#include "unk_020755E8.h"

#include "msgdata/msg.naix"
#include "msgdata/msg/msg_0197.h"

#include "bag.h"
#include "bg_window.h"
#include "evolution_particle_manager.h"
#include "gf_3d_vramman.h"
#include "gf_gfx_loader.h"
#include "mail.h"
#include "msgdata.h"
#include "overlay_manager.h"
#include "render_text.h"
#include "render_window.h"
#include "screen_fade.h"
#include "text.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "unk_020163E0.h"
#include "unk_02026E30.h"
#include "unk_02026E84.h"
#include "unk_0203A3B0.h"
#include "unk_02088288.h"
#include "vram_transfer_manager.h"
#include "yes_no_prompt.h"

struct EvolutionTaskData {
    BgConfig *unk_00;
    Window *unk_04;
    MsgData *unk_08;
    MessageFormat *unk_0C;
    String *unk_10;
    PaletteData *unk_14;
    PokepicManager *unk_18;
    Pokepic *unk_1C[2];
    Party *unk_24;
    Pokemon *unk_28;
    Options *unk_2C;
    EvolutionParticleManager *unk_30;
    GF3DVramMan *unk_34;
    OverlayManager *unk_38;
    PokemonSummaryArgs *unk_3C;
    u8 filler_40[4];
    PokepicAnimManager *unk_44;
    Pokedex *unk_48;
    Bag *unk_4C;
    GameStats *unk_50;
    u8 filler_54[4];
    UnkStruct_020163E0 *unk_58;
    enum HeapID unk_5C;
    u16 unk_60;
    u16 unk_62;
    u8 unk_64;
    u8 unk_65;
    u8 unk_66;
    u8 unk_67;
    int unk_68;
    u16 unk_6C;
    u8 unk_6E;
    u8 unk_6F;
    u8 unk_70;
    u8 unk_71;
    u8 unk_72;
    u8 unk_73;
    u8 unk_74;
    u8 unk_75;
    int unk_78;
    int unk_7C;
    u8 unk_80;
    NARC *unk_84;
    u8 unk_88;
    u8 unk_89;
    u8 unk_8A;
    u8 unk_8B;
    Window unk_8C[2];
    SpriteSystem *unk_AC;
    SpriteManager *unk_B0;
    ManagedSprite *unk_B4;
    BOOL unk_B8;
};

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation);
void sub_02075630(EvolutionTaskData *evolutionData);
void sub_02075770(EvolutionTaskData *evolutionData);
void sub_020757AC(EvolutionTaskData *evolutionData);
void sub_02075804(EvolutionTaskData *evolutionData, Window *a1, MsgData *a2, int a3);
void sub_0207584C(EvolutionTaskData *evolutionData, BOOL a1);
BOOL sub_020758D0(EvolutionTaskData *evolutionData);
BOOL sub_020759CC(EvolutionTaskData *evolutionData);
YesNoResponse sub_02075A04(EvolutionTaskData *evolutionData);
void sub_02075D08(SysTask *sysTask, void *taskData);
void sub_02075E14(EvolutionTaskData *evolutionData);
void sub_02076C90(EvolutionTaskData *evolutionData);
void sub_02076E64(EvolutionTaskData *evolutionData, BgConfig *bgConfig);
void sub_020771A0(BgConfig *bgConfig);
void sub_020771E8(EvolutionTaskData *evolutionData);
void sub_02077270(void *cbData);
u8 sub_020772F8(EvolutionTaskData *evolutionData, int msgId);
BOOL sub_02077340(TextPrinterTemplate *template, u16 glyphId);
void sub_02077394(EvolutionTaskData *evolutionData);

static const u8 sSummaryScreenPages[] = { 1, 4 };

static const s16 sYesNoMenuCursorPos[2][2] = {
    { 128, 72  },
    { 128, 120 },
};

static const TouchscreenHitbox sYesNoButtonsTouchHitboxes[] = {
    { .rect = { 50, 92, 3, 251 } },
    { .rect = { 99, 140, 3, 251 } },
    { .rect = { TOUCHSCREEN_RECTLIST_END } },
};

ManagedSprite *sub_020755E8(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation) {
    ManagedSpriteTemplate spriteTemplate = {
        .x = 0,
        .y = 0,
        .z = 0,
        .animation = 0,
        .drawPriority = 0,
        .pal = 0xFFFF,
        .vram = NNS_G2D_VRAM_TYPE_2DSUB,
        .resIdList = { 0, 0, 0, 0, 0, 0 },
        .bgPriority = 0,
        .vramTransfer = 0,
    };

    spriteTemplate.x = x;
    spriteTemplate.y = y;
    spriteTemplate.animation = animation;

    ManagedSprite *sprite = SpriteSystem_NewSprite(spriteSystem, spriteManager, &spriteTemplate);
    ManagedSprite_SetAnimateFlag(sprite, TRUE);
    return sprite;
}

