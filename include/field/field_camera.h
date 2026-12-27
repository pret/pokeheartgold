#ifndef POKEHEARTGOLD_FIELD_FIELD_CAMERA_H
#define POKEHEARTGOLD_FIELD_FIELD_CAMERA_H

#include "camera_translation.h"
#include "field_types_def.h"

typedef struct FieldSystemUnkSub28 {
    Camera *camera;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    CameraTranslationPathTemplate_Sub translationTemplateSub;
    u8 unk18[0x10];
    u32 unk28;
    u16 unk2C;
    u16 unk2E;
    u32 type;
} FieldSystemUnkSub28;

void FieldCamera_Create(const VecFx32 *_target, FieldSystem *fieldSystem, u32 cameraType, BOOL withHistory);
void FieldCamera_Delete(FieldSystem *fieldSystem);
FieldSystemUnkSub28 *ov01_021EAC4C(enum HeapID heapID);
void ov01_021EACBC(FieldSystemUnkSub28 *unkStruct, u8 fieldCamPathID);
void ov01_021EAD8C(FieldSystemUnkSub28 *unkStruct);

#endif // POKEHEARTGOLD_FIELD_FIELD_CAMERA_H
