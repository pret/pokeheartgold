#include "field/field_camera.h"

#include "constants/field/camera_type.h"

#include "field_system.h"

// History size must be greater than the delay, so we add 1 to the delay to get the minimum acceptable size.
#define FIELD_CAMERA_DELAY        6
#define FIELD_CAMERA_HISTORY_SIZE (FIELD_CAMERA_DELAY + 1)

typedef struct {
    fx32 distance;
    CameraAngle cameraAngle;
    u16 projection;
    u16 verticalFOV;
    fx32 nearPlaneDistance;
    fx32 farPlaneDistance;
    const VecFx32 lookAt;
} CameraSettings;

static const CameraSettings sCameraTypes[] = {
    [CAMERA_TYPE_DEFAULT] = {
                             .distance = 0x29AEC1,                              // FX32_CONST?
        .cameraAngle = { 0xDD62, 0, 0 }, // -F32_DEG_TO_IDX?
        .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,                               // F32_DEG_TO_IDX?
        .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_VIOLET_GYM] = {
                             .distance = 0x19465C,
                             .cameraAngle = { 0xE383, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x981,
                             .nearPlaneDistance = FX32_ONE * 134,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0x25000, 0xFFFF1000 },
                             },
    [CAMERA_TYPE_GOLDENROD_GYM] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xE3C2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_BUILDING_ROOF] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xF242, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0x1E9C5, 0xFFFF3F37 },
                             },
    [CAMERA_TYPE_INTERIOR_ORTHOGRAPHIC] = {
                             .distance = 0x61B89B,
                             .cameraAngle = { 0xDC82, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC,
                             .verticalFOV = 0x281,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1735,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_AZALEA_GYM] = {
                             .distance = 0x1D19F6,
                             .cameraAngle = { 0xDDA2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x881,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1160,
                             .lookAt = { 0, 0, 0xFFFE8000 },
                             },
    [CAMERA_TYPE_UNUSED_6] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xDFE2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1500,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_POKEATHLON_STANDS] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xE1E2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0x17C5B, 0xFFFE95E2 },
                             },
    [CAMERA_TYPE_FRONTIER_EXTERIOR] = {
                             .distance = 0x20374C,
                             .cameraAngle = { 0xD922, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x770,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 900,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_VERMILION_GYM] = {
                             .distance = 0x29BEC1,
                             .cameraAngle = { 0xD582, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_WHIRL_ISLANDS_LUGIA_CAVE_OVERLOOK] = {
                             .distance = 0x13C805,
                             .cameraAngle = { 0xDF42, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0xC81,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1700,
                             .lookAt = { 0, 0xC5F1, 0xFFFDA38C },
                             },
    [CAMERA_TYPE_UNUSED_11] = {
                             .distance = 0x215C29,
                             .cameraAngle = { 0xE3C2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x741,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0xFFFF8000, 0 },
                             },
    [CAMERA_TYPE_WHIRL_ISLANDS_LUGIA_CAVE] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xDFE2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1700,
                             .lookAt = { 0, 0, 0xFFFE0000 },
                             },
    [CAMERA_TYPE_BELL_TOWER_ROOF] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xF242, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1700,
                             .lookAt = { 0, 0x1E9C5, 0xFFFE1F37 },
                             },
    [CAMERA_TYPE_FUCHSIA_GYM] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xD4C2, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = CAMERA_DEFAULT_FAR_CLIP,
                             .lookAt = { 0, 0, 0 },
                             },
    [CAMERA_TYPE_ECRUTEAK_DANCE_THEATER] = {
                             .distance = 0x61B89B,
                             .cameraAngle = { 0xDC82, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC,
                             .verticalFOV = 0x281,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 1735,
                             .lookAt = { 0, 0, 0xFFFD2000 },
                             },
    [CAMERA_TYPE_FRONTIER_FACILITY_ENTRANCE] = {
                             .distance = 0x29AEC1,
                             .cameraAngle = { 0xD602, 0, 0 },
                             .projection = CAMERA_PERSPECTIVE_TYPE_PERSPECTIVE,
                             .verticalFOV = 0x5C1,
                             .nearPlaneDistance = CAMERA_DEFAULT_NEAR_CLIP,
                             .farPlaneDistance = FX32_ONE * 900,
                             .lookAt = { 0, 0, 0 },
                             },
};

