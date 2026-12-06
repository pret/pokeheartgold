#include "field/area_light.h"

#include "global.h"

#include "constants/gx.h"
#include "constants/heap.h"

#include "field/model_attributes.h"

#include "ascii_util.h"
#include "gf_rtc.h"
#include "heap.h"

#define AREA_LIGHT_FILE_COUNT 5
#define SCRATCH_BUFFER_SIZE   256
#define INVALID_LIGHT_COLOR   0xFFFF

static const char *const sAreaLightFiles[AREA_LIGHT_FILE_COUNT] = {
    "data/area00light.txt",
    "data/area01light.txt",
    "data/area02light.txt",
    "data/dun20_01light.txt",
    "data/dun20_02light.txt"
};

static void AreaLightManager_ApplyActiveTemplateToAreaModelAttributes(AreaLightManager *areaLightManager);
static u32 AreaLightTemplate_New(const char *archiveID, AreaLightTemplate **templates);
static void AreaLightTemplate_Free(AreaLightTemplate **template);
static char *AreaLightTemplate_ParseLightAttributes(char *fileIter, GXRgb *lightColor, VecFx16 *lightVector);
static char *AreaLightTemplate_ParseColor(char *fileIter, GXRgb *color);

AreaLightManager *AreaLightManager_New(ModelAttributes *areaModelAttributes, const u8 archiveID) {
    GF_ASSERT(archiveID < AREA_LIGHT_FILE_COUNT);

    AreaLightManager *areaLightManager = Heap_Alloc(HEAP_ID_FIELD1, sizeof(AreaLightManager));

    areaLightManager->areaModelAttributes = areaModelAttributes;
    areaLightManager->templateCount = AreaLightTemplate_New(sAreaLightFiles[archiveID], &areaLightManager->templates); // ov01_021EA3E0 
    areaLightManager->activeTemplateIndex = 0;

    int currentTime = GF_RTC_TimeToSec() / 2;

    for (int i = 0; i < areaLightManager->templateCount; i++) {
        if (areaLightManager->templates[i].endTime > currentTime) {
            areaLightManager->activeTemplateIndex = i;
            break;
        }
    }

    areaLightManager->applyToAreaModelAttributes = TRUE;
    AreaLightManager_ApplyActiveTemplateToAreaModelAttributes(areaLightManager);

    return areaLightManager;
}

void AreaLightManager_Free(AreaLightManager **areaLightManager) {
    GF_ASSERT(areaLightManager != NULL);

    AreaLightTemplate_Free(&(*areaLightManager)->templates);
    Heap_FreeExplicit(HEAP_ID_FIELD1, *areaLightManager);

    *areaLightManager = NULL;
}

void AreaLightManager_UpdateActiveTemplate(AreaLightManager *areaLightManager) {
    GF_ASSERT(areaLightManager != NULL);

    int currentTime = GF_RTC_TimeToSec() / 2;

    if (areaLightManager->templateCount > 1) {
        int previousEndTime = areaLightManager->activeTemplateIndex - 1 >= 0
            ? areaLightManager->templates[areaLightManager->activeTemplateIndex - 1].endTime
            : 0;

        int activeEndTime = areaLightManager->templates[areaLightManager->activeTemplateIndex].endTime;

        if (currentTime >= activeEndTime || currentTime < previousEndTime) {
            areaLightManager->activeTemplateIndex++;

            if (areaLightManager->activeTemplateIndex >= areaLightManager->templateCount) {
                areaLightManager->activeTemplateIndex = 0;
            }

            if (areaLightManager->applyToAreaModelAttributes) {
                AreaLightManager_ApplyActiveTemplateToAreaModelAttributes(areaLightManager);
            }
        }
    }
}

