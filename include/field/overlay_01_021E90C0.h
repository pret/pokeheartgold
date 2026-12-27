#ifndef POKEHEARTGOLD_OVERLAY_01_021E90C0_H
#define POKEHEARTGOLD_OVERLAY_01_021E90C0_H

#include "camera_translation.h"
#include "script.h"
#include "task.h"

typedef struct UnkStruct_021E8894 {
    u8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
    s32 unk8[4];
} UnkStruct_021E8894;

typedef struct UnkStruct_021E90C0 {
    int state;
    u32 x;
    u32 z;
    u8 unkC;
    u8 unkD;
    u16 cameraAngle;
    u32 unk10;
    u32 unk14;
    GFCameraTranslationWrapper *camTransWrap;
    u16 unk1C;
    u16 camPathID;
} UnkStruct_021E90C0;

typedef struct UnkStruct_021E9EEC {
    u8 state;
    u8 unk1;
    u16 unk2;
    BOOL unk4;
} UnkStruct_021E9EEC;

UnkStruct_021E90C0 *UnkStruct_021E90C0_Alloc(void);
void UnkStruct_021E90C0_Free(UnkStruct_021E90C0 *data);
void ov01_021E90DC(const int x, const int z, UnkStruct_021E90C0 *data);
BOOL ov01_021E90E4(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data);
BOOL ov01_021E9374(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data);
BOOL ov01_021E971C(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data, u8 direction);
BOOL ov01_021E98F0(FieldSystem *fieldSystem, UnkStruct_021E90C0 *data, u8 direction);
void ov01_021E9AE8(FieldSystem *fieldSystem, int x, int z, u8 tag);
void ov01_021E9BB8(FieldSystem *fieldSystem, u8 tag);
void ov01_021E9BDC(FieldSystem *fieldSystem, u8 tag);
void FieldSystem_WaitForAnimation(FieldSystem *fieldSystem, u8 tag);
void FieldSystem_UnloadAnimation(FieldSystem *fieldSystem, u8 tag);
UnkStruct_021E9EEC *ov01_021E9C30(void);
BOOL Task_ExitDoor(TaskManager *taskManager);
BOOL ov01_021E9EEC(TaskManager *taskManager);
BOOL ov01_021E9F78(TaskManager *taskManager);
BOOL ov01_021E9FF8(TaskManager *taskManager);
BOOL ov01_021EA128(TaskManager *taskManager);

#endif // POKEHEARTGOLD_OVERLAY_01_021E90C0_H
