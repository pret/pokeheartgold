#include "field/overlay_01_022053EC.h"

#include "global.h"

#include "constants/scrcmd.h"

#include "billboard.h"
#include "field_system.h"
#include "follow_mon.h"
#include "map_object.h"
#include "overlay_01_021F72DC.h"
#include "overlay_01_021F8D80.h"
#include "overlay_01_021F944C.h"
#include "overlay_01_022031C0.h"
#include "overlay_25.h"
#include "palette.h"
#include "poke_overlay.h"
#include "scrcmd.h"
#include "script_pokemon_util.h"
#include "unk_02023694.h"
#include "unk_02054648.h"
#include "unk_02062108.h"
#include "unk_020658D4.h"
#include "vram_transfer_manager.h"

FS_EXTERN_OVERLAY(OVY_25);

static int thunk_GetMoveModelNoBySpriteId(u32 spriteID);
static void ov01_0220596C(SysTask *task, void *data);
static BOOL ov01_02205B14(TaskManager *taskManager);
static int ov01_02205CF0(FieldSystem *fieldSystem, UnkStruct_02205AEC *unkStruct);
static BOOL ov01_02205DB4(TaskManager *taskManager);
static BOOL ov01_02205F00(TaskManager *taskManager);
static void ov01_02206028(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject);
static BOOL ov01_0220610C(TaskManager *taskManager);

BOOL ScrCmd_StartTrainerHouseBattle(ScriptContext *ctx) {
    int trainerHouseTrainerID = FieldSystem_VarGet(ctx->fieldSystem, ScriptReadHalfword(ctx));
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_25), OVY_LOAD_ASYNC);
    TrainerHouse_StartBattle(ctx->fieldSystem, trainerHouseTrainerID);
    UnloadOverlayByID(FS_OVERLAY_ID(OVY_25));
    return TRUE;
}

void ov01_02205424(FieldSystem *fieldSystem) { // FieldSystem_FollowMon_SetUnk15_True
    fieldSystem->followMon.unk15 = TRUE;
}

