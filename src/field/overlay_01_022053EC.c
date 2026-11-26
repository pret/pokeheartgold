#include "field/overlay_01_022053EC.h"

#include "global.h"

#include "field_system.h"
#include "overlay_25.h"
#include "poke_overlay.h"
#include "scrcmd.h"

FS_EXTERN_OVERLAY(OVY_25);

BOOL ScrCmd_StartTrainerHouseBattle(ScriptContext* ctx) {
    int trainerHouseTrainerID = FieldSystem_VarGet(ctx->fieldSystem, ScriptReadHalfword(ctx));
    HandleLoadOverlay(FS_OVERLAY_ID(OVY_25), OVY_LOAD_ASYNC);
    TrainerHouse_StartBattle(ctx->fieldSystem, trainerHouseTrainerID);
    UnloadOverlayByID(FS_OVERLAY_ID(OVY_25));
    return TRUE;
}

void ov01_02205424(FieldSystem *fieldSystem) { // FieldSystem_FollowMon_SetUnk15_True
    fieldSystem->followMon.unk15 = 1;
}

extern int ov01_02209710[4]; // = {20,21,22,23};
extern int ov01_02209720[4]; // = {8,9,10,11};
extern int ov01_02209730[4]; // = {12,13,14,15};
extern int ov01_02209740[4]; // = {16,17,18,19};

int ov01_0220542C(int direction, int movement) {
    int sp30[4];
    sp30 = ov01_02209720;
    int sp20[4];
    sp20 = ov01_02209730;
    int sp10[4];
    sp10 = ov01_02209740;
    int sp0[4];
    sp0 = ov01_02209710;

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == sp30[i]) {
            return sp20[direction];
        }
    }

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == sp20[i]) {
            return sp10[direction];
        }
    }

    for (u8 i = DIR_NORTH; i < DIR_MAX; i++) {
        if (movement == sp10[i]) {
            return sp0[direction];
        }
    }
    
    GF_ASSERT(FALSE);
    return 0;
}