void sub_02075630(EvolutionTaskData *evolutionData) {
    evolutionData->unk_AC = SpriteSystem_Alloc(evolutionData->unk_5C);
    evolutionData->unk_B0 = SpriteManager_New(evolutionData->unk_AC);

    OamManagerParam oamMgrParam = {
        .fromOBJmain = 0,
        .numOBJmain = 128,
        .fromAffineMain = 0,
        .numAffineMain = 32,
        .fromOBJsub = 0,
        .numOBJsub = 128,
        .fromAffineSub = 0,
        .numAffineSub = 32,
    };

    OamCharTransferParam oamCharXferParam = {
        .maxTasks = 0,
        .sizeMain = 0,
        .sizeSub = 0x4000,
        .charModeMain = GX_OBJVRAMMODE_CHAR_1D_32K,
        .charModeSub = GX_OBJVRAMMODE_CHAR_1D_32K,
    };
    oamCharXferParam.maxTasks = 16;

    SpriteSystem_Init(evolutionData->unk_AC, &oamMgrParam, &oamCharXferParam, 32);
    SpriteSystem_InitSprites(evolutionData->unk_AC, evolutionData->unk_B0, 16);

    SpriteResourceCountsListUnion spriteResourceCounts = {
        .numChar = 1,
        .numPltt = 1,
        .numCell = 1,
        .numAnim = 1,
    };

    SpriteSystem_InitManagerWithCapacities(evolutionData->unk_AC, evolutionData->unk_B0, &spriteResourceCounts);

    SpriteSystem *spriteSystem = evolutionData->unk_AC;
    SpriteManager *spriteManager = evolutionData->unk_B0;
    NARC *narc = NARC_New(NARC_a_2_3_7, evolutionData->unk_5C);
    SpriteSystem_LoadPlttResObjFromOpenNarc(spriteSystem, spriteManager, narc, 11, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCharResObjFromOpenNarc(spriteSystem, spriteManager, narc, 12, FALSE, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCellResObjFromOpenNarc(spriteSystem, spriteManager, narc, 13, FALSE, 0);
    SpriteSystem_LoadAnimResObjFromOpenNarc(spriteSystem, spriteManager, narc, 14, FALSE, 0);
    NARC_Delete(narc);

    evolutionData->unk_B4 = sub_020755E8(evolutionData->unk_AC, evolutionData->unk_B0, 0x80, 0x48, 1);
    ManagedSprite_SetDrawFlag(evolutionData->unk_B4, FALSE);
    evolutionData->unk_B8 = TRUE;
}

void sub_02075770(EvolutionTaskData *evolutionData) {
    SpriteSystem *r4 = evolutionData->unk_AC;
    SpriteManager *r6 = evolutionData->unk_B0;

    GF_ASSERT(evolutionData->unk_B4 != NULL);

    Sprite_DeleteAndFreeResources(evolutionData->unk_B4);
    SpriteSystem_FreeResourcesAndManager(r4, r6);
    SpriteSystem_Free(r4);
    evolutionData->unk_B8 = FALSE;
}

#ifndef __MWERKS__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsometimes-uninitialized"
#endif // __MWERKS__
void sub_020757AC(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->unk_B8);
    GF_ASSERT(evolutionData->unk_B4 != NULL);

    int r4;
    switch (evolutionData->unk_8B) {
    case 1:
        r4 = 0;
        break;
    case 2:
        r4 = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    ManagedSprite_SetPositionXY(evolutionData->unk_B4, sYesNoMenuCursorPos[r4][0], sYesNoMenuCursorPos[r4][1]);
}
#ifndef __MWERKS__
#pragma clang diagnostic pop
#endif // __MWERKS__

void sub_02075804(EvolutionTaskData *evolutionData, Window *a1, MsgData *a2, int a3) {
    String *r4 = ReadMsgData_ExpandPlaceholders(evolutionData->unk_0C, evolutionData->unk_08, a3, evolutionData->unk_5C);
    FillWindowPixelBuffer(a1, 0);
    AddTextPrinterParameterizedWithColor(a1, FONT_UNK_4, r4, 0, 0, TEXT_SPEED_INSTANT, MAKE_TEXT_COLOR(1, 2, 0), NULL);
    CopyWindowToVram(a1);
    String_Delete(r4);
}

void sub_0207584C(EvolutionTaskData *evolutionData, BOOL a1) {
    int r6 = msg_0197_01181; // Forget a move!
    int r4 = msg_0197_01182; // Keep old moves!

    GF_ASSERT(evolutionData->unk_B8);
    if (!a1) {
        BufferMoveName(evolutionData->unk_0C, 0, evolutionData->unk_6C);
        r6 = msg_0197_01186; // Give up on %s!
        r4 = msg_0197_01187; // Don't give up on %s!
    }
    sub_02075804(evolutionData, &evolutionData->unk_8C[0], evolutionData->unk_08, r6);
    sub_02075804(evolutionData, &evolutionData->unk_8C[1], evolutionData->unk_08, r4);
    evolutionData->unk_8A = 0;
    evolutionData->unk_8B = 1;
    sub_020757AC(evolutionData);
    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_ON);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_ON);
    ManagedSprite_SetDrawFlag(evolutionData->unk_B4, TRUE);
}

