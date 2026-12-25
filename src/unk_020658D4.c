#include "unk_020658D4.h"

#include "global.h"

#include "constants/movements.h"
#include "constants/player_avatar.h"

#include "field/overlay_01_021FEEEC.h"
#include "field/overlay_01_021FF854.h"
#include "field/overlay_01_021FFECC.h"
#include "field/overlay_01_022031C0.h"
#include "field/overlay_01_022053EC.h"

#include "field_system.h"
#include "follow_mon.h"
#include "map_object.h"
#include "metatile_behavior.h"
#include "overworld_animation_manager.h"
#include "player_avatar.h"
#include "unk_02054648.h"
#include "unk_0205FD20.h"
#include "unk_02062108.h"
#include "unk_020632B0.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 x;
    s16 z;
    u16 unk8;
    u16 unkA_0 : 1;
    u16 unkA_1 : 2;
    u16 unkA_3 : 13;
} UnkStruct_020658D4;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 x;
    s16 z;
    u16 unk6;
    LocalMapObject *mapObject;
} UnkStruct_02065FFC;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    OverworldAnimationManager *overworldAnimationManager;
} UnkStruct_0206A0BC;

static BOOL sub_02065CD0(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static void sub_02065CFC(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static BOOL sub_02065D24(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static void sub_02065D58(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static u32 sub_02065D78(LocalMapObject *mapObject);
static BOOL sub_02065DF4(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static BOOL MapObject_ForceSetHeldMovementFromPlayer_TowardsPlayer(LocalMapObject *mapObject);
static BOOL MapObject_ForceSetHeldMovementFromPlayer(LocalMapObject *mapObject);
static BOOL sub_02066150(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct);
static void sub_020661CC(LocalMapObject *mapObject_unused, UnkStruct_02065FFC *unkStruct, LocalMapObject *mapObject);
static BOOL sub_020661F0(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct);
static BOOL sub_0206623C(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct);
static u32 sub_02066444(u32 movement);
static void sub_020664D8(LocalMapObject *mapObject);

static int (*const Unk_020FE3CC[])(LocalMapObject *mapObject, UnkStruct_0206A0BC *unkStruct);
static int (*const Unk_020FE3D4[])(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct);

static int (*const Unk_020FE404[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static int (*const Unk_020FE414[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);
static int (*const Unk_020FE424[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct);

void sub_020658D4(LocalMapObject *mapObject) {
    sub_02065CD0(mapObject, sub_0205F370(mapObject, sizeof(UnkStruct_020658D4)));
    sub_0205F328(mapObject, 0);
    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearFlag18(mapObject, FALSE);
}

void sub_02065900(LocalMapObject *mapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);

    if (sub_02065CD0(mapObject, unkStruct) == FALSE) {
        return;
    }

    MapObject_ClearFlag18(mapObject, FALSE);

    while (Unk_020FE404[unkStruct->unk0](mapObject, unkStruct) == TRUE) {
        (void)0;
    }
}

void sub_02065938(LocalMapObject *mapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);

    if (sub_02065CD0(mapObject, unkStruct) == FALSE) {
        return;
    }

    while (Unk_020FE414[unkStruct->unk0](mapObject, unkStruct) == TRUE) {
        (void)0;
    }
}

void sub_02065968(LocalMapObject *mapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);

    if (sub_02065CD0(mapObject, unkStruct) == FALSE) {
        return;
    }

    while (Unk_020FE424[unkStruct->unk0](mapObject, unkStruct) == TRUE) {
        (void)0;
    }
}

void sub_02065998(LocalMapObject *mapObject) {
    return;
}

u8 sub_0206599C(LocalMapObject *mapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);
    return unkStruct->unk3;
}

u32 sub_020659A8(LocalMapObject *mapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);
    return unkStruct->unkA_1;
}

void sub_020659B8(LocalMapObject *followMonMapObject) {
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(followMonMapObject);
    unkStruct->unkA_0 = TRUE;
}

void sub_020659CC(LocalMapObject *mapObject) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);
    UnkStruct_020658D4 *unkStruct = MapObject_GetUnkD8(mapObject);

    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);
    MapObject_ClearFlagsBits(mapObject, MAPOBJECTFLAG_UNK5);
    MapObject_SetMovementCommand(mapObject, MOVEMENT_NONE);
    MapObject_SetMovementStep(mapObject, 0);

    unkStruct->unk0 = 0;

    fieldSystem->followMon.movement = MOVEMENT_FACE_UP;
    fieldSystem->followMon.unk1C = 0;

    fieldSystem->followMon.x = 0;
    fieldSystem->followMon.z = 0;

    MapObject_SetPositionFromXYZAndDirection(mapObject, MapObject_GetXCoord(mapObject), MapObject_GetYCoord(mapObject), MapObject_GetZCoord(mapObject), MapObject_GetFacingDirection(mapObject));
}

static BOOL sub_02065A4C(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);

    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);

    if (fieldSystem->followMon.unk1C == 1) {
        fieldSystem->followMon.unk1C = 2;
        return FALSE;
    } else if (fieldSystem->followMon.unk1C == 2) {
        sub_02065D58(mapObject, unkStruct);

        if (fieldSystem->followMon.x == MapObject_GetXCoord(mapObject) && fieldSystem->followMon.z == MapObject_GetZCoord(mapObject)) {
            fieldSystem->followMon.unk1C = 0;
            unkStruct->unk0 = 3;
            if (sub_02069E14(mapObject) && !unkStruct->unkA_0) {
                if (sub_02069EAC(mapObject)) {
                    ov01_0220329C(mapObject, 0);
                    sub_02069E84(mapObject, 0);
                } else {
                    sub_02069DC8(mapObject, 0);
                }
                sub_020664D8(mapObject);
            }

            if (Movement_IsJumpFar(sub_02065D78(mapObject))) {
                sub_02069E28(mapObject, PlayerAvatar_GetFacingDirection(FieldSystem_GetPlayerAvatar(fieldSystem)));
            }
            return TRUE;
        }

        if (sub_02065DF4(mapObject, unkStruct) == TRUE) {
            if (sub_02069E14(mapObject)) {
                if (sub_02069EAC(mapObject)) {
                    ov01_0220329C(mapObject, 0);
                    sub_02069E84(mapObject, 0);
                } else {
                    sub_02069DC8(mapObject, 0);
                }

                sub_020664D8(mapObject);
            }

            MapObject_SetSingleMovement(mapObject);
            fieldSystem->followMon.unk1C = 3;
            return TRUE;
        }
    } else if (fieldSystem->followMon.unk1C == 3) {
        fieldSystem->followMon.unk1C = 0;
    }

    return FALSE;
}

