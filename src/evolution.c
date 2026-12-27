#include "evolution.h"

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
    BgConfig *bgConfig;
    Window *msgWindows;
    MsgData *msgData;
    MessageFormat *msgFormat;
    String *strbuf;
    PaletteData *plttData;
    PokepicManager *pokepicMgr;
    Pokepic *pokepics[2];
    Party *party;
    Pokemon *pokemon;
    Options *options;
    EvolutionParticleManager *particleManager;
    GF3DVramMan *gf3dVramMan;
    OverlayManager *ovyMgr_Summary;
    PokemonSummaryArgs *summaryArgs;
    u8 filler_40[4];
    PokepicAnimManager *pokepicAnimMgr;
    Pokedex *pokedex;
    Bag *bag;
    GameStats *gameStats;
    u8 filler_54[4];
    UnkStruct_020163E0 *msgIcon;
    enum HeapID heapId;
    u16 currentSpecies;
    u16 targetSpecies;
    u8 state;
    u8 textPrinterId;
    u8 delayTimer;
    u8 done;
    int moveLearnLoop_LastIdx;
    u16 currentMoveLearn;
    u8 selectedMoveIndex;
    u8 unk_6F; // unused
    u8 shrinkGrowStateFlags;
    u8 shrinkGrowRate;
    u8 win0_left;
    u8 win0_top;
    u8 win0_right;
    u8 win0_bottom;
    int evolutionCondition;
    int flags;
    u8 form;
    NARC *narc;
    u8 oldSpeciesPokepicId;
    u8 newSpeciesPokepicId;
    u8 yesNoMenuState;
    u8 yesNoMenuResponse;
    Window yesNoMenuWindows[2];
    SpriteSystem *spriteSystem;
    SpriteManager *spriteManager;
    ManagedSprite *yesNoMenuCursor;
    BOOL yesNoMenuActive;
};

static ManagedSprite *Evolution_CreateYesNoCursorSprite(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation);
static void Evolution_InitSpriteSystem(EvolutionTaskData *evolutionData);
static void Evolution_FreeSpriteSystem(EvolutionTaskData *evolutionData);
static void Evolution_UpdateCursorPosition(EvolutionTaskData *evolutionData);
static void Evolution_PrintYesNoOptionTextOnButton(EvolutionTaskData *evolutionData, Window *window, MsgData *msgData, int msgno);
static void Evolution_PrintYesNoButtonTexts(EvolutionTaskData *evolutionData, BOOL isFirstChoicePair);
static BOOL Evolution_HandleYesNoMenuInput(EvolutionTaskData *evolutionData);
static BOOL Evolution_WaitYesNoMenuCursorAnim(EvolutionTaskData *evolutionData);
static YesNoResponse Evolution_PollPlayerYesNoChoice(EvolutionTaskData *evolutionData);
static void SysTask_Evolution(SysTask *sysTask, void *taskData);
static void Evolution_Main(EvolutionTaskData *evolutionData);
static void Evolution_ProcessEvolutionEffects(EvolutionTaskData *evolutionData);
static void Evolution_InitGraphics(EvolutionTaskData *evolutionData, BgConfig *bgConfig);
static void Evolution_FreeBgs(BgConfig *bgConfig);
static void Evolution_CreateSprites(EvolutionTaskData *evolutionData);
static void Evolution_VBlankCallback(void *cbData);
static u8 Evolution_PrintString(EvolutionTaskData *evolutionData, int msgId);
static BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 glyphId);
static void Evolution_NewSummaryScreenApplicationManager(EvolutionTaskData *evolutionData);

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