BOOL sub_020758D0(EvolutionTaskData *evolutionData) {
    BOOL r4 = FALSE;
    int r6 = TouchscreenHitbox_FindRectAtTouchNew(sYesNoButtonsTouchHitboxes);

    GF_ASSERT(evolutionData->unk_B8);

    if (r6 != TOUCH_MENU_NO_INPUT) {
        PlaySE(SEQ_SE_DP_SELECT);
        switch (r6) {
        case 0:
            evolutionData->unk_8B = YESNORESPONSE_YES;
            r4 = TRUE;
            break;
        case 1:
            evolutionData->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
            break;
        default:
            GF_ASSERT(FALSE);
            break;
        }
    } else {
        if (gSystem.newKeys & PAD_KEY_UP) {
            if (evolutionData->unk_8B != YESNORESPONSE_YES) {
                evolutionData->unk_8B = YESNORESPONSE_YES;
                sub_020757AC(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_KEY_DOWN) {
            if (evolutionData->unk_8B != YESNORESPONSE_NO) {
                evolutionData->unk_8B = YESNORESPONSE_NO;
                sub_020757AC(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_BUTTON_A) {
            if (evolutionData->unk_8B == YESNORESPONSE_WAIT) {
                GF_ASSERT(FALSE);
                evolutionData->unk_8B = YESNORESPONSE_NO;
            }
            r4 = TRUE;
        } else if (gSystem.newKeys & PAD_BUTTON_B) {
            evolutionData->unk_8B = YESNORESPONSE_NO;
            r4 = TRUE;
        }
    }

    if (r4) {
        sub_020757AC(evolutionData);
        ManagedSprite_SetAnim(evolutionData->unk_B4, 3);
        PlaySE(SEQ_SE_DP_SELECT);
    }

    return r4;
}

BOOL sub_020759CC(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->unk_B8);
    GF_ASSERT(ManagedSprite_GetActiveAnim(evolutionData->unk_B4) == 3);
    return !ManagedSprite_IsAnimated(evolutionData->unk_B4);
}

YesNoResponse sub_02075A04(EvolutionTaskData *evolutionData) {
    switch (evolutionData->unk_8A) {
    case 0:
        if (sub_020758D0(evolutionData)) {
            ++evolutionData->unk_8A;
        }
        break;
    case 1:
        if (sub_020759CC(evolutionData)) {
            GF_ASSERT(evolutionData->unk_B8);
            GF_ASSERT(evolutionData->unk_8B != YESNORESPONSE_WAIT);
            ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
            ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);
            ManagedSprite_SetDrawFlag(evolutionData->unk_B4, FALSE);
            return (YesNoResponse)evolutionData->unk_8B;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return YESNORESPONSE_WAIT;
}

EvolutionTaskData *sub_02075A7C(Party *party, Pokemon *mon, int species, Options *options, u32 a4, Pokedex *dex, Bag *bag, GameStats *stats, u32 evolutionCondition, u32 a9, enum HeapID heapID) {
    gSystem.screensFlipped = FALSE;
    GfGfx_SwapDisplay();
    FontID_Alloc(FONT_UNK_4, heapID);

    EvolutionTaskData *evolutionData = Heap_Alloc(heapID, sizeof(EvolutionTaskData));
    MI_CpuClearFast(evolutionData, sizeof(EvolutionTaskData));
    MI_CpuClear16(GetMainBgPlttAddr(), sub_02026E8C());
    MI_CpuClear16(GetSubBgPlttAddr(), sub_02026E9C());

    evolutionData->unk_24 = party;
    evolutionData->unk_28 = mon;
    evolutionData->unk_60 = GetMonData(mon, MON_DATA_SPECIES, NULL);
    evolutionData->unk_80 = GetMonData(mon, MON_DATA_FORM, NULL);
    evolutionData->unk_62 = species;
    evolutionData->unk_5C = heapID;
    evolutionData->unk_38 = 0;
    evolutionData->unk_84 = NARC_New(NARC_a_1_8_0, heapID);
    sub_020729A4(evolutionData->unk_84, &evolutionData->unk_88, evolutionData->unk_60, TRUE);
    sub_020729A4(evolutionData->unk_84, &evolutionData->unk_89, evolutionData->unk_62, TRUE);

    evolutionData->unk_14 = PaletteData_Init(heapID);
    PaletteData_SetAutoTransparent(evolutionData->unk_14, TRUE);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_MAIN_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_SUB_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->unk_14, PLTTBUF_MAIN_OBJ, 0x1C0, heapID);

    evolutionData->unk_00 = BgConfig_Alloc(heapID);
    evolutionData->unk_04 = AllocWindows(heapID, 1);
    evolutionData->unk_2C = options;

    evolutionData->unk_34 = EvolutionParticleManager_Create3DVramMan(heapID);
    EvolutionParticleManager_Disable2DEnginePlanes();
    EvolutionParticleManager_SetG2BlendAlpha();
    EvolutionParticleManager_AllocGfdSpace();

    sub_02076E64(evolutionData, evolutionData->unk_00);
    sub_02075630(evolutionData);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_04[0], GF_BG_LYR_MAIN_1, 2, 19, 27, 4, 11, 0x01F);
    FillWindowPixelBuffer(&evolutionData->unk_04[0], 0xFF);
    Window_DrawMessageBoxWithScrollCursor(&evolutionData->unk_04[0], FALSE, 0x001, 10);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_8C[0], GF_BG_LYR_SUB_2, 3, 8, 26, 2, 15, 0x050);
    AddWindowParameterized(evolutionData->unk_00, &evolutionData->unk_8C[1], GF_BG_LYR_SUB_2, 3, 14, 26, 2, 15, 0x084);

    evolutionData->unk_18 = PokepicManager_Create(heapID);
    evolutionData->unk_44 = sub_02016EDC(heapID, 1, 0);

    evolutionData->unk_67 = 0;
    evolutionData->unk_66 = 2;

    evolutionData->unk_08 = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, msg_0197, heapID);
    evolutionData->unk_0C = MessageFormat_New(heapID);
    evolutionData->unk_10 = String_New(0x140, heapID);

    evolutionData->unk_3C = Heap_Alloc(heapID, sizeof(PokemonSummaryArgs));
    MI_CpuClearFast(evolutionData->unk_3C, sizeof(PokemonSummaryArgs));
    evolutionData->unk_3C->unk2C = a4;
    evolutionData->unk_48 = dex;
    evolutionData->unk_4C = bag;
    evolutionData->unk_50 = stats;
    evolutionData->unk_78 = evolutionCondition;
    evolutionData->unk_7C = a9;
    sub_020771E8(evolutionData);

    PaletteData_BeginPaletteFade(evolutionData->unk_14, 0x000F, 0xFFFF, 1, 16, 0, RGB_BLACK);
    Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 16, 0, 0, RGB_BLACK);

    evolutionData->unk_58 = sub_020163E0(evolutionData->unk_14, PM_LCD_TOP, 11, heapID);
    sub_0201649C(evolutionData->unk_58, 1);

    SysTask_CreateOnMainQueue(sub_02075D08, evolutionData, 0);
    TextFlags_SetCanABSpeedUpPrint(TRUE);
    TextFlags_SetCanTouchSpeedUpPrint(TRUE);
    sub_0203A880();

    return evolutionData;
}

void sub_02075D08(SysTask *sysTask, void *taskData) {
    EvolutionTaskData *evolutionData = taskData;

    sub_02075E14(evolutionData);
    if (!evolutionData->unk_38) {
        PokepicManager_DrawAll(evolutionData->unk_18);
        sub_020774E0();
        RequestSwap3DBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    }
    if (evolutionData->unk_67) {
        SysTask_Destroy(sysTask);
    }
}

BOOL sub_02075D3C(EvolutionTaskData *evolutionData) {
    return evolutionData->unk_67 == TRUE;
}

void sub_02075D4C(EvolutionTaskData *evolutionData) {
    sub_0200FBF4(PM_LCD_TOP, RGB_BLACK);
    sub_0200FBF4(PM_LCD_BOTTOM, RGB_BLACK);
    Main_SetVBlankIntrCB(NULL, NULL);
    FontID_Release(FONT_UNK_4);
    sub_02075770(evolutionData);
    WindowArray_Delete(evolutionData->unk_04, 1);
    RemoveWindow(&evolutionData->unk_8C[0]);
    RemoveWindow(&evolutionData->unk_8C[1]);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffers(evolutionData->unk_14, PLTTBUF_MAIN_OBJ);
    PaletteData_Free(evolutionData->unk_14);
    PokepicManager_Delete(evolutionData->unk_18);
    sub_02016F2C(evolutionData->unk_44);
    GF_3DVramMan_Delete(evolutionData->unk_34);
    sub_020771A0(evolutionData->unk_00);
    DestroyMsgData(evolutionData->unk_08);
    MessageFormat_Delete(evolutionData->unk_0C);
    Heap_Free(evolutionData->unk_10);
    Heap_Free(evolutionData->unk_3C);
    sub_020164C4(evolutionData->unk_58);
    Heap_Free(evolutionData->unk_00);
    NARC_Delete(evolutionData->unk_84);
    Heap_Free(evolutionData);
    TextFlags_SetCanABSpeedUpPrint(FALSE);
    TextFlags_SetCanTouchSpeedUpPrint(FALSE);
    gSystem.screensFlipped = TRUE;
    GfGfx_SwapDisplay();
}

