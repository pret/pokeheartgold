#ifndef POKEHEARTGOLD_OVERLAY_01_021F944C_H
#define POKEHEARTGOLD_OVERLAY_01_021F944C_H

#include "billboard.h"
#include "player_avatar.h"
#include "sprite.h"

BOOL ov01_021F9744(MapObjectManager *mapObjectManager, u32 spriteID, BillboardResources *billboardResources);
void ov01_021F9FB0(MapObjectManager *manager, void *arg1);
void *ov01_021FA1D0(void *arg0);
BOOL ov01_021FA2D4(LocalMapObject *obj);
void ov01_021FA3E8(LocalMapObject *obj, Sprite *sprite);
u32 ov01_021FA44C(u32 facingDirection);
void ov01_021FA930(LocalMapObject *obj, u32 sprite);
void ov01_021FA108(MapObjectManager *mgr, int gfxId, LocalMapObject *mapObject);

#endif // POKEHEARTGOLD_OVERLAY_01_021F944C_H