int GetAcceleratedMovementInDirection(int direction, int movement) {
    int movementsWalkSlow[4] = { MOVEMENT_WALK_SLOW_UP, MOVEMENT_WALK_SLOW_DOWN, MOVEMENT_WALK_SLOW_LEFT, MOVEMENT_WALK_SLOW_RIGHT };
    int movementsStep[4] = { MOVEMENT_STEP_UP, MOVEMENT_STEP_DOWN, MOVEMENT_STEP_LEFT, MOVEMENT_STEP_RIGHT };
    int movementsWalkFast[4] = { MOVEMENT_WALK_FAST_UP, MOVEMENT_WALK_FAST_DOWN, MOVEMENT_WALK_FAST_LEFT, MOVEMENT_WALK_FAST_RIGHT };
    int movementsWalkFaster[4] = { MOVEMENT_WALK_FASTER_UP, MOVEMENT_WALK_FASTER_DOWN, MOVEMENT_WALK_FASTER_LEFT, MOVEMENT_WALK_FASTER_RIGHT };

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
        { 0, FX32_CONST(8), FX32_CONST(12), FX32_CONST(8),  0,              0,              0,              0,              0,              0,              0,              0,              0,              0,             0,             0             },
        { 0, FX32_CONST(6), FX32_CONST(8),  FX32_CONST(10), FX32_CONST(12), FX32_CONST(10), FX32_CONST(8),  FX32_CONST(6),  0,              0,              0,              0,              0,              0,             0,             0             },
        { 0, FX32_CONST(6), FX32_CONST(8),  FX32_CONST(8),  FX32_CONST(10), FX32_CONST(10), FX32_CONST(12), FX32_CONST(12), FX32_CONST(12), FX32_CONST(12), FX32_CONST(12), FX32_CONST(10), FX32_CONST(10), FX32_CONST(8), FX32_CONST(8), FX32_CONST(6) },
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

BOOL ov01_0220553C(LocalMapObject *mapObject) {
    int id = MapObject_GetID(mapObject);
    if (id != obj_partner_poke && id != obj_daycare_poke_1 && id != obj_daycare_poke_2) {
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

    return ((u8)data >> 4) & 15;
}

u8 ov01_022055B0(LocalMapObject *mapObject) {
    u16 data = MapObject_GetParam(mapObject, 1);

    if (MapObject_GetID(mapObject) != 253) {
        return 0;
    }

    return (u8)data & 15;
}

u8 ov01_022055DC(LocalMapObject *mapObject) {
    u16 data = MapObject_GetParam(mapObject, 1);

    if (MapObject_GetID(mapObject) != 253) {
        return 0;
    }

    return (data >> 8) & 15;
}

void ov01_02205604(LocalMapObject *mapObject, int *x, int *z) {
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

void ov01_02205664(LocalMapObject *mapObject, int *x, int *z) {
    u8 facingDirection = MapObject_GetFacingDirection(mapObject);
    *x = MapObject_GetPreviousXCoord(mapObject);
    *z = MapObject_GetPreviousZCoord(mapObject);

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

u8 MapObject_GetMetatileBehaviorInDirection(LocalMapObject *mapObject, u32 direction) {
    FieldSystem *fieldSystem = MapObject_GetFieldSystem(mapObject);
    u32 x = MapObject_GetXCoord(mapObject);
    u32 z = MapObject_GetZCoord(mapObject);

    switch (direction) {
    case DIR_NORTH:
        z--;
        break;
    case DIR_SOUTH:
        z++;
        break;
    case DIR_EAST:
        x--;
        break;
    case DIR_WEST:
        x++;
        break;
    case DIR_SOUTHEAST:
        x++;
        z++;
        break;
    case DIR_SOUTHWEST:
        x--;
        z++;
        break;
    }

    return GetMetatileBehavior(fieldSystem, x, z);
}

void ov01_02205720(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject, u32 direction1, u32 direction2) {
    VecFx32 positionVector;
    MapObject_CopyPositionVector(playerMapObject, &positionVector);

    switch (direction1) {
    case DIR_NORTH:
        positionVector.z -= FX32_CONST(16);
        break;
    case DIR_SOUTH:
        positionVector.z += FX32_CONST(16);
        break;
    case DIR_EAST:
        positionVector.x += FX32_CONST(16);
        break;
    case DIR_WEST:
        positionVector.x -= FX32_CONST(16);
        break;
    }

    MapObject_SetPositionFromVectorAndDirection(followMonMapObject, &positionVector, direction2);
}

void ov01_02205784(LocalMapObject *mapObject) {
    ov01_0220329C(mapObject, 0);
}

void FieldSystem_SetFollowMonBesidePlayer(FieldSystem *fieldSystem, u8 direction) {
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

void ov01_022057DC(MapObjectManager *manager) {
    int i, unkVal;
    UnkStruct_MapObjectManager_18 *unkStruct = MapObjectManager_GetUnkStruct18(manager);

    u8 *item = ResourceHeap_GetItemData(unkStruct->unk_FC, 22);
    unkVal = *((int *)item);

    u8 *item2 = item + sizeof(int) + 2 * unkVal + unkVal;

    for (i = 0; i < unkVal; i++) {
        item2[i] = 1;
    }
}

void ov01_02205808(int arg0, LocalMapObject *mapObject, void *arg2) {
    BillboardResources billboardResources;

    ov01_021F9744(MapObject_GetManager(mapObject), MapObject_GetSpriteID(mapObject), &billboardResources);
    u32 id = MapObject_GetID(mapObject);

    if (id != 253 && id != 250 && id != 251) {
        return;
    }

    ov01_02205870(arg0, mapObject, arg2, &billboardResources);
    sub_02023EC8(arg2, &billboardResources);
    sub_02023EE0(arg2, ov01_021FA44C(MapObject_GetFacingDirection(mapObject)));
    sub_02023F40(arg2, 0);
}

void ov01_02205870(BOOL arg0, LocalMapObject *mapObject, void *arg2_unused, BillboardResources *billboardResources) {
    UnkStruct_MapObjectManager_18 *unkStruct = MapObjectManager_GetUnkStruct18(MapObject_GetManager(mapObject));

    u32 id = arg0 ? 22 : 21;

    BillboardGfxSequence_SetData(ResourceHeap_GetItemData(unkStruct->unk_FC, id), &billboardResources->gfxSequence);
}

void ov01_0220589C(int arg0_unused, LocalMapObject *mapObject, void *arg2) {
    UnkStruct_0220589C *unkStruct = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_0220589C));
    MI_CpuFill8(unkStruct, 0, 4);

    u32 moveModelID = thunk_GetMoveModelNoBySpriteId((u32)(MapObject_GetParam(mapObject, 2) << 0xF) >> 0x10);
    NNSG3dResFileHeader *resFileHeader = NARC_AllocAndReadWholeMember(MapObjectManager_GetMapModelNarc(MapObject_GetManager(mapObject)), moveModelID, HEAP_ID_FIELD2);

    unkStruct->resFileHeader = resFileHeader;
    NNSG3dResTex *resTex = NNS_G3dGetTex(resFileHeader);
    u16 *palette = sub_02020888(resTex, 0);
    unkStruct->texData = GetTextureDataVRAMBuffer(resTex, 0);
    MIi_CpuCopy16(palette, unkStruct->palette, 16 * sizeof(u16));
    TintPalette_GrayScale(unkStruct->palette, 16);
    TintPalette_CustomTone(unkStruct->palette, 16, 256, 180, 0);
    GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_PLTT, (u32)((u16)sub_02023FB0(arg2) * 8), unkStruct->palette, 32);
    int unk94 = sub_02023FA0(arg2);
    GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_VRAM, (u32)((u16)sub_02023FA0(arg2)) * 8, unkStruct->texData, ((u32)(0x7FFF0000 & unk94) >> 0x10) * 16);
    SysTask_CreateOnVWaitQueue(ov01_0220596C, unkStruct, 0);
}

static void ov01_0220596C(SysTask *task, void *data) {
    UnkStruct_0220589C *unkStruct;
    unkStruct = (UnkStruct_0220589C *)data;

    if (!GF_GetNumPendingVramTransferTasks()) {
        SysTask_Destroy(task);
        Heap_Free(unkStruct->resFileHeader);
        Heap_Free(unkStruct);
    }
}

void FollowMon_SetFollowingMovement(int movement, int x, int z, FollowMon *mon) {
    mon->movement = movement;
    mon->x = x;
    mon->z = z;

    if (mon->unk1C == 3) {
        mon->unk1C = 2;
    } else if (mon->unk1C == 0) {
        mon->unk1C = 1;
    }
}

void ov01_022059AC(FieldSystem *fieldSystem) {
    if (fieldSystem->followMon.unk15) {
        if (fieldSystem->followMon.active == FALSE) {
            FollowMon_InitMapObject(fieldSystem->mapObjectManager, PlayerAvatar_GetXCoord(fieldSystem->playerAvatar), PlayerAvatar_GetZCoord(fieldSystem->playerAvatar), PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar), fieldSystem->location->mapId);
            LocalMapObject *followerObject = fieldSystem->followMon.mapObject;
            if (fieldSystem->followMon.active == TRUE) {
                ov01_021F9048(followerObject);
            }
        } else if (!FollowMon_GetPermissionBySpeciesAndMap(FollowMon_GetSpecies(fieldSystem->followMon.mapObject), fieldSystem->location->mapId)) {
            MapObject_Remove(fieldSystem->followMon.mapObject);
            fieldSystem->followMon.active = FALSE;
        }
    }

    fieldSystem->followMon.unk15 = FALSE;
}