static ManagedSprite *Evolution_CreateYesNoCursorSprite(SpriteSystem *spriteSystem, SpriteManager *spriteManager, s16 x, s16 y, u8 animation) {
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

static void Evolution_InitSpriteSystem(EvolutionTaskData *evolutionData) {
    evolutionData->spriteSystem = SpriteSystem_Alloc(evolutionData->heapId);
    evolutionData->spriteManager = SpriteManager_New(evolutionData->spriteSystem);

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

    SpriteSystem_Init(evolutionData->spriteSystem, &oamMgrParam, &oamCharXferParam, 32);
    SpriteSystem_InitSprites(evolutionData->spriteSystem, evolutionData->spriteManager, 16);

    SpriteResourceCountsListUnion spriteResourceCounts = {
        .numChar = 1,
        .numPltt = 1,
        .numCell = 1,
        .numAnim = 1,
    };

    SpriteSystem_InitManagerWithCapacities(evolutionData->spriteSystem, evolutionData->spriteManager, &spriteResourceCounts);

    SpriteSystem *spriteSystem = evolutionData->spriteSystem;
    SpriteManager *spriteManager = evolutionData->spriteManager;
    NARC *narc = NARC_New(NARC_a_2_3_7, evolutionData->heapId);
    SpriteSystem_LoadPlttResObjFromOpenNarc(spriteSystem, spriteManager, narc, 11, FALSE, 1, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCharResObjFromOpenNarc(spriteSystem, spriteManager, narc, 12, FALSE, NNS_G2D_VRAM_TYPE_2DSUB, 0);
    SpriteSystem_LoadCellResObjFromOpenNarc(spriteSystem, spriteManager, narc, 13, FALSE, 0);
    SpriteSystem_LoadAnimResObjFromOpenNarc(spriteSystem, spriteManager, narc, 14, FALSE, 0);
    NARC_Delete(narc);

    evolutionData->yesNoMenuCursor = Evolution_CreateYesNoCursorSprite(evolutionData->spriteSystem, evolutionData->spriteManager, 0x80, 0x48, 1);
    ManagedSprite_SetDrawFlag(evolutionData->yesNoMenuCursor, FALSE);
    evolutionData->yesNoMenuActive = TRUE;
}

static void Evolution_FreeSpriteSystem(EvolutionTaskData *evolutionData) {
    SpriteSystem *spriteSystem = evolutionData->spriteSystem;
    SpriteManager *spriteManager = evolutionData->spriteManager;

    GF_ASSERT(evolutionData->yesNoMenuCursor != NULL);

    Sprite_DeleteAndFreeResources(evolutionData->yesNoMenuCursor);
    SpriteSystem_FreeResourcesAndManager(spriteSystem, spriteManager);
    SpriteSystem_Free(spriteSystem);
    evolutionData->yesNoMenuActive = FALSE;
}

#ifndef __MWERKS__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsometimes-uninitialized"
#endif // __MWERKS__
static void Evolution_UpdateCursorPosition(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->yesNoMenuActive);
    GF_ASSERT(evolutionData->yesNoMenuCursor != NULL);

    int posIdx;
    switch (evolutionData->yesNoMenuResponse) {
    case YESNORESPONSE_YES:
        posIdx = 0;
        break;
    case YESNORESPONSE_NO:
        posIdx = 1;
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    ManagedSprite_SetPositionXY(evolutionData->yesNoMenuCursor, sYesNoMenuCursorPos[posIdx][0], sYesNoMenuCursorPos[posIdx][1]);
}
#ifndef __MWERKS__
#pragma clang diagnostic pop
#endif // __MWERKS__

static void Evolution_PrintYesNoOptionTextOnButton(EvolutionTaskData *evolutionData, Window *window, MsgData *msgData, int msgno) {
    String *string = ReadMsgData_ExpandPlaceholders(evolutionData->msgFormat, evolutionData->msgData, msgno, evolutionData->heapId);
    FillWindowPixelBuffer(window, 0);
    AddTextPrinterParameterizedWithColor(window, FONT_UNK_4, string, 0, 0, TEXT_SPEED_INSTANT, MAKE_TEXT_COLOR(1, 2, 0), NULL);
    CopyWindowToVram(window);
    String_Delete(string);
}

static void Evolution_PrintYesNoButtonTexts(EvolutionTaskData *evolutionData, BOOL isFirstChoicePair) {
    int yext_yes = msg_0197_01181; // Forget a move!
    int text_no = msg_0197_01182;  // Keep old moves!

    GF_ASSERT(evolutionData->yesNoMenuActive);
    if (!isFirstChoicePair) {
        BufferMoveName(evolutionData->msgFormat, 0, evolutionData->currentMoveLearn);
        yext_yes = msg_0197_01186; // Give up on %s!
        text_no = msg_0197_01187;  // Don't give up on %s!
    }
    Evolution_PrintYesNoOptionTextOnButton(evolutionData, &evolutionData->yesNoMenuWindows[0], evolutionData->msgData, yext_yes);
    Evolution_PrintYesNoOptionTextOnButton(evolutionData, &evolutionData->yesNoMenuWindows[1], evolutionData->msgData, text_no);
    evolutionData->yesNoMenuState = 0;
    evolutionData->yesNoMenuResponse = YESNORESPONSE_YES;
    Evolution_UpdateCursorPosition(evolutionData);
    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_ON);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_ON);
    ManagedSprite_SetDrawFlag(evolutionData->yesNoMenuCursor, TRUE);
}