typedef enum EvolutionTaskState {
    EVOLUTION_STATE_START_DELAY,
    EVOLUTION_STATE_START_RESET_SCREEN_BRIGHTNESS,
    EVOLUTION_STATE_PRINT_WHAT,
    EVOLUTION_STATE_WAIT_PRINT_WHAT,
    EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING,
    EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING,
    EVOLUTION_STATE_START_FADE,
    EVOLUTION_STATE_CLAMP_IN,
    EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON,
    EVOLUTION_STATE_CLAMP_OUT_AND_FADE,
    EVOLUTION_STATE_PLAY_EVOLVED_POKEMON_ANIMATION_AND_CRY,
    EVOLUTION_STATE_SET_POKEMON_VALUES_AND_PRINT_CONGRATULATIONS,
    EVOLUTION_STATE_LOG_EVOLVED_POKEMON,
    EVOLUTION_STATE_CHECK_LEARN_MOVE,
    EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_WANTS_TO_LEARN_MOVE,
    EVOLUTION_STATE_PRINT_ALREADY_KNOWS_FOUR_MOVES,
    EVOLUTION_STATE_WAIT_PRINT_ALREADY_KNOWS_FOUR_MOVES,
    EVOLUTION_STATE_PRINT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_WAIT_PRINT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_PRINT_YES_NO_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_PROCESS_INPUT_SHOULD_A_MOVE_BE_DELETED,
    EVOLUTION_STATE_SET_SUMMARY_DATA,
    EVOLUTION_STATE_CHOOSE_MOVE_TO_DELETE,
    EVOLUTION_STATE_WAIT_FADE_FROM_SUMMARY_SCREEN,
    EVOLUTION_STATE_PRINT_ONE_TWO_THREE_POOF,
    EVOLUTION_STATE_WAIT_PRINT_ONE_TWO_THREE_POOF,
    EVOLUTION_STATE_PRINT_FORGOT_HOW_TO_USE_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_FORGOT_HOW_TO_USE_MOVE,
    EVOLUTION_STATE_PRINT_AND_DOT_DOT_DOT,
    EVOLUTION_STATE_WAIT_PRINT_AND_DOT_DOT_DOT,
    EVOLUTION_STATE_PRINT_POKEMON_LEARNED_MOVE,
    EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_PRINT_YES_NO_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_PROCESS_INPUT_STOP_TRYING_TO_TEACH_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE,
    EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE,
    EVOLUTION_STATE_WAIT_LEARNED_MOVE_FANFARE,
    EVOLUTION_STATE_NO_MOVE_TO_LEARN,
    EVOLUTION_STATE_END,
    EVOLUTION_STATE_CANCEL_EVOLUTION,
    EVOLUTION_STATE_CANCEL_EVOLUTION_ANIMATION,
    EVOLUTION_STATE_PRINT_POKEMON_STOPPED_EVOLVING,
    EVOLUTION_STATE_FADE_CANCELED_EVOLUTION,
    EVOLUTION_STATE_END_CANCELED_EVOLUTION,
} EvolutionTaskState;

