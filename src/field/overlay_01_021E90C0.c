#include "field/overlay_01_021E90C0.h"

#include "global.h"

#include "constants/sndseq.h"

#include "field/fieldmap.h"
#include "field/map_prop_animation.h"
#include "field/overlay_01_021FB878.h"
#include "field/overlay_01_022053EC.h"

#include "follow_mon.h"
#include "map_header.h"
#include "unk_02005D10.h"
#include "unk_02054648.h"
#include "unk_02055BF0.h"
#include "unk_02062108.h"

static void ov01_021E95CC(Camera *camera, u8 *arg1);
static void ov01_021E9610(Camera *camera, u8 *arg1);
static u16 GetCamPathID(u32 modelID);
static u16 GetDoorSE(FieldSystem *fieldSystem, u32 doorFileID, BOOL open);
static BOOL ov01_021EA1F4(FieldSystem *fieldSystem, u32 doorFileID);

UnkStruct_021E90C0 *UnkStruct_021E90C0_Alloc(void) {
    UnkStruct_021E90C0 *unkStruct = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(UnkStruct_021E90C0));

    unkStruct->state = 0;
    unkStruct->unk1C = 0;

    return unkStruct;
}

void UnkStruct_021E90C0_Free(UnkStruct_021E90C0 *unkStruct) {
    Heap_Free(unkStruct);
}

void ov01_021E90DC(const int x, const int z, UnkStruct_021E90C0 *unkStruct) {
    unkStruct->x = x;
    unkStruct->z = z;
}

static const CameraTranslationPathTemplate sDoorCamPaths[2] = {
    { .sub = {
          .angleX = 0xE882,
          .perspectiveAngle = 0x5C1,
          .position = { 0, 0x5D4C3, 0xFFFDC043 },
      },
     .distance = 0x29AEC1 },
    { .sub = {
          .angleX = 0xE262,
          .perspectiveAngle = 0x5C1,
          .position = { 0, 0x5209B, 0xFFFC6BDA },
      },
     .distance = 0x2C7EC1 }
};

enum {
    STATE_021E90E4_START = 0,
    STATE_021E90E4_1,
    STATE_021E90E4_2,
    STATE_021E90E4_3,
    STATE_021E90E4_4,
    STATE_021E90E4_5,
    STATE_021E90E4_100 = 100,
    STATE_021E90E4_101,
};

