#ifndef POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
#define POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H

#include "field_system.h"

// TODO: These don't belong in here.
u32 ov01_022052C4(FieldEffectManager *fieldEffectManager, VecFx32 *a1);
BOOL ov01_022052F4();

void ov01_02205424(FieldSystem *fieldSystem);
int ov01_0220542C(int direction, int movement);
fx32 ov01_022054E0(LocalMapObject *mapObject);
BOOL ov01_0220553C(LocalMapObject *mapObject);
BOOL ov01_02205564(LocalMapObject *mapObject);
u8 ov01_02205584(LocalMapObject *mapObject); // TODO: Double-check if this causes issues.
u8 ov01_022055B0(LocalMapObject *mapObject);
u8 ov01_022055DC(LocalMapObject *mapObject);
void ov01_02205604(LocalMapObject *obj, int *x, int *z);
void ov01_02205664(LocalMapObject *obj, int *x, int *z);
u8 ov01_022056C4(LocalMapObject *mapObject, u32 arg1);
void ov01_02205720(LocalMapObject *playerMapObject, LocalMapObject *followMonMapObject, u32 arg2, u32 direction);
void ov01_02205784(LocalMapObject *mapObject);
void ov01_02205790(FieldSystem *fieldSystem, u8 direction);
BOOL FollowMon_IsVisible(FieldSystem *fieldSystem);
void ov01_022057D0(FieldSystem *fieldSystem);
void ov01_022057DC(MapObjectManager *mapObjectManager);

void ov01_02205990(int a0, int x, int z, FollowMon *mon);
void ov01_022059AC(FieldSystem *fieldSystem);
void ov01_02205A34(FieldSystem *fieldSystem, fx32 y);
BOOL ov01_02205A60(TaskManager *taskMan);

#endif // POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