void FieldSystem_SetFollowMonY(FieldSystem *fieldSystem, fx32 y) {
    VecFx32 positionVector;

    if (FollowMon_IsActive(fieldSystem)) {
        LocalMapObject *followMonMapObject = FollowMon_GetMapObject(fieldSystem);
        MapObject_CopyPositionVector(followMonMapObject, &positionVector);
        positionVector.y = y;
        MapObject_SetPositionVector(followMonMapObject, &positionVector);
    }
}

enum {
    STATE_02205A60_START = 0,
    STATE_02205A60_1,
    STATE_02205A60_2,
};

BOOL ov01_02205A60(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    if (!FollowMon_IsActive(fieldSystem)) {
        return TRUE;
    }

    LocalMapObject *followMonMapObject = fieldSystem->followMon.mapObject;

    switch (*state) {
    case STATE_02205A60_START:
        if (MapObject_CheckMovementPaused(followMonMapObject)) {
            MapObject_UnpauseMovement(followMonMapObject);
            *state = STATE_02205A60_1;
        } else {
            *state = STATE_02205A60_2;
        }
        break;
    case STATE_02205A60_1:
        if (MapObject_IsMovementPaused(followMonMapObject) && MapObject_AreBitsSetForMovementScriptInit(followMonMapObject)) {
            MapObject_PauseMovement(followMonMapObject);
            return TRUE;
        }
        break;
    case STATE_02205A60_2:
        if (MapObject_IsMovementPaused(followMonMapObject) && MapObject_AreBitsSetForMovementScriptInit(followMonMapObject)) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void ov01_02205AEC(FieldSystem *fieldSystem) {
    UnkStruct_02205AEC *unkStruct;

    unkStruct = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_02205AEC));
    unkStruct->state = 0;
    unkStruct->unk1 = 0;
    unkStruct->unk2 = 0;
    unkStruct->unk3 = 0;
    TaskManager_Call(fieldSystem->taskman, ov01_02205B14, unkStruct);
}