void sub_02075E14(EvolutionTaskData *evolutionData) {
    // Alternating grow/shink animation cycle
    if (evolutionData->unk_70) {
        if ((evolutionData->unk_70 & 1) == 0) {
            Pokepic_AddAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEW, -evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEH, -evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW, evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEH, evolutionData->unk_71);
            if (Pokepic_GetAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEW) == 0) {
                evolutionData->unk_70 ^= 1;
            }
        } else {
            Pokepic_AddAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEW, evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEH, evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW, -evolutionData->unk_71);
            Pokepic_AddAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEH, -evolutionData->unk_71);
            if (Pokepic_GetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW) == 0) {
                evolutionData->unk_70 ^= 1;
                // Double speed until max of 8 frames per cycle
                if (evolutionData->unk_71 < 0x40) {
                    evolutionData->unk_71 *= 2;
                }
            }
        }
    }

    if (evolutionData->unk_7C & EVO_FLAG_CAN_CANCEL && evolutionData->unk_64 == EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON && (gSystem.newKeys & PAD_BUTTON_B)) {
        PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xF3FF, 0, 0, 16, RGB_WHITE);
        evolutionData->unk_64 = EVOLUTION_STATE_CANCEL_EVOLUTION;
    }

    switch (evolutionData->unk_64) {
    case EVOLUTION_STATE_START_DELAY:
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_START_RESET_SCREEN_BRIGHTNESS:
        SetMasterBrightnessNeutral(PM_LCD_TOP);
        SetMasterBrightnessNeutral(PM_LCD_BOTTOM);
        sub_0201649C(evolutionData->unk_58, 0);
        if (evolutionData->unk_7C & EVO_FLAG_PRINT_WHAT) {
            evolutionData->unk_64 = EVOLUTION_STATE_PRINT_WHAT;
        } else {
            evolutionData->unk_64 = EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING;
        }
        break;
    case EVOLUTION_STATE_PRINT_WHAT:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }

        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00916); // What?
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_WAIT_PRINT_WHAT:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }

        evolutionData->unk_64 = EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }

        PokepicAnimScript sp68[10];
        sub_0207294C(evolutionData->unk_84, evolutionData->unk_44, evolutionData->unk_1C[0], evolutionData->unk_60, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->unk_84, sp68, evolutionData->unk_60, 1);
        Pokepic_SetAnimScript(evolutionData->unk_1C[0], sp68);
        Pokepic_StartAnim(evolutionData->unk_1C[0], 0);
        PlayCry(evolutionData->unk_60, evolutionData->unk_80);
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        if (evolutionData->unk_7C & EVO_FLAG_PRINT_WHAT) {
            evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00917); // %s is evolving!
        } else {
            evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00915); // What? %s is evolving!
        }
        evolutionData->unk_64 = EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING;
        break;
    case EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->unk_44, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->unk_1C[0])) {
            break;
        }

        sub_0201649C(evolutionData->unk_58, 1);
        sub_02005D10(SEQ_GS_SHINKA);
        evolutionData->unk_66 = 20;
        evolutionData->unk_64 = EVOLUTION_STATE_START_FADE;
        break;
    case EVOLUTION_STATE_START_FADE:
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            EvolutionParticleManagerTemplate sp10;

            sp10.heapId = evolutionData->unk_5C;
            sp10.fileId = 0;
            evolutionData->unk_30 = EvolutionParticleManager_Create(&sp10);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 0);
            Pokepic_StartPaletteFade(evolutionData->unk_1C[0], 0, 16, 4, RGB_WHITE);
            Pokepic_StartPaletteFade(evolutionData->unk_1C[1], 0, 16, 4, RGB_WHITE);
            GF_ASSERT(HeapExp_FndGetTotalFreeSize(evolutionData->unk_5C) > 0x8000);
            PlaySE(SEQ_SE_DP_W025);
            evolutionData->unk_66 = 40;
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_CLAMP_IN:
        if (evolutionData->unk_73 < 40) {
            evolutionData->unk_73 += 2;
            evolutionData->unk_75 -= 2;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 1);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 2);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 7);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 8);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 9);
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 11);
            PlaySE(SEQ_SE_DP_W060C);
            evolutionData->unk_70 = 16;
            evolutionData->unk_71 = 8;
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON:
        if (EvolutionParticleManager_IsEmittingParticles(evolutionData->unk_30)) {
            break;
        }
        EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 3);
        EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 4);
        EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 5);
        EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 6);
        EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 10);
        PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xF3FF, 2, 0, 16, RGB_WHITE);
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEW, 0);
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEH, 0);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW, 0x100);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEH, 0x100);
        PlaySE(SEQ_SE_DP_W062);
        evolutionData->unk_70 = 0;
        evolutionData->unk_66 = 8;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_CLAMP_OUT_AND_FADE:
        if (evolutionData->unk_73 != 0) {
            evolutionData->unk_73 -= 2;
            evolutionData->unk_75 += 2;
        }
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            EvolutionParticleManager_EmitParticle(evolutionData->unk_30, 12);
            PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xF3FF, 4, 16, 0, RGB_WHITE);
            Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 16, 0, 3, RGB_WHITE);
            PlaySE(SEQ_SE_DP_W080);
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_PLAY_EVOLVED_POKEMON_ANIMATION_AND_CRY:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }
        if (EvolutionParticleManager_IsEmittingParticles(evolutionData->unk_30)) {
            break;
        }

        PokepicAnimScript sp40[10];
        sub_0207294C(evolutionData->unk_84, evolutionData->unk_44, evolutionData->unk_1C[1], evolutionData->unk_62, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->unk_84, sp40, evolutionData->unk_62, 1);
        Pokepic_SetAnimScript(evolutionData->unk_1C[1], sp40);
        Pokepic_StartAnim(evolutionData->unk_1C[1], 0);
        PlayCry(evolutionData->unk_62, evolutionData->unk_80);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_SET_POKEMON_VALUES_AND_PRINT_CONGRATULATIONS:
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->unk_44, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->unk_1C[1])) {
            break;
        }
        SetMonData(evolutionData->unk_28, MON_DATA_SPECIES, &evolutionData->unk_62);
        UpdateMonAbility(evolutionData->unk_28);
        CalcMonLevelAndStats(evolutionData->unk_28);
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        BufferBoxMonSpeciesName(evolutionData->unk_0C, 1, Mon_GetBoxMon(evolutionData->unk_28));
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00918); // Congratulations! Your %s evolved into %s!
        evolutionData->unk_66 = 40;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_LOG_EVOLVED_POKEMON:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            Pokedex_SetMonCaughtFlag(evolutionData->unk_48, evolutionData->unk_28);
            GameStats_Inc(evolutionData->unk_50, GAME_STAT_UNIQUE_MONS_CAUGHT);
            GameStats_AddScore(evolutionData->unk_50, SCORE_EVENT_REGISTER_SPECIES_CAUGHT);
            if (!GetMonData(evolutionData->unk_28, MON_DATA_HAS_NICKNAME, NULL)) {
                SetMonData(evolutionData->unk_28, MON_DATA_SPECIES_NAME, NULL);
            }
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_CHECK_LEARN_MOVE: {
        u16 spC;
        switch (MonTryLearnMoveOnLevelUp(evolutionData->unk_28, &evolutionData->unk_68, &spC)) {
        case 0:
            evolutionData->unk_64 = EVOLUTION_STATE_NO_MOVE_TO_LEARN;
            break;
        case MOVE_APPEND_FULL:
            evolutionData->unk_6C = spC;
            evolutionData->unk_64 = EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE;
            break;
        case MOVE_APPEND_KNOWN:
            break;
        default:
            BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
            BufferMoveName(evolutionData->unk_0C, 1, spC);
            evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00004); // %s learned %s!
            evolutionData->unk_66 = 30;
            evolutionData->unk_64 = EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE;
            break;
        }
        break;
    }
    case EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE:
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        BufferMoveName(evolutionData->unk_0C, 1, evolutionData->unk_6C);
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01193); // %s is trying to learn %s.
        evolutionData->unk_66 = 30;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_ALREADY_KNOWS_FOUR_MOVES:
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01194); // However, %s already knows four moves.
        evolutionData->unk_66 = 30;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_SHOULD_A_MOVE_BE_DELETED:
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01195); // Should a move be deleted?
        evolutionData->unk_66 = 1;
        ++evolutionData->unk_64;
        break;

    // these states are together
    case EVOLUTION_STATE_WAIT_PRINT_WANTS_TO_LEARN_MOVE:
    case EVOLUTION_STATE_WAIT_PRINT_ALREADY_KNOWS_FOUR_MOVES:
    case EVOLUTION_STATE_WAIT_PRINT_SHOULD_A_MOVE_BE_DELETED:
    case EVOLUTION_STATE_WAIT_PRINT_ONE_TWO_THREE_POOF:
    case EVOLUTION_STATE_WAIT_PRINT_FORGOT_HOW_TO_USE_MOVE:
    case EVOLUTION_STATE_WAIT_PRINT_AND_DOT_DOT_DOT:
    case EVOLUTION_STATE_WAIT_PRINT_STOP_TRYING_TO_TEACH_MOVE:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            ++evolutionData->unk_64;
        }
        break;

    case EVOLUTION_STATE_PRINT_YES_NO_SHOULD_A_MOVE_BE_DELETED:
        sub_0207584C(evolutionData, TRUE);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PROCESS_INPUT_SHOULD_A_MOVE_BE_DELETED:
        switch (sub_02075A04(evolutionData)) {
        case YESNORESPONSE_YES:
            evolutionData->unk_64 = EVOLUTION_STATE_SET_SUMMARY_DATA;
            PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
            Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 0, 16, 0, RGB_BLACK);
            break;
        case YESNORESPONSE_NO:
            evolutionData->unk_64 = EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE;
            break;
        default:
            break;
        }
        break;
    case EVOLUTION_STATE_SET_SUMMARY_DATA:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }

        sub_0200FBF4(PM_LCD_TOP, RGB_BLACK);
        sub_0200FBF4(PM_LCD_BOTTOM, RGB_BLACK);
        sub_020771A0(evolutionData->unk_00);
        sub_02075770(evolutionData);
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_VANISHED, TRUE);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_VANISHED, TRUE);
        evolutionData->unk_3C->pokemon = evolutionData->unk_28;
        evolutionData->unk_3C->options = evolutionData->unk_2C;
        evolutionData->unk_3C->unk11 = 0;
        evolutionData->unk_3C->partySlot = 0;
        evolutionData->unk_3C->partyCount = 1;
        evolutionData->unk_3C->moveToLearn = evolutionData->unk_6C;
        evolutionData->unk_3C->unk12 = 2;
        evolutionData->unk_3C->unk28 = 0;
        evolutionData->unk_3C->menuInputStatePtr = NULL;
        sub_02089D40(evolutionData->unk_3C, sSummaryScreenPages);
        sub_02077394(evolutionData);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_CHOOSE_MOVE_TO_DELETE:
        if (!OverlayManager_Run(evolutionData->unk_38)) {
            break;
        }
        OverlayManager_Delete(evolutionData->unk_38);
        evolutionData->unk_38 = NULL;
        sub_02076E64(evolutionData, evolutionData->unk_00);
        sub_02075630(evolutionData);
        Window_DrawMessageBoxWithScrollCursor(&evolutionData->unk_04[0], FALSE, 0x001, 10);
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_VANISHED, FALSE);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_VANISHED, FALSE);
        Pokepic_ScheduleReloadFromNarc(evolutionData->unk_1C[0]);
        Pokepic_ScheduleReloadFromNarc(evolutionData->unk_1C[1]);
        PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xFFFF, 1, 16, 0, RGB_BLACK);
        Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 16, 0, 0, RGB_BLACK);
        sub_0203A880();
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_WAIT_FADE_FROM_SUMMARY_SCREEN:
        SetMasterBrightnessNeutral(PM_LCD_TOP);
        SetMasterBrightnessNeutral(PM_LCD_BOTTOM);
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }
        if (evolutionData->unk_3C->unk16 == 4) {
            evolutionData->unk_64 = 32;
        } else {
            evolutionData->unk_6E = evolutionData->unk_3C->unk16;
            evolutionData->unk_64 = 25;
        }
        break;

    case EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE:
        BufferMoveName(evolutionData->unk_0C, 0, evolutionData->unk_6C);
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01197); // Stop trying to teach %s?
        evolutionData->unk_66 = 1;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_YES_NO_STOP_TRYING_TO_TEACH_MOVE:
        sub_0207584C(evolutionData, FALSE);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PROCESS_INPUT_STOP_TRYING_TO_TEACH_MOVE:
        switch (sub_02075A04(evolutionData)) {
        case YESNORESPONSE_YES:
            BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
            BufferMoveName(evolutionData->unk_0C, 1, evolutionData->unk_6C);
            evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01198); // %s did not learn the move %s.
            evolutionData->unk_66 = 30;
            evolutionData->unk_64 = EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE;
            break;
        case YESNORESPONSE_NO:
            evolutionData->unk_64 = EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE;
            break;
        default:
            break;
        }
        break;
    case EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            evolutionData->unk_64 = EVOLUTION_STATE_CHECK_LEARN_MOVE;
        }
        break;

    case EVOLUTION_STATE_PRINT_ONE_TWO_THREE_POOF:
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01199); // 1, 2, and... ... Poof!
        evolutionData->unk_66 = 30;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_FORGOT_HOW_TO_USE_MOVE:
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        BufferMoveName(evolutionData->unk_0C, 1, GetMonData(evolutionData->unk_28, MON_DATA_MOVE1 + evolutionData->unk_6E, NULL));
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01200); // %s forgot how to use %s.
        evolutionData->unk_66 = 30;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_AND_DOT_DOT_DOT:
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01201); // And...
        evolutionData->unk_66 = 30;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_LEARNED_MOVE:
        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        BufferMoveName(evolutionData->unk_0C, 1, evolutionData->unk_6C);
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_01202); // %s learned %s!
        evolutionData->unk_66 = 0;
        SetMonData(evolutionData->unk_28, MON_DATA_MOVE1_PP_UPS + evolutionData->unk_6E, &evolutionData->unk_66);
        MonSetMoveInSlot(evolutionData->unk_28, evolutionData->unk_6C, evolutionData->unk_6E);
        evolutionData->unk_66 = 30;
        evolutionData->unk_64 = EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE;
        break;

    case EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_WAIT_LEARNED_MOVE_FANFARE:
        if (IsFanfarePlaying()) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            evolutionData->unk_64 = EVOLUTION_STATE_CHECK_LEARN_MOVE;
        }
        break;
    case EVOLUTION_STATE_NO_MOVE_TO_LEARN:
        PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
        Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 0, 16, 0, RGB_BLACK);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_END:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }
        EvolutionParticleManager_Free(evolutionData->unk_30);
        sub_02076C90(evolutionData);
        evolutionData->unk_67 = 1;
        break;

    case EVOLUTION_STATE_CANCEL_EVOLUTION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEW, 0x100);
        Pokepic_SetAttr(evolutionData->unk_1C[0], POKEPIC_AFFINEH, 0x100);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW, 0);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEH, 0);
        Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_VANISHED, TRUE);
        PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xF3FF, 0, 16, 0, RGB_WHITE);
        Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 16, 0, 0, RGB_WHITE);
        evolutionData->unk_72 = 0;
        evolutionData->unk_73 = 0;
        evolutionData->unk_74 = 0xFF;
        evolutionData->unk_75 = 0xA0;
        evolutionData->unk_70 = 0;
        StopBGM(SEQ_GS_SHINKA, 0);
        EvolutionParticleManager_Free(evolutionData->unk_30);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_CANCEL_EVOLUTION_ANIMATION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }

        PokepicAnimScript sp18[10];
        sub_0207294C(evolutionData->unk_84, evolutionData->unk_44, evolutionData->unk_1C[0], evolutionData->unk_60, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->unk_84, sp18, evolutionData->unk_60, 1);
        Pokepic_SetAnimScript(evolutionData->unk_1C[0], sp18);
        Pokepic_StartAnim(evolutionData->unk_1C[0], 0);
        PlayCry(evolutionData->unk_60, evolutionData->unk_80);
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_STOPPED_EVOLVING:
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->unk_44, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->unk_1C[0])) {
            break;
        }

        BufferBoxMonNickname(evolutionData->unk_0C, 0, Mon_GetBoxMon(evolutionData->unk_28));
        evolutionData->unk_65 = sub_020772F8(evolutionData, msg_0197_00919); // Huh? %s stopped evolving!
        evolutionData->unk_66 = 20;
        ++evolutionData->unk_64;
        break;
    case EVOLUTION_STATE_FADE_CANCELED_EVOLUTION:
        if (TextPrinterCheckActive(evolutionData->unk_65)) {
            break;
        }
        --evolutionData->unk_66;
        if (evolutionData->unk_66 == 0) {
            PaletteData_BeginPaletteFade(evolutionData->unk_14, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
            Pokepic_StartPaletteFadeAll(evolutionData->unk_18, 0, 16, 0, RGB_BLACK);
            ++evolutionData->unk_64;
        }
        break;
    case EVOLUTION_STATE_END_CANCELED_EVOLUTION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->unk_14) != 0) {
            break;
        }

        evolutionData->unk_67 = 1;
        break;
    }
}