static BOOL Evolution_HandleYesNoMenuInput(EvolutionTaskData *evolutionData) {
    BOOL chosen = FALSE;
    int input = TouchscreenHitbox_FindRectAtTouchNew(sYesNoButtonsTouchHitboxes);

    GF_ASSERT(evolutionData->yesNoMenuActive);

    if (input != TOUCH_MENU_NO_INPUT) {
        PlaySE(SEQ_SE_DP_SELECT);
        switch (input) {
        case 0:
            evolutionData->yesNoMenuResponse = YESNORESPONSE_YES;
            chosen = TRUE;
            break;
        case 1:
            evolutionData->yesNoMenuResponse = YESNORESPONSE_NO;
            chosen = TRUE;
            break;
        default:
            GF_ASSERT(FALSE);
            break;
        }
    } else {
        if (gSystem.newKeys & PAD_KEY_UP) {
            if (evolutionData->yesNoMenuResponse != YESNORESPONSE_YES) {
                evolutionData->yesNoMenuResponse = YESNORESPONSE_YES;
                Evolution_UpdateCursorPosition(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_KEY_DOWN) {
            if (evolutionData->yesNoMenuResponse != YESNORESPONSE_NO) {
                evolutionData->yesNoMenuResponse = YESNORESPONSE_NO;
                Evolution_UpdateCursorPosition(evolutionData);
                PlaySE(SEQ_SE_DP_SELECT);
            }
        } else if (gSystem.newKeys & PAD_BUTTON_A) {
            if (evolutionData->yesNoMenuResponse == YESNORESPONSE_WAIT) {
                GF_ASSERT(FALSE);
                evolutionData->yesNoMenuResponse = YESNORESPONSE_NO;
            }
            chosen = TRUE;
        } else if (gSystem.newKeys & PAD_BUTTON_B) {
            evolutionData->yesNoMenuResponse = YESNORESPONSE_NO;
            chosen = TRUE;
        }
    }

    if (chosen) {
        Evolution_UpdateCursorPosition(evolutionData);
        ManagedSprite_SetAnim(evolutionData->yesNoMenuCursor, 3);
        PlaySE(SEQ_SE_DP_SELECT);
    }

    return chosen;
}

static BOOL Evolution_WaitYesNoMenuCursorAnim(EvolutionTaskData *evolutionData) {
    GF_ASSERT(evolutionData->yesNoMenuActive);
    GF_ASSERT(ManagedSprite_GetActiveAnim(evolutionData->yesNoMenuCursor) == 3);
    return !ManagedSprite_IsAnimated(evolutionData->yesNoMenuCursor);
}

static YesNoResponse Evolution_PollPlayerYesNoChoice(EvolutionTaskData *evolutionData) {
    switch (evolutionData->yesNoMenuState) {
    case 0:
        if (Evolution_HandleYesNoMenuInput(evolutionData)) {
            ++evolutionData->yesNoMenuState;
        }
        break;
    case 1:
        if (Evolution_WaitYesNoMenuCursorAnim(evolutionData)) {
            GF_ASSERT(evolutionData->yesNoMenuActive);
            GF_ASSERT(evolutionData->yesNoMenuResponse != YESNORESPONSE_WAIT);
            ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
            ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);
            ManagedSprite_SetDrawFlag(evolutionData->yesNoMenuCursor, FALSE);
            return (YesNoResponse)evolutionData->yesNoMenuResponse;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    return YESNORESPONSE_WAIT;
}

EvolutionTaskData *Evolution_Begin(Party *party, Pokemon *mon, int species, Options *options, u32 a4, Pokedex *dex, Bag *bag, GameStats *stats, u32 evolutionCondition, u32 flags, enum HeapID heapID) {
    gSystem.screensFlipped = FALSE;
    GfGfx_SwapDisplay();
    FontID_Alloc(FONT_UNK_4, heapID);

    EvolutionTaskData *evolutionData = Heap_Alloc(heapID, sizeof(EvolutionTaskData));
    MI_CpuClearFast(evolutionData, sizeof(EvolutionTaskData));
    MI_CpuClear16(GetMainBgPlttAddr(), sub_02026E8C());
    MI_CpuClear16(GetSubBgPlttAddr(), sub_02026E9C());

    evolutionData->party = party;
    evolutionData->pokemon = mon;
    evolutionData->currentSpecies = GetMonData(mon, MON_DATA_SPECIES, NULL);
    evolutionData->form = GetMonData(mon, MON_DATA_FORM, NULL);
    evolutionData->targetSpecies = species;
    evolutionData->heapId = heapID;
    evolutionData->ovyMgr_Summary = 0;
    evolutionData->narc = NARC_New(NARC_a_1_8_0, heapID);
    sub_020729A4(evolutionData->narc, &evolutionData->oldSpeciesPokepicId, evolutionData->currentSpecies, TRUE);
    sub_020729A4(evolutionData->narc, &evolutionData->newSpeciesPokepicId, evolutionData->targetSpecies, TRUE);

    evolutionData->plttData = PaletteData_Init(heapID);
    PaletteData_SetAutoTransparent(evolutionData->plttData, TRUE);
    PaletteData_AllocBuffers(evolutionData->plttData, PLTTBUF_MAIN_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->plttData, PLTTBUF_SUB_BG, 0x200, heapID);
    PaletteData_AllocBuffers(evolutionData->plttData, PLTTBUF_MAIN_OBJ, 0x1C0, heapID);

    evolutionData->bgConfig = BgConfig_Alloc(heapID);
    evolutionData->msgWindows = AllocWindows(heapID, 1);
    evolutionData->options = options;

    evolutionData->gf3dVramMan = EvolutionParticleManager_Create3DVramMan(heapID);
    EvolutionParticleManager_Disable2DEnginePlanes();
    EvolutionParticleManager_SetG2BlendAlpha();
    EvolutionParticleManager_AllocGfdSpace();

    Evolution_InitGraphics(evolutionData, evolutionData->bgConfig);
    Evolution_InitSpriteSystem(evolutionData);
    AddWindowParameterized(evolutionData->bgConfig, &evolutionData->msgWindows[0], GF_BG_LYR_MAIN_1, 2, 19, 27, 4, 11, 0x01F);
    FillWindowPixelBuffer(&evolutionData->msgWindows[0], 0xFF);
    Window_DrawMessageBoxWithScrollCursor(&evolutionData->msgWindows[0], FALSE, 0x001, 10);
    AddWindowParameterized(evolutionData->bgConfig, &evolutionData->yesNoMenuWindows[0], GF_BG_LYR_SUB_2, 3, 8, 26, 2, 15, 0x050);
    AddWindowParameterized(evolutionData->bgConfig, &evolutionData->yesNoMenuWindows[1], GF_BG_LYR_SUB_2, 3, 14, 26, 2, 15, 0x084);

    evolutionData->pokepicMgr = PokepicManager_Create(heapID);
    evolutionData->pokepicAnimMgr = sub_02016EDC(heapID, 1, 0);

    evolutionData->done = 0;
    evolutionData->delayTimer = 2;

    evolutionData->msgData = NewMsgDataFromNarc(MSGDATA_LOAD_LAZY, NARC_msgdata_msg, msg_0197, heapID);
    evolutionData->msgFormat = MessageFormat_New(heapID);
    evolutionData->strbuf = String_New(0x140, heapID);

    evolutionData->summaryArgs = Heap_Alloc(heapID, sizeof(PokemonSummaryArgs));
    MI_CpuClearFast(evolutionData->summaryArgs, sizeof(PokemonSummaryArgs));
    evolutionData->summaryArgs->unk2C = a4;
    evolutionData->pokedex = dex;
    evolutionData->bag = bag;
    evolutionData->gameStats = stats;
    evolutionData->evolutionCondition = evolutionCondition;
    evolutionData->flags = flags;
    Evolution_CreateSprites(evolutionData);

    PaletteData_BeginPaletteFade(evolutionData->plttData, 0x000F, 0xFFFF, 1, 16, 0, RGB_BLACK);
    Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 16, 0, 0, RGB_BLACK);

    evolutionData->msgIcon = sub_020163E0(evolutionData->plttData, PM_LCD_TOP, 11, heapID);
    sub_0201649C(evolutionData->msgIcon, 1);

    SysTask_CreateOnMainQueue(SysTask_Evolution, evolutionData, 0);
    TextFlags_SetCanABSpeedUpPrint(TRUE);
    TextFlags_SetCanTouchSpeedUpPrint(TRUE);
    sub_0203A880();

    return evolutionData;
}

static void SysTask_Evolution(SysTask *sysTask, void *taskData) {
    EvolutionTaskData *evolutionData = taskData;

    Evolution_Main(evolutionData);
    if (!evolutionData->ovyMgr_Summary) {
        PokepicManager_DrawAll(evolutionData->pokepicMgr);
        sub_020774E0();
        RequestSwap3DBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    }
    if (evolutionData->done) {
        SysTask_Destroy(sysTask);
    }
}

BOOL Evolution_IsDone(EvolutionTaskData *evolutionData) {
    return evolutionData->done == TRUE;
}

void Evolution_Free(EvolutionTaskData *evolutionData) {
    sub_0200FBF4(PM_LCD_TOP, RGB_BLACK);
    sub_0200FBF4(PM_LCD_BOTTOM, RGB_BLACK);
    Main_SetVBlankIntrCB(NULL, NULL);
    FontID_Release(FONT_UNK_4);
    Evolution_FreeSpriteSystem(evolutionData);
    WindowArray_Delete(evolutionData->msgWindows, 1);
    RemoveWindow(&evolutionData->yesNoMenuWindows[0]);
    RemoveWindow(&evolutionData->yesNoMenuWindows[1]);
    PaletteData_FreeBuffers(evolutionData->plttData, PLTTBUF_MAIN_BG);
    PaletteData_FreeBuffers(evolutionData->plttData, PLTTBUF_SUB_BG);
    PaletteData_FreeBuffers(evolutionData->plttData, PLTTBUF_MAIN_OBJ);
    PaletteData_Free(evolutionData->plttData);
    PokepicManager_Delete(evolutionData->pokepicMgr);
    sub_02016F2C(evolutionData->pokepicAnimMgr);
    GF_3DVramMan_Delete(evolutionData->gf3dVramMan);
    Evolution_FreeBgs(evolutionData->bgConfig);
    DestroyMsgData(evolutionData->msgData);
    MessageFormat_Delete(evolutionData->msgFormat);
    Heap_Free(evolutionData->strbuf);
    Heap_Free(evolutionData->summaryArgs);
    sub_020164C4(evolutionData->msgIcon);
    Heap_Free(evolutionData->bgConfig);
    NARC_Delete(evolutionData->narc);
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

static void Evolution_Main(EvolutionTaskData *evolutionData) {
    // Alternating grow/shink animation cycle
    if (evolutionData->shrinkGrowStateFlags) {
        if ((evolutionData->shrinkGrowStateFlags & 1) == 0) {
            Pokepic_AddAttr(evolutionData->pokepics[0], POKEPIC_AFFINEW, -evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[0], POKEPIC_AFFINEH, -evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW, evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[1], POKEPIC_AFFINEH, evolutionData->shrinkGrowRate);
            if (Pokepic_GetAttr(evolutionData->pokepics[0], POKEPIC_AFFINEW) == 0) {
                evolutionData->shrinkGrowStateFlags ^= 1;
            }
        } else {
            Pokepic_AddAttr(evolutionData->pokepics[0], POKEPIC_AFFINEW, evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[0], POKEPIC_AFFINEH, evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW, -evolutionData->shrinkGrowRate);
            Pokepic_AddAttr(evolutionData->pokepics[1], POKEPIC_AFFINEH, -evolutionData->shrinkGrowRate);
            if (Pokepic_GetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW) == 0) {
                evolutionData->shrinkGrowStateFlags ^= 1;
                // Double speed until max of 8 frames per cycle
                if (evolutionData->shrinkGrowRate < 0x40) {
                    evolutionData->shrinkGrowRate *= 2;
                }
            }
        }
    }

    if (evolutionData->flags & EVO_FLAG_CAN_CANCEL && evolutionData->state == EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON && (gSystem.newKeys & PAD_BUTTON_B)) {
        PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xF3FF, 0, 0, 16, RGB_WHITE);
        evolutionData->state = EVOLUTION_STATE_CANCEL_EVOLUTION;
    }

    switch (evolutionData->state) {
    case EVOLUTION_STATE_START_DELAY:
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_START_RESET_SCREEN_BRIGHTNESS:
        SetMasterBrightnessNeutral(PM_LCD_TOP);
        SetMasterBrightnessNeutral(PM_LCD_BOTTOM);
        sub_0201649C(evolutionData->msgIcon, 0);
        if (evolutionData->flags & EVO_FLAG_PRINT_WHAT) {
            evolutionData->state = EVOLUTION_STATE_PRINT_WHAT;
        } else {
            evolutionData->state = EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING;
        }
        break;
    case EVOLUTION_STATE_PRINT_WHAT:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }

        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00916); // What?
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_WAIT_PRINT_WHAT:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }

        evolutionData->state = EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_IS_EVOLVING:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }

        PokepicAnimScript sp68[10];
        sub_0207294C(evolutionData->narc, evolutionData->pokepicAnimMgr, evolutionData->pokepics[0], evolutionData->currentSpecies, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->narc, sp68, evolutionData->currentSpecies, 1);
        Pokepic_SetAnimScript(evolutionData->pokepics[0], sp68);
        Pokepic_StartAnim(evolutionData->pokepics[0], 0);
        PlayCry(evolutionData->currentSpecies, evolutionData->form);
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        if (evolutionData->flags & EVO_FLAG_PRINT_WHAT) {
            evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00917); // %s is evolving!
        } else {
            evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00915); // What? %s is evolving!
        }
        evolutionData->state = EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING;
        break;
    case EVOLUTION_STATE_WAIT_PRINT_POKEMON_IS_EVOLVING:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->pokepicAnimMgr, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->pokepics[0])) {
            break;
        }

        sub_0201649C(evolutionData->msgIcon, 1);
        sub_02005D10(SEQ_GS_SHINKA);
        evolutionData->delayTimer = 20;
        evolutionData->state = EVOLUTION_STATE_START_FADE;
        break;
    case EVOLUTION_STATE_START_FADE:
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            EvolutionParticleManagerTemplate sp10;

            sp10.heapId = evolutionData->heapId;
            sp10.fileId = 0;
            evolutionData->particleManager = EvolutionParticleManager_Create(&sp10);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 0);
            Pokepic_StartPaletteFade(evolutionData->pokepics[0], 0, 16, 4, RGB_WHITE);
            Pokepic_StartPaletteFade(evolutionData->pokepics[1], 0, 16, 4, RGB_WHITE);
            GF_ASSERT(HeapExp_FndGetTotalFreeSize(evolutionData->heapId) > 0x8000);
            PlaySE(SEQ_SE_DP_W025);
            evolutionData->delayTimer = 40;
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_CLAMP_IN:
        if (evolutionData->win0_top < 40) {
            evolutionData->win0_top += 2;
            evolutionData->win0_bottom -= 2;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 1);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 2);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 7);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 8);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 9);
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 11);
            PlaySE(SEQ_SE_DP_W060C);
            evolutionData->shrinkGrowStateFlags = 16;
            evolutionData->shrinkGrowRate = 8;
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_ANIMATION_ALTERNATE_POKEMON:
        if (EvolutionParticleManager_IsEmittingParticles(evolutionData->particleManager)) {
            break;
        }
        EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 3);
        EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 4);
        EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 5);
        EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 6);
        EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 10);
        PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xF3FF, 2, 0, 16, RGB_WHITE);
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_AFFINEW, 0);
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_AFFINEH, 0);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW, 0x100);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEH, 0x100);
        PlaySE(SEQ_SE_DP_W062);
        evolutionData->shrinkGrowStateFlags = 0;
        evolutionData->delayTimer = 8;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_CLAMP_OUT_AND_FADE:
        if (evolutionData->win0_top != 0) {
            evolutionData->win0_top -= 2;
            evolutionData->win0_bottom += 2;
        }
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            EvolutionParticleManager_EmitParticle(evolutionData->particleManager, 12);
            PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xF3FF, 4, 16, 0, RGB_WHITE);
            Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 16, 0, 3, RGB_WHITE);
            PlaySE(SEQ_SE_DP_W080);
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_PLAY_EVOLVED_POKEMON_ANIMATION_AND_CRY:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }
        if (EvolutionParticleManager_IsEmittingParticles(evolutionData->particleManager)) {
            break;
        }

        PokepicAnimScript sp40[10];
        sub_0207294C(evolutionData->narc, evolutionData->pokepicAnimMgr, evolutionData->pokepics[1], evolutionData->targetSpecies, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->narc, sp40, evolutionData->targetSpecies, 1);
        Pokepic_SetAnimScript(evolutionData->pokepics[1], sp40);
        Pokepic_StartAnim(evolutionData->pokepics[1], 0);
        PlayCry(evolutionData->targetSpecies, evolutionData->form);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_SET_POKEMON_VALUES_AND_PRINT_CONGRATULATIONS:
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->pokepicAnimMgr, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->pokepics[1])) {
            break;
        }
        SetMonData(evolutionData->pokemon, MON_DATA_SPECIES, &evolutionData->targetSpecies);
        UpdateMonAbility(evolutionData->pokemon);
        CalcMonLevelAndStats(evolutionData->pokemon);
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        BufferBoxMonSpeciesName(evolutionData->msgFormat, 1, Mon_GetBoxMon(evolutionData->pokemon));
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00918); // Congratulations! Your %s evolved into %s!
        evolutionData->delayTimer = 40;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_LOG_EVOLVED_POKEMON:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            Pokedex_SetMonCaughtFlag(evolutionData->pokedex, evolutionData->pokemon);
            GameStats_Inc(evolutionData->gameStats, GAME_STAT_UNIQUE_MONS_CAUGHT);
            GameStats_AddScore(evolutionData->gameStats, SCORE_EVENT_REGISTER_SPECIES_CAUGHT);
            if (!GetMonData(evolutionData->pokemon, MON_DATA_HAS_NICKNAME, NULL)) {
                SetMonData(evolutionData->pokemon, MON_DATA_SPECIES_NAME, NULL);
            }
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_CHECK_LEARN_MOVE: {
        u16 move;
        switch (MonTryLearnMoveOnLevelUp(evolutionData->pokemon, &evolutionData->moveLearnLoop_LastIdx, &move)) {
        case 0:
            evolutionData->state = EVOLUTION_STATE_NO_MOVE_TO_LEARN;
            break;
        case MOVE_APPEND_FULL:
            evolutionData->currentMoveLearn = move;
            evolutionData->state = EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE;
            break;
        case MOVE_APPEND_KNOWN:
            break;
        default:
            BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
            BufferMoveName(evolutionData->msgFormat, 1, move);
            evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00004); // %s learned %s!
            evolutionData->delayTimer = 30;
            evolutionData->state = EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE;
            break;
        }
        break;
    }
    case EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE:
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        BufferMoveName(evolutionData->msgFormat, 1, evolutionData->currentMoveLearn);
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01193); // %s is trying to learn %s.
        evolutionData->delayTimer = 30;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_ALREADY_KNOWS_FOUR_MOVES:
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01194); // However, %s already knows four moves.
        evolutionData->delayTimer = 30;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_SHOULD_A_MOVE_BE_DELETED:
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01195); // Should a move be deleted?
        evolutionData->delayTimer = 1;
        ++evolutionData->state;
        break;

    // these states are together
    case EVOLUTION_STATE_WAIT_PRINT_WANTS_TO_LEARN_MOVE:
    case EVOLUTION_STATE_WAIT_PRINT_ALREADY_KNOWS_FOUR_MOVES:
    case EVOLUTION_STATE_WAIT_PRINT_SHOULD_A_MOVE_BE_DELETED:
    case EVOLUTION_STATE_WAIT_PRINT_ONE_TWO_THREE_POOF:
    case EVOLUTION_STATE_WAIT_PRINT_FORGOT_HOW_TO_USE_MOVE:
    case EVOLUTION_STATE_WAIT_PRINT_AND_DOT_DOT_DOT:
    case EVOLUTION_STATE_WAIT_PRINT_STOP_TRYING_TO_TEACH_MOVE:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            ++evolutionData->state;
        }
        break;

    case EVOLUTION_STATE_PRINT_YES_NO_SHOULD_A_MOVE_BE_DELETED:
        Evolution_PrintYesNoButtonTexts(evolutionData, TRUE);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PROCESS_INPUT_SHOULD_A_MOVE_BE_DELETED:
        switch (Evolution_PollPlayerYesNoChoice(evolutionData)) {
        case YESNORESPONSE_YES:
            evolutionData->state = EVOLUTION_STATE_SET_SUMMARY_DATA;
            PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
            Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 0, 16, 0, RGB_BLACK);
            break;
        case YESNORESPONSE_NO:
            evolutionData->state = EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE;
            break;
        default:
            break;
        }
        break;
    case EVOLUTION_STATE_SET_SUMMARY_DATA:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }

        sub_0200FBF4(PM_LCD_TOP, RGB_BLACK);
        sub_0200FBF4(PM_LCD_BOTTOM, RGB_BLACK);
        Evolution_FreeBgs(evolutionData->bgConfig);
        Evolution_FreeSpriteSystem(evolutionData);
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_VANISHED, TRUE);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_VANISHED, TRUE);
        evolutionData->summaryArgs->pokemon = evolutionData->pokemon;
        evolutionData->summaryArgs->options = evolutionData->options;
        evolutionData->summaryArgs->unk11 = 0;
        evolutionData->summaryArgs->partySlot = 0;
        evolutionData->summaryArgs->partyCount = 1;
        evolutionData->summaryArgs->moveToLearn = evolutionData->currentMoveLearn;
        evolutionData->summaryArgs->unk12 = 2;
        evolutionData->summaryArgs->unk28 = 0;
        evolutionData->summaryArgs->menuInputStatePtr = NULL;
        sub_02089D40(evolutionData->summaryArgs, sSummaryScreenPages);
        Evolution_NewSummaryScreenApplicationManager(evolutionData);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_CHOOSE_MOVE_TO_DELETE:
        if (!OverlayManager_Run(evolutionData->ovyMgr_Summary)) {
            break;
        }
        OverlayManager_Delete(evolutionData->ovyMgr_Summary);
        evolutionData->ovyMgr_Summary = NULL;
        Evolution_InitGraphics(evolutionData, evolutionData->bgConfig);
        Evolution_InitSpriteSystem(evolutionData);
        Window_DrawMessageBoxWithScrollCursor(&evolutionData->msgWindows[0], FALSE, 0x001, 10);
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_VANISHED, FALSE);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_VANISHED, FALSE);
        Pokepic_ScheduleReloadFromNarc(evolutionData->pokepics[0]);
        Pokepic_ScheduleReloadFromNarc(evolutionData->pokepics[1]);
        PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xFFFF, 1, 16, 0, RGB_BLACK);
        Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 16, 0, 0, RGB_BLACK);
        sub_0203A880();
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_WAIT_FADE_FROM_SUMMARY_SCREEN:
        SetMasterBrightnessNeutral(PM_LCD_TOP);
        SetMasterBrightnessNeutral(PM_LCD_BOTTOM);
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }
        if (evolutionData->summaryArgs->unk16 == 4) {
            evolutionData->state = 32;
        } else {
            evolutionData->selectedMoveIndex = evolutionData->summaryArgs->unk16;
            evolutionData->state = 25;
        }
        break;

    case EVOLUTION_STATE_PRINT_STOP_TRYING_TO_TEACH_MOVE:
        BufferMoveName(evolutionData->msgFormat, 0, evolutionData->currentMoveLearn);
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01197); // Stop trying to teach %s?
        evolutionData->delayTimer = 1;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_YES_NO_STOP_TRYING_TO_TEACH_MOVE:
        Evolution_PrintYesNoButtonTexts(evolutionData, FALSE);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PROCESS_INPUT_STOP_TRYING_TO_TEACH_MOVE:
        switch (Evolution_PollPlayerYesNoChoice(evolutionData)) {
        case YESNORESPONSE_YES:
            BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
            BufferMoveName(evolutionData->msgFormat, 1, evolutionData->currentMoveLearn);
            evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01198); // %s did not learn the move %s.
            evolutionData->delayTimer = 30;
            evolutionData->state = EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE;
            break;
        case YESNORESPONSE_NO:
            evolutionData->state = EVOLUTION_STATE_PRINT_WANTS_TO_LEARN_MOVE;
            break;
        default:
            break;
        }
        break;
    case EVOLUTION_STATE_WAIT_PRINT_DID_NOT_LEARN_MOVE:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            evolutionData->state = EVOLUTION_STATE_CHECK_LEARN_MOVE;
        }
        break;

    case EVOLUTION_STATE_PRINT_ONE_TWO_THREE_POOF:
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01199); // 1, 2, and... ... Poof!
        evolutionData->delayTimer = 30;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_FORGOT_HOW_TO_USE_MOVE:
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        BufferMoveName(evolutionData->msgFormat, 1, GetMonData(evolutionData->pokemon, MON_DATA_MOVE1 + evolutionData->selectedMoveIndex, NULL));
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01200); // %s forgot how to use %s.
        evolutionData->delayTimer = 30;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_AND_DOT_DOT_DOT:
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01201); // And...
        evolutionData->delayTimer = 30;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_LEARNED_MOVE:
        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        BufferMoveName(evolutionData->msgFormat, 1, evolutionData->currentMoveLearn);
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_01202); // %s learned %s!
        evolutionData->delayTimer = 0;
        SetMonData(evolutionData->pokemon, MON_DATA_MOVE1_PP_UPS + evolutionData->selectedMoveIndex, &evolutionData->delayTimer);
        MonSetMoveInSlot(evolutionData->pokemon, evolutionData->currentMoveLearn, evolutionData->selectedMoveIndex);
        evolutionData->delayTimer = 30;
        evolutionData->state = EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE;
        break;

    case EVOLUTION_STATE_WAIT_PRINT_POKEMON_LEARNED_MOVE:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_WAIT_LEARNED_MOVE_FANFARE:
        if (IsFanfarePlaying()) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            evolutionData->state = EVOLUTION_STATE_CHECK_LEARN_MOVE;
        }
        break;
    case EVOLUTION_STATE_NO_MOVE_TO_LEARN:
        PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
        Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 0, 16, 0, RGB_BLACK);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_END:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }
        EvolutionParticleManager_Free(evolutionData->particleManager);
        Evolution_ProcessEvolutionEffects(evolutionData);
        evolutionData->done = 1;
        break;

    case EVOLUTION_STATE_CANCEL_EVOLUTION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_AFFINEW, 0x100);
        Pokepic_SetAttr(evolutionData->pokepics[0], POKEPIC_AFFINEH, 0x100);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW, 0);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEH, 0);
        Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_VANISHED, TRUE);
        PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xF3FF, 0, 16, 0, RGB_WHITE);
        Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 16, 0, 0, RGB_WHITE);
        evolutionData->win0_left = 0;
        evolutionData->win0_top = 0;
        evolutionData->win0_right = 0xFF;
        evolutionData->win0_bottom = 0xA0;
        evolutionData->shrinkGrowStateFlags = 0;
        StopBGM(SEQ_GS_SHINKA, 0);
        EvolutionParticleManager_Free(evolutionData->particleManager);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_CANCEL_EVOLUTION_ANIMATION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }

        PokepicAnimScript sp18[10];
        sub_0207294C(evolutionData->narc, evolutionData->pokepicAnimMgr, evolutionData->pokepics[0], evolutionData->currentSpecies, 2, 0, 0);
        NARC_ReadPokepicAnimScript(evolutionData->narc, sp18, evolutionData->currentSpecies, 1);
        Pokepic_SetAnimScript(evolutionData->pokepics[0], sp18);
        Pokepic_StartAnim(evolutionData->pokepics[0], 0);
        PlayCry(evolutionData->currentSpecies, evolutionData->form);
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_PRINT_POKEMON_STOPPED_EVOLVING:
        if (Cry_IsPlaying()) {
            break;
        }
        if (sub_02017068(evolutionData->pokepicAnimMgr, 0) != TRUE) {
            break;
        }
        if (Pokepic_IsAnimActive(evolutionData->pokepics[0])) {
            break;
        }

        BufferBoxMonNickname(evolutionData->msgFormat, 0, Mon_GetBoxMon(evolutionData->pokemon));
        evolutionData->textPrinterId = Evolution_PrintString(evolutionData, msg_0197_00919); // Huh? %s stopped evolving!
        evolutionData->delayTimer = 20;
        ++evolutionData->state;
        break;
    case EVOLUTION_STATE_FADE_CANCELED_EVOLUTION:
        if (TextPrinterCheckActive(evolutionData->textPrinterId)) {
            break;
        }
        --evolutionData->delayTimer;
        if (evolutionData->delayTimer == 0) {
            PaletteData_BeginPaletteFade(evolutionData->plttData, 0xF, 0xFFFF, 1, 0, 16, RGB_BLACK);
            Pokepic_StartPaletteFadeAll(evolutionData->pokepicMgr, 0, 16, 0, RGB_BLACK);
            ++evolutionData->state;
        }
        break;
    case EVOLUTION_STATE_END_CANCELED_EVOLUTION:
        if (PaletteData_GetSelectedBuffersBitmask(evolutionData->plttData) != 0) {
            break;
        }

        evolutionData->done = 1;
        break;
    }
}

