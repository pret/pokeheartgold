#ifndef POKEHEARTGOLD_POKEATHLON_SAVE_H
#define POKEHEARTGOLD_POKEATHLON_SAVE_H

#include "constants/species.h"

#include "save.h"

typedef struct Pokeathlon_UnkSubStruct_B00 {
    u32 unk0;
    u32 participated;
    u32 wins;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 jumps;
    u32 unk20;
    u32 tackles;
    u32 unk28;
    u32 dashes;
    u32 switches;
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 winsPerEvent[10];
    u32 unk6C;
    u32 fame;
} Pokeathlon_UnkSubStruct_B00; // size: 0x74

typedef struct Pokeathlon_CourseEntry {
    u16 unk_0;
    u8 unk_2[6];
} Pokeathlon_CourseEntry; // size: 0x8

typedef struct Pokeathlon_RecordsSolo {
    Pokeathlon_CourseEntry entries[5];
    u8 unk_28[0x4];
} Pokeathlon_RecordsSolo; // size: 0x2C

typedef struct Pokeathlon_RecordsLink {
    Pokeathlon_CourseEntry entries[5];
    u8 unk_28[0x7C];
} Pokeathlon_RecordsLink; // size: 0xA4

typedef struct Pokeathlon_UnkSub0 {
    u8 filler_00[6];
    u16 unk_06; // capped at 999
    u8 filler_08[0x24];
} Pokeathlon_UnkSub0; // size: 0x2C

typedef struct PokeathlonSave {
    Pokeathlon_UnkSub0 unk_0[5]; // records?
    u8 unk_DC[MAX_SPECIES];      // sub-struct pointed to by PokeathlonSave_GetUnkDC; byte[slot-1] holds per-pokemon event bits
    u8 padding_2CC[3];
    Pokeathlon_RecordsSolo recordsSolo[10]; // 0x2CC
    Pokeathlon_RecordsLink recordsLink[10]; // 0x484
    u8 unk_AEC[0x14];                       // pointed to by PokeathlonSave_GetUnkAEC
    Pokeathlon_UnkSubStruct_B00 unk_B00;    // pointed to by PokeathlonSave_GetUnkB00_Const / PokeathlonSave_GetUnkB00_Mut
    int athletePoints;                      // 0xB74 - capped at 99999
    u32 receivedDataCards;                  // bitfield, bits 0-26 (PokeathlonSave_CheckReceivedDataCard / PokeathlonSave_SetReceivedDataCard)
    u16 receivedDailyShopItems;             // bitfield (PokeathlonSave_CheckReceivedDailyItemSlot / PokeathlonSave_SetReceivedDailyItemSlot / PokeathlonSave_ResetDailyItemReceivedFlags)
    u16 unk_B7E;
} PokeathlonSave; // size: 0xB80

typedef struct PokeathlonFriendshipRoomStatueData {
    u16 species;
    u8 gender;
    u8 form;
} PokeathlonFriendshipRoomStatueData;

typedef struct PokeathlonSave_FriendshipRecords {
    PokeathlonFriendshipRoomStatueData friendshipRoomStatues[3];
    u8 unk[0x1C];
} PokeathlonSave_FriendshipRecords;

u32 PokeathlonSave_sizeof();
void PokeathlonSave_Init(PokeathlonSave *dest);
PokeathlonSave *Save_Pokeathlon_Get(SaveData *saveData);
PokeathlonSave *PokeathlonSave_dummy1(PokeathlonSave *pokeathlon);
void *PokeathlonSave_GetUnkDC(PokeathlonSave *pokeathlonSave);
Pokeathlon_RecordsSolo *PokeathlonSave_GetRecordsSolo(PokeathlonSave *pokeathlonSave);
Pokeathlon_RecordsLink *PokeathlonSave_GetRecordsLink(PokeathlonSave *pokeathlonSave);
void *PokeathlonSave_GetUnkAEC(PokeathlonSave *pokeathlonSave);
const Pokeathlon_UnkSubStruct_B00 *PokeathlonSave_GetUnkB00_Const(const PokeathlonSave *pokeathlonSave);
Pokeathlon_UnkSub0 *PokeathlonSave_GetUnk000(PokeathlonSave *pokeathlon);
BOOL PokeathlonSave_GetUnkDC_AtIndex(PokeathlonSave *pokeathlonSave, int shift, int index);
Pokeathlon_RecordsSolo *PokeathlonSave_GetRecordsSolo2(PokeathlonSave *pokeathlonSave);
Pokeathlon_RecordsLink *PokeathlonSave_GetRecordsLink2(PokeathlonSave *pokeathlonSave);
Pokeathlon_UnkSubStruct_B00 *PokeathlonSave_GetUnkB00_Mut(PokeathlonSave *pokeathlonSave);
void PokeathlonSave_SetUnkDC_AtIndex(PokeathlonSave *pokeathlonSave, int shift, int index);
void PokeathlonSave_AddAthletePoints(PokeathlonSave *pokeathlonSave, u16 amount);
void PokeathlonSave_SubAthletePoints(PokeathlonSave *pokeathlonSave, u16 amount);
u32 PokeathlonSave_GetAthletePoints(PokeathlonSave *pokeathlonSave);
BOOL PokeathlonSave_CheckReceivedDataCard(PokeathlonSave *pokeathlon, int idx);
void PokeathlonSave_SetReceivedDataCard(PokeathlonSave *pokeathlon, int idx);
BOOL PokeathlonSave_CheckReceivedDailyItemSlot(PokeathlonSave *pokeathlon, int idx);
void PokeathlonSave_SetReceivedDailyItemSlot(PokeathlonSave *pokeathlon, int idx);
void PokeathlonSave_ResetDailyItemReceivedFlags(PokeathlonSave *pokeathlon);

u32 PokeathlonSave_FriendshipRecords_sizeof();
void PokeathlonSave_FriendshipRecords_Init(PokeathlonSave_FriendshipRecords *dest);
PokeathlonSave_FriendshipRecords *Save_Pokeathlon_FriendshipRecords_Get(SaveData *saveData);

#endif // POKEHEARTGOLD_POKEATHLON_SAVE_H