void sub_02076C90(EvolutionTaskData *evolutionData) {
    int i;

    switch (evolutionData->unk_78) {
    case EVO_LEVEL_NINJASK:
    case EVO_LEVEL_SHEDINJA:
        if (Bag_GetQuantity(evolutionData->unk_4C, ITEM_POKE_BALL, evolutionData->unk_5C) == 0 || Party_GetCount(evolutionData->unk_24) >= Party_GetMaxCount(evolutionData->unk_24)) {
            break;
        }

        Pokemon *mon = AllocMonZeroed(evolutionData->unk_5C);
        CopyPokemonToPokemon(evolutionData->unk_28, mon);

        int monData;

        monData = SPECIES_SHEDINJA;
        SetMonData(mon, MON_DATA_SPECIES, &monData);

        monData = ITEM_POKE_BALL;
        SetMonData(mon, MON_DATA_POKEBALL, &monData);

        monData = ITEM_NONE;
        SetMonData(mon, MON_DATA_HELD_ITEM, &monData);

        SetMonData(mon, MON_DATA_MARKINGS, &monData);

        for (i = MON_DATA_SINNOH_CHAMP_RIBBON; i < MON_DATA_UNUSED_RIBBON_53 + 1; ++i) {
            SetMonData(mon, i, &monData);
        }
        for (i = MON_DATA_COOL_RIBBON; i < MON_DATA_WORLD_RIBBON + 1; ++i) {
            SetMonData(mon, i, &monData);
        }
        for (i = MON_DATA_SUPER_COOL_RIBBON; i < MON_DATA_UNUSED_RIBBON_143 + 1; ++i) {
            SetMonData(mon, i, &monData);
        }
        SetMonData(mon, MON_DATA_SHINY_LEAF_A, &monData);
        SetMonData(mon, MON_DATA_SHINY_LEAF_B, &monData);
        SetMonData(mon, MON_DATA_SHINY_LEAF_C, &monData);
        SetMonData(mon, MON_DATA_SHINY_LEAF_D, &monData);
        SetMonData(mon, MON_DATA_SHINY_LEAF_E, &monData);
        SetMonData(mon, MON_DATA_SHINY_LEAF_CROWN, &monData);
        SetMonData(mon, MON_DATA_MOOD, &monData);
        SetMonData(mon, MON_DATA_SPECIES_NAME, NULL);
        SetMonData(mon, MON_DATA_HAS_NICKNAME, &monData);
        SetMonData(mon, MON_DATA_STATUS, &monData);
        Mail *mail = Mail_New(evolutionData->unk_5C);
        SetMonData(mon, MON_DATA_MAIL, mail);
        Heap_Free(mail);
        SetMonData(mon, MON_DATA_BALL_CAPSULE_ID, &monData);
        BallCapsule capsule;
        MI_CpuClearFast(&capsule, sizeof(BallCapsule));
        SetMonData(mon, MON_DATA_BALL_CAPSULE, &capsule);
        UpdateMonAbility(mon);
        CalcMonLevelAndStats(mon);
        Party_AddMon(evolutionData->unk_24, mon);
        Pokedex_SetMonCaughtFlag(evolutionData->unk_48, mon);
        GameStats_Inc(evolutionData->unk_50, GAME_STAT_UNIQUE_MONS_CAUGHT);
        GameStats_AddScore(evolutionData->unk_50, SCORE_EVENT_REGISTER_SPECIES_CAUGHT);
        Heap_Free(mon);
        Bag_TakeItem(evolutionData->unk_4C, ITEM_POKE_BALL, 1, evolutionData->unk_5C);
        break;
    case EVO_TRADE_ITEM:
    case EVO_ITEM_DAY:
    case EVO_ITEM_NIGHT:
        i = ITEM_NONE;
        SetMonData(evolutionData->unk_28, MON_DATA_HELD_ITEM, &i);
        break;
    }
}