BOOL ov01_021E90E4(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data) {
    LocalMapObject *playerMapObject;

    switch (data->state) {
    case STATE_021E90E4_START:
        data->unk10 = 0;
        data->unkD = 0;

        MtxFx22 hitbox;
        TerrainCollisionHitbox_Init(data->x, data->z, -1, -1, 3, 1, &hitbox);

        data->unkC = 1;

        BOOL hasModels = FALSE;
        u32 modelID;
        NARC *narc = ov01_021FB904(fieldSystem->areaDataManager);
        u32 *modelIDs = sub_02054D10(fieldSystem, HEAP_ID_FIELD1, 4, &hitbox, 0);

        MapProp *mapProp;
        UnkStruct_021E8894 unkStruct;

        for (int i = 0; i < 4; i++) {
            if (modelIDs[i]) {
                NARC_ReadWholeMember(narc, modelIDs[i], &unkStruct);
                if (unkStruct.unk4) {
                    sub_02054AE4(fieldSystem, modelIDs[i], &hitbox, &mapProp);
                    hasModels = TRUE;
                    modelID = modelIDs[i];
                    break;
                }
            }
        }

        Heap_Free(modelIDs);

        if (hasModels) {
            u32 animCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimationManager, modelID);
            if (animCount == 0) {
                return TRUE;
            }

            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1, modelID, renderObject, model, texture, animCount, 1, FALSE);
            ov01_021E90B0(fieldSystem->mapPropOneShotAnimationManager, 1, 1); // New to HGSS
        } else {
            return TRUE;
        }

        data->camPathID = GetCamPathID(modelID); // New to HGSS
        if (data->camPathID != 0xFFFF) {
            data->state = STATE_021E90E4_100;
        } else {
            data->state++;
        }
        break;
    case STATE_021E90E4_1:
        u32 doorFileID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1);
        if (!ov01_021EA1F4(fieldSystem, doorFileID)) {
            Camera_ClearFixedTarget(fieldSystem->camera);
            data->unk10 = 1;
        }

        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 0, GetDoorSE(fieldSystem, doorFileID, TRUE));
        data->state++;
        break;
    case STATE_021E90E4_2:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1)) {
            data->state++;
        }
        break;
    case STATE_021E90E4_3:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHeldMovement(playerMapObject, MOVEMENT_STEP_UP);

        if (FollowMon_IsActive(fieldSystem) && !FollowMon_IsVisible(fieldSystem)) {
            FollowMon_SetFollowingMovement(MOVEMENT_STEP_UP, MapObject_GetPreviousXCoord(playerMapObject), MapObject_GetPreviousZCoord(playerMapObject), &fieldSystem->followMon);
        }
        data->state++;
        break;
    case STATE_021E90E4_4:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            if (FollowMon_IsActive(fieldSystem)) {
                LocalMapObject *followMonMapObject = FollowMon_GetMapObject(fieldSystem);
                if (MapObject_IsMovementPaused(followMonMapObject) == TRUE) {
                    MapObject_ClearHeldMovementIfActive(playerMapObject);
                    MapObject_ClearHeldMovementIfActive(followMonMapObject);
                    data->state++;
                }
            } else {
                data->state++;
            }
        }
        break;
    case STATE_021E90E4_5:
        MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), TRUE);
        return TRUE;
    case STATE_021E90E4_100:
        Camera_SetPerspectiveClippingPlane(0x96000, 0x456000, fieldSystem->camera);
        GFCameraTranslationWrapper *camTransWrap = CreateCameraTranslationWrapper(HEAP_ID_FIELD1, fieldSystem->camera);
        data->camTransWrap = camTransWrap;
        SetCameraTranslationPath(camTransWrap, (CameraTranslationPathTemplate *)&sDoorCamPaths[data->camPathID], 24);
        data->state++;
        break;
    case STATE_021E90E4_101:
        if (IsCameraTranslationFinished(data->camTransWrap)) {
            DeleteCameraTranslationWrapper(data->camTransWrap);
            data->unk1C = 1;
            data->state = STATE_021E90E4_1;
        }
        break;
    }

    if (data->unk10 && !data->unk1C) {
        ov01_021E95CC(fieldSystem->camera, &data->unkD);
    }

    return FALSE;
}

enum {
    STATE_021E9374_START = 0,
    STATE_021E9374_1,
    STATE_021E9374_2,
    STATE_021E9374_3,
    STATE_021E9374_4,
    STATE_021E9374_5,
    STATE_021E9374_6,
};

