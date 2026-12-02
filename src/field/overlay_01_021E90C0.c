#include "field/overlay_01_021E90C0.h"

#include "global.h"

#include "follow_mon.h"
#include "unk_02054648.h"
#include "unk_02055BF0.h"
#include "unk_02062108.h"

#include "field/fieldmap.h"
#include "field/map_prop_animation.h"
#include "field/overlay_01_021FB878.h"
#include "field/overlay_01_022053EC.h"

/*static*/ void ov01_021E95CC(Camera *camera, u8 *arg1);
/*static*/ void ov01_021E9610(Camera *camera, u8 *arg1);
/*static*/ u16 ov01_021E9700(u32 modelID);
/*static*/ int GetDoorSE(FieldSystem *fieldSystem, u32 doorFileID, BOOL arg2);
/*static*/ BOOL ov01_021EA1F4(FieldSystem *fieldSystem, u32 doorFileID);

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

extern CameraTranslationPathTemplate ov01_02206428[2] /*= { // Init, Target?
    {
        .angleX = 0xE882, 
        .perspectiveAngle = 0x5C1,
        .position = {0x5D4C3, 0xFFFDC043},
        .distance = 0x29AEC1
    },
    {
        .angleX = 0xE262,
        .perspectiveAngle = 0x5C1,
        .position = {0x5209B, 0xFFFC6BDA},
        .distance = 0x2C7EC
    }
}*/;

BOOL ov01_021E90E4(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data) {
    LocalMapObject *playerMapObject;
    
    switch (data->state) {
    case 0:
        data->unk10 = 0;
        data->unkD = 0;
        
        MtxFx22 hitbox;
        TerrainCollisionHitbox_Init(data->x, data->z, -1, -1, 3, 1, &hitbox);

        data->unkC = 1;
        
        // FieldSystem_FindCollidingLoadedMapPropByModelIDs in plat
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
        
        data->unk1E = ov01_021E9700(modelID); // New to HGSS
        if (data->unk1E != 0xFFFF) {
            data->state = 100;
        } else {
            data->state++;
        }
        break;
    case 1:
        u32 doorFileID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1);
        if (ov01_021EA1F4(fieldSystem, doorFileID) == FALSE) { // Plat just checks doorFileID != 75
            Camera_ClearFixedTarget(fieldSystem->camera);
            data->unk10 = 1;
        }

        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 0, GetDoorSE(fieldSystem, doorFileID, TRUE));
        data->state++;
        break;
    case 2:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1)) {
            data->state++;
        }
        break;
    case 3:
        playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        MapObject_SetHeldMovement(playerMapObject, MOVEMENT_STEP_UP);
        
        if (FollowMon_IsActive(fieldSystem) && !FollowMon_IsVisible(fieldSystem)) {
            FollowMon_SetFollowingMovement(MOVEMENT_STEP_UP, MapObject_GetPreviousXCoord(playerMapObject), MapObject_GetPreviousZCoord(playerMapObject), &fieldSystem->followMon);
        }
        data->state++;
        break;
    case 4:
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
    case 5:
        MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), TRUE);
        return TRUE;
    case 100:
        Camera_SetPerspectiveClippingPlane(0x96000, 0x456000, fieldSystem->camera);
        GFCameraTranslationWrapper *camTransWrap = CreateCameraTranslationWrapper(HEAP_ID_FIELD1, fieldSystem->camera);
        data->camTransWrap = camTransWrap;
        SetCameraTranslationPath(camTransWrap, &ov01_02206428[data->unk1E], 24);
        data->state++;
        break;
    case 101:
        if (IsCameraTranslationFinished(data->camTransWrap)) {
            DeleteCameraTranslationWrapper(data->camTransWrap);
            data->unk1C = 1;
            data->state = 1;
        }
        break;
    }
    
    if (data->unk10 && !data->unk1C) {
        ov01_021E95CC(fieldSystem->camera, &data->unkD);
    }
    
    return FALSE;
}

BOOL ov01_021E9374(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data) {
    switch (data->state) {
    case 0:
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
                FieldMap_FadeScreen(TRUE);
                data->state = 6;
                return FALSE;
            }

            NNSG3dResTex *texture = AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager);
            NNSG3dRenderObj *renderObject = MapProp_GetRenderSurface(mapProp);
            NNSG3dResMdl *model = MapProp_GetResModel(mapProp);
        
            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1, modelID, renderObject, model, texture, animCount, 1, 0);
        } else {
            FieldMap_FadeScreen(TRUE);
            data->state = 6;
            return FALSE;
        }
        
        data->unkE = Camera_GetPerspectiveAngle(fieldSystem->camera);
        if (ov01_021EA1F4(fieldSystem, modelID) == 0) {
            Camera_AdjustPerspectiveAngle(0xFFA0, fieldSystem->camera);
        }
        data->state++;
        break;
    case 1:
        NewFieldFadeEnvironment(fieldSystem->taskman, FADE_BOTH_SCREENS, FADE_TYPE_CAMERA_SHUTTER_OPEN, FADE_TYPE_BRIGHTNESS_IN, RGB_BLACK, 6, 1, HEAP_ID_FIELD2);
        u32 doorFileID = MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1);
        if (!ov01_021EA1F4(fieldSystem, doorFileID)) {
            data->unk10 = TRUE;
        }
        MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 0, GetDoorSE(fieldSystem, doorFileID, 1));
        data->state++;
        break;
    case 2:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1)) {
            MapObject_SetVisible(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), 0);
            data->state++;
        }
        break;
    case 3:
        MapObject_SetHeldMovement(PlayerAvatar_GetMapObject(fieldSystem->playerAvatar), 0xD);
        data->state++;
        break;
    case 4:
        LocalMapObject *playerMapObject = PlayerAvatar_GetMapObject(fieldSystem->playerAvatar);
        if (MapObject_IsMovementPaused(playerMapObject) == TRUE) {
            MapObject_ClearHeldMovementIfActive(playerMapObject);
            FieldSystem_SetFollowMonBesidePlayer(fieldSystem, 1);
            MapPropOneShotAnimationManager_PlayAnimationWithSoundEffect(fieldSystem->mapPropOneShotAnimationManager, 1, 1, GetDoorSE(fieldSystem, MapPropOneShotAnimationManager_GetAnimationMapPropModelID(fieldSystem->mapPropOneShotAnimationManager, 1), 0));
            data->state++;
        }
        break;
    case 5:
        if (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimationManager, 1) && IsPaletteFadeFinished() && data->unkE == Camera_GetPerspectiveAngle(fieldSystem->camera)) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimationManager, fieldSystem->mapPropOneShotAnimationManager, 1);
            return TRUE;
        }
        break;
    case 6:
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

void ov01_021E95CC(Camera *camera, u8 *arg1) {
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

void ov01_021E9610(Camera *camera, u8 *arg1) {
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