enum {
    STATE_02205B14_START = 0,
    STATE_02205B14_1,
    STATE_02205B14_2,
    STATE_02205B14_3,
    STATE_02205B14_4,
    STATE_02205B14_5,
    STATE_02205B14_6,
    STATE_02205B14_DONE,
};

static BOOL ov01_02205B14(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_02205AEC *env = TaskManager_GetEnvironment(taskManager);

    switch (env->state) {
    case STATE_02205B14_START:
        if (!FollowMon_IsActive(fieldSystem)) {
            Heap_Free(env);
            return TRUE;
        }

        if (FollowMon_IsVisible(fieldSystem)) {
            Heap_Free(env);
            return TRUE;
        }

        MapObject_UnpauseMovement(FollowMon_GetMapObject(fieldSystem));
        env->state++;
    case STATE_02205B14_1:
        if (MapObject_IsMovementPaused(FollowMon_GetMapObject(fieldSystem))) {
            env->state = ov01_02205CF0(fieldSystem, env);
        }
        break;
    case STATE_02205B14_2:
        u32 movements[2] = { MOVEMENT_STEP_LEFT, MOVEMENT_STEP_UP };
        LocalMapObject *followMonMapObject = FollowMon_GetMapObject(fieldSystem);
        if (MapObject_IsMovementPaused(followMonMapObject)) {
            MapObject_SetHeldMovement(followMonMapObject, movements[env->unk3++]);
            if (env->unk3 >= 2) {
                env->state++;
            }
        }
        break;
    case STATE_02205B14_3:
        followMonMapObject = FollowMon_GetMapObject(fieldSystem);
        if (MapObject_IsMovementPaused(followMonMapObject)) {
            MapObject_SetHeldMovement(followMonMapObject, MOVEMENT_FACE_UP);
            env->state++;
        }
        break;
    case STATE_02205B14_4:
        s8 sp8[8] = { 4, 4, 4, 2, 2, 2, 0, 0 };

        s8 sp0[8] = { 1, 2, 2, 3, 3, 2, 2, 0 };

        followMonMapObject = FollowMon_GetMapObject(fieldSystem);

        int x = FX32_CONST(2);
        if (env->unk44 == FALSE) {
            x *= -1;
        }

        VecFx32 positionVector;
        MapObject_CopyPositionVector(followMonMapObject, &positionVector);
        positionVector.z -= sp8[env->unk1] * FX32_CONST(1);
        positionVector.x += x;
        positionVector.y += sp0[env->unk1] * FX32_CONST(1);
        MapObject_SetPositionVector(followMonMapObject, &positionVector);

        env->unk1++;
        if (env->unk1 >= 8) {
            env->state++;
        }
        break;
    case STATE_02205B14_5:
        ov01_0220329C(FollowMon_GetMapObject(fieldSystem), 3);
        env->state++;
        break;
    case STATE_02205B14_6:
        env->unk2++;
        if (env->unk2 >= 20) {
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, DIR_NORTH);
            VecFx32 coords = {
                .x = FX32_ONE,
                .y = FX32_ONE,
                .z = FX32_ONE,
            };
            sub_02023E78(ov01_021F771C(fieldSystem->mapObjectManager), &coords);
            sub_02069E84(fieldSystem->followMon.mapObject, 1);
            env->state++;
        }
        break;
    case STATE_02205B14_DONE:
        Heap_Free(env);
        return TRUE;
    }
    return FALSE;
}

