
#include "evolution_particle_manager.h"

#include "gf_gfx_planes.h"
#include "particle_system.h"
#include "unk_02026E30.h"

#define EFVOLUTION_PARTICLE_HEAP_SIZE 0x4800

static void EvolutionParticleManager_Init3DVramMan(void);
static u32 EvolutionParticleManager_AllocTex(u32 size, BOOL is4x4comp);
static u32 EvolutionParticleManager_AllocPal(u32 size, BOOL is4pltt);
static ParticleSystem *EvolutionParticleManager_CreateParticleSystem(enum HeapID heapId);
static ParticleSystem *EvolutionParticleManager_CreateParticleSystemWithResource(enum HeapID heapId, NarcId narcId, int fileId);
static void EvolutionParticleSystem_FreeParticleSystem(ParticleSystem *particleSystem);
static void EvolutionParticleSystem_SetEmitterPos(SPLEmitter *emitter);

void EvolutionParticleManager_Disable2DEnginePlanes(void) {
    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void EvolutionParticleManager_SetG2BlendAlpha(void) {
    G2_SetBlendAlpha(0, 14, 11, 7);
    G2S_SetBlendAlpha(0, 14, 7, 8);
}

GF3DVramMan *EvolutionParticleManager_Create3DVramMan(enum HeapID heapId) {
    return GF_3DVramMan_Create(heapId, 0, 2, 0, 2, EvolutionParticleManager_Init3DVramMan);
}

static void EvolutionParticleManager_Init3DVramMan(void) {
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GF_PLANE_TOGGLE_ON);
    G2_SetBG0Priority(1);
    G3X_SetShading(GX_SHADING_TOON);
    G3X_AntiAlias(TRUE);
    G3X_AlphaTest(FALSE, 0);
    G3X_AlphaBlend(TRUE);
    G3X_EdgeMarking(FALSE);
    G3X_SetFog(FALSE, GX_FOGBLEND_COLOR_ALPHA, GX_FOGSLOPE_0x8000, 0);
    G3X_SetClearColor(RGB_BLACK, 0, 0x7FFF, 0x3F, FALSE);
    G3_ViewPort(0, 0, 255, 191);
}

void EvolutionParticleManager_AllocGfdSpace(void) {
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(0x8000, FALSE, 0);
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(0xA0, FALSE, 0);

    GF_ASSERT(texKey != 0);
    GF_ASSERT(plttKey != 0);

    ParticleSystem_ZeroAll();
}

void sub_020774E0(void) {
    Thunk_G3X_Reset();
    if (ParticleSystem_DrawAll() > 0) {
        Thunk_G3X_Reset();
        NNS_G2dSetupSoftwareSpriteCamera();
    }
    ParticleSystem_UpdateAll();
    RequestSwap3DBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
}

static u32 EvolutionParticleManager_AllocTex(u32 size, BOOL is4x4comp) {
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(size, is4x4comp, 0);
    ParticleSystem_RegisterTextureKey(texKey);
    return ((u16)texKey) * 8;
}

static u32 EvolutionParticleManager_AllocPal(u32 size, BOOL is4pltt) {
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(size, is4pltt, 0);
    ParticleSystem_RegisterPaletteKey(plttKey);
    return ((u16)plttKey) * 8;
}

static ParticleSystem *EvolutionParticleManager_CreateParticleSystem(enum HeapID heapId) {
    ParticleSystem *particleSystem = ParticleSystem_New(EvolutionParticleManager_AllocTex, EvolutionParticleManager_AllocPal, Heap_Alloc(heapId, EFVOLUTION_PARTICLE_HEAP_SIZE), EFVOLUTION_PARTICLE_HEAP_SIZE, TRUE, heapId);
    Camera *camera = ParticleSystem_GetCamera(particleSystem);
    if (camera != NULL) {
        Camera_SetPerspectiveClippingPlane(FX32_CONST(1), FX32_CONST(900), camera);
    }
    return particleSystem;
}

static ParticleSystem *EvolutionParticleManager_CreateParticleSystemWithResource(enum HeapID heapId, NarcId narcId, int fileId) {
    ParticleSystem *particleSystem = EvolutionParticleManager_CreateParticleSystem(heapId);
    ParticleSystem_SetResource(particleSystem, ParticleSystem_LoadResourceFromNARC(narcId, fileId, heapId), VRAM_AUTO_RELEASE_TEXTURE_LNK | VRAM_AUTO_RELEASE_PALETTE_LNK, TRUE);
    return particleSystem;
}

static void EvolutionParticleSystem_FreeParticleSystem(ParticleSystem *particleSystem) {
    void *heapStart = ParticleSystem_GetHeapStart(particleSystem);
    ParticleSystem_Free(particleSystem);
    Heap_Free(heapStart);
}

static void EvolutionParticleSystem_SetEmitterPos(SPLEmitter *emitter) {
    VecFx32 pos = { 0 };

    VEC_Set(&pos, 0, FX32_CONST(0.3359375), 0);

    SPLEmitter_SetPos(emitter, &pos);
}

EvolutionParticleManager *EvolutionParticleManager_Create(const EvolutionParticleManagerTemplate *tmplate) {
    EvolutionParticleManager *ret = Heap_Alloc(tmplate->heapId, sizeof(EvolutionParticleManager));
    GF_ASSERT(ret != NULL);
    ret->tmplate = *tmplate;
    ret->particleSystem = EvolutionParticleManager_CreateParticleSystemWithResource(ret->tmplate.heapId, NARC_demo_shinka_data_particle_shinka_demo_particle, ret->tmplate.fileId);
    ParticleSystem_SetCameraProjection(ret->particleSystem, CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC);
    return ret;
}

void EvolutionParticleManager_EmitParticle(EvolutionParticleManager *particleManager, int res_no) {
    ParticleSystem_CreateEmitterWithCallback(particleManager->particleSystem, res_no, EvolutionParticleSystem_SetEmitterPos, particleManager);
    ParticleSystem_SetCameraProjection(particleManager->particleSystem, CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC);
}

BOOL EvolutionParticleManager_IsEmittingParticles(EvolutionParticleManager *particleManager) {
    return ParticleSystem_GetActiveEmitterCount(particleManager->particleSystem) != 0;
}

void EvolutionParticleManager_Free(EvolutionParticleManager *particleManager) {
    EvolutionParticleSystem_FreeParticleSystem(particleManager->particleSystem);
    Heap_Free(particleManager);
}