static BOOL sub_02065B70(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);

    if (sub_02065D24(mapObject, unkStruct) == TRUE) {
        sub_02065D58(mapObject, unkStruct);

        if (sub_02069E14(mapObject)) {
            if (sub_02069EAC(mapObject)) {
                ov01_0220329C(mapObject, 0);
                sub_02069E84(mapObject, 0);
            } else {
                sub_02069DC8(mapObject, 0);
            }

            sub_020664D8(mapObject);
        }

        if (MapObject_ForceSetHeldMovementFromPlayer_TowardsPlayer(mapObject) == TRUE) {
            MapObject_SetSingleMovement(mapObject);
            unkStruct->unk0++;
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL sub_02065BE8(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);

    if (sub_02065D24(mapObject, unkStruct) == TRUE) {
        sub_02065D58(mapObject, unkStruct);
        if (MapObject_ForceSetHeldMovementFromPlayer(mapObject) == TRUE) {
            MapObject_SetSingleMovement(mapObject);
            unkStruct->unk0++;
            return TRUE;
        }
    }

    return FALSE;
}

static BOOL sub_02065C2C(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    if (sub_02062428(mapObject) == TRUE) {
        MapObject_ClearSingleMovement(mapObject);
        unkStruct->unk0 = 0;
    }

    return FALSE;
}

static BOOL sub_02065C48(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    if (sub_02062428(mapObject) == TRUE) {
        unkStruct->unk2++;
        if (unkStruct->unk2 >= 2) {
            MapObject_ClearSingleMovement(mapObject);
            unkStruct->unk0 = 0;
            unkStruct->unk3 = 0;
            unkStruct->unkA_1 = 0;
            return FALSE;
        }

        MapObject_ForceSetHeldMovement(mapObject, sub_02069ED4(mapObject));
    }

    unkStruct->unk3++;
    return FALSE;
}

static BOOL sub_02065C90(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    LocalMapObject *playerMapObject = PlayerAvatar_GetMapObject(playerAvatar);

    if (MapObject_TestFlagsBits(playerMapObject, MAPOBJECTFLAG_UNK4) == TRUE && MapObject_TestFlagsBits(playerMapObject, MAPOBJECTFLAG_UNK5) == TRUE) {
        unkStruct->unk0 = 0;
    }

    if (PlayerAvatar_GetPlayerMoveState(playerAvatar) == PLAYER_MOVE_STATE_END) {
        unkStruct->unk0 = 0;
    }

    return FALSE;
}

static int (*const Unk_020FE404[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) = {
    sub_02065A4C,
    sub_02065C2C,
    sub_02065C48,
    sub_02065C90
};

static int (*const Unk_020FE414[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) = {
    sub_02065B70,
    sub_02065C2C,
    sub_02065C48,
    sub_02065C90
};

static int (*const Unk_020FE424[])(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) = {
    sub_02065BE8,
    sub_02065C2C,
    sub_02065C48,
    sub_02065C90
};

static BOOL sub_02065CD0(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    if (MapObjectManager_GetFirstActiveObjectWithMovement1(MapObject_GetManager(mapObject)) == NULL) {
        unkStruct->unk1 = 0;
        return FALSE;
    }

    if (unkStruct->unk1 == 0) {
        sub_02065CFC(mapObject, unkStruct);
    }

    return TRUE;
}

static void sub_02065CFC(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    unkStruct->unk1 = 1;
    unkStruct->x = PlayerAvatar_GetXCoord(playerAvatar);
    unkStruct->z = PlayerAvatar_GetZCoord(playerAvatar);
    unkStruct->unk8 = 0xFF;
}

static BOOL sub_02065D24(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    if (playerAvatar) {
        int playerX = PlayerAvatar_GetXCoord(playerAvatar);
        int playerZ = PlayerAvatar_GetZCoord(playerAvatar);
        if (playerX != unkStruct->x || playerZ != unkStruct->z) {
            return TRUE;
        }
    }

    return FALSE;
}

static void sub_02065D58(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    unkStruct->x = PlayerAvatar_GetXCoord(playerAvatar);
    unkStruct->z = PlayerAvatar_GetZCoord(playerAvatar);
}

static u32 sub_02065D78(LocalMapObject *mapObject) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);
    PlayerAvatar *unused = FieldSystem_GetPlayerAvatar(fieldSystem);

    u32 facingDirection = fieldSystem->followMon.movement - MOVEMENT_RUN_UP;
    switch (facingDirection) {
    case DIR_NORTH:
        return MOVEMENT_WALK_FAST_UP;
    case DIR_SOUTH:
        return MOVEMENT_WALK_FAST_DOWN;
    case DIR_WEST:
        return MOVEMENT_WALK_FAST_LEFT;
    case DIR_EAST:
        return MOVEMENT_WALK_FAST_RIGHT;
    }
    return fieldSystem->followMon.movement;
}

static u32 GetPlayerMovement_DecelerateIfRun(LocalMapObject *mapObject) {
    u32 movement = MapObject_GetMovementCommand(PlayerAvatar_GetMapObject(FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject))));

    u32 facingDirection = movement - MOVEMENT_RUN_UP;
    switch (facingDirection) {
    case DIR_NORTH:
        return MOVEMENT_WALK_FAST_UP;
    case DIR_SOUTH:
        return MOVEMENT_WALK_FAST_DOWN;
    case DIR_WEST:
        return MOVEMENT_WALK_FAST_LEFT;
    case DIR_EAST:
        return MOVEMENT_WALK_FAST_RIGHT;
    }
    return movement;
}

