#include "field/model_attributes.h"

#include "global.h"

#include "heap.h"

ModelAttributes *ModelAttributes_Init(void) {
    ModelAttributes *modelAttributes = Heap_Alloc(HEAP_ID_FIELD1, sizeof(ModelAttributes));
    MI_CpuClear32(modelAttributes, sizeof(ModelAttributes));

    return modelAttributes;
}

void ModelAttributes_Free(ModelAttributes **modelAttributes) {
    Heap_FreeExplicit(HEAP_ID_FIELD1, *modelAttributes);
    *modelAttributes = NULL;
}

void ModelAttributes_ApplyGlobal(ModelAttributes *modelAttributes, int attributes) {
    for (int lightID = MODEL_LIGHT_VECTORS_SHIFT; lightID < MODEL_LIGHT_VECTORS_SHIFT + GX_LIGHTS_COUNT; lightID++) {
        if (attributes & (1 << lightID)) {
            NNS_G3dGlbLightVector((GXLightId)lightID, modelAttributes->lightVectors[lightID].x, modelAttributes->lightVectors[lightID].y, modelAttributes->lightVectors[lightID].z);
        }

        if (attributes & (1 << (lightID + GX_LIGHTS_COUNT))) {
            NNS_G3dGlbLightColor((GXLightId)lightID, modelAttributes->lightColors[lightID]);
        }
    }

    if (attributes & (MODEL_DIFFUSE_REFLECT_COLOR | MODEL_AMBIENT_REFLECT_COLOR)) {
        NNS_G3dGlbMaterialColorDiffAmb(modelAttributes->diffuse, modelAttributes->ambient, modelAttributes->setDiffuseColorAsVertexColor);
    }

    if (attributes & (MODEL_SPECULAR_REFLECT_COLOR | MODEL_EMISSION_COLOR)) {
        NNS_G3dGlbMaterialColorSpecEmi(modelAttributes->specular, modelAttributes->emission, modelAttributes->enableSpecularReflectShininessTable);
    }

    if (attributes >= MODEL_POLYGON_ATTRS) {
        NNS_G3dGlbPolygonAttr(modelAttributes->lightMask, modelAttributes->polygonMode, modelAttributes->cullMode, modelAttributes->id, modelAttributes->alpha, modelAttributes->miscFlags);
    }
}

void ModelAttributes_ApplyToModel(ModelAttributes *modelAttributes, NNSG3dResMdl *model, int attributes) {
    if (attributes & MODEL_DIFFUSE_REFLECT_COLOR) {
        NNS_G3dMdlSetMdlDiffAll(model, modelAttributes->diffuse);
    }

    if (attributes & MODEL_AMBIENT_REFLECT_COLOR) {
        NNS_G3dMdlSetMdlAmbAll(model, modelAttributes->ambient);
    }

    if (attributes & MODEL_SPECULAR_REFLECT_COLOR) {
        NNS_G3dMdlSetMdlSpecAll(model, modelAttributes->specular);
    }

    if (attributes & MODEL_EMISSION_COLOR) {
        NNS_G3dMdlSetMdlEmiAll(model, modelAttributes->emission);
    }

    if (attributes & MODEL_LIGHT_ENABLE_FLAGS) {
        NNS_G3dMdlSetMdlLightEnableFlagAll(model, modelAttributes->lightMask);
    }

    if (attributes & MODEL_POLYGON_MODE) {
        NNS_G3dMdlSetMdlPolygonModeAll(model, modelAttributes->polygonMode);
    }

    if (attributes & MODEL_CULL_MODE) {
        NNS_G3dMdlSetMdlCullModeAll(model, modelAttributes->cullMode);
    }

    if (attributes & MODEL_POLYGON_ID) {
        NNS_G3dMdlSetMdlPolygonIDAll(model, modelAttributes->id);
    }

    if (attributes & MODEL_ALPHA) {
        NNS_G3dMdlSetMdlAlphaAll(model, modelAttributes->alpha);
    }

    if (attributes & MODEL_MISC_FOG) {
        NNS_G3dMdlSetMdlFogEnableFlagAll(model, modelAttributes->miscFlags & GX_POLYGON_ATTR_MISC_FOG);
    }

    if (attributes & MODEL_MISC_DEPTHTEST_DECAL) {
        NNS_G3dMdlSetMdlDepthTestCondAll(model, modelAttributes->miscFlags & GX_POLYGON_ATTR_MISC_DEPTHTEST_DECAL);
    }

    if (attributes & MODEL_MISC_DISP_1DOT) {
        NNS_G3dMdlSetMdl1DotAll(model, modelAttributes->miscFlags & GX_POLYGON_ATTR_MISC_DISP_1DOT);
    }

    if (attributes & MODEL_MISC_FAR_CLIPPING) {
        NNS_G3dMdlSetMdlFarClipAll(model, modelAttributes->miscFlags & GX_POLYGON_ATTR_MISC_FAR_CLIPPING);
    }

    if (attributes & MODEL_MISC_XLU_DEPTH_UPDATE) {
        NNS_G3dMdlSetMdlXLDepthUpdateAll(model, modelAttributes->miscFlags & GX_POLYGON_ATTR_MISC_XLU_DEPTH_UPDATE);
    }
}