static FieldSystemUnkSub28 *FieldSystemUnkSub28_Alloc(enum HeapID heapID);
static void FieldSystemUnkSub28_Free(FieldSystemUnkSub28 *unkStruct);
static void ov01_021EAC6C(FieldSystem *fieldSystem, u32 cameraType);
static void ov01_021EAE50(Camera *camera, u16 *unk2C, u16 *angleX, u8 unk5, u8 unk4);
static void ov01_021EAEA4(Camera *camera, VecFx32 *position, u8 unk5, u8 unk4);
static int ov01_021EAEE0(int coord, u8 unk5, u8 unk4);

void FieldCamera_Create(const VecFx32 *_target, FieldSystem *fieldSystem, u32 cameraType, BOOL withHistory) {
    const VecFx32 *target = _target;
    const CameraSettings *config = &sCameraTypes[cameraType];

    GF_ASSERT(cameraType < NELEMS(sCameraTypes));

    fieldSystem->camera = Camera_New(HEAP_ID_FIELD1);

    Camera_Init_FromTargetDistanceAndAngle(target, config->distance, &config->cameraAngle, config->verticalFOV, config->projection, TRUE, fieldSystem->camera);
    Camera_SetStaticPtr(fieldSystem->camera);
    Camera_SetPerspectiveClippingPlane(config->nearPlaneDistance, config->farPlaneDistance, fieldSystem->camera);
    Camera_OffsetLookAtPosAndTarget(&config->lookAt, fieldSystem->camera);

    if (withHistory) {
        Camera_History_New(FIELD_CAMERA_HISTORY_SIZE, FIELD_CAMERA_DELAY, CAMERA_UPDATE_ENABLE_Y, HEAP_ID_FIELD1, fieldSystem->camera);
    }

    fieldSystem->unk28 = FieldSystemUnkSub28_Alloc(HEAP_ID_FIELD1);
    ov01_021EAC6C(fieldSystem, cameraType);
}

void FieldCamera_Delete(FieldSystem *fieldSystem) {
    FieldSystemUnkSub28_Free(fieldSystem->unk28);

    Camera_UnsetStaticPtr();
    Camera_History_Delete(fieldSystem->camera);
    Camera_Delete(fieldSystem->camera);
}

static FieldSystemUnkSub28 *FieldSystemUnkSub28_Alloc(enum HeapID heapID) {
    FieldSystemUnkSub28 *unkStruct = Heap_Alloc(heapID, sizeof(FieldSystemUnkSub28));
    MI_CpuFill8(unkStruct, 0, sizeof(FieldSystemUnkSub28));
    return unkStruct;
}

static void FieldSystemUnkSub28_Free(FieldSystemUnkSub28 *unkStruct) {
    Heap_Free(unkStruct);
}

static const CameraTranslationPathTemplate sFieldCamPath[1] = {
    { .sub = {
          .angleX = 0xE562,
          .perspectiveAngle = 0,
          .position = { 0, 0, 0xFFF94000 },
      },
     .distance = 0x18 },
};

int ov01_02209B60 = 0;

static void ov01_021EAC6C(FieldSystem *fieldSystem, u32 cameraType) {
    FieldSystemUnkSub28 *unkStruct = fieldSystem->unk28;
    unkStruct->camera = fieldSystem->camera;
    unkStruct->type = cameraType;

    u8 var0 = ov01_02209B60;
    if (var0) {
        CameraAngle angle = { 0 };
        angle.x = sFieldCamPath[var0 - 1].sub.angleX;
        unkStruct->unk7 = var0;
        Camera_SetAnglePos(&angle, unkStruct->camera);
        Camera_OffsetLookAtPosAndTarget(&sFieldCamPath[var0 - 1].sub.position, unkStruct->camera);
    }
}