BOOL ov01_021E9374(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data) {
    switch (data->state) {
    case STATE_021E9374_START:
        data->unk10 = 0;
        data->unkD = 0;

        MtxFx22 hitbox;
        TerrainCollisionHitbox_Init(data->x, data->z, -1, 0, 3, 1, &hitbox);

        data->unkC = 1;

        BOOL hasModels = FALSE;
        u32 modelID;
        NARC *narc = ov01_021FB904(fieldSystem->areaDataManager);
        u32 *modelIDs = sub_02054D10(fieldSystem, HEAP_ID_FIELD1, 4, &hitbox, 0);

        MapProp *mapProp;
        UnkStruct_021E8894 unkStruct;

        for (int i = 0; i < 4; i++) {
            if (modelIDs[i]) {
                NARC_ReadWholeMember(narc, modelIDs[i], &unkStruct);
                if (unkStruct.unk4) {
                    sub_02054AE4(fieldSystem, modelIDs[i], &hitbox, &mapProp);
                    hasModels = TRUE;
                    modelID = modelIDs[i];
                    break;
                }
            }
        }

        Heap_Free(modelIDs);

        u32 animCount = 0;
        if (hasModels) {
            animCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimationManager, modelID);
            if (animCount == 0) {
                FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
                data->state = STATE_021E9374_6;
                return FALSE;
            }

            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1, modelID, renderObject, model, texture, animCount, 1, 0);
        } else {
            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
            data->state = STATE_021E9374_6;
            return FALSE;
        }

        data->cameraAngle = Camera_GetPerspectiveAngle(fieldSystem->camera);
        if (!ov01_021EA1F4(fieldSystem, modelID)) {
            Camera_AdjustPerspectiveAngle(0xFFA0, fieldSystem->camera);
        }
        data->state++;
        break;
    case STATE_021E9374_1:
        NewFieldFadeEnvironment(fieldSystem->taskman, FADE_BOTH_SCREENS, FADE_TYPE_CAMERA_SHUTTER_OPEN, FADE_TYPE_BRIGHTNESS_IN, RGB_BLACK, 6, 1, HEAP_ID_FIELD2);
        u32 doorFileID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1);
        if (!ov01_021EA1F4(fieldSystem, doorFileID)) {
            data->unk10 = TRUE;
        }
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 0, GetDoorSE(fieldSystem, doorFileID, TRUE));
        data->state++;
        break;
    case STATE_021E9374_2:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1)) {
            MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), FALSE);
            data->state++;
        }
        break;
    case STATE_021E9374_3:
        MapObject_SetHeldMovement(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), MOVEMENT_STEP_DOWN);
        data->state++;
        break;
    case STATE_021E9374_4:
        LocalMapObject *playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, DIR_SOUTH);
            MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 1, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1), FALSE));
            data->state++;
        }
        break;
    case STATE_021E9374_5:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1) && IsPaletteFadeFinished() && data->cameraAngle == Camera_GetPerspectiveAngle(fieldSystem->camera)) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1);
            return TRUE;
        }
        break;
    case STATE_021E9374_6:
        if (IsPaletteFadeFinished()) {
            return TRUE;
        }
        break;
    }

    if (data->unk10) {
        ov01_021E9610(fieldSystem->camera, &data->unkD);
    }

    return FALSE;
}

static void ov01_021E95CC(Camera *camera, u8 *arg1) {
    u8 rotation = 12;

    if ((*arg1) * rotation > 96) {
        return;
    }

    u16 v0 = (*arg1) * rotation;

    if (v0 > 96) {
        rotation = v0 - 96;
    }

    if ((u16)(Camera_GetPerspectiveAngle(camera) - rotation)) {
        Camera_AdjustPerspectiveAngle(-rotation, camera);
    }

    (*arg1)++;
}

static void ov01_021E9610(Camera *camera, u8 *arg1) {
    int v0 = *arg1 * 16;

    if (v0 >= 96) {
        return;
    }

    u8 rotation;
    u16 v1 = (u16)v0;

    if (v1 > 96) {
        rotation = v1 - 96;
    } else {
        rotation = 16;
    }

    u16 camAngle = Camera_GetPerspectiveAngle(camera);
    if ((u16)(camAngle + rotation) != 0) {
        Camera_AdjustPerspectiveAngle(rotation, camera);
    }

    (*arg1)++;
}

enum {
    DOOR_SOUND_EFFECT_TYPE_HINGED = 1,
    DOOR_SOUND_EFFECT_TYPE_SLIDING,
    DOOR_SOUND_EFFECT_TYPE_DPT_STORE_CHIME,
    DOOR_SOUND_EFFECT_TYPE_TRADITIONAL_SLIDING,
};

