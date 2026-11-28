#include "field/overlay_01_022053EC.h"

#include "global.h"

#include "field_system.h"
#include "map_object.h"
#include "overlay_01_022031C0.h"
#include "overlay_25.h"
#include "poke_overlay.h"
#include "scrcmd.h"
#include "unk_020658D4.h"

FS_EXTERN_OVERLAY(OVY_25);

BOOL ScrCmd_StartTrainerHouseBattle(ScriptContext* ctx) {
    int trainerHouseTrainerID = FieldSystem_VarGet(ctx->fieldSystem, ScriptReadHalfword(ctx));
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_25), OVY_LOAD_ASYNC);
    TrainerHouse_StartBattle(ctx->fieldSystem, trainerHouseTrainerID);
    UnloadOverlayByID(FS_OVERLAY_ID(OVY_25));
    return TRUE;
}

void ov01_02205424(FieldSystem *fieldSystem) { // FieldSystem_FollowMon_SetUnk15_True
    fieldSystem->followMon.unk15 = 1;
}

extern int ov01_02209710[4]; // = { MOVEMENT_WALK_FASTER_UP, MOVEMENT_WALK_FASTER_DOWN, MOVEMENT_WALK_FASTER_LEFT, MOVEMENT_WALK_FASTER_RIGHT };
extern int ov01_02209720[4]; // = { MOVEMENT_WALK_SLOW_UP, MOVEMENT_WALK_SLOW_DOWN, MOVEMENT_WALK_SLOW_LEFT, MOVEMENT_WALK_SLOW_RIGHT };
extern int ov01_02209730[4]; // = { MOVEMENT_STEP_UP, MOVEMENT_STEP_DOWN, MOVEMENT_STEP_LEFT, MOVEMENT_STEP_RIGHT };
extern int ov01_02209740[4]; // = { MOVEMENT_WALK_FAST_UP, MOVEMENT_WALK_FAST_DOWN, MOVEMENT_WALK_FAST_LEFT, MOVEMENT_WALK_FAST_RIGHT };

int ov01_0220542C(int direction, int movement) { // ChangeDirectionAndAccelerateWalk?
    int movementsWalkSlow[4];
    movementsWalkSlow = ov01_02209720;
    int movementsStep[4];
    movementsStep = ov01_02209730;
    int movementsWalkFast[4];
    movementsWalkFast = ov01_02209740;
    int movementsWalkFaster[4];
    movementsWalkFaster = ov01_02209710;

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == movementsWalkSlow[i]) {
            return movementsStep[direction];
        }
    }

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == movementsStep[i]) {
            return movementsWalkFast[direction];
        }
    }

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == movementsWalkFast[i]) {
            return movementsWalkFaster[direction];
        }
    }
    
    GF_ASSERT(FALSE);
    return MOVEMENT_FACE_UP;
}

fx32 ov01_022054E0(LocalMapObject *mapObject) {
    int temp_r0;
    
    fx32 ov01_02209750[3][16] = {
        {
            0,FX32_CONST(8),
            FX32_CONST(12),FX32_CONST(8),
            0,0,
            0,0,
            0,0,
            0,0,
            0,0,
            0,0
        },
        {
            0,FX32_CONST(6),
            FX32_CONST(8),FX32_CONST(10),
            FX32_CONST(12),FX32_CONST(10),
            FX32_CONST(8),FX32_CONST(6),
            0,0,
            0,0,
            0,0,
            0,0
        },
        {
            0,FX32_CONST(6),
            FX32_CONST(8),FX32_CONST(6),
            FX32_CONST(10),FX32_CONST(10),
            FX32_CONST(12),FX32_CONST(12),
            FX32_CONST(12),FX32_CONST(12),
            FX32_CONST(12),FX32_CONST(10),
            FX32_CONST(10),FX32_CONST(8),
            FX32_CONST(8),FX32_CONST(6)
        },
    };

    if (ov01_02205584(mapObject)) {
        return 0;
    }
    
    u8 temp_r5 = sub_020659A8(mapObject);
    if (!temp_r5) {
        return 0;
    }
    
    temp_r0 = sub_0206599C(mapObject);
    
    GF_ASSERT(temp_r0 < 16);
    
    temp_r5--;
    
    return ov01_02209750[temp_r5][temp_r0];
}

