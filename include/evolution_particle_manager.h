#ifndef POKEHEARTGOLD_EVOLUTION_PARTICLE_MANAGER_H
#define POKEHEARTGOLD_EVOLUTION_PARTICLE_MANAGER_H

#include "gf_3d_vramman.h"
#include "particle_system.h"

typedef struct EvolutionParticleManagerTemplate {
    enum HeapID heapId;
    int fileId;
} EvolutionParticleManagerTemplate;

typedef struct EvolutionParticleManager {
    EvolutionParticleManagerTemplate tmplate;
    u8 filler_08[4];
    ParticleSystem *particleSystem;
} EvolutionParticleManager;

void EvolutionParticleManager_Disable2DEnginePlanes(void);
void EvolutionParticleManager_SetG2BlendAlpha(void);
GF3DVramMan *EvolutionParticleManager_Create3DVramMan(enum HeapID heapId);
void EvolutionParticleManager_AllocGfdSpace(void);
void sub_020774E0(void);
EvolutionParticleManager *EvolutionParticleManager_Create(const EvolutionParticleManagerTemplate *tmplate);
void EvolutionParticleManager_EmitParticle(EvolutionParticleManager *particleManager, int res_no);
BOOL EvolutionParticleManager_IsEmittingParticles(EvolutionParticleManager *particleManager);
void EvolutionParticleManager_Free(EvolutionParticleManager *particleManager);

#endif // POKEHEARTGOLD_EVOLUTION_PARTICLE_MANAGER_H
