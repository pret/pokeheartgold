#ifndef POKEHEARTGOLD_FIELD_AREA_LIGHT_H
#define POKEHEARTGOLD_FIELD_AREA_LIGHT_H

#include "global.h"

#include "field/model_attributes.h"

typedef struct AreaLightTemplate {
    u32 endTime;
    u8 validLightsMask;
    GXRgb lightColors[GX_LIGHTS_COUNT];
    VecFx16 lightVectors[GX_LIGHTS_COUNT];
    GXRgb diffuseReflectColor;
    GXRgb ambientReflectColor;
    GXRgb specularReflectColor;
    GXRgb emissionColor;
} AreaLightTemplate;

typedef struct AreaLightManager {
    u32 templateCount;
    AreaLightTemplate *templates;
    int activeTemplateIndex;
    ModelAttributes *areaModelAttributes;
    BOOL applyToAreaModelAttributes;
} AreaLightManager;

AreaLightManager *AreaLightManager_New(ModelAttributes *areaModelAttributes, const u8 archiveID);
void AreaLightManager_Free(AreaLightManager **areaLightManager);
void AreaLightManager_UpdateActiveTemplate(AreaLightManager *areaLightManager);
void AreaLightTemplate_ApplyToModelAttributes(const AreaLightTemplate *template, ModelAttributes *areaModelAttributes);
void AreaLight_UseGlobalModelAttributes(NNSG3dResMdl *model);
void LoadAreaOrDungeonLightTxt(u32 areaLightFileID, ModelAttributes *areaModelAttributes);

#endif // POKEHEARTGOLD_FIELD_AREA_LIGHT_H
