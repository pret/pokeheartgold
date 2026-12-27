#ifndef POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
#define POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H

#include "field/overlay_01_022053EC.h"

#include "billboard.h"
#include "field_system.h"
#include "unk_0202068C.h"

typedef struct UnkStruct_0220589C {
    NNSG3dResFileHeader *resFileHeader;
    void *texData;
    u16 palette[16];
} UnkStruct_0220589C;

typedef struct UnkStruct_02205AEC {
    u8 state;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x40];
    BOOL unk44;
} UnkStruct_02205AEC;

typedef struct UnkStruct_02205D68 {
    int count;
    void *unk4[16];
} UnkStruct_02205D68;

typedef struct UnkStruct_022060B8 {
    s8 count;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4[32];
    u16 unk44[32];
} UnkStruct_022060B8;

// TODO: These don't belong in here.
u32 ov01_022052C4(FieldEffectManager *fieldEffectManager, VecFx32 *a1);
BOOL ov01_022052F4();

void ov01_02205424(FieldSystem *fieldSystem);
int GetAcceleratedMovementInDirection(int direction, int movement);
fx32 ov01_022054E0(LocalMapObject *mapObject);
BOOL ov01_0220553C(LocalMapObject *mapObject);
BOOL ov01_02205564(LocalMapObject *mapObject);
u8 ov01_02205584(LocalMapObject *mapObject); // TODO: Double-check if this causes issues.
u8 ov01_022055B0(LocalMapObject *mapObject);
u8 ov01_022055DC(LocalMapObject *mapObject);
void ov01_02205604(LocalMapObject *obj, int *x, int *z);
void ov01_02205664(LocalMapObject *obj, int *x, int *z);
u8 MapObject_GetMetatileBehaviorInDirection(LocalMapObject *mapObject, u32 direction);
void ov01_02205720(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject, u32 direction1, u32 direction2);
void ov01_02205784(LocalMapObject *mapObject);
void FieldSystem_SetFollowMonBesidePlayer(FieldSystem *fieldSystem, u8 direction);
BOOL FollowMon_IsVisible(FieldSystem *fieldSystem);
void ov01_022057D0(FieldSystem *fieldSystem);
void ov01_022057DC(MapObjectManager *mapObjectManager);
void ov01_02205808(int arg0, LocalMapObject *mapObject, void *arg2);
void ov01_02205870(BOOL arg0, LocalMapObject *mapObject, void *arg2_unused, BillboardResources *billboardResources);
void ov01_0220589C(int arg0_unused, LocalMapObject *mapObject, void *arg2);
void FollowMon_SetFollowingMovement(int movement, int x, int z, FollowMon *mon);
void ov01_022059AC(FieldSystem *fieldSystem);
void FieldSystem_SetFollowMonY(FieldSystem *fieldSystem, fx32 y);
BOOL ov01_02205A60(TaskManager *taskManager);
void ov01_02205AEC(FieldSystem *fieldSystem);
BOOL ov01_02205D68(FieldSystem *fieldSystem);
void ov01_02205EE0(TaskManager *taskManager);
void FieldSystem_SetFollowMonFacingDirection(FieldSystem *fieldSystem, int direction);
BOOL ov01_022060B8(FieldSystem *fieldSystem, u8 arg1, u8 arg2);
BOOL FieldSystem_IsFollowMonAdjacentToPlayer(FieldSystem *fieldSystem);
u8 FieldSystem_GetIndexOfFirstAliveMonInParty(FieldSystem *fieldSystem);

#endif // POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