static BOOL sub_02065DF4(LocalMapObject *mapObject, UnkStruct_020658D4 *unkStruct) {
    u8 var0;

    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    u32 playerPreviousX = PlayerAvatar_GetPreviousXCoord(playerAvatar);
    u32 playerPreviousZ = PlayerAvatar_GetPreviousZCoord(playerAvatar);

    if (x != playerPreviousX || z != playerPreviousZ) {
        u32 movement = sub_02065D78(mapObject);
        u32 direction = GetDirectionBetweenPoints(x, z, playerPreviousX, playerPreviousZ);
        u32 unkDirection = sub_02069EC0(mapObject);
        BOOL isJumpFar = Movement_IsJumpFar(movement);
        var0 = 1;
        u32 alteredMovement;
        if (unkDirection != DIR_NORTH) {
            if (isJumpFar) {
                alteredMovement = GetAcceleratedMovementInDirection(unkDirection, GetWalkSlowMovementInDirection(unkDirection));
                unkStruct->unkA_1 = sub_02066444(alteredMovement);
                sub_02069E50(mapObject, alteredMovement);
                var0 = 2;
                unkStruct->unk2 = 0;
                unkStruct->unk3 = 0;
                sub_02069E28(mapObject, PlayerAvatar_GetFacingDirection(playerAvatar));
            } else if (!PlayerAvatar_CheckStep(playerAvatar)) {
                return FALSE;
            } else {
                alteredMovement = GetAcceleratedMovementInDirection(unkDirection, movement);
                unkStruct->unkA_1 = sub_02066444(alteredMovement);
                sub_02069E50(mapObject, alteredMovement);
                var0 = 2;
                unkStruct->unk2 = 0;
                unkStruct->unk3 = 0;
                sub_02069E28(mapObject, DIR_NORTH);
            }
        } else if (isJumpFar) {
            alteredMovement = GetWalkSlowMovementInDirection(direction);
            sub_02069E28(mapObject, PlayerAvatar_GetFacingDirection(playerAvatar));
        } else {
            alteredMovement = MovementCommand_TurnCommandTowardsDirection(direction, movement);
        }

        MapObject_ForceSetHeldMovement(mapObject, alteredMovement);
        unkStruct->unk0 = var0;
        return TRUE;
    }

    return FALSE;
}