static void Evolution_ProcessEvolutionEffects(EvolutionTaskData *evolutionData) {
    int i;

    switch (evolutionData->evolutionCondition) {
    case EVO_LEVEL_NINJASK:
    case EVO_LEVEL_SHEDINJA:
        if (Bag_GetQuantity(evolutionData->bag, ITEM_POKE_BALL, evolutionData->heapId) == 0 || Party_GetCount(evolutionData->party) >= Party_GetMaxCount(evolutionData->party)) {
            break;
        }

        Pokemon *mon = AllocMonZeroed(evolutionData->heapId);
        CopyPokemonToPokemon(evolutionData->pokemon, mon);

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
        Mail *mail = Mail_New(evolutionData->heapId);
        SetMonData(mon, MON_DATA_MAIL, mail);
        Heap_Free(mail);
        SetMonData(mon, MON_DATA_BALL_CAPSULE_ID, &monData);
        BallCapsule capsule;
        MI_CpuClearFast(&capsule, sizeof(BallCapsule));
        SetMonData(mon, MON_DATA_BALL_CAPSULE, &capsule);
        UpdateMonAbility(mon);
        CalcMonLevelAndStats(mon);
        Party_AddMon(evolutionData->party, mon);
        Pokedex_SetMonCaughtFlag(evolutionData->pokedex, mon);
        GameStats_Inc(evolutionData->gameStats, GAME_STAT_UNIQUE_MONS_CAUGHT);
        GameStats_AddScore(evolutionData->gameStats, SCORE_EVENT_REGISTER_SPECIES_CAUGHT);
        Heap_Free(mon);
        Bag_TakeItem(evolutionData->bag, ITEM_POKE_BALL, 1, evolutionData->heapId);
        break;
    case EVO_TRADE_ITEM:
    case EVO_ITEM_DAY:
    case EVO_ITEM_NIGHT:
        i = ITEM_NONE;
        SetMonData(evolutionData->pokemon, MON_DATA_HELD_ITEM, &i);
        break;
    }
}