int ov01_02205CF0(FieldSystem *fieldSystem, UnkStruct_02205AEC *unkStruct) {
    u32 playerObjectX = MapObject_GetXCoord(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar));
    u32 playerObjectZ = MapObject_GetZCoord(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar));

    u32 followMonObjectX = MapObject_GetXCoord(FollowMon_GetMapObject(fieldSystem));
    u32 followMonObjectZ = MapObject_GetZCoord(FollowMon_GetMapObject(fieldSystem));

    if (followMonObjectX == playerObjectX && followMonObjectZ == playerObjectZ + 1) {
        unkStruct->unk44 = TRUE;
        return 2;
    }

    if (followMonObjectX == playerObjectX + 1 && followMonObjectZ == playerObjectZ) {
        unkStruct->unk44 = FALSE;
        return 3;
    }

    if (followMonObjectX + 1 == playerObjectX && followMonObjectZ == playerObjectZ) {
        unkStruct->unk44 = TRUE;
        return 3;
    }

    GF_ASSERT(FALSE);
    return 2;
}

BOOL ov01_02205D68(FieldSystem *fieldSystem) {
    if (!FollowMon_IsActive(fieldSystem)) {
        return FALSE;
    }

    if (FollowMon_IsVisible(fieldSystem)) {
        sub_0206A054(fieldSystem);
        FieldSystem_SetFollowMonBesidePlayer(fieldSystem, DIR_NORTH);
        return FALSE;
    }

    UnkStruct_02205D68 *unkStruct = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_02205D68));
    unkStruct->count = 0;
    TaskManager_Call(fieldSystem->taskman, ov01_02205DB4, unkStruct);

    return TRUE;
}

enum {
    STATE_02205DB4_START = 0,
    STATE_02205DB4_1,
    STATE_02205DB4_2,
    STATE_02205DB4_3,
    STATE_02205DB4_FREE,
};

static BOOL ov01_02205DB4(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_02205D68 *env = TaskManager_GetEnvironment(taskManager);

    u32 *state = TaskManager_GetStatePtr(taskManager);
    switch (*state) {
    case STATE_02205DB4_START:
        MapObject_UnpauseMovement(FollowMon_GetMapObject(fieldSystem));
        (*state)++;
    case STATE_02205DB4_1:
        if (MapObject_IsMovementPaused(FollowMon_GetMapObject(fieldSystem))) {
            (*state)++;
        }
        break;
    case STATE_02205DB4_2:
        LocalMapObject *followMonMapObject = FollowMon_GetMapObject(fieldSystem);
        u32 moveModelID = thunk_GetMoveModelNoBySpriteId(MapObject_GetSpriteID(followMonMapObject));
        NNSG3dResFileHeader *resFileHeader = NARC_AllocAndReadWholeMember(MapObjectManager_GetMapModelNarc(fieldSystem->mapObjectManager), moveModelID, HEAP_ID_FIELD2);
        MI_CpuCopy16(NNS_G3dGetPlttData(NNS_G3dGetTex(resFileHeader)), env->unk4, sizeof(u32) * 16);
        Heap_Free(resFileHeader);
        ov01_0220329C(followMonMapObject, 1);
        (*state)++;
        break;
    case STATE_02205DB4_3:
        env->count++;
        if (env->count >= 20) {
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, DIR_NORTH);

            VecFx32 coords = {
                .x = FX32_ONE,
                .y = FX32_ONE,
                .z = FX32_ONE,
            };

            void *temp_r0 = ov01_021F771C(fieldSystem->mapObjectManager);
            sub_02023E78(temp_r0, &coords);
            int sp4 = sub_02023FB0(temp_r0);
            GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_PLTT, ((u16)sub_02023FB0(temp_r0)) * 8, env->unk4, ((u32)(sp4 & 0xFFFF0000) >> 0x10) * 8);
            sub_0206A054(fieldSystem);
            sub_02069E28(FollowMon_GetMapObject(fieldSystem), 0);
            (*state)++;
        }
        break;
    case STATE_02205DB4_FREE:
        Heap_Free(env);
        return TRUE;
    }

    return FALSE;
}

void ov01_02205EE0(TaskManager *taskManager) {
    int *waitFrame = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(int));
    *waitFrame = NULL;
    TaskManager_Call(taskManager, ov01_02205F00, waitFrame);
}

