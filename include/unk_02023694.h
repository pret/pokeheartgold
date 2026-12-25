#ifndef POKEHEARTGOLD_UNK_02023694_H
#define POKEHEARTGOLD_UNK_02023694_H

#include "constants/heap.h"

#include "billboard.h"
#include "sprite.h"

void BillboardLists_Create(int count, enum HeapID heapID);
void BillboardLists_Delete(void);
void BillboardLists_Draw(void);
void sub_02023910(void *arg0);
void sub_02023E78(void *arg0, VecFx32 *coords);
void sub_02023EA4(Sprite *sprite, int arg1);
void sub_02023EC8(void *arg0, BillboardResources *billboardResources);
void sub_02023EE0(void *arg0, u32 directionVar);
void sub_02023F40(void *arg0, int arg1);
NNSG3dResMdl *sub_02023F90(Sprite *sprite);
int sub_02023FA0(void *arg0);
int sub_02023FB0(void *arg0);

#endif // POKEHEARTGOLD_UNK_02023694_H
