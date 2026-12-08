#ifndef POKEHEARTGOLD_UNK_0202068C_H
#define POKEHEARTGOLD_UNK_0202068C_H

#include "global.h"

void *GetTextureDataVRAMBuffer(NNSG3dResTex *resTex, u8 texDataID);
void *sub_02020888(const NNSG3dResTex *resTex, u8 plttID);
void *GetTextureDataBufferFromResourceName(NNSG3dResTex *texture, const char *name);
int CalcTextureDataSizeFromResourceName(NNSG3dResTex *texture, const char *name);

#endif // POKEHEARTGOLD_UNK_0202068C_H
