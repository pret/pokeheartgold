#ifndef POKEHEARTGOLD_UNK_02062108_H
#define POKEHEARTGOLD_UNK_02062108_H

#include "constants/movements.h"

#include "field_system.h"

typedef struct MovementScriptCommand {
    u16 command;
    u16 length;
} MovementScriptCommand;

typedef struct EventObjectMovementMan EventObjectMovementMan;

EventObjectMovementMan *EventObjectMovementMan_Create(LocalMapObject *object, const MovementScriptCommand *data);
BOOL EventObjectMovementMan_IsFinish(EventObjectMovementMan *movementMan);
void EventObjectMovementMan_Delete(EventObjectMovementMan *movementMan);
BOOL MapObject_AreBitsSetForMovementScriptInit(LocalMapObject *obj);
BOOL MapObject_ClearHeldMovementIfActive(LocalMapObject *obj);
void MapObject_ClearHeldMovement(LocalMapObject *obj);
void MapObject_SetHeldMovement(LocalMapObject *object, u32 movement);
void MapObject_ForceSetHeldMovement(LocalMapObject *object, u32 movement);
BOOL MapObject_IsMovementPaused(LocalMapObject *object);
int MovementCommand_TurnCommandTowardsDirection(int direction, int movementAction);
BOOL Movement_IsJumpFar(u32 movement);
u32 GetWalkSlowMovementInDirection(u32 direction);
BOOL sub_02062428(LocalMapObject *object);

#endif // POKEHEARTGOLD_UNK_02062108_H
