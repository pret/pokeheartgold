#include "constants/scrcmd.h"
#include "fielddata/script/scr_seq/event_R16.h"
#include "msgdata/msg/msg_0354_R16.h"
#include "macros/script.inc"


	ScrDef scr_seq_R16_000
	ScrDef scr_seq_R16_001
	ScrDefEnd

scr_seq_R16_000:
	SetBikeStateLock 1
	SetFlag FLAG_ON_CYCLING_ROAD
	End

scr_seq_R16_001:
	TrainerTipsEx SIGNPOST_TYPE_LANDMARK, msg_0354_R16_00000
	End
	.balign 4, 0
