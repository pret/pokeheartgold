#include "sys_flags.h"

#include "global.h"

#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/sndseq.h"

struct MusicOverride {
    u16 map;
    u16 flag;
    u16 seq;
};

static const struct MusicOverride sMusicOverrideMap[] = {
    { MAP_NATIONAL_PARK,                                FLAG_SYS_BUG_CONTEST_ACTIVE,         SEQ_GS_TAIKAIMAE_D5 },
    { MAP_ROUTE_35_NATIONAL_PARK_POKEATHALON_GATEHOUSE, FLAG_SYS_BUG_CONTEST_ACTIVE,         SEQ_GS_TAIKAIMAE    },
    { MAP_ROUTE_36_NATIONAL_PARK_GATEHOUSE,             FLAG_SYS_BUG_CONTEST_ACTIVE,         SEQ_GS_TAIKAIMAE    },
    { MAP_CERULEAN_GYM,                                 FLAG_SYS_CERULEAN_GYM_ROCKET_ACTIVE, SEQ_GS_EYE_ROCKET   },
    { MAP_ROUTE_24,                                     FLAG_SYS_ROUTE_24_ROCKET_ACTIVE,     SEQ_GS_EYE_ROCKET   },
    { MAP_PAL_PARK,                                     FLAG_SYS_CATCHING_SHOW_ACTIVE,       SEQ_GS_SAFARI_FIELD },
    { MAP_GOLDENROD_RADIO_TOWER_1F,                     FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_2F,                     FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_3F,                     FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_4F,                     FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_5F,                     FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_OBSERVATION_DECK,       FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
    { MAP_GOLDENROD_RADIO_TOWER_ELEVATOR,               FLAG_SYS_ROCKET_TAKEOVER_ACTIVE,     SEQ_GS_SENKYO       },
};

void SetScriptFlag(SaveVarsFlags *state, u16 flag_id) {
    Save_VarsFlags_SetFlagInArray(state, flag_id);
}

void ClearScriptFlag(SaveVarsFlags *state, u16 flag_id) {
    Save_VarsFlags_ClearFlagInArray(state, flag_id);
}

BOOL CheckScriptFlag(SaveVarsFlags *state, u16 flag_id) {
    return Save_VarsFlags_CheckFlagInArray(state, flag_id);
}

BOOL FlagAction(SaveVarsFlags *state, u32 action, u32 flag_id) {
    switch (action) {
    case FLAG_ACTION_SET:
        SetScriptFlag(state, flag_id);
        break;
    case FLAG_ACTION_CLEAR:
        ClearScriptFlag(state, flag_id);
        break;
    case FLAG_ACTION_CHECK:
        return CheckScriptFlag(state, flag_id);
    default:
        GF_ASSERT(FALSE);
    }

    return FALSE;
}

void SetFlag960(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_UNK_960);
}

BOOL CheckFlag960(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_UNK_960);
}

void SetGameClearFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_GAME_CLEAR);
}

BOOL CheckGameClearFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_GAME_CLEAR);
}

void Save_VarsFlags_SetHaveFollowerFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_HAVE_FOLLOWER);
}

void Save_VarsFlags_ClearHaveFollowerFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_HAVE_FOLLOWER);
}

BOOL Save_VarsFlags_CheckHaveFollower(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_HAVE_FOLLOWER);
}

void Save_VarsFlags_SetGotShinyLeafFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_GOT_SHINY_LEAF);
}

void Save_VarsFlags_SetStepTakenFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_STEP_TAKEN);
}

void Save_VarsFlags_ClearStepTakenFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_STEP_TAKEN);
}

BOOL Save_VarsFlags_CheckStepTakenFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_STEP_TAKEN);
}

void Save_VarsFlags_SetRocketCostumeFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_ROCKET_COSTUME);
}

void Save_VarsFlags_ClearRocketCostumeFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_ROCKET_COSTUME);
}

BOOL Save_VarsFlags_CheckRocketCostumeFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_ROCKET_COSTUME);
}

BOOL EventFlagCheck_RematchGroup(SaveVarsFlags *state, u16 flag_id) {
    return CheckScriptFlag(state, FLAG_SYS_REMATCH_GROUP_UNLOCKED_0 + flag_id);
}

void Save_VarsFlags_SetAlphPuzzleFlag(SaveVarsFlags *state, u8 flag) {
    switch (flag) {
    case 0:
        SetScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_KABUTO);
        return;
    case 1:
        SetScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_AERODACTYL);
        return;
    case 2:
        SetScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_OMANYTE);
        return;
    case 3:
        SetScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_HO_OH);
        return;
    }
}

BOOL Save_VarsFlags_CheckAlphPuzzleFlag(SaveVarsFlags *state, int flag) {
    BOOL ret = FALSE;

    switch (flag) {
    case 0:
        ret = CheckScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_KABUTO);
        break;
    case 1:
        ret = CheckScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_AERODACTYL);
        break;
    case 2:
        ret = CheckScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_OMANYTE);
        break;
    case 3:
        ret = CheckScriptFlag(state, FLAG_SYS_ALPH_PUZZLE_HO_OH);
        break;
    }

    return ret;
}