enum {
    STATE_02205F00_START = 0,
    STATE_02205F00_1,
    STATE_02205F00_2,
    STATE_02205F00_3,
    STATE_02205F00_4,
    STATE_02205F00_5,
    STATE_02205F00_DONE,
};

static BOOL ov01_02205F00(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    int *waitFrame = TaskManager_GetEnvironment(taskManager);

    u32 *state = TaskManager_GetStatePtr(taskManager);
    switch (*state) {
    case STATE_02205F00_START:
        sub_020659CC(fieldSystem->followMon.mapObject);
        sub_0205F484(fieldSystem->followMon.mapObject);
        (*state)++;
        break;
    case STATE_02205F00_1:
        if (MapObject_AreBitsSetForMovementScriptInit(fieldSystem->followMon.mapObject) == TRUE) {
            ov01_02206028(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), fieldSystem->followMon.mapObject);
            (*state)++;
        }
        break;
    case STATE_02205F00_2:
        if (MapObject_AreBitsSetForMovementScriptInit(fieldSystem->followMon.mapObject) == TRUE) {
            MapObject_SetFacingDirection(fieldSystem->followMon.mapObject, MapObject_GetFacingDirection(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar)));
            (*state)++;
        }
        break;
    case STATE_02205F00_3:
        (*waitFrame)++;
        if (*waitFrame > 10) {
            (*state)++;
        }
        break;
    case STATE_02205F00_4:
        if (MapObject_AreBitsSetForMovementScriptInit(fieldSystem->followMon.mapObject) == TRUE) {
            sub_0206A040(fieldSystem->followMon.mapObject, FALSE);
            MapObject_SetHeldMovement(fieldSystem->followMon.mapObject, MovementCommand_TurnCommandTowardsDirection(MapObject_GetFacingDirection(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar)), MOVEMENT_JUMP_NEAR_FAST_UP));
            (*state)++;
        }
        break;
    case STATE_02205F00_5:
        if (MapObject_AreBitsSetForMovementScriptInit(fieldSystem->followMon.mapObject) == TRUE) {
            ov01_0220329C(fieldSystem->followMon.mapObject, 2);
            sub_0206A054(fieldSystem);
            (*state)++;
        }
        break;
    case STATE_02205F00_DONE:
        Heap_Free(waitFrame);
        return TRUE;
    }
    return FALSE;
}

static void ov01_02206028(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject) {
    u32 playerX = MapObject_GetXCoord(playerMapObject);
    u32 playerZ = MapObject_GetZCoord(playerMapObject);

    u32 followMonX = MapObject_GetXCoord(followMonMapObject);
    u32 followMonZ = MapObject_GetZCoord(followMonMapObject);

    int followerXDiff = playerX - followMonX;
    int followerZDiff = playerZ - followMonZ;

    MapObject_GetFacingDirection(playerMapObject); // Does nothing. The FollowMon's facing direction is set along with their movement below.

    if (followerXDiff < 0) {
        MapObject_SetHeldMovement(followMonMapObject, MOVEMENT_WALK_SLOW_LEFT);
    } else if (followerXDiff > 0) {
        MapObject_SetHeldMovement(followMonMapObject, MOVEMENT_WALK_SLOW_RIGHT);
    } else if (followerZDiff < 0) {
        MapObject_SetHeldMovement(followMonMapObject, MOVEMENT_WALK_SLOW_UP);
    } else if (followerZDiff > 0) {
        MapObject_SetHeldMovement(followMonMapObject, MOVEMENT_WALK_SLOW_DOWN);
    }
}

static int thunk_GetMoveModelNoBySpriteId(u32 spriteID) {
    int moveModelID = GetMoveModelNoBySpriteId(spriteID);

    if (moveModelID < 0) {
        GF_ASSERT(FALSE);
        moveModelID = 0;
    }

    return moveModelID;
}

void FieldSystem_SetFollowMonFacingDirection(FieldSystem *fieldSystem, int direction) {
    if (FollowMon_IsActive(fieldSystem)) {
        MapObject_SetFacingDirection(fieldSystem->followMon.mapObject, direction);
    }
}