static u16 GetDoorSE(FieldSystem *fieldSystem, u32 doorFileID, BOOL open) {
    u8 doorData[24];
    NARC_ReadWholeMember(ov01_021FB904(fieldSystem->areaDataManager), doorFileID, &doorData);

    if (open) {
        switch (doorData[4]) {
        case DOOR_SOUND_EFFECT_TYPE_HINGED:
            return SEQ_SE_DP_DOOR_OPEN;
        case DOOR_SOUND_EFFECT_TYPE_SLIDING:
            return SEQ_SE_DP_DOOR10;
        case DOOR_SOUND_EFFECT_TYPE_DPT_STORE_CHIME:
            return SEQ_SE_PL_DOOR_OPEN5;
        case DOOR_SOUND_EFFECT_TYPE_TRADITIONAL_SLIDING:
            return SEQ_SE_GS_HIKIDO_OPEN;
        default:
            GF_ASSERT(FALSE);
            return SEQ_SE_DP_DOOR_OPEN;
        }
    } else {
        switch (doorData[4]) {
        case DOOR_SOUND_EFFECT_TYPE_HINGED:
            return SEQ_SE_DP_DOOR_CLOSE2;
        case DOOR_SOUND_EFFECT_TYPE_SLIDING:
            return SEQ_NONE;
        case DOOR_SOUND_EFFECT_TYPE_DPT_STORE_CHIME:
            return SEQ_NONE;
        case DOOR_SOUND_EFFECT_TYPE_TRADITIONAL_SLIDING:
            return SEQ_SE_GS_HIKIDO_CLOSE;
        default:
            GF_ASSERT(FALSE);
            return SEQ_SE_DP_DOOR_CLOSE2;
        }
    }
}

static u16 GetCamPathID(u32 modelID) {
    u16 camPathID = 0xFFFF;

    switch (modelID) {
    case 0x3D:
        camPathID = 0;
        break;
    case 0xE0:
        camPathID = 1;
        break;
    }

    return camPathID;
}

enum {
    STATE_021E971C_START = 0,
    STATE_021E971C_1,
    STATE_021E971C_2,
    STATE_021E971C_3,
    STATE_021E971C_4,
    STATE_021E971C_5,
};