static void Evolution_InitGraphics(EvolutionTaskData *evolutionData, BgConfig *bgConfig) {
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

    int frame = Options_GetFrame(evolutionData->options);
    ReplaceTransparentTiles(bgConfig, GF_BG_LYR_MAIN_1, 0x001, 10, frame, evolutionData->heapId);

    GfGfxLoader_LoadCharData(NARC_a_1_1_5, 0, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->heapId);
    GfGfxLoader_LoadScrnData(NARC_a_1_1_5, 1, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->heapId);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_a_1_1_5, 8, evolutionData->heapId, PLTTBUF_MAIN_BG, 0x40, 0);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_graphic_gs_winframe, GetMessageBoxPaletteNARCMember(frame), evolutionData->heapId, PLTTBUF_MAIN_BG, 0x20, 0xA0);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_graphic_font, 8, evolutionData->heapId, PLTTBUF_MAIN_BG, 0x20, 0xB0);

    LoadStandardWindowTiles(evolutionData->bgConfig, GF_BG_LYR_MAIN_2, 0x001, 0, evolutionData->heapId);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_graphic_gs_winframe, GetStandardWindowPaletteNARCMember(), evolutionData->heapId, PLTTBUF_MAIN_BG, 0x20, 0x80);

    PaletteData_LoadNarc(evolutionData->plttData, NARC_a_2_3_7, 0, evolutionData->heapId, PLTTBUF_SUB_BG, 0xA0, 0);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_a_2_3_7, 15, evolutionData->heapId, PLTTBUF_SUB_BG, 0x20, 0x90);
    PaletteData_LoadNarc(evolutionData->plttData, NARC_graphic_font, 9, evolutionData->heapId, PLTTBUF_SUB_BG, 0x20, 0xF0);

    NARC *narc = NARC_New(NARC_a_2_3_7, evolutionData->heapId);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 16, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->heapId);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 17, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->heapId);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 1, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->heapId);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 10, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->heapId);
    NARC_Delete(narc);

    ToggleBgLayer(GF_BG_LYR_SUB_1, GF_PLANE_TOGGLE_OFF);
    ToggleBgLayer(GF_BG_LYR_SUB_2, GF_PLANE_TOGGLE_OFF);

    GX_SetVisibleWnd(GX_WNDMASK_W0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, NULL);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_OBJ, NULL);

    evolutionData->win0_left = 0;
    evolutionData->win0_top = 0;
    evolutionData->win0_right = 0xFF;
    evolutionData->win0_bottom = 0xA0;
    GfGfx_BothDispOn();
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, GF_PLANE_TOGGLE_ON);
    GfGfx_EngineBTogglePlanes(GX_PLANEMASK_OBJ, GF_PLANE_TOGGLE_ON);
    Main_SetVBlankIntrCB(Evolution_VBlankCallback, evolutionData);
}