void sub_02076E64(EvolutionTaskData *evolutionData, BgConfig *bgConfig) {
    GfGfx_DisableEngineAPlanes();

    GraphicsBanks graphicsBanks = {
        .bg = GX_VRAM_BG_128_C,
        .bgextpltt = GX_VRAM_BGEXTPLTT_NONE,
        .subbg = GX_VRAM_SUB_BG_32_H,
        .subbgextpltt = GX_VRAM_SUB_BGEXTPLTT_NONE,
        .obj = GX_VRAM_OBJ_64_E,
        .objextpltt = GX_VRAM_OBJEXTPLTT_NONE,
        .subobj = GX_VRAM_SUB_OBJ_16_I,
        .subobjextpltt = GX_VRAM_SUB_OBJEXTPLTT_NONE,
        .tex = GX_VRAM_TEX_01_AB,
        .texpltt = GX_VRAM_TEXPLTT_01_FG,
    };
    GfGfx_SetBanks(&graphicsBanks);

    MI_CpuClear32((void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClear32((void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClear32((void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);

    GraphicsModes graphicsModes = {
        .dispMode = GX_DISPMODE_GRAPHICS,
        .bgMode = GX_BGMODE_0,
        .subMode = GX_BGMODE_0,
        ._2d3dMode = GX_BG0_AS_3D,
    };
    SetBothScreensModesAndDisable(&graphicsModes);

    BgTemplate bgTemplates_Main[3] = {
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_256x256_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_256x256,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x0000,
         .charBase = GX_BG_CHARBASE_0x04000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 0,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_512x512_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_512x512,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x1000,
         .charBase = GX_BG_CHARBASE_0x0c000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 1,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_512x256_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_512x256,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x3000,
         .charBase = GX_BG_CHARBASE_0x10000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 3,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
    };
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_1, &bgTemplates_Main[0], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_1);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_2, &bgTemplates_Main[1], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_2);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_3, &bgTemplates_Main[2], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_3);
    G2_SetBG0Priority(1);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GF_PLANE_TOGGLE_ON);

    BgTemplate bgTemplates_Sub[3] = {
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_256x256_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_256x256,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x7000,
         .charBase = GX_BG_CHARBASE_0x04000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 2,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_256x256_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_256x256,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x6800,
         .charBase = GX_BG_CHARBASE_0x00000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 1,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
        {
         .x = 0,
         .y = 0,
         .bufferSize = GF_BG_BUF_SIZE_256x256_4BPP,
         .baseTile = 0,
         .size = GF_BG_SCR_SIZE_256x256,
         .colorMode = GX_BG_COLORMODE_16,
         .screenBase = GX_BG_SCRBASE_0x6000,
         .charBase = GX_BG_CHARBASE_0x00000,
         .bgExtPltt = GX_BG_EXTPLTT_01,
         .priority = 0,
         .areaOver = GX_BG_AREAOVER_XLU,
         .mosaic = 0,
         },
    };
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_0, &bgTemplates_Sub[0], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_0);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_1, &bgTemplates_Sub[1], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_1);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_2, &bgTemplates_Sub[2], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_2);

    int frame = Options_GetFrame(evolutionData->unk_2C);
    ReplaceTransparentTiles(bgConfig, GF_BG_LYR_MAIN_1, 0x001, 10, frame, evolutionData->unk_5C);

    GfGfxLoader_LoadCharData(NARC_a_1_1_5, 0, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->unk_5C);
    GfGfxLoader_LoadScrnData(NARC_a_1_1_5, 1, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->unk_5C);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_a_1_1_5, 8, evolutionData->unk_5C, PLTTBUF_MAIN_BG, 0x40, 0);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_graphic_gs_winframe, GetMessageBoxPaletteNARCMember(frame), evolutionData->unk_5C, PLTTBUF_MAIN_BG, 0x20, 0xA0);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_graphic_font, 8, evolutionData->unk_5C, PLTTBUF_MAIN_BG, 0x20, 0xB0);

    LoadStandardWindowTiles(evolutionData->unk_00, GF_BG_LYR_MAIN_2, 0x001, 0, evolutionData->unk_5C);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_graphic_gs_winframe, GetStandardWindowPaletteNARCMember(), evolutionData->unk_5C, PLTTBUF_MAIN_BG, 0x20, 0x80);

    PaletteData_LoadNarc(evolutionData->unk_14, NARC_a_2_3_7, 0, evolutionData->unk_5C, PLTTBUF_SUB_BG, 0xA0, 0);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_a_2_3_7, 15, evolutionData->unk_5C, PLTTBUF_SUB_BG, 0x20, 0x90);
    PaletteData_LoadNarc(evolutionData->unk_14, NARC_graphic_font, 9, evolutionData->unk_5C, PLTTBUF_SUB_BG, 0x20, 0xF0);

    NARC *narc = NARC_New(NARC_a_2_3_7, evolutionData->unk_5C);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 16, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->unk_5C);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 17, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->unk_5C);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 1, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->unk_5C);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 10, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->unk_5C);
    NARC_Delete(narc);

    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);

    GX_SetVisibleWnd(GX_WNDMASK_W0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, NULL);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_OBJ, NULL);

    evolutionData->unk_72 = 0;
    evolutionData->unk_73 = 0;
    evolutionData->unk_74 = 0xFF;
    evolutionData->unk_75 = 0xA0;
    GfGfx_BothDispOn();
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, GF_PLANE_TOGGLE_ON);
    GfGfx_EngineBTogglePlanes(GX_PLANEMASK_OBJ, GF_PLANE_TOGGLE_ON);
    Main_SetVBlankIntrCB(sub_02077270, evolutionData);
}

