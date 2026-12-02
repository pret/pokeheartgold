#include "unk_0202DB34.h"

struct UnkStruct_0202DB34_Sub0 {
    u8 filler_00[0xEC];
};

struct UnkStruct_0202DB34 {
    UnkStruct_0202DB34_Sub0 unk_00;
    u16 unk_EC;
    u16 unk_EE;
    u32 unk_F0;
    u32 unk_F4;
}; // size: 0xF8

UnkStruct_0202DB34 *sub_0202DB34(SaveData *saveData) {
    return SaveArray_Get(saveData, SAVE_UNK_22);
}

u32 sub_0202DB40(void) {
    return sizeof(UnkStruct_0202DB34);
}

void sub_0202DB44(UnkStruct_0202DB34 *a0) {
    MI_CpuClearFast(a0, sizeof(UnkStruct_0202DB34));
}

u16 sub_0202DB54(const UnkStruct_0202DB34 *a0) {
    return a0->unk_EC;
}

void sub_0202DB5C(UnkStruct_0202DB34 *a0, u16 a1) {
    a0->unk_EC = a1;
}

void sub_0202DB64(const UnkStruct_0202DB34 *a0, UnkStruct_0202DB34_Sub0 *a1) {
    MI_CpuCopyFast(&a0->unk_00, a1, sizeof(UnkStruct_0202DB34_Sub0));
}

void sub_0202DB70(UnkStruct_0202DB34 *a0, const UnkStruct_0202DB34_Sub0 *a1) {
    MI_CpuCopyFast(a1, &a0->unk_00, sizeof(UnkStruct_0202DB34_Sub0));
}

u32 sub_0202DB80(const UnkStruct_0202DB34 *a0) {
    return a0->unk_F0;
}

void sub_0202DB88(UnkStruct_0202DB34 *a0, u32 a1) {
    a0->unk_F0 = a1;
}

u32 sub_0202DB90(const UnkStruct_0202DB34 *a0) {
    return a0->unk_F4;
}

void sub_0202DB98(UnkStruct_0202DB34 *a0, u32 a1) {
    a0->unk_F4 = a1;
}

u16 sub_0202DBA0(const UnkStruct_0202DB34 *a0) {
    return a0->unk_EE;
}