static void Evolution_FreeBgs(BgConfig *bgConfig) {
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, GF_PLANE_TOGGLE_OFF);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG1, GF_PLANE_TOGGLE_OFF);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_1);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_2);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_MAIN_3);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_0);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_1);
    FreeBgTilemapBuffer(bgConfig, GF_BG_LYR_SUB_2);
}

static void Evolution_CreateSprites(EvolutionTaskData *evolutionData) {
    PokepicTemplate pokepicTemplate;

    GetPokemonSpriteCharAndPlttNarcIds(&pokepicTemplate, evolutionData->pokemon, MON_PIC_FACING_FRONT);
    evolutionData->pokepics[0] = PokepicManager_CreatePokepic(evolutionData->pokepicMgr, &pokepicTemplate, 128, 80, 0, 0, NULL, NULL);

    Pokemon *mon = AllocMonZeroed(evolutionData->heapId);
    CopyPokemonToPokemon(evolutionData->pokemon, mon);
    SetMonData(mon, MON_DATA_SPECIES, &evolutionData->targetSpecies);
    CalcMonLevelAndStats(mon);
    GetPokemonSpriteCharAndPlttNarcIds(&pokepicTemplate, mon, MON_PIC_FACING_FRONT);
    Heap_Free(mon);
    evolutionData->pokepics[1] = PokepicManager_CreatePokepic(evolutionData->pokepicMgr, &pokepicTemplate, 128, 80, 0, 0, NULL, NULL);
    Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEW, 0);
    Pokepic_SetAttr(evolutionData->pokepics[1], POKEPIC_AFFINEH, 0);
}

