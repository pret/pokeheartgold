
#include "unk_020773AC.h"

#include "gf_gfx_planes.h"
#include "particle_system.h"
#include "unk_02026E30.h"

static void sub_0207741C(void);
static u32 sub_02077504(u32 size, BOOL is4x4comp);
static u32 sub_02077520(u32 size, BOOL is4pltt);
static ParticleSystem *sub_0207753C(enum HeapID heapId);
static ParticleSystem *sub_02077584(enum HeapID heapId, NarcId narcId, int fileId);
static void sub_020775AC(ParticleSystem *particleSystem);
static void sub_020775C4(SPLEmitter *emitter);

void sub_020773AC(void) {
    GfGfx_DisableEngineAPlanes();
    GfGfx_DisableEngineBPlanes();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void sub_020773D4(void) {
    G2_SetBlendAlpha(0, 14, 11, 7);
    G2S_SetBlendAlpha(0, 14, 7, 8);
}

GF3DVramMan *sub_02077400(enum HeapID heapId) {
    return GF_3DVramMan_Create(heapId, 0, 2, 0, 2, sub_0207741C);
}

static void sub_0207741C(void) {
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

void sub_020774A0(void) {
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(0x8000, FALSE, 0);
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(0xA0, 0, 0);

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

static u32 sub_02077504(u32 size, BOOL is4x4comp) {
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(size, is4x4comp, 0);
    ParticleSystem_RegisterTextureKey(texKey);
    return ((u16)texKey) * 8;
}

static u32 sub_02077520(u32 size, BOOL is4pltt) {
    NNSGfdPlttKey plttKey = NNS_GfdAllocPlttVram(size, is4pltt, 0);
    ParticleSystem_RegisterPaletteKey(plttKey);
    return ((u16)plttKey) * 8;
}

static ParticleSystem *sub_0207753C(enum HeapID heapId) {
    ParticleSystem *particleSystem = ParticleSystem_New(sub_02077504, sub_02077520, Heap_Alloc(heapId, 0x4800), 0x4800, TRUE, heapId);
    Camera *camera = ParticleSystem_GetCamera(particleSystem);
    if (camera != NULL) {
        Camera_SetPerspectiveClippingPlane(FX32_CONST(1), FX32_CONST(900), camera);
    }
    return particleSystem;
}

static ParticleSystem *sub_02077584(enum HeapID heapId, NarcId narcId, int fileId) {
    ParticleSystem *particleSystem = sub_0207753C(heapId);
    ParticleSystem_SetResource(particleSystem, ParticleSystem_LoadResourceFromNARC(narcId, fileId, heapId), 0xA, TRUE);
    return particleSystem;
}

static void sub_020775AC(ParticleSystem *particleSystem) {
    void *r4 = ParticleSystem_GetHeapStart(particleSystem);
    ParticleSystem_Free(particleSystem);
    Heap_Free(r4);
}

static void sub_020775C4(SPLEmitter *emitter) {
    VecFx32 sp0 = { 0 };

    VEC_Set(&sp0, 0, FX32_CONST(0.3359375), 0);

    SPLEmitter_SetPos(emitter, &sp0);
}

UnkStruct_02077604 *sub_02077604(const UnkSplTemplate_02077604 *tmplate) {
    UnkStruct_02077604 *ret = Heap_Alloc(tmplate->heapId, sizeof(UnkStruct_02077604));
    GF_ASSERT(ret != NULL);
    ret->tmplate = *tmplate;
    ret->particleSystem = sub_02077584(ret->tmplate.heapId, NARC_demo_shinka_data_particle_shinka_demo_particle, ret->tmplate.fileId);
    ParticleSystem_SetCameraProjection(ret->particleSystem, CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC);
    return ret;
}

void sub_02077634(UnkStruct_02077604 *a0, int res_no) {
    ParticleSystem_CreateEmitterWithCallback(a0->particleSystem, res_no, sub_020775C4, a0);
    ParticleSystem_SetCameraProjection(a0->particleSystem, CAMERA_PERSPECTIVE_TYPE_ORTHOGRAPHIC);
}

BOOL sub_02077650(UnkStruct_02077604 *a0) {
    return ParticleSystem_GetActiveEmitterCount(a0->particleSystem) != FALSE;
}

void sub_02077664(UnkStruct_02077604 *a0) {
    sub_020775AC(a0->particleSystem);
    Heap_Free(a0);
}
