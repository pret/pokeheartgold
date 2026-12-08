#ifndef POKEHEARTGOLD_UNK_02054648_H
#define POKEHEARTGOLD_UNK_02054648_H

#include "field/field_control.h"
#include "field/map_prop.h"

#include "script.h"

SoundplateStruct *sub_02054874(FieldSystem *fieldSystem, int x, int z);
void sub_0205489C(void **a0, int a1);
BOOL sub_020548C0(FieldSystem *fieldSystem, int x, int z);
u8 GetMetatileBehavior(FieldSystem *fieldSystem, int x, int z);
BOOL sub_020549A8(FieldSystem *fieldSystem, VecFx32 *playerPos, int xInFront, int yInFront, int a4);
void TerrainCollisionHitbox_Init(const int tileX, const int tileZ, const int offsetTileX, const int offsetTileZ, const u32 sizeX, const u32 sizeZ, MtxFx22 *hitbox);
BOOL TerrainCollisionManager_WillPlayerCollide(FieldSystem *fieldSystem, VecFx32 *objectPosition, int tileX, int tileZ, s8 *verticalDirection);
void sub_02054AE4(FieldSystem *fieldSystem, u32 modelID, MtxFx22 *hitbox, MapProp **mapProp);
BOOL FieldSystem_FindCollidingLoadedMapPropByModelIDs(const FieldSystem *fieldSystem, const int *mapPropModelIDs, const u8 mapPropModelIDsCount, MtxFx22 *hitbox, MapProp **mapPropOut, int *mapPropModelIDOut);
u32 *sub_02054D10(FieldSystem *fieldSystem, enum HeapID heapID, int arg2, MtxFx22 *hitbox, u32 arg4);
BOOL sub_02060BFC(LocalMapObject *playerObj, int xInFront, int playerElev, int yInFront);
void sub_020659CC(LocalMapObject *object);

#endif // POKEHEARTGOLD_UNK_02054648_H
