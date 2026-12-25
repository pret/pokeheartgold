#include "field/field_texture_manager.h"

#include "global.h"

#include "heap.h"
#include "unk_0202068C.h"
#include "vram_transfer_manager.h"

static int TextureResourceManager_LoadSingleTexture(FieldTextureManager *textureManager, NNSG3dResTex *texture, int index, NARC *narc);

FieldTextureManager *FieldTextureManager_Init(void) {
    FieldTextureManager *textureManager = Heap_Alloc(HEAP_ID_FIELD1, sizeof(FieldTextureManager));

    GF_ASSERT(textureManager != NULL);

    for (int slotIndex = 0; slotIndex < MAX_TEXTURE_KEYS; slotIndex++) {
        textureManager->textureSlots[slotIndex].currentFrame = 0;
        textureManager->textureSlots[slotIndex].frameCounter = 0;
        textureManager->textureSlots[slotIndex].textureData = NULL;
        textureManager->textureSlots[slotIndex].textureResource = NULL;
        textureManager->textureSlots[slotIndex].animationData = NULL;
        textureManager->textureSlots[slotIndex].narcData = NULL;
    }
    textureManager->unk188 = 0;

    return textureManager;
}

int FieldTextureManager_LoadTexture(FieldTextureManager *textureManager, NNSG3dResTex *texture) {
    int loadedCount = 0;
    NARC *narc = NARC_New(NARC_a_1_3_9, HEAP_ID_FIELD1);

    textureManager->dataBuffer = NARC_AllocAndReadWholeMember(narc, 0, HEAP_ID_FIELD1);
    textureManager->dataHeader = (TextureDataHeader *)textureManager->dataBuffer;

    for (int index = 0; index < textureManager->dataHeader->textureCount; index++) {
        if (TextureResourceManager_LoadSingleTexture(textureManager, texture, index, narc) >= 0) {
            loadedCount++;
        }
    }

    NARC_Delete(narc);

    return loadedCount;
}

static int TextureResourceManager_LoadSingleTexture(FieldTextureManager *textureManager, NNSG3dResTex *texture, int index, NARC *narc) {
    int slotIndex;
    char debugString[40];

    if (textureManager == NULL) {
        return -1;
    }

    for (slotIndex = 0; slotIndex < MAX_TEXTURE_KEYS; slotIndex++) {
        if (textureManager->textureSlots[slotIndex].narcData == NULL) {
            break;
        }
    }

    if (slotIndex == MAX_TEXTURE_KEYS || texture == NULL) {
        return -1;
    }

    textureManager->textureSlots[slotIndex].textureData = GetTextureDataBufferFromResourceName(texture, textureManager->dataHeader->animationData[index].name);

    if (textureManager->textureSlots[slotIndex].textureData == NULL) {
        return -1;
    }

    textureManager->textureSlots[slotIndex].textureSize = CalcTextureDataSizeFromResourceName(texture, textureManager->dataHeader->animationData[index].name);
    sprintf(debugString, "data/fld_anime%d.bin", index);
    textureManager->textureSlots[slotIndex].animationData = &textureManager->dataHeader->animationData[index];
    textureManager->textureSlots[slotIndex].narcData = NARC_AllocAndReadWholeMember(narc, index + 1, HEAP_ID_FIELD1);
    textureManager->textureSlots[slotIndex].textureResource = NNS_G3dGetTex(textureManager->textureSlots[slotIndex].narcData);

    return slotIndex;
}

void FieldTextureManager_Free(FieldTextureManager *textureManager) {
    if (textureManager == NULL || textureManager->unk188 != 0) {
        return;
    }

    for (int slotIndex = 0; slotIndex < MAX_TEXTURE_KEYS; slotIndex++) {
        TextureSlot *textureSlot = &textureManager->textureSlots[slotIndex];

        if (textureSlot->narcData == NULL || textureSlot->animationData == NULL) {
            continue;
        }

        if (textureSlot->animationData->animationData[textureSlot->currentFrame][1] <= textureSlot->frameCounter) {
            textureSlot->frameCounter = 1; // 0 in Platinum.
            textureSlot->currentFrame++;

            if (textureSlot->animationData->animationData[textureSlot->currentFrame][0] == 255) {
                textureSlot->currentFrame = 0;
            }

            GF_CreateNewVramTransferTask(NNS_GFD_DST_3D_TEX_VRAM, (u32)textureSlot->textureData, GetTextureDataVRAMBuffer(textureSlot->textureResource, textureSlot->animationData->animationData[textureSlot->currentFrame][0]), textureSlot->textureSize);
        } else {
            textureSlot->frameCounter++;
        }
    }
}

static void TextureResourceManager_FreeSlot(FieldTextureManager *textureManager, int slotIndex) {
    if (textureManager == NULL) {
        return;
    }

    if (textureManager->textureSlots[slotIndex].narcData) {
        Heap_Free(textureManager->textureSlots[slotIndex].narcData);
    }

    if (textureManager->textureSlots[slotIndex].animationData != NULL) {
        textureManager->textureSlots[slotIndex].animationData = NULL;
    }

    textureManager->textureSlots[slotIndex].currentFrame = 0;
    textureManager->textureSlots[slotIndex].frameCounter = 0;
}

void FieldTextureManager_FreeAllSlots(FieldTextureManager *textureManager) {
    if (textureManager == NULL) {
        return;
    }

    for (int slotIndex = 0; slotIndex < MAX_TEXTURE_KEYS; slotIndex++) {
        TextureResourceManager_FreeSlot(textureManager, slotIndex);
    }

    Heap_Free(textureManager->dataBuffer);
}

void FieldTextureManager_Destroy(FieldTextureManager *textureManager) {
    if (textureManager != NULL) {
        Heap_Free(textureManager);
        textureManager = NULL;
    }
}
