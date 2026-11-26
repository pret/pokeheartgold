#ifndef POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
#define POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H

#include "field_system.h"

// TODO: These don't belong in here.
u32 ov01_022052C4(FieldEffectManager *fieldEffectManager, VecFx32 *a1);
BOOL ov01_022052F4();

void ov01_02205424(FieldSystem *fieldSystem);
int ov01_0220542C(int direction, int movement);
BOOL ov01_0220553C(LocalMapObject *mapObject);
void ov01_022057D0(FieldSystem *fieldSystem);
void ov01_022057DC(MapObjectManager *mapObjectManager);
void ov01_02205990(int a0, int x, int z, FollowMon *mon);
void ov01_022059AC(FieldSystem *fieldSystem);
void ov01_02205A34(FieldSystem *fieldSystem, fx32 y);
BOOL ov01_02205A60(TaskManager *taskMan);

#endif // POKEHEARTGOLD_FIELD_OVERLAY_01_022053EC_H