void ModelAttributes_SetLightVector(ModelAttributes *modelAttributes, int index, fx16 x, fx16 y, fx16 z) {
    modelAttributes->lightVectors[index].x = x;
    modelAttributes->lightVectors[index].y = y;
    modelAttributes->lightVectors[index].z = z;

    NNS_G3dGlbLightVector((GXLightId)index, modelAttributes->lightVectors[index].x, modelAttributes->lightVectors[index].y, modelAttributes->lightVectors[index].z);
}

void ModelAttributes_SetLightColor(ModelAttributes *modelAttributes, int index, GXRgb lightColor) {
    modelAttributes->lightColors[index] = lightColor;
    NNS_G3dGlbLightColor((GXLightId)index, modelAttributes->lightColors[index]);
}

void ModelAttributes_SetDiffuseReflection(ModelAttributes *modelAttributes, GXRgb diffuseReflectColor, BOOL setDiffuseColorAsVertexColor, BOOL applyGlobal) {
    modelAttributes->diffuse = diffuseReflectColor;
    modelAttributes->setDiffuseColorAsVertexColor = setDiffuseColorAsVertexColor;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_DIFFUSE_REFLECT_COLOR);
    }
}

void ModelAttributes_SetAmbientReflection(ModelAttributes *modelAttributes, GXRgb ambientReflectColor, BOOL applyGlobal) {
    modelAttributes->ambient = ambientReflectColor;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_AMBIENT_REFLECT_COLOR);
    }
}

void ModelAttributes_SetSpecularReflection(ModelAttributes *modelAttributes, GXRgb specularReflectColor, BOOL enableSpecularReflectShininessTable, BOOL applyGlobal) {
    modelAttributes->specular = specularReflectColor;
    modelAttributes->enableSpecularReflectShininessTable = enableSpecularReflectShininessTable;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_SPECULAR_REFLECT_COLOR);
    }
}

void ModelAttributes_SetEmissionColor(ModelAttributes *modelAttributes, GXRgb emissionColor, BOOL applyGlobal) {
    modelAttributes->emission = emissionColor;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_EMISSION_COLOR);
    }
}

void ModelAttributes_SetPolygonMode(ModelAttributes *modelAttributes, GXPolygonMode polygonMode, BOOL applyGlobal) {
    modelAttributes->polygonMode = polygonMode;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_POLYGON_MODE);
    }
}

void ModelAttributes_SetCullMode(ModelAttributes *modelAttributes, GXCull cullMode, BOOL applyGlobal) {
    modelAttributes->cullMode = cullMode;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_CULL_MODE);
    }
}

void ModelAttributes_SetAlpha(ModelAttributes *modelAttributes, int alpha, BOOL applyGlobal) {
    modelAttributes->alpha = alpha;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_ALPHA);
    }
}

void ModelAttributes_SetMiscAttrEnabled(ModelAttributes *modelAttributes, int miscFlagsMask, BOOL enable, BOOL applyGlobal) {
    if (enable == TRUE) {
        if (modelAttributes->miscFlags & miscFlagsMask) {
            return;
        }
    } else {
        if (!(modelAttributes->miscFlags & miscFlagsMask)) {
            return;
        }
    }

    modelAttributes->miscFlags ^= miscFlagsMask;

    if (applyGlobal == TRUE) {
        ModelAttributes_ApplyGlobal(modelAttributes, MODEL_POLYGON_ATTRS);
    }
}