void Save_VarsFlags_MomsSavingsFlagAction(SaveVarsFlags *state, BOOL set) {
    if (set) {
        SetScriptFlag(state, FLAG_SYS_MOMS_SAVINGS);
    } else {
        ClearScriptFlag(state, FLAG_SYS_MOMS_SAVINGS);
    }
}

BOOL Save_VarsFlags_MomsSavingsFlagCheck(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_MOMS_SAVINGS);
}

u16 GetOverriddenMapMusic(SaveVarsFlags *state, u32 map_no) {
    for (u32 i = 0; i < NELEMS(sMusicOverrideMap); i++) {
        if (map_no == sMusicOverrideMap[i].map && CheckScriptFlag(state, sMusicOverrideMap[i].flag)) {
            return sMusicOverrideMap[i].seq;
        }
    }

    return 0;
}

void Save_VarsFlags_SetCommErrorFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_IS_COMM_ERROR);
}

void Save_VarsFlags_ClearCommErrorFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_IS_COMM_ERROR);
}

BOOL Save_VarsFlags_CheckCommErrorFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_IS_COMM_ERROR);
}

BOOL CheckMetBill(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_MET_BILL);
}

void SetFlag975(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_BATTLE_TOWER);
}

void ClearFlag975(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_BATTLE_TOWER);
}

void Save_VarsFlags_SetSafariSysFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_SAFARI);
}

void Save_VarsFlags_ClearSafariSysFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_SAFARI);
}

BOOL Save_VarsFlags_CheckSafariSysFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_SAFARI);
}

BOOL Save_VarsFlags_CheckBugContestFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_BUG_CONTEST_ACTIVE_2);
}

void Save_VarsFlags_SetPalParkSysFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_PAL_PARK);
}

void Save_VarsFlags_ClearPalParkSysFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_PAL_PARK);
}

BOOL Save_VarsFlags_CheckPalParkSysFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_PAL_PARK);
}

void ClearFlag972(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_UNK_972);
}

BOOL StrengthFlagAction(SaveVarsFlags *state, u32 action) {
    return FlagAction(state, action, FLAG_SYS_STRENGTH_ACTIVE);
}

void SysFlagFlashSet(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_FLASH);
}

void SysFlagFlashClear(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_FLASH);
}

BOOL SysFlagFlashCheck(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_FLASH);
}

void SysFlagDefogSet(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_DEFOG);
}

void SysFlagDefogClear(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_DEFOG);
}

BOOL SysFlagDefogCheck(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_DEFOG);
}

BOOL Save_VarsFlags_FlypointFlagAction(SaveVarsFlags *state, u32 action, u32 flypoint_flag_no) {
    GF_ASSERT(flypoint_flag_no < 38);
    return FlagAction(state, action, FLAG_SYS_FLYPOINT_PALLET + flypoint_flag_no);
}

void SetFlag970(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_UNK_970);
}

BOOL CheckGotStarter(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_GOT_STARTER);
}

BOOL CheckGotPokegear(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_GOT_POKEGEAR);
}

BOOL CheckGotPokedex(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_GOT_POKEDEX);
}

BOOL CheckGotMenuIconI(SaveVarsFlags *state, s32 icon_idx) {
    GF_ASSERT(icon_idx < 4);
    return CheckScriptFlag(state, FLAG_GOT_BAG + icon_idx);
}

BOOL CheckFlag96A(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_HEALED_AMPHAROS);
}

BOOL sub_020669B4(SaveVarsFlags *state, u32 a1) {
    if (a1 > 2) {
        return FALSE;
    }

    return CheckScriptFlag(state, FLAG_SYS_BEAT_ELECTRODE_1 + a1);
}

BOOL CheckDisabledCianwoodWaterfall(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_CIANWOOD_WATERFALL_DISABLE);
}

BOOL CheckSolvedLtSurgeGym(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_SOLVED_LT_SURGE_GYM);
}

BOOL CheckFlag982(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_POKEATHLON_AVAILABLE);
}

BOOL CheckUnlockedPokeBallsInMarts(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_WATCHED_CATCHING_TUTORIAL);
}

BOOL CheckFlag997(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_GOT_APRIBLENDER);
}

void Save_SetSuppressSurfMusicSysFlag(SaveVarsFlags *state) {
    SetScriptFlag(state, FLAG_SYS_SUPPRESS_SURF_MUSIC);
}

void Save_ClearSuppressSurfMusicSysFlag(SaveVarsFlags *state) {
    ClearScriptFlag(state, FLAG_SYS_SUPPRESS_SURF_MUSIC);
}

BOOL Save_CheckSuppressSurfMusicSysFlag(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SYS_SUPPRESS_SURF_MUSIC);
}

BOOL CheckBattledSnorlax(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_SNORLAX_MEET);
}

BOOL CheckRocketHideoutCleared(SaveVarsFlags *state) {
    return CheckScriptFlag(state, FLAG_ROCKET_HIDEOUT_CLEARED);
}

void ChangeFlag99D(SaveVarsFlags *state, BOOL set) {
    if (set) {
        SetScriptFlag(state, FLAG_SYS_QUEUED_SAFARI_AREA_SWAP);
    } else {
        ClearScriptFlag(state, FLAG_SYS_QUEUED_SAFARI_AREA_SWAP);
    }
}
