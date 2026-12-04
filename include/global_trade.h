#ifndef POKEHEARTGOLD_UNK_0202DB34_H
#define POKEHEARTGOLD_UNK_0202DB34_H

#include "pokemon_types_def.h"
#include "save.h"

typedef struct GlobalTrade GlobalTrade;

GlobalTrade *Save_GlobalTrade_Get(SaveData *saveData);
u32 Save_GlobalTrade_sizeof(void);
void Save_GlobalTrade_Init(GlobalTrade *gtsSaveData);
u16 GlobalTrade_IsPokemonListed(const GlobalTrade *gtsSaveData);
void GlobalTrade_SetPokemonListed(GlobalTrade *gtsSaveData, u16 flag);
void GlobalTrade_CopyFromStoredPokemon(const GlobalTrade *gtsSaveData, Pokemon *pokemon);
void GlobalTrade_CopyToStoredPokemon(GlobalTrade *gtsSaveData, const Pokemon *pokemon);
u32 GlobalTrade_GetDepositTradeDatestamp(const GlobalTrade *gtsSaveData);
void GlobalTrade_SetDepositTradeDatestamp(GlobalTrade *gtsSaveData, u32 datetime);
u32 GlobalTrade_GetSearchTradeDatestamp(const GlobalTrade *gtsSaveData);
void GlobalTrade_SetSearchTradeDatestamp(GlobalTrade *gtsSaveData, u32 datetime);
u16 GlobalTrade_GetUnusedInt(const GlobalTrade *gtsSaveData);
void GlobalTrade_SetUnusedInt(GlobalTrade *gtsSaveData, u16 a1);

#endif // POKEHEARTGOLD_UNK_0202DB34_H
