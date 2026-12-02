#include "unk_0202DB34.h"

struct GlobalTrade {
    Pokemon storedPokemon;
    u16 pokemonListed;
    u16 neverSet_EE;
    u32 depositTradeDatestamp;
    u32 searchTradeDatestamp;
}; // size: 0xF8

GlobalTrade *Save_GlobalTrade_Get(SaveData *saveData) {
    return SaveArray_Get(saveData, SAVE_UNK_22);
}

u32 Save_GlobalTrade_sizeof(void) {
    return sizeof(GlobalTrade);
}

void Save_GlobalTrade_Init(GlobalTrade *gtsSaveData) {
    MI_CpuClearFast(gtsSaveData, sizeof(GlobalTrade));
}

u16 GlobalTrade_IsPokemonListed(const GlobalTrade *gtsSaveData) {
    return gtsSaveData->pokemonListed;
}

void GlobalTrade_SetPokemonListed(GlobalTrade *gtsSaveData, u16 flag) {
    gtsSaveData->pokemonListed = flag;
}

void GlobalTrade_CopyFromStoredPokemon(const GlobalTrade *gtsSaveData, Pokemon *pokemon) {
    MI_CpuCopyFast(&gtsSaveData->storedPokemon, pokemon, sizeof(Pokemon));
}

void GlobalTrade_CopyToStoredPokemon(GlobalTrade *gtsSaveData, const Pokemon *pokemon) {
    MI_CpuCopyFast(pokemon, &gtsSaveData->storedPokemon, sizeof(Pokemon));
}

u32 GlobalTrade_GetDepositTradeDatestamp(const GlobalTrade *gtsSaveData) {
    return gtsSaveData->depositTradeDatestamp;
}

void GlobalTrade_SetDepositTradeDatestamp(GlobalTrade *gtsSaveData, u32 datetime) {
    gtsSaveData->depositTradeDatestamp = datetime;
}

u32 GlobalTrade_GetSearchTradeDatestamp(const GlobalTrade *gtsSaveData) {
    return gtsSaveData->searchTradeDatestamp;
}

void GlobalTrade_SetSearchTradeDatestamp(GlobalTrade *gtsSaveData, u32 datetime) {
    gtsSaveData->searchTradeDatestamp = datetime;
}

u16 GlobalTrade_GetUnusedInt(const GlobalTrade *gtsSaveData) {
    return gtsSaveData->neverSet_EE;
}

// unused and dead-stripped but presumably exists
void GlobalTrade_SetUnusedInt(GlobalTrade *gtsSaveData, u16 a1) {
    gtsSaveData->neverSet_EE = a1;
}