static void Evolution_VBlankCallback(void *cbData) {
    EvolutionTaskData *evolutionData = cbData;

    G2_SetWnd0Position(evolutionData->win0_left, evolutionData->win0_top, evolutionData->win0_right, evolutionData->win0_bottom);
    PokepicManager_HandleLoadImgAndOrPltt(evolutionData->pokepicMgr);
    if (evolutionData->yesNoMenuActive) {
        GF_ASSERT(evolutionData->spriteManager != NULL);
        SpriteSystem_DrawSprites(evolutionData->spriteManager);
        SpriteSystem_TransferOam();
    }
    GF_RunVramTransferTasks();
    PaletteData_PushTransparentBuffers(evolutionData->plttData);
    DoScheduledBgGpuUpdates(evolutionData->bgConfig);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}

static u8 Evolution_PrintString(EvolutionTaskData *evolutionData, int msgId) {
    String *string = NewString_ReadMsgData(evolutionData->msgData, msgId);
    StringExpandPlaceholders(evolutionData->msgFormat, evolutionData->strbuf, string);
    Heap_Free(string);
    FillWindowPixelBuffer(&evolutionData->msgWindows[0], 0xFF);
    return AddTextPrinterParameterized(&evolutionData->msgWindows[0], FONT_MESSAGE, evolutionData->strbuf, 0, 0, Options_GetTextFrameDelay(evolutionData->options), Evolution_TextPrinterCallback);
}

static BOOL Evolution_TextPrinterCallback(TextPrinterTemplate *template, u16 glyphId) {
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

static void Evolution_NewSummaryScreenApplicationManager(EvolutionTaskData *evolutionData) {
    evolutionData->ovyMgr_Summary = OverlayManager_New(&gOverlayTemplate_PokemonSummary, evolutionData->summaryArgs, evolutionData->heapId);
}
