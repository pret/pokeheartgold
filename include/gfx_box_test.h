#ifndef POKEHEARTGOLD_GFX_BOX_TEST_H
#define POKEHEARTGOLD_GFX_BOX_TEST_H

#include <nitro/fx/fx.h>
#include <nnsys.h>

typedef struct GFXTestBox {
    fx16 width;
    fx16 height;
    fx16 depth;
    u8 padding[2];
    int xScale;
    int yScale;
    int zScale;
} GFXTestBox;

/*
 * @brief Tests whether any face or part of a face of the model's axis-aligned
 * bounding box is inside the view volume.
 *
 * @param model
 * @param position The model's position in the world.
 * @param rotation The model's rotation.
 * @param scale    The model's scale.
 * @return 2 if the model is in view, 0 if it isn't.
 */
u32 GFXBoxTest_IsModelInView(const NNSG3dResMdl *model, const VecFx32 *position, const MtxFx33 *rotation, const VecFx32 *scale);

/*
 * @brief Tests whether any face or part of a face of the given box is inside
 * the view volume.
 *
 * @param position The position of box's corner with the lowest X, Y and Z coordinates.
 * @param box
 * @return 2 if the model is in view, 0 if it isn't.
 */
u32 GFXBoxTest_IsBoxAtPositionInView(const VecFx32 *position, const GFXTestBox *box);

#endif // POKEHEARTGOLD_GFX_BOX_TEST_H
