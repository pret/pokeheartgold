#include "gfx_box_test.h"

#include <nitro.h>
#include <nnsys.h>

#include "global.h"

#define BOX_TEST_RESULT_READY 0

static void SetBoxTestParams(fx16 x, fx16 y, fx16 z, fx16 width, fx16 height, fx16 depth, GXBoxTestParam *boxTestParam);
static u32 PerformBoxTest(const GXBoxTestParam *boxTestParam);

u32 GFXBoxTest_IsModelInView(const NNSG3dResMdl *model, const VecFx32 *positionPtr, const MtxFx33 *rotation, const VecFx32 *scale) {
    GXBoxTestParam boxTestParam;

    VecFx32 position = *positionPtr;
    NNSG3dResMdlInfo *modelInfo = NNS_G3dGetMdlInfo(model);

    SetBoxTestParams(modelInfo->boxX, modelInfo->boxY, modelInfo->boxZ, modelInfo->boxW, modelInfo->boxH, modelInfo->boxD, &boxTestParam);

    NNS_G3dGlbSetBaseTrans(&position);
    NNS_G3dGlbSetBaseRot(rotation);
    NNS_G3dGlbSetBaseScale(scale);
    NNS_G3dGlbFlush();
    NNS_G3dGePushMtx();
    NNS_G3dGeScale(modelInfo->boxPosScale, modelInfo->boxPosScale, modelInfo->boxPosScale);

    u32 boxTestResult = PerformBoxTest(&boxTestParam);
    NNS_G3dGePopMtx(1);

    return boxTestResult;
}

u32 GFXBoxTest_IsBoxAtPositionInView(const VecFx32 *position, const GFXTestBox *box) {
    GXBoxTestParam boxTestParam;
    SetBoxTestParams(0, 0, 0, box->width, box->height, box->depth, &boxTestParam);

    NNS_G3dGlbSetBaseTrans(position);
    NNS_G3dGlbFlush();
    NNS_G3dGePushMtx();
    NNS_G3dGeScale(box->xScale * FX32_ONE, box->yScale * FX32_ONE, box->zScale * FX32_ONE);

    u32 boxTestResult = PerformBoxTest(&boxTestParam);
    NNS_G3dGePopMtx(1);

    return boxTestResult;
}

static void SetBoxTestParams(fx16 x, fx16 y, fx16 z, fx16 width, fx16 height, fx16 depth, GXBoxTestParam *boxTestParam) {
    boxTestParam->x = x;
    boxTestParam->y = y;
    boxTestParam->z = z;
    boxTestParam->width = width;
    boxTestParam->height = height;
    boxTestParam->depth = depth;
}

static u32 PerformBoxTest(const GXBoxTestParam *boxTestParam) {
    s32 boxTestResult = 1;

    NNS_G3dGePolygonAttr(GX_LIGHTMASK_0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 0, GX_POLYGON_ATTR_MISC_FAR_CLIPPING | GX_POLYGON_ATTR_MISC_DISP_1DOT);
    NNS_G3dGeBegin(GX_BEGIN_TRIANGLES);
    NNS_G3dGeEnd();
    NNS_G3dGeBoxTest(boxTestParam);
    NNS_G3dGeFlushBuffer();

    while (G3X_GetBoxTestResult(&boxTestResult) != BOX_TEST_RESULT_READY) {}

    return boxTestResult;
}