BOOL ov01_021E971C(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data, u8 direction) {
    LocalMapObject *playerMapObject;

    switch (data->state) {
    case STATE_021E971C_START:
        MtxFx22 hitbox;
        int modelIDs[4] = { 11, 13, 12, 14 };

        if (direction == DIR_WEST) {
            TerrainCollisionHitbox_Init(data->x, data->z, -1, 0, 2, 1, &hitbox);
        } else {
            TerrainCollisionHitbox_Init(data->x, data->z, 0, 0, 2, 1, &hitbox);
        }

        data->unkC = 2;

        MapProp *mapProp;
        int modelID;
        if (FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, modelIDs, NELEMS(modelIDs), &hitbox, &mapProp, &modelID)) {
            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 2, modelID, renderObject, model, texture, 1, 1, 1);
        } else {
            GF_ASSERT(FALSE);
            return TRUE;
        }

        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            MapObject_SetHeldMovement(playerMapObject, MOVEMENT_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        data->state++;
        break;
    case STATE_021E971C_1:
        FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_IN);
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 2, 0, SEQ_SE_DP_ESUKA);

        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            u32 movement;
            if (direction == DIR_EAST) {
                movement = MOVEMENT_WALK_SLOW_RIGHT;
            } else {
                movement = MOVEMENT_WALK_SLOW_LEFT;
            }
            MapObject_SetHeldMovement(playerMapObject, movement);
        } else {
            GF_ASSERT(FALSE);
        }
        data->state++;
        break;
    case STATE_021E971C_2:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            MapObject_SetHeldMovement(playerMapObject, MOVEMENT_RESUME_ANIMATION);
            data->state++;
        }
        break;
    case STATE_021E971C_3:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            u32 movement;
            if (direction == DIR_EAST) {
                movement = MOVEMENT_WALK_SLOW_RIGHT;
            } else {
                movement = MOVEMENT_WALK_SLOW_LEFT;
            }
            MapObject_SetHeldMovement(playerMapObject, movement);
            data->state++;
        }
        break;
    case STATE_021E971C_4:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, direction);
            data->state++;
        }
        break;
    case STATE_021E971C_5:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 2) && IsPaletteFadeFinished()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 2);
            StopSE(SEQ_SE_DP_ESUKA, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

enum {
    STATE_021E98F0_START = 0,
    STATE_021E98F0_1,
    STATE_021E98F0_2,
    STATE_021E98F0_3,
    STATE_021E98F0_4,
};

BOOL ov01_021E98F0(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data, u8 direction) {
    LocalMapObject *playerMapObject;

    switch (data->state) {
    case STATE_021E98F0_START:
        MtxFx22 hitbox;
        int modelIDs[4] = { 11, 13, 12, 14 };

        if (direction == DIR_WEST) {
            TerrainCollisionHitbox_Init(data->x, data->z, -1, 0, 2, 1, &hitbox);
        } else {
            TerrainCollisionHitbox_Init(data->x, data->z, 0, 0, 2, 1, &hitbox);
        }

        data->unkC = 2;

        MapProp *mapProp;
        int modelID;
        if (FieldSystem_FindCollidingLoadedMapPropByModelIDs(fieldSystem, modelIDs, NELEMS(modelIDs), &hitbox, &mapProp, &modelID)) {
            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 2, modelID, renderObject, model, texture, 1, 1, 0);
        } else {
            GF_ASSERT(FALSE);
            return TRUE;
        }

        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            MapObject_SetHeldMovement(playerMapObject, MOVEMENT_PAUSE_ANIMATION);
        } else {
            GF_ASSERT(FALSE);
        }

        data->state++;
        break;
    case STATE_021E98F0_1:
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 2, 0, SEQ_SE_DP_ESUKA);

        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            u32 movement;
            if (direction == DIR_WEST) {
                movement = MOVEMENT_WALK_SLOW_LEFT;
            } else {
                movement = MOVEMENT_WALK_SLOW_RIGHT;
            }
            MapObject_SetHeldMovement(playerMapObject, movement);

            if (FollowMon_IsActive(fieldSystem)) {
                FollowMon_SetFollowingMovement(movement, MapObject_GetPreviousXCoord(playerMapObject), MapObject_GetPreviousZCoord(playerMapObject), &fieldSystem->followMon);
            }
        } else {
            GF_ASSERT(FALSE);
        }

        data->state++;
        break;
    case STATE_021E98F0_2:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_AreBitsSetForMovementScriptInit(playerMapObject) == TRUE) {
            MapObject_SetHeldMovement(playerMapObject, MOVEMENT_RESUME_ANIMATION);
            FieldMap_FadeScreen(FADE_TYPE_BRIGHTNESS_OUT);
            data->state++;
        }
        break;
    case STATE_021E98F0_3:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            data->state++;
        }
        break;
    case STATE_021E98F0_4:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 2) && IsPaletteFadeFinished()) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 2);
            StopSE(SEQ_SE_DP_ESUKA, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static BOOL Task_WaitForAnimation(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    u8 *env = TaskManager_GetEnvironment(taskManager);

    if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, *env)) {
        Heap_Free(env);
        return TRUE;
    }

    return FALSE;
}

void ov01_021E9AE8(FieldSystem *fieldSystem, int x, int z, u8 tag) {
    BOOL hasModels;

    MtxFx22 hitbox;
    TerrainCollisionHitbox_Init(x, z, -1, 0, 3, 1, &hitbox);

    u32 modelID;
    NARC *narc = ov01_021FB904(fieldSystem->areaDataManager);
    u32 *modelIDs = sub_02054D10(fieldSystem, HEAP_ID_FIELD1, 4, &hitbox, 0);
    hasModels = FALSE;

    MapProp *mapProp;
    UnkStruct_021E8894 unkStruct;

    for (int i = 0; i < 4; i++) {
        if (modelIDs[i]) {
            NARC_ReadWholeMember(narc, modelIDs[i], &unkStruct);
            if (unkStruct.unk4) {
                sub_02054AE4(fieldSystem, modelIDs[i], &hitbox, &mapProp);
                hasModels = TRUE;
                modelID = modelIDs[i];
                break;
            }
        }
    }

    Heap_Free(modelIDs);

    if (hasModels) {
        u32 animCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimationManager, modelID);
        if (animCount) {
            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, tag, modelID, renderObject, model, texture, animCount, 1, 0);
        }
    } else {
        GF_ASSERT(FALSE);
    }
}