void AreaLightTemplate_ApplyToModelAttributes(const AreaLightTemplate *template, ModelAttributes *areaModelAttributes) {
    for (int lightID = 0; lightID < GX_LIGHTS_COUNT; lightID++) {
        if (template->validLightsMask & (1 << lightID)) {
            ModelAttributes_SetLightVector(areaModelAttributes, lightID, template->lightVectors[lightID].x, template->lightVectors[lightID].y, template->lightVectors[lightID].z);
            ModelAttributes_SetLightColor(areaModelAttributes, lightID, template->lightColors[lightID]);
        } else {
            ModelAttributes_SetLightVector(areaModelAttributes, lightID, 0, 0, 0);
            ModelAttributes_SetLightColor(areaModelAttributes, lightID, GX_RGB(0, 0, 0));
        }
    }
    
    ModelAttributes_SetDiffuseReflection(areaModelAttributes, template->diffuseReflectColor, FALSE, FALSE);
    ModelAttributes_SetAmbientReflection(areaModelAttributes, template->ambientReflectColor, TRUE);
    ModelAttributes_SetSpecularReflection(areaModelAttributes, template->specularReflectColor, FALSE, FALSE);
    ModelAttributes_SetEmissionColor(areaModelAttributes, template->emissionColor, TRUE);
}

static void AreaLightManager_ApplyActiveTemplateToAreaModelAttributes(AreaLightManager *areaLightManager) {
    AreaLightTemplate *activeTemplate = &areaLightManager->templates[areaLightManager->activeTemplateIndex];
    AreaLightTemplate_ApplyToModelAttributes(activeTemplate, areaLightManager->areaModelAttributes);
}

void AreaLight_UseGlobalModelAttributes(NNSG3dResMdl *model) {
    NNS_G3dMdlUseGlbDiff(model);
    NNS_G3dMdlUseGlbAmb(model);
    NNS_G3dMdlUseGlbSpec(model);
    NNS_G3dMdlUseGlbEmi(model);
}

static u32 AreaLightTemplate_New(const char *archiveID, AreaLightTemplate **templates) {
    int i, j;
    char lineBuffer[SCRATCH_BUFFER_SIZE];
    char endTimeBuffer[SCRATCH_BUFFER_SIZE];

    void *fileBuffer = Sys_AllocAndReadFile(HEAP_ID_FIELD1, archiveID);
    void *fileIter = fileBuffer;
    int templateCount = 0;

    do {
        fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');

        if (!(lineBuffer[0] == 'E' && lineBuffer[1] == 'O' && lineBuffer[2] == 'F')) {
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
            templateCount++;
        }
    } while (!(lineBuffer[0] == 'E' && lineBuffer[1] == 'O' && lineBuffer[2] == 'F'));

    *templates = Heap_Alloc(HEAP_ID_FIELD1, sizeof(AreaLightTemplate) * templateCount);
    MI_CpuFill8(*templates, 0, sizeof(AreaLightTemplate) * templateCount);
    fileIter = fileBuffer;

    for (i = 0; i < templateCount; i++) {
        AreaLightTemplate *template = &(*templates)[i];
        fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
        char *iter = lineBuffer;
        iter = Ascii_GetDelim(iter, endTimeBuffer, ',');
        template->endTime = Ascii_StrToL(endTimeBuffer);

        for (j = 0; j < GX_LIGHTS_COUNT; j++) {
            fileIter = AreaLightTemplate_ParseLightAttributes(fileIter, &template->lightColors[j], &template->lightVectors[j]);

            if (template->lightColors[j] != INVALID_LIGHT_COLOR) {
                template->validLightsMask |= 1 << j;
            } else {
                template->lightColors[j] = 0;
            }
        }

        fileIter = AreaLightTemplate_ParseColor(fileIter, &template->diffuseReflectColor); // ov01_021EA668
        fileIter = AreaLightTemplate_ParseColor(fileIter, &template->ambientReflectColor);
        fileIter = AreaLightTemplate_ParseColor(fileIter, &template->specularReflectColor);
        fileIter = AreaLightTemplate_ParseColor(fileIter, &template->emissionColor);
        fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
    }

    Heap_FreeExplicit(HEAP_ID_FIELD1, fileBuffer);

    return templateCount;
}

