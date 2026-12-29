#include "constants/scrcmd.h"
#include "fielddata/script/scr_seq/event_R27.h"
#include "msgdata/msg/msg_0369_R27.h"
#include "macros/script.inc"


	ScrDef scr_seq_R27_000
	ScrDef scr_seq_R27_001
	ScrDef scr_seq_R27_002
	ScrDef scr_seq_R27_003
	ScrDef scr_seq_R27_004
	ScrDefEnd

scr_seq_R27_003:
	GoToIfSet FLAG_FIRST_TIME_ARRIVED_AT_VERMILION, _0026
	ScrCmd_804 1
	End

_0026:
	End

scr_seq_R27_000:
	SimpleNPCMsg msg_0369_R27_00001
	End

scr_seq_R27_001:
	ScrCmd_609
	LockAll
	ApplyMovement obj_R27_gsbigman, _00A8
	WaitMovement
	NPCMsg msg_0369_R27_00000
	CloseMsg
	GetPlayerCoords VAR_TEMP_x4000, VAR_TEMP_x4001
	Compare VAR_TEMP_x4001, 402
	GoToIfNe _006F
	ApplyMovement obj_R27_gsbigman, _00C4
	GoTo _0092

_006F:
	Compare VAR_TEMP_x4001, 403
	GoToIfNe _008A
	ApplyMovement obj_R27_gsbigman, _00B0
	GoTo _0092

_008A:
	ApplyMovement obj_R27_gsbigman, _00B8
_0092:
	WaitMovement
	NPCMsg msg_0369_R27_00001
	WaitButton
	CloseMsg
	ReleaseAll
	SetVar VAR_UNK_408A, 1
	End

	.balign 4, 0
_00A8:
	EmoteExclamationMark
	EndMovement

	.balign 4, 0
_00B0:
	WalkNormalWest 4
	EndMovement

	.balign 4, 0
_00B8:
	WalkNormalSouth
	WalkNormalWest 4
	EndMovement

	.balign 4, 0
_00C4:
	WalkNormalNorth
	WalkNormalWest 4
	EndMovement

scr_seq_R27_002:
	TrainerTipsEx SIGNPOST_TYPE_LANDMARK, msg_0369_R27_00002
	End

scr_seq_R27_004:
	DirectionSignpostEx SIGNPOST_TYPE_ARROW, 5, msg_0369_R27_00003
	End
	.balign 4, 0