static BOOL MapObject_ForceSetHeldMovementFromPlayer_TowardsPlayer(LocalMapObject *mapObject) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));

    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    u32 playerPreviousX = PlayerAvatar_GetPreviousXCoord(playerAvatar);
    u32 playerPreviousZ = PlayerAvatar_GetPreviousZCoord(playerAvatar);

    if (x != playerPreviousX || z != playerPreviousZ) {
        u32 movement = GetPlayerMovement_DecelerateIfRun(mapObject);
        u32 direction = GetDirectionBetweenPoints(x, z, playerPreviousX, playerPreviousZ);

        if (movement == MOVEMENT_NONE) {
            GF_ASSERT(FALSE);
            return FALSE;
        }

        MapObject_ForceSetHeldMovement(mapObject, MovementCommand_TurnCommandTowardsDirection(direction, movement));
        return TRUE;
    }
    return FALSE;
}

static BOOL MapObject_ForceSetHeldMovementFromPlayer(LocalMapObject *mapObject) {
    PlayerAvatar *playerAvatar = FieldSystem_GetPlayerAvatar(MapObject_GetFieldSystem(mapObject));
    u32 x_unused = MapObject_GetXCoord(mapObject);
    u32 z_unused = MapObject_GetZCoord(mapObject);
    u32 playerPreviousX_unused = PlayerAvatar_GetPreviousXCoord(playerAvatar);
    u32 playerPreviousZ_unused = PlayerAvatar_GetPreviousZCoord(playerAvatar);

    u32 movement = GetPlayerMovement_DecelerateIfRun(mapObject);
    if (movement == MOVEMENT_NONE) {
        return FALSE;
    }

    MapObject_ForceSetHeldMovement(mapObject, movement);
    return TRUE;
}

