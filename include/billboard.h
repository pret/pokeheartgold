#ifndef POKEHEARTGOLD_BILLBOARD_H
#define POKEHEARTGOLD_BILLBOARD_H

#include "billboard_gfx_sequence.h"

typedef struct BillboardAnim {
    int startFrame;
    int endFrame;
    int animType;
} BillboardAnim;

typedef struct BillboardResources {
    void *modelRes;
    const NNSG3dResTex *texture;
    const BillboardAnim *anims;
    BillboardGfxSequence gfxSequence;
    NNSGfdTexKey texKey;
    NNSGfdTexKey tex4x4Key;
    NNSGfdPlttKey plttKey;
} BillboardResources;

#endif // POKEHEARTGOLD_BILLBOARD_H