void ov01_021E9BB8(FieldSystem *fieldSystem, u8 tag) {
    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, tag, 0, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, tag), 1));
}

void ov01_021E9BDC(FieldSystem *fieldSystem, u8 tag) {
    MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, tag, 1, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, tag), 0));
}

void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, u8 tag) {
    u8 *env = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(u8));

    *env = tag;
    TaskManager_Call(fieldSystem->taskman, Task_WaitForAnimation, env);
}

void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, u8 tag) {
    MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, tag);
}

UnkStruct_021E9EEC *ov01_021E9C30(void) {
    UnkStruct_021E9EEC *ret = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(UnkStruct_021E9EEC));
    ret->state = 0;
}

enum {
    STATE_EXIT_DOOR_START = 0,
    STATE_EXIT_DOOR_STEP_DOWN,
    STATE_EXIT_DOOR_STEP_DOWN_FINISH,
    STATE_EXIT_DOOR_DONE,
    STATE_EXIT_DOOR_WITH_ANIMATION,
    STATE_EXIT_DOOR_WAIT_FOR_DOOR_ANIMATION,
    STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN,
    STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN_FINISH,
    STATE_EXIT_DOOR_WITH_ANIMATION_DONE,
};

BOOL Task_ExitDoor(TaskManager *taskManager) {
    LocalMapObject *playerMapObject;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_021E90C0 *env = TaskManager_GetEnvironment(taskManager);

    switch (env->state) {
    case STATE_EXIT_DOOR_START:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        env->unk10 = 0;
        env->unkD = 0;
        env->cameraAngle = Camera_GetPerspectiveAngle(fieldSystem->camera);
        Camera_AdjustPerspectiveAngle(0xFFA0, fieldSystem->camera);

        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, RGB_WHITE, 6, 1, HEAP_ID_FIELD2);
        env->unk10 = 1;

        if (PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar) == DIR_SOUTH) {
            env->unkC = 1;
            BOOL hasModels = FALSE;

            MtxFx22 hitbox;
            TerrainCollisionHitbox_Init(env->x, env->z, -1, 0, 3, 1, &hitbox);

            u32 modelID;
            NARC *narc = ov01_021FB904(fieldSystem->areaDataManager);
            u32 *modelIDs = sub_02054D10(fieldSystem, HEAP_ID_FIELD1, 4, &hitbox, 0);

            MapProp *mapProp;
            UnkStruct_021E8894 unkStruct;

            for (int i = 0; i < 4; i++) {
                if (modelIDs[i]) {
                    NARC_ReadWholeMember(narc, modelIDs[i], &unkStruct);
                    if (unkStruct.unk4) {
                        sub_02054AE4(fieldSystem, modelIDs[i], &hitbox, &mapProp);
                        hasModels = TRUE;
                        modelID = modelIDs[i];
                        break;
                    }
                }
            }

            Heap_Free(modelIDs);

            if (hasModels) {
                u32 animCount = MapPropAnimationManager_GetPropAnimationCount(fieldSystem->mapPropAnimationManager, modelID);
                if (animCount == 0) {
                    return FALSE;
                }

                NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
                NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
                NNSG3dResMdl *model = MapProp_GetResModel(mapProp);

                MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1, modelID, renderObject, model, texture, animCount, 1, 0);
                env->state = STATE_EXIT_DOOR_WITH_ANIMATION;
                break;
            }
        }

        if (PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar) == DIR_SOUTH) {
            MapObject_SetVisible(playerMapObject, TRUE);
            env->state = STATE_EXIT_DOOR_STEP_DOWN;
        } else {
            MapObject_SetVisible(playerMapObject, FALSE);
            env->state = STATE_EXIT_DOOR_DONE;
        }
        break;
    case STATE_EXIT_DOOR_STEP_DOWN:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetVisible(playerMapObject, FALSE);
        MapObject_SetHeldMovement(playerMapObject, MOVEMENT_STEP_DOWN);
        env->state++;
        break;
    case STATE_EXIT_DOOR_STEP_DOWN_FINISH:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            env->state++;
        }
        break;
    case STATE_EXIT_DOOR_DONE:
        if (IsPaletteFadeFinished() && env->cameraAngle == Camera_GetPerspectiveAngle(fieldSystem->camera)) {
            return TRUE;
        }
        break;
    case STATE_EXIT_DOOR_WITH_ANIMATION:
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 0, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1), 1));
        env->state = STATE_EXIT_DOOR_WAIT_FOR_DOOR_ANIMATION;
        break;
    case STATE_EXIT_DOOR_WAIT_FOR_DOOR_ANIMATION:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1)) {
            MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), FALSE);
            env->state = STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN;
        }
        break;
    case STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN:
        MapObject_SetHeldMovement(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), MOVEMENT_STEP_DOWN);
        env->state = STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN_FINISH;
        break;
    case STATE_EXIT_DOOR_WITH_ANIMATION_STEP_DOWN_FINISH:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, DIR_SOUTH);
            MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 1, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1), 0));
            env->state++;
        }
        break;
    case STATE_EXIT_DOOR_WITH_ANIMATION_DONE:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1) && IsPaletteFadeFinished() && env->cameraAngle == Camera_GetPerspectiveAngle(fieldSystem->camera)) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1);
            return TRUE;
        }
        break;
    }

    if (env->unk10) {
        ov01_021E9610(fieldSystem->camera, &env->unkD);
    }
    return FALSE;
}