void sub_02065FFC(LocalMapObject *mapObject) {
    UnkStruct_02065FFC *unkStruct = sub_0205F370(mapObject, sizeof(UnkStruct_02065FFC));
    sub_02066150(mapObject, unkStruct);
    sub_0205F328(mapObject, 0);
    MapObject_ClearSingleMovement(mapObject);
    unkStruct->unk1 = 0;
}

void sub_02066024(LocalMapObject *mapObject) {
    UnkStruct_02065FFC *unkStruct = MapObject_GetUnkD8(mapObject);
    if (!sub_02066150(mapObject, unkStruct)) {
        return;
    }

    while (Unk_020FE3D4[unkStruct->unk0](mapObject, unkStruct) == TRUE) {
        (void)0;
    }
}

void sub_02066054(LocalMapObject *mapObject) {
    return;
}

void sub_02066058(LocalMapObject *mapObject) {
    UnkStruct_02065FFC *unkStruct = MapObject_GetUnkD8(mapObject);
    unkStruct->unk1 = 0;
}

static BOOL sub_02066064(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) {
    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);

    if (sub_020661F0(mapObject, unkStruct) == TRUE && sub_0206623C(mapObject, unkStruct) == TRUE) {
        MapObject_SetSingleMovement(mapObject);
        unkStruct->unk0++;
        return TRUE;
    }

    return FALSE;
}

static BOOL sub_020660A0(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) {
    if (!sub_02062428(mapObject)) {
        return FALSE;
    }

    MapObject_ClearSingleMovement(mapObject);
    unkStruct->unk0 = 0;

    return FALSE;
}

static int (*const Unk_020FE3D4[])(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) = {
    sub_02066064,
    sub_020660A0
};

LocalMapObject *sub_020660C0(LocalMapObject *lastTalked) {
    int index = 0;
    LocalMapObject *mapObjectToCheck;

    u32 mapObjectType = MapObject_GetType(lastTalked);
    int mapID = MapObject_GetMapID(lastTalked);
    int trainerID = MapObject_GetTrainerID(lastTalked);
    MapObjectManager *mapObjectManager = MapObject_GetManager(lastTalked);

    switch (mapObjectType) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        while (MapObjectManager_GetNextObjectWithFlagFromIndex(mapObjectManager, &mapObjectToCheck, &index, MAPOBJECTFLAG_ACTIVE) == TRUE) {
            if (lastTalked != mapObjectToCheck && mapID == MapObject_GetMapID(mapObjectToCheck) && trainerID == MapObject_GetTrainerID(mapObjectToCheck)) {
                return mapObjectToCheck;
            }
        }
    }

    return NULL;
}

static BOOL sub_02066150(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) {
    int mapID;
    u32 trainerID;

    MapObjectManager *mapObjectManager = MapObject_GetManager(mapObject);
    int index = 0;
    mapID = MapObject_GetMapID(mapObject);
    trainerID = MapObject_GetTrainerID(mapObject);

    LocalMapObject *mapObjectToCheck;
    while (MapObjectManager_GetNextObjectWithFlagFromIndex(mapObjectManager, &mapObjectToCheck, &index, MAPOBJECTFLAG_ACTIVE) == TRUE) {
        if (mapObject != mapObjectToCheck && mapID == MapObject_GetMapID(mapObjectToCheck) && trainerID == MapObject_GetTrainerID(mapObjectToCheck)) {
            if (unkStruct->unk1 == 0) {
                sub_020661CC(mapObject, unkStruct, mapObjectToCheck);
            }
            return TRUE;
        }
    }

    unkStruct->unk1 = 0;
    return FALSE;
}

static void sub_020661CC(LocalMapObject *mapObject_unused, UnkStruct_02065FFC *unkStruct, LocalMapObject *mapObject) {
    unkStruct->unk1 = 1;
    unkStruct->x = MapObject_GetXCoord(mapObject);
    unkStruct->z = MapObject_GetZCoord(mapObject);
    unkStruct->unk6 = 0xFF;
    unkStruct->mapObject = mapObject;
}

