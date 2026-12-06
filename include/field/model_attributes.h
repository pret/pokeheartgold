#ifndef POKEHEARTGOLD_FIELD_MODEL_ATTRIBUTES_H
#define POKEHEARTGOLD_FIELD_MODEL_ATTRIBUTES_H

#include "global.h"

typedef struct ModelAttributes {
    VecFx16 lightVectors[GX_LIGHTS_COUNT];
    GXRgb lightColors[GX_LIGHTS_COUNT];
    GXRgb diffuse;
    GXRgb ambient;
    GXRgb specular;
    GXRgb emission;
    BOOL setDiffuseColorAsVertexColor;
    BOOL enableSpecularReflectShininessTable;
    int lightMask;
    GXPolygonMode polygonMode;
    GXCull cullMode;
    int id;
    int alpha;
    int miscFlags;
} ModelAttributes;

ModelAttributes *ModelAttributes_Init();
void ModelAttributes_Free(ModelAttributes **modelAttributes);
void ModelAttributes_ApplyGlobal(ModelAttributes *modelAttributes, int attributes);
void ModelAttributes_SetLightVector(ModelAttributes *modelAttributes, int index, fx16 x, fx16 y, fx16 z);
void ModelAttributes_SetLightColor(ModelAttributes *modelAttributes, int index, GXRgb lightColor);
void ModelAttributes_SetDiffuseReflection(ModelAttributes *modelAttributes, GXRgb diffuseReflectColor, BOOL setDiffuseColorAsVertexColor, BOOL applyGlobal);
void ModelAttributes_SetAmbientReflection(ModelAttributes *modelAttributes, GXRgb ambientReflectColor, BOOL applyGlobal);
void ModelAttributes_SetSpecularReflection(ModelAttributes *modelAttributes, GXRgb specularReflectColor, BOOL enableSpecularReflectShininessTable, BOOL applyGlobal);
void ModelAttributes_SetEmissionColor(ModelAttributes *modelAttributes, GXRgb emissionColor, BOOL applyGlobal);
void ModelAttributes_SetPolygonMode(ModelAttributes *modelAttributes, GXPolygonMode polygonMode, BOOL applyGlobal);
void ModelAttributes_SetCullMode(ModelAttributes *modelAttributes, GXCull cullMode, BOOL applyGlobal);
void ModelAttributes_SetAlpha(ModelAttributes *modelAttributes, int alpha, BOOL applyGlobal);
void ModelAttributes_SetMiscAttrEnabled(ModelAttributes *modelAttributes, int miscFlagsMask, BOOL enable, BOOL applyGlobal);
void ov01_021EA9B0(ModelAttributes *modelAttributes, NNSG3dResMdl *model, u32 a2);

#endif // POKEHEARTGOLD_FIELD_MODEL_ATTRIBUTES_H