enum {
    STATE_021E9EEC_START = 0,
    STATE_021E9EEC_1,
};

BOOL ov01_021E9EEC(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_021E9EEC *env = TaskManager_GetEnvironment(taskManager);
    switch (env->state) {
    case STATE_021E9EEC_START:
        MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), TRUE);
        env->unk4 = FALSE;
        env->unk1 = 0;
        PlaySE(SEQ_SE_DP_KAIDAN2);
        BeginNormalPaletteFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, RGB_WHITE, 6, 1, HEAP_ID_FIELD2);
        env->unk4 = TRUE;
        env->state++;
        break;
    case STATE_021E9EEC_1:
        if (IsPaletteFadeFinished()) {
            Heap_Free(env);
            return TRUE;
        }
        break;
    }

    if (env->unk4) {
        ov01_021E95CC(fieldSystem->camera, &env->unk1);
    }

    return FALSE;
}

enum {
    STATE_021E9F78_START = 0,
    STATE_021E9F78_1,
};

BOOL ov01_021E9F78(TaskManager *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_021E9EEC *env = TaskManager_GetEnvironment(taskManager);
    switch (env->state) {
    case STATE_021E9F78_START:
        env->unk4 = FALSE;
        env->unk1 = 0;
        PlaySE(SEQ_SE_DP_KAIDAN2);
        NewFieldFadeEnvironment(taskManager, FADE_BOTH_SCREENS, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_BRIGHTNESS_OUT, RGB_BLACK, 6, 1, HEAP_ID_FIELD2);
        env->unk4 = TRUE;
        env->state++;
        break;
    case STATE_021E9F78_1:
        if (IsPaletteFadeFinished()) {
            Heap_Free(env);
            return TRUE;
        }
        break;
    }
    if (env->unk4) {
        ov01_021E95CC(fieldSystem->camera, &env->unk1);
    }
    return FALSE;
}

enum {
    STATE_021E9FF8_START = 0,
    STATE_021E9FF8_1,
    STATE_021E9FF8_2,
    STATE_021E9FF8_3,
};