BOOL ov01_0220553C(LocalMapObject *mapObject) { // Possibly following pokemon?
    int id = MapObject_GetID(mapObject);
    if (id != 253 && id != 250 && id != 251) {
        return FALSE;
    }

    return MapObject_GetParam(mapObject, 2) & 1;
}

BOOL ov01_02205564(LocalMapObject *mapObject) {
    int id = MapObject_GetSpriteID(mapObject);
    if (id >= 415 && id <= 420) {
        return TRUE;
    }
    
    return FALSE;
}

u8 ov01_02205584(LocalMapObject *mapObject) { // Some sort of directional flags?
    u16 data = MapObject_GetParam(mapObject, 1);
    
    if (MapObject_GetID(mapObject) != 253) {
        return 0;
    }
    
    return (((u8)data >> 4) & 15);
}

u8 ov01_022055B0(LocalMapObject *mapObject) {
    u16 data = MapObject_GetParam(mapObject, 1);
    
    if (MapObject_GetID(mapObject) != 253) {
        return 0;
    }
    
    return ((u8)data & 15);
}

u8 ov01_022055DC(LocalMapObject *mapObject) {
    u16 data = MapObject_GetParam(mapObject, 1);

    if (MapObject_GetID(mapObject) != 253) {
        return 0;
    }
    
    return ((data >> 8) & 15);
}

void ov01_02205604(LocalMapObject *obj, int *x, int *z) {
    u8 facingDirection = MapObject_GetFacingDirection(mapObject);
    *x = MapObject_GetXCoord(mapObject);
    *z = MapObject_GetZCoord(mapObject);

    switch (facingDirection) {
        case DIR_NORTH:
            (*z)++;
            break;
        case DIR_SOUTH:
            (*z)--;
            break;
        case DIR_WEST:
            (*x)++;
            break;
        case DIR_EAST:
            (*x)--;
            break;
        default:
            GF_ASSERT(FALSE);
    }
}

void ov01_02205664(LocalMapObject *obj, int *x, int *z) {
    u8 facingDirection = MapObject_GetFacingDirection(obj);
    *x = MapObject_GetPreviousXCoord(obj);
    *z = MapObject_GetPreviousZCoord(obj);

    switch(facingDirection) {
        case DIR_NORTH:
            (*z)++;
            break;
        case DIR_SOUTH:
            (*z)--;
            break;
        case DIR_WEST:
            (*x)++;
            break;
        case DIR_EAST:
            (*x)--;
            break;
        default:
            GF_ASSERT(FALSE);
    }
}

u8 ov01_022056C4(LocalMapObject *mapObject, u32 arg1) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    
    switch (arg1) {
        case 0:
            z--;
            break;
        case 1:
            z++;
            break;
        case 3:
            x--;
            break;
        case 2:
            x++;
            break;
        case 4:
            x++;
            z++;
            break;
        case 5:
            x--;
            z++;
            break;
    }

    return GetMetatileBehavior(fieldSystem, x, z);
}

void ov01_02205720(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject, u32 arg2, u32 direction) {
    VecFx32 positionVector;
    MapObject_CopyPositionVector(playerMapObject, &positionVector);
    
    switch (arg2) {
        case 0:
            positionVector.z -= FX32_CONST(16);
            break;
        case 1:
            positionVector.z += FX32_CONST(16);
            break;
        case 3:
            positionVector.x += FX32_CONST(16);
            break;
        case 2:
            positionVector.x -= FX32_CONST(16);
            break;
    }
    
    MapObject_SetPositionFromVectorAndDirection(followMonMapObject, &positionVector, direction);
}

void ov01_02205784(LocalMapObject *mapObject) {
    ov01_0220329C(mapObject, 0);
}

void ov01_02205790(FieldSystem *fieldSystem, u8 direction) {
    VecFx32 position;

    if (FollowMon_IsActive(fieldSystem)) {
        LocalMapObject *followMonMapObject = FollowMon_GetMapObject(fieldSystem);
        MapObject_CopyPositionVector(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), &position);
        MapObject_SetPositionFromVectorAndDirection(followMonMapObject, &position, direction);
    }
}

BOOL FollowMon_IsVisible(FieldSystem *fieldSystem) {
    return MapObject_CheckVisible(FollowMon_GetMapObject(fieldSystem));
}

void ov01_022057D0(FieldSystem *fieldSystem) {
    sub_020659B8(FollowMon_GetMapObject(fieldSystem));
}

