#include "field/overlay_01_021EAF00.h"

#include "global.h"

#include "application/view_photo.h"
#include "field/overlay_01_021F6830.h"

#include "field_system.h"
#include "poke_overlay.h"
#include "unk_0203DB6C.h"

FS_EXTERN_OVERLAY(OVY_19);

typedef struct BottomScreenHandlers {
    // clang-format off
    void (* init)(FieldSystem *);
    BOOL (* isRunningDummy)(FieldSystem *);
    void (* end)(FieldSystem *);
    BOOL (* isDone)(FieldSystem *);
    // clang-format on
} BottomScreenHandlers;

static void ov01_021EAF8C(FieldSystem *fieldSystem);
static void ov01_021EAF90(FieldSystem *fieldSystem);
static BOOL ov01_021EAF94(FieldSystem *fieldSystem);
static void ov01_021EAF98(FieldSystem *fieldSystem);
static void ov01_021EAFB4(FieldSystem *fieldSystem);
static BOOL ov01_021EAFD0(FieldSystem *fieldSystem);

static const BottomScreenHandlers sBottomScreenHandlers[] = {
    { ov01_021F6894, NULL, ov01_021F68B8, ov01_021F68C0 },
    { ov01_021EAF8C, NULL, ov01_021EAF90, ov01_021EAF94 },
    { ov01_021F6894, NULL, ov01_021F68B8, ov01_021F68C0 },
    { ov01_021F6840, NULL, ov01_021F6864, ov01_021F6874 },
    { sub_0203DB6C,  NULL, sub_0203DB70,  sub_0203DB74  },
    { ov01_021EAF98, NULL, ov01_021EAFB4, ov01_021EAFD0 }
};

static int FieldSystem_GetBottomScreenIndex(FieldSystem *fieldSystem) {
    int bottomScreenType = fieldSystem->bottomScreenType;

    GF_ASSERT(bottomScreenType != 0);
    GF_ASSERT(bottomScreenType < 7);

    return bottomScreenType - 1;
}

void FieldSystem_InitBottomScreen(FieldSystem *fieldSystem) {
    sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].init(fieldSystem);
}

BOOL FieldSystem_IsBottomScreenRunningDummy(FieldSystem *fieldSystem) {
    // clang-format off
    BOOL (* isRunningDummy)(FieldSystem *);
    // clang-format on

    isRunningDummy = sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].isRunningDummy;

    if (isRunningDummy == NULL) {
        return TRUE;
    }

    return isRunningDummy(fieldSystem);
}

void FieldSystem_EndBottomScreen(FieldSystem *fieldSystem) {
    sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].end(fieldSystem);
}

BOOL FieldSystem_IsBottomScreenDone(FieldSystem *fieldSystem) {
    return sBottomScreenHandlers[FieldSystem_GetBottomScreenIndex(fieldSystem)].isDone(fieldSystem);
}

static void ov01_021EAF8C(FieldSystem *fieldSystem) {
}

static void ov01_021EAF90(FieldSystem *fieldSystem) {
}

static BOOL ov01_021EAF94(FieldSystem *fieldSystem) {
    return TRUE;
}

static void ov01_021EAF98(FieldSystem *fieldSystem) {
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_19), OVY_LOAD_ASYNC);
    fieldSystem->unk_D8 = FieldSystem_CreateViewPhotoTask(fieldSystem);
}

static void ov01_021EAFB4(FieldSystem *fieldSystem) {
    FieldSystem_DestroyViewPhotoTask(fieldSystem);
    fieldSystem->unk_D8 = 0;
    UnloadOverlayByID(FS_OVERLAY_ID(OVY_19));
}

static BOOL ov01_021EAFD0(FieldSystem *fieldSystem) {
    return TRUE;
}