static BOOL sub_020661F0(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) {
    LocalMapObject *unkMapObject = unkStruct->mapObject;
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    u32 unkPreviousX = MapObject_GetPreviousXCoord(unkMapObject);
    u32 unkPreviousZ = MapObject_GetPreviousZCoord(unkMapObject);

    if ((x != unkPreviousX || z != unkPreviousZ) && (MapObject_CheckSingleMovement(unkMapObject) == TRUE || MapObject_GetFlagsBitsMask(unkMapObject, (MapObjectFlagBits)(MAPOBJECTFLAG_MOVEMENT_PAUSED | MAPOBJECTFLAG_UNK11 | MAPOBJECTFLAG_UNK12)) == 0)) {
        return TRUE;
    }

    return FALSE;
}

static BOOL sub_0206623C(LocalMapObject *mapObject, UnkStruct_02065FFC *unkStruct) {
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    u32 unkX = MapObject_GetXCoord(unkStruct->mapObject);
    u32 unkZ = MapObject_GetZCoord(unkStruct->mapObject);
    u32 unkPreviousX = MapObject_GetPreviousXCoord(unkStruct->mapObject);
    u32 unkPreviousZ = MapObject_GetPreviousZCoord(unkStruct->mapObject);

    if (x == unkX && z == unkZ) {
        return FALSE;
    }

    u32 direction = GetDirectionBetweenPoints(x, z, unkPreviousX, unkPreviousZ);
    x += GetDeltaXByFacingDirection(direction);
    z += GetDeltaZByFacingDirection(direction);

    if (x != unkX || z != unkZ) {
        MapObject_ForceSetHeldMovement(mapObject, MovementCommand_TurnCommandTowardsDirection(direction, MOVEMENT_STEP_UP));
        return TRUE;
    }

    return FALSE;
}

static void sub_020662C4(LocalMapObject *mapObject, u8 arg1) {
    UnkStruct_0206A0BC *unkStruct = sub_0205F370(mapObject, sizeof(UnkStruct_0206A0BC));

    unkStruct->unk1 = arg1;

    sub_0205F328(mapObject, 0);
    MapObject_ClearSingleMovement(mapObject);
    MapObject_SetFlagsBits(mapObject, MAPOBJECTFLAG_HIDE_SHADOW);

    VecFx32 facingVector = { 0, FX32_ONE * -32, 0 };
    MapObject_SetFacingVector(mapObject, &facingVector);
}

void sub_0206630C(LocalMapObject *mapObject) {
    sub_020662C4(mapObject, 0);
}

void sub_02066318(LocalMapObject *mapObject) {
    sub_020662C4(mapObject, 1);
}

void sub_02066324(LocalMapObject *mapObject) {
    sub_020662C4(mapObject, 2);
}

void sub_02066330(LocalMapObject *mapObject) {
    sub_020662C4(mapObject, 3);
}

void sub_0206633C(LocalMapObject *mapObject) {
    UnkStruct_0206A0BC *unkStruct = MapObject_GetUnkD8(mapObject);

    while (Unk_020FE3CC[unkStruct->unk0](mapObject, unkStruct) == TRUE) {
        (void)0;
    }
}

void sub_02066360(LocalMapObject *mapObject) {
    OverworldAnimationManager *overworldAnimationManager = sub_0206642C(mapObject);

    if (overworldAnimationManager != NULL) {
        FieldEffectManager_FinishAnimationManager(overworldAnimationManager);
    }
}

void sub_02066370(LocalMapObject *mapObject) {
    UnkStruct_0206A0BC *unkStruct = MapObject_GetUnkD8(mapObject);

    unkStruct->unk0 = 0;
    sub_02066420(mapObject, NULL);

    if (unkStruct->unk2 == 0) {
        VecFx32 facingVector = { 0, (FX32_ONE * -32), 0 };

        MapObject_SetFacingVector(mapObject, &facingVector);
        MapObject_SetFlagsBits(mapObject, MAPOBJECTFLAG_HIDE_SHADOW);
    }
}

static BOOL sub_020663B4(LocalMapObject *mapObject, UnkStruct_0206A0BC *unkStruct) {
    if (unkStruct->unk2 == 0) {
        sub_02066420(mapObject, ov01_021FFF5C(mapObject, unkStruct->unk1));
    }

    MapObject_ClearSingleMovement(mapObject);
    MapObject_ClearEndMovement(mapObject);
    unkStruct->unk0++;

    return FALSE;
}

