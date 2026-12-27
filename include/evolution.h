#ifndef POKEHEARTGOLD_EVOLUTION_H
#define POKEHEARTGOLD_EVOLUTION_H

#include "bag_types_def.h"
#include "game_stats.h"
#include "heap.h"
#include "party.h"
#include "pokedex.h"
#include "pokemon.h"

typedef enum EvolutionFlags {
    EVO_FLAG_CAN_CANCEL_F = 0,
    EVO_FLAG_PRINT_WHAT_F,
    EVO_FLAG_UNK_2_F,

    EVO_FLAG_NONE = 0,
    EVO_FLAG_CAN_CANCEL = (1 << EVO_FLAG_CAN_CANCEL_F),
    EVO_FLAG_PRINT_WHAT = (1 << EVO_FLAG_PRINT_WHAT_F),
    EVO_FLAG_UNK_2 = (1 << EVO_FLAG_UNK_2_F),
} EvolutionFlags;

// This file is related to handling evolutions of Pokemon
typedef struct EvolutionTaskData EvolutionTaskData;

EvolutionTaskData *Evolution_Begin(Party *party, Pokemon *mon, int species, Options *options, u32 a4, Pokedex *dex, Bag *bag, GameStats *stats, u32 evolutionCondition, u32 flags, enum HeapID heapID);
BOOL Evolution_IsDone(EvolutionTaskData *evolutionData);
void Evolution_Free(EvolutionTaskData *evolutionData);

#endif // POKEHEARTGOLD_EVOLUTION_H