BOOL ov01_022060B8(FieldSystem *fieldSystem, u8 arg1, u8 arg2) {
    if (!FollowMon_IsActive(fieldSystem)) {
        return FALSE;
    }

    if (FollowMon_IsVisible(fieldSystem)) {
        return FALSE;
    }

    if (arg1 == 0) {
        return FALSE;
    }

    UnkStruct_022060B8 *env = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(UnkStruct_022060B8));
    MI_CpuFill8(env, 0, sizeof(UnkStruct_022060B8));
    env->unk1 = arg1;
    env->unk3 = arg2;
    TaskManager_Call(fieldSystem->taskman, ov01_0220610C, env);
    return TRUE;
}

enum {
    STATE_0220610C_START = 0,
    STATE_0220610C_1,
    STATE_0220610C_2,
    STATE_0220610C_DONE,
};

static BOOL ov01_0220610C(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_022060B8 *env = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);
    int temp_r5;

    switch (*state) {
    case STATE_0220610C_START:
        u32 moveModelID = thunk_GetMoveModelNoBySpriteId(MapObject_GetSpriteID(FollowMon_GetMapObject(fieldSystem)));
        NNSG3dResFileHeader *resFileHeader = NARC_AllocAndReadWholeMember(MapObjectManager_GetMapModelNarc(fieldSystem->mapObjectManager), moveModelID, HEAP_ID_FIELD2);
        NNSG3dResTex *resTex = NNS_G3dGetTex(resFileHeader);
        MIi_CpuCopy16(NNS_G3dGetPlttData(resTex), env->unk4, 32 * sizeof(u16));
        Heap_Free(resFileHeader);
        (*state)++;
        break;
    case STATE_0220610C_1:
        if (env->unk2) {
            env->unk2--;
        } else {
            env->count += env->unk1;
            if (env->count >= 16) {
                env->count = 16;
                (*state)++;
            }

            BlendPalette(env->unk4, env->unk44, 32, env->count, GX_RGBA(31, 31, 31, 1));
            void *temp_r0_6 = ov01_021F771C(fieldSystem->mapObjectManager);
            temp_r5 = sub_02023FB0(temp_r0_6);
            GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_PLTT, ((u16)sub_02023FB0(temp_r0_6)) * 8, env->unk44, ((u32)(0xFFFF0000 & temp_r5) >> 0x10) * 8);
            env->unk2 = env->unk3;
        }
        break;
    case STATE_0220610C_2:
        if (env->unk2 != 0) {
            env->unk2--;
        } else {
            env->count -= env->unk1;
            if (env->count <= 0) {
                (*state)++;
            }

            BlendPalette(env->unk4, env->unk44, 32, env->count, GX_RGBA(31, 31, 31, 1));
            void *temp_r0_8 = ov01_021F771C(fieldSystem->mapObjectManager);
            temp_r5 = sub_02023FB0(temp_r0_8);
            GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_PLTT, ((u16)sub_02023FB0(temp_r0_8)) * 8, env->unk44, ((u32)(0xFFFF0000 & temp_r5) >> 0x10) * 8);
            env->unk2 = env->unk3;
        }
        break;
    case STATE_0220610C_DONE:
        Heap_Free(env);
        return TRUE;
    }
    return FALSE;
}

BOOL FieldSystem_IsFollowMonAdjacentToPlayer(FieldSystem *fieldSystem) {
    if (!FollowMon_IsHidden(fieldSystem)) {
        return FALSE;
    }

    LocalMapObject *playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
    LocalMapObject *followMonObject = fieldSystem->followMon.mapObject;

    u32 playerX = MapObject_GetXCoord(playerMapObject);
    u32 playerZ = MapObject_GetZCoord(playerMapObject);

    u32 followMonX = MapObject_GetXCoord(followMonObject);
    u32 followMonZ = MapObject_GetZCoord(followMonObject);

    if (playerX == followMonX) {
        if (playerZ + 1 == followMonZ || playerZ - 1 == followMonZ) {
            return TRUE;
        }
    } else if (playerZ == followMonZ && (playerX + 1 == followMonX || playerX - 1 == followMonX)) {
        return TRUE;
    }

    return FALSE;
}

u8 FieldSystem_GetIndexOfFirstAliveMonInParty(FieldSystem *fieldSystem) {
    return GetIdxOfFirstAliveMonInParty_CrashIfNone(SaveArray_Party_Get(fieldSystem->saveData));
}