static void AreaLightTemplate_Free(AreaLightTemplate **template) {
    Heap_FreeExplicit(HEAP_ID_FIELD1, *template);
    *template = NULL;
}

static char *AreaLightTemplate_ParseLightAttributes(char *fileIter, GXRgb *lightColor, VecFx16 *lightVector) {
    char lineBuffer[SCRATCH_BUFFER_SIZE];
    char partBuffer[SCRATCH_BUFFER_SIZE];

    fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');

    char *iter = lineBuffer;
    iter = Ascii_GetDelim(iter, partBuffer, ',');
    u32 lightValid = Ascii_StrToL(partBuffer);

    if (lightValid == TRUE) {
        int i;
        u16 lightColorParts[GX_COLOR_DIMS];
        s32 lightVectorParts[GX_VEC_FX_DIMS];

        for (i = 0; i < GX_COLOR_DIMS; i++) {
            iter = Ascii_GetDelim(iter, partBuffer, ',');
            lightColorParts[i] = Ascii_StrToL(partBuffer);
        }

        *lightColor = GX_RGB(lightColorParts[0], lightColorParts[1], lightColorParts[2]);

        for (i = 0; i < GX_VEC_FX_DIMS; i++) {
            iter = Ascii_GetDelim(iter, partBuffer, ',');
            lightVectorParts[i] = Ascii_StrToL(partBuffer);
        }

        lightVector->x = lightVectorParts[0];
        lightVector->y = lightVectorParts[1];
        lightVector->z = lightVectorParts[2];

        if (lightVector->x > FX16_ONE) {
            lightVector->x = FX16_ONE;
        }

        if (lightVector->x < -FX16_ONE) {
            lightVector->x = -FX16_ONE;
        }

        if (lightVector->y > FX16_ONE) {
            lightVector->y = FX16_ONE;
        }

        if (lightVector->y < -FX16_ONE) {
            lightVector->y = -FX16_ONE;
        }

        if (lightVector->z > FX16_ONE) {
            lightVector->z = FX16_ONE;
        }

        if (lightVector->z < -FX16_ONE) {
            lightVector->z = -FX16_ONE;
        }
    } else {
        *lightColor = INVALID_LIGHT_COLOR;
    }

    return fileIter;
}

static char *AreaLightTemplate_ParseColor(char *fileIter, GXRgb *color) {
    char lineBuffer[SCRATCH_BUFFER_SIZE];
    char partBuffer[SCRATCH_BUFFER_SIZE];
    u16 colorParts[GX_COLOR_DIMS];

    fileIter = Ascii_GetDelim(fileIter, lineBuffer, '\r');
    char *iter = lineBuffer;

    for (int i = 0; i < GX_COLOR_DIMS; i++) {
        iter = Ascii_GetDelim(iter, partBuffer, ',');
        colorParts[i] = Ascii_StrToL(partBuffer);
    }

    *color = GX_RGB(colorParts[0], colorParts[1], colorParts[2]);

    return fileIter;
}

void LoadAreaOrDungeonLightTxt(u32 areaLightFileID, ModelAttributes *areaModelAttributes) {
    GF_ASSERT(areaLightFileID < 5);
    
    AreaLightTemplate *template;
    int templateCount = AreaLightTemplate_New(sAreaLightFiles[areaLightFileID], &template);
    int time = GF_RTC_TimeToSec() / 2;

    int areaLightTemplateID;
    for (int id = 0; id < templateCount; id++) {
        if (template[id].endTime > time) {
            areaLightTemplateID = id;
            break;
        }
    }
    AreaLightTemplate_ApplyToModelAttributes(&template[areaLightTemplateID], areaModelAttributes);
    AreaLightTemplate_Free(&template);
}