BOOL ov01_021E9FF8(TaskManager *taskManager) {
    LocalMapObject *playerMapObject;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_021E9EEC *env = TaskManager_GetEnvironment(taskManager);

    switch (env->state) {
    case STATE_021E9FF8_START:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        u8 playerDir = PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar);

        if (playerDir == DIR_SOUTH) {
            MapObject_SetVisible(playerMapObject, TRUE);
            env->state = STATE_021E9FF8_1;
        } else {
            MapObject_SetVisible(playerMapObject, FALSE);
            env->state = STATE_021E9FF8_3;
        }

        env->unk4 = FALSE;
        env->unk1 = 0;

        env->unk2 = Camera_GetPerspectiveAngle(fieldSystem->camera);
        Camera_AdjustPerspectiveAngle(0xFFA0, fieldSystem->camera);

        enum FadeType fadeTypeTop;
        switch (playerDir) {
        case DIR_NORTH:
            fadeTypeTop = FADE_TYPE_DOWNWARD_IN;
            break;
        case DIR_SOUTH:
            fadeTypeTop = FADE_TYPE_UNK_5; // UPWARD_IN?
            break;
        case DIR_WEST:
            fadeTypeTop = FADE_TYPE_UNK_7;
            break;
        case DIR_EAST:
            fadeTypeTop = FADE_TYPE_UNK_39;
            break;
        default:
            GF_ASSERT(FALSE);
        }
        NewFieldFadeEnvironment(taskManager, FADE_BOTH_SCREENS, fadeTypeTop, FADE_TYPE_BRIGHTNESS_IN, RGB_BLACK, 6, 1, HEAP_ID_FIELD2);
        env->unk4 = TRUE;
        break;
    case STATE_021E9FF8_1:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetVisible(playerMapObject, FALSE);
        MapObject_SetHeldMovement(playerMapObject, MOVEMENT_STEP_DOWN);
        env->state++;
        break;
    case STATE_021E9FF8_2:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            env->state++;
        }
        break;
    case STATE_021E9FF8_3:
        if (IsPaletteFadeFinished() && env->unk2 == Camera_GetPerspectiveAngle(fieldSystem->camera)) {
            Heap_Free(env);
            return TRUE;
        }
        break;
    }

    if (env->unk4) {
        ov01_021E9610(fieldSystem->camera, &env->unk1);
    }

    return FALSE;
}

enum {
    STATE_021EA128_START = 0,
    STATE_021EA128_1,
    STATE_021EA128_2,
    STATE_021EA128_3,
};

BOOL ov01_021EA128(TaskManager *taskManager) {
    LocalMapObject *playerMapObject;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    UnkStruct_021E9EEC *env = TaskManager_GetEnvironment(taskManager);

    switch (env->state) {
    case STATE_021EA128_START:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if ((u8)PlayerAvatar_GetFacingDirection(fieldSystem->playerAvatar) == DIR_SOUTH) {
            MapObject_SetVisible(playerMapObject, TRUE);
            env->state = STATE_021EA128_1;
        } else {
            MapObject_SetVisible(playerMapObject, FALSE);
            env->state = STATE_021EA128_3;
        }
        NewFieldFadeEnvironment(taskManager, FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, RGB_BLACK, 6, 1, HEAP_ID_FIELD2);
        break;
    case STATE_021EA128_1:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetVisible(playerMapObject, FALSE);
        MapObject_SetHeldMovement(playerMapObject, MOVEMENT_STEP_DOWN);
        env->state++;
        break;
    case STATE_021EA128_2:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            env->state++;
        }
        break;
    case STATE_021EA128_3:
        if (IsPaletteFadeFinished()) {
            Heap_Free(env);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static BOOL ov01_021EA1F4(FieldSystem *fieldSystem, u32 doorFileID) {
    if (MapHeader_IsInBuilding(fieldSystem->location->mapId)) {
        if (doorFileID == 0x3F || doorFileID == 0xA2 || doorFileID == 0xC5) {
            return TRUE;
        }
    } else if (doorFileID == 0x7C) {
        return TRUE;
    }
    return FALSE;
}