void ov01_021EACBC(FieldSystemUnkSub28 *unkStruct, u8 fieldCamPathID) {
    if (fieldCamPathID == 0) {
        return;
    }

    if (unkStruct->unk28) {
        if (unkStruct->unk7 == fieldCamPathID) {
            unkStruct->unk2E = (unkStruct->unk2E + 1) % 2;
            return;
        }
        GF_ASSERT(FALSE);
        return;
    }

    const CameraSettings *cameraSettings = &sCameraTypes[unkStruct->type];
    unkStruct->unk7 = fieldCamPathID;
    unkStruct->unk28 = 1;

    if (ov01_02209B60 == 0) {
        unkStruct->unk2C = cameraSettings->cameraAngle.x;
        unkStruct->translationTemplateSub = sFieldCamPath[fieldCamPathID - 1].sub;
        ov01_02209B60 = unkStruct->unk7;
    } else {
        unkStruct->unk2C = sFieldCamPath[fieldCamPathID - 1].sub.angleX;
        unkStruct->translationTemplateSub.angleX = cameraSettings->cameraAngle.x;
        unkStruct->translationTemplateSub.perspectiveAngle = 0;
        unkStruct->translationTemplateSub.position = sFieldCamPath[fieldCamPathID - 1].sub.position;
        unkStruct->translationTemplateSub.position.x *= -1;
        unkStruct->translationTemplateSub.position.y *= -1;
        unkStruct->translationTemplateSub.position.z *= -1;
        ov01_02209B60 = 0;
    }
    unkStruct->unk4 = sFieldCamPath[fieldCamPathID - 1].distance;
    unkStruct->unk5 = 0;
}

void ov01_021EAD8C(FieldSystemUnkSub28 *unkStruct) {
    if (unkStruct->unk28 == 0) {
        return;
    }

    if (unkStruct->unk2E == 0) {
        unkStruct->unk5++;

        ov01_021EAE50(unkStruct->camera, &unkStruct->unk2C, &unkStruct->translationTemplateSub.angleX, unkStruct->unk5, unkStruct->unk4);
        ov01_021EAEA4(unkStruct->camera, &unkStruct->translationTemplateSub.position, unkStruct->unk5, unkStruct->unk4);

        if (unkStruct->unk5 >= unkStruct->unk4) {
            unkStruct->unk28 = 0;
        }
    } else {
        VecFx32 position = unkStruct->translationTemplateSub.position;
        position.x *= -1;
        position.y *= -1;
        position.z *= -1;
        ov01_021EAE50(unkStruct->camera, &unkStruct->translationTemplateSub.angleX, &unkStruct->unk2C, unkStruct->unk4 - unkStruct->unk5, unkStruct->unk4);
        ov01_021EAEA4(unkStruct->camera, &position, unkStruct->unk5, unkStruct->unk4);

        unkStruct->unk5--;
        if (unkStruct->unk5 == 0) {
            if (ov01_02209B60 != 0) {
                ov01_02209B60 = 0;
            } else {
                ov01_02209B60 = unkStruct->unk7;
            }

            unkStruct->unk2E = 0;
            unkStruct->unk28 = 0;
        }
    }
}

static void ov01_021EAE50(Camera *camera, u16 *unk2C, u16 *angleX, u8 unk5, u8 unk4) {
    CameraAngle angle = { 0 };
    u16 angle0 = *unk2C;
    u16 angle1 = *angleX;

    u32 adjustment;
    if (angle1 >= angle0) {
        u16 angleDiff = angle1 - angle0;
        adjustment = (angleDiff * unk5) / unk4;
    } else {
        u16 angleDiff = angle0 - angle1;
        adjustment = -((angleDiff * unk5) / unk4);
    }

    angle.x = angle0 + adjustment;
    Camera_SetAnglePos(&angle, camera);
}

static void ov01_021EAEA4(Camera *camera, VecFx32 *position, u8 unk5, u8 unk4) {
    VecFx32 delta = { 0 };
    delta.x = ov01_021EAEE0(position->x, unk5, unk4);
    delta.z = ov01_021EAEE0(position->z, unk5, unk4);
    Camera_OffsetLookAtPosAndTarget(&delta, camera);
}

static int ov01_021EAEE0(int coord, u8 unk5, u8 unk4) {
    return ((coord * unk5) / unk4) - ((coord * (unk5 - 1)) / unk4);
}
