#include "constants/scrcmd.h"
#include "fielddata/script/scr_seq/event_R16R0301.h"
#include "msgdata/msg/msg_0003_EVERYWHERE.h"
#include "macros/script.inc"


	ScrDef scr_seq_R16R0301_000
	ScrDefEnd

scr_seq_R16R0301_000:
	ClearFlag FLAG_ON_CYCLING_ROAD
	End

_000C:
	End

	.balign 4, 0