static BOOL sub_020663E4(LocalMapObject *mapObject, UnkStruct_0206A0BC *unkStruct) {
    if (unkStruct->unk2 == 0) {
        if (sub_0206642C(mapObject) == NULL && sub_0205F73C(mapObject) == TRUE) {
            sub_02066420(mapObject, ov01_021FFF5C(mapObject, unkStruct->unk1));
        }
        MapObject_SetFlagsBits(mapObject, MAPOBJECTFLAG_HIDE_SHADOW);
    }

    return FALSE;
}

static int (*const Unk_020FE3CC[])(LocalMapObject *mapObject, UnkStruct_0206A0BC *unkStruct) = {
    sub_020663B4,
    sub_020663E4
};

void sub_02066420(LocalMapObject *mapObject, OverworldAnimationManager *overworldAnimationManager) {
    UnkStruct_0206A0BC *unkStruct = MapObject_GetUnkD8(mapObject);
    unkStruct->overworldAnimationManager = overworldAnimationManager;
}

OverworldAnimationManager *sub_0206642C(LocalMapObject *mapObject) {
    UnkStruct_0206A0BC *unkStruct = MapObject_GetUnkD8(mapObject);
    return unkStruct->overworldAnimationManager;
}

void sub_02066438(LocalMapObject *mapObject) {
    UnkStruct_0206A0BC *unkStruct = MapObject_GetUnkD8(mapObject);
    unkStruct->unk2 = 1;
}

static u32 sub_02066444(u32 movement) {
    u32 sStepMovements[] = { MOVEMENT_STEP_UP, MOVEMENT_STEP_DOWN, MOVEMENT_STEP_LEFT, MOVEMENT_STEP_RIGHT };
    u32 sWalkFastMovements[] = { MOVEMENT_WALK_FAST_UP, MOVEMENT_WALK_FAST_DOWN, MOVEMENT_WALK_FAST_LEFT, MOVEMENT_WALK_FAST_RIGHT };
    u32 sWalkFasterMovements[] = { MOVEMENT_WALK_FASTER_UP, MOVEMENT_WALK_FASTER_DOWN, MOVEMENT_WALK_FASTER_LEFT, MOVEMENT_WALK_FASTER_RIGHT };

    for (u8 direction = DIR_NORTH; direction < DIR_MAX; direction++) {
        if (movement == sStepMovements[direction]) {
            return 3;
        }
    }

    for (u8 direction = DIR_NORTH; direction < DIR_MAX; direction++) {
        if (movement == sWalkFastMovements[direction]) {
            return 2;
        }
    }

    for (u8 direction = DIR_NORTH; direction < DIR_MAX; direction++) {
        if (movement == sWalkFasterMovements[direction]) {
            return 1;
        }
    }

    GF_ASSERT(FALSE);
    return 0;
}

static void sub_020664D8(LocalMapObject *mapObject) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);
    u16 metatileBehavior = GetMetatileBehavior(fieldSystem, x, z);

    if (MetatileBehavior_IsTallGrass(metatileBehavior) == TRUE) {
        ov01_021FF070(mapObject, 0);
    } else if (MetatileBehavior_IsVeryTallGrass(metatileBehavior) == TRUE) {
        ov01_021FF8F0(mapObject, 0);
    }

    if (ov01_022055DC(mapObject) != 0) {
        u8 facingDirection = MapObject_GetFacingDirection(mapObject);
        if (facingDirection == DIR_WEST || facingDirection == DIR_EAST) {
            ov01_02205604(mapObject, &x, &z);
            metatileBehavior = GetMetatileBehavior(fieldSystem, x, z);

            if (MetatileBehavior_IsTallGrass(metatileBehavior) == TRUE) {
                ov01_021FF0E4(mapObject, 1, x, z, 1);
                return;
            }

            if (MetatileBehavior_IsVeryTallGrass(metatileBehavior) == TRUE) {
                ov01_021FF964(mapObject, 1, x, z, 1);
            }
        }
    }
}