void sub_020771A0(BgConfig *bgConfig) {
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GF_PLANE_TOGGLE_OFF);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, GF_PLANE_TOGGLE_OFF);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_1);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_2);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_3);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_0);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_1);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_2);
}

void sub_020771E8(EvolutionTaskData *evolutionData) {
    PokepicTemplate pokepicTemplate;

    GetPokemonSpriteCharAndPlttNarcIds(&pokepicTemplate, evolutionData->unk_28, MON_PIC_FACING_FRONT);
    evolutionData->unk_1C[0] = PokepicManager_CreatePokepic(evolutionData->unk_18, &pokepicTemplate, 128, 80, 0, 0, NULL, NULL);

    Pokemon *mon = AllocMonZeroed(evolutionData->unk_5C);
    CopyPokemonToPokemon(evolutionData->unk_28, mon);
    SetMonData(mon, MON_DATA_SPECIES, &evolutionData->unk_62);
    CalcMonLevelAndStats(mon);
    GetPokemonSpriteCharAndPlttNarcIds(&pokepicTemplate, mon, MON_PIC_FACING_FRONT);
    Heap_Free(mon);
    evolutionData->unk_1C[1] = PokepicManager_CreatePokepic(evolutionData->unk_18, &pokepicTemplate, 128, 80, 0, 0, NULL, NULL);
    Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEW, 0);
    Pokepic_SetAttr(evolutionData->unk_1C[1], POKEPIC_AFFINEH, 0);
}

void sub_02077270(void *cbData) {
    EvolutionTaskData *evolutionData = cbData;

    G2_SetWnd0Position(evolutionData->unk_72, evolutionData->unk_73, evolutionData->unk_74, evolutionData->unk_75);
    PokepicManager_HandleLoadImgAndOrPltt(evolutionData->unk_18);
    if (evolutionData->unk_B8) {
        GF_ASSERT(evolutionData->unk_B0 != NULL);
        SpriteSystem_DrawSprites(evolutionData->unk_B0);
        SpriteSystem_TransferOam();
    }
    GF_RunVramTransferTasks();
    PaletteData_PushTransparentBuffers(evolutionData->unk_14);
    DoScheduledBgGpuUpdates(evolutionData->unk_00);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

u8 sub_020772F8(EvolutionTaskData *evolutionData, int msgId) {
    String *string = NewString_ReadMsgData(evolutionData->unk_08, msgId);
    StringExpandPlaceholders(evolutionData->unk_0C, evolutionData->unk_10, string);
    Heap_Free(string);
    FillWindowPixelBuffer(&evolutionData->unk_04[0], 0xFF);
    return AddTextPrinterParameterized(&evolutionData->unk_04[0], FONT_MESSAGE, evolutionData->unk_10, 0, 0, Options_GetTextFrameDelay(evolutionData->unk_2C), sub_02077340);
}

BOOL sub_02077340(TextPrinterTemplate *template, u16 glyphId) {
    BOOL ret = FALSE;

    switch (glyphId) {
    case 0:
        break;
    case 1:
        ret = GF_IsAnySEPlaying();
        break;
    case 2:
        ret = IsFanfarePlaying();
        break;
    case 3:
        PlayFanfare(SEQ_ME_SHINKAOME);
        break;
    case 4:
        PlaySE(SEQ_SE_DP_KON);
        break;
    case 5:
        PlayFanfare(SEQ_ME_LVUP);
        break;
    }

    return ret;
}

void sub_02077394(EvolutionTaskData *evolutionData) {
    evolutionData->unk_38 = OverlayManager_New(&gOverlayTemplate_PokemonSummary, evolutionData->unk_3C, evolutionData->unk_5C);
}
