#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "field_effect_helpers.h"
#include "field_player_avatar.h"
#include "main.h"
#include "party_menu.h"
#include "pokeride.h"
#include "sprite.h"
#include "surfable.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"
#include "constants/moves.h"
#include "constants/species.h"

extern const struct OamData gObjectEventBaseOam_32x32;
extern const struct OamData gObjectEventBaseOam_64x64;
extern const struct SpriteTemplate *const gFieldEffectObjectTemplatePointers[];

extern void SynchroniseSurfAnim(struct ObjectEvent *playerObj, struct Sprite *sprite);
extern void SynchroniseSurfPosition(struct ObjectEvent *playerObj, struct Sprite *sprite);
extern void UpdateBobbingEffect(struct ObjectEvent *playerObj, struct Sprite *playerSprite, struct Sprite *sprite);

static void CreateOverlaySprite(u16 graphicsId, const union AnimCmd *const *overlayAnims);
static void UpdateSurfMonOverlay(struct Sprite *sprite);

struct RideablePokemon
{
    u16 species;
    u8 trainerPose;
};

static EWRAM_DATA u16 sCurrentSurfMon = {0};
static bool16 sFreezeSurfBlob = FALSE;

static u16 GetSurfMonSpecies(void)
{
    u8 i;
	u16 species;
	
	i = gSaveBlock1Ptr->rideMonIndex;
    if (i >= PARTY_SIZE)
        return SPECIES_NONE;

	species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
    return species;
}

u32 CreateSurfablePokemonSprite(void)
{
    u8 spriteId;
    struct Sprite *sprite;
    u8 surfMon = gSaveBlock1Ptr->rideMonIndex;
    u16 species = GetMonData(&gPlayerParty[surfMon], MON_DATA_SPECIES);
    
    u16 graphicsId = GetMonGraphicsId(&gPlayerParty[surfMon]);

    const struct ObjectEventGraphicsInfo *graphicsInfo;
    graphicsInfo = GetObjectEventGraphicsInfo(graphicsId, MOVEMENTSTATE_SURFING);

    SetSpritePosToOffsetMapCoords((s16 *)&gFieldEffectArguments[0], (s16 *)&gFieldEffectArguments[1], 8, 8);

    if (species != SPECIES_NONE && species < NUM_SPECIES)
    {
        spriteId = CreateObjectGraphicsSprite(graphicsId, UpdateSurfBlobFieldEffect, gFieldEffectArguments[0], gFieldEffectArguments[1], 0x96, MOVEMENTSTATE_SURFING);
        gSprites[spriteId].anims = gSurfablePokemonAnimTable;
        if (gSpeciesInfo[species].overworldAnimsSurfingOverlay != NULL)
        {
            CreateOverlaySprite(graphicsId, gSpeciesInfo[species].overworldAnimsSurfingOverlay);
        }
    }
    else
    { 
		// Create surf blob
        LoadObjectEventPalette(FLDEFFOBJ_SURF_BLOB);
        spriteId = CreateSpriteAtEnd(gFieldEffectObjectTemplatePointers[FLDEFFOBJ_SURF_BLOB], gFieldEffectArguments[0], gFieldEffectArguments[1], 0x96);
    }

    if (spriteId != MAX_SPRITES)
    {
        sprite = &gSprites[spriteId];
        sprite->coordOffsetEnabled = TRUE;
        sprite->data[2] = gFieldEffectArguments[2];
        sprite->data[3] = -1;
        sprite->data[6] = -1;
        sprite->data[7] = -1;
    }
    FieldEffectActiveListRemove(FLDEFF_SURF_BLOB);
    return spriteId;
}

static void CreateOverlaySprite(u16 graphicsId, const union AnimCmd *const *overlayAnims)
{
    u8 overlaySprite;
    u8 subpriority;
    struct Sprite *sprite;

    subpriority = gSprites[gPlayerAvatar.spriteId].subpriority - 1;
    overlaySprite = CreateObjectGraphicsSprite(graphicsId, UpdateSurfMonOverlay, gFieldEffectArguments[0], gFieldEffectArguments[1], subpriority, MOVEMENTSTATE_SURFING);

    if (overlaySprite != MAX_SPRITES)
    {
        sprite = &gSprites[overlaySprite];
        sprite->anims = overlayAnims;
        StartSpriteAnim(sprite, 0);
        sprite->coordOffsetEnabled = TRUE;
        sprite->data[2] = gFieldEffectArguments[2];
        sprite->data[3] = -1;
        sprite->data[6] = -1;
        sprite->data[7] = -1;
        sprite->oam.priority = 2;
    }
    SetSurfBlob_BobState(overlaySprite, BOB_PLAYER_AND_MON);
}

static void UpdateSurfMonOverlay(struct Sprite *sprite)
{
    struct ObjectEvent *playerObj;
    struct Sprite *linkedSprite;
    u8 subpriority;
	
    playerObj = &gObjectEvents[gPlayerAvatar.objectEventId];
    linkedSprite = &gSprites[playerObj->spriteId];
	
    // Fix for Fishing whilst surfing having overlay sprite "bob" up and down appropriately, unfortunately breaks proper "jump" onto Surfing Pokemon - Needs further investigation to fix.
	if (GetFreezeSurfBlob())
	{
		SynchroniseSurfAnim(playerObj, sprite);
		SynchroniseSurfPosition(playerObj, sprite);
	}
	else
	{
    SynchroniseSurfAnim(playerObj, sprite);
    SynchroniseSurfPosition(playerObj, sprite);
	UpdateBobbingEffect(playerObj, linkedSprite, sprite);
	}

    // Reset the subpriority for the overlay sprite so it shows on top of the player
    // We need this here so the subprio is correct after a screen transition (e.g. after exiting a battle)
    subpriority = gSprites[gPlayerAvatar.spriteId].subpriority - 1;
    sprite->subpriority = subpriority;

    if (linkedSprite->animNum < MOVEMENT_ACTION_DELAY_16)
    {
        sprite->x = linkedSprite->x;
        sprite->y = linkedSprite->y + 8;
        sprite->y2 = linkedSprite->y2;
    }
    if (!(gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_SURFING))
        DestroySprite(sprite);
}

void SetFreezeSurfBlob(bool16 state)
{
    sFreezeSurfBlob = state;
}

bool16 GetFreezeSurfBlob(void)
{
    return sFreezeSurfBlob;
}