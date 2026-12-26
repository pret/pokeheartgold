#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
	.include "macros.inc"
	.include "unk_020755E8.inc"
	.include "global.inc"

	.rodata

	.global _020FFEC0
_020FFEC0:
	.byte 0x01, 0x04, 0x00, 0x00
	.size _020FFEC0,.-_020FFEC0

	.global _020FFEC4
_020FFEC4:
	.short 0x0080, 0x0048
	.short 0x0080, 0x0078
	.size _020FFEC4,.-_020FFEC4

	.global _020FFECC
_020FFECC:
	.byte 0x32, 0x5C, 0x03, 0xFB
	.byte 0x63, 0x8C, 0x03, 0xFB
	.byte 0xFF, 0x00, 0x00, 0x00
	.size _020FFECC,.-_020FFECC

	.global _020FFED8
_020FFED8:
	.byte 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00
	.size _020FFED8,.-_020FFED8

	.global _020FFEE8
_020FFEE8:
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x40, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00
	.size _020FFEE8,.-_020FFEE8

	.global _020FFEFC
_020FFEFC:
	.byte 0x01, 0x00, 0x00, 0x00
	.byte 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00
	.size _020FFEFC,.-_020FFEFC

	.global _020FFF14
_020FFF14:
	.byte 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x20, 0x00, 0x00, 0x00
	.size _020FFF14,.-_020FFF14

	.global _020FFF34
_020FFF34:
	.byte 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00
	.size _020FFF34,.-_020FFF34

	.global _020FFF5C
_020FFF5C:
	.short 0, 0, 0, 0
	.word 0, 0xFFFF, 2
	.word 0, 0, 0, 0, 0, 0
	.word 0, 0
	.size _020FFF5C,.-_020FFF5C

	.global _020FFF90
_020FFF90:
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x02, 0x03
	.byte 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x06, 0x04, 0x00, 0x03, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00
	.size _020FFF90,.-_020FFF90

	.global _020FFFE4
_020FFFE4:
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x0E, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x01, 0x00, 0x0D, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x0C, 0x00
	.byte 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
	.size _020FFFE4,.-_020FFFE4

	.text

	.extern sub_02075630
	.extern sub_02075770
	.extern sub_0207584C
	.extern sub_02075A04

	thumb_func_start sub_020771A0
sub_020771A0: ; 0x020771A0
	push {r4, lr}
	add r4, r0, #0
	mov r0, #1
	mov r1, #0
	bl GfGfx_EngineATogglePlanes
	mov r0, #2
	mov r1, #0
	bl GfGfx_EngineATogglePlanes
	add r0, r4, #0
	mov r1, #1
	bl FreeBgTilemapBuffer
	add r0, r4, #0
	mov r1, #2
	bl FreeBgTilemapBuffer
	add r0, r4, #0
	mov r1, #3
	bl FreeBgTilemapBuffer
	add r0, r4, #0
	mov r1, #4
	bl FreeBgTilemapBuffer
	add r0, r4, #0
	mov r1, #5
	bl FreeBgTilemapBuffer
	add r0, r4, #0
	mov r1, #6
	bl FreeBgTilemapBuffer
	pop {r4, pc}
	.balign 4, 0
	thumb_func_end sub_020771A0

	thumb_func_start sub_020771E8
sub_020771E8: ; 0x020771E8
	push {r3, r4, r5, lr}
	sub sp, #0x20
	add r4, r0, #0
	ldr r1, [r4, #0x28]
	add r0, sp, #0x10
	mov r2, #2
	bl GetPokemonSpriteCharAndPlttNarcIds
	mov r0, #0
	str r0, [sp]
	str r0, [sp, #4]
	str r0, [sp, #8]
	str r0, [sp, #0xc]
	ldr r0, [r4, #0x18]
	add r1, sp, #0x10
	mov r2, #0x80
	mov r3, #0x50
	bl PokepicManager_CreatePokepic
	str r0, [r4, #0x1c]
	ldr r0, [r4, #0x5c]
	bl AllocMonZeroed
	add r5, r0, #0
	ldr r0, [r4, #0x28]
	add r1, r5, #0
	bl CopyPokemonToPokemon
	add r2, r4, #0
	add r0, r5, #0
	mov r1, #5
	add r2, #0x62
	bl SetMonData
	add r0, r5, #0
	bl CalcMonLevelAndStats
	add r0, sp, #0x10
	add r1, r5, #0
	mov r2, #2
	bl GetPokemonSpriteCharAndPlttNarcIds
	add r0, r5, #0
	bl Heap_Free
	mov r0, #0
	str r0, [sp]
	str r0, [sp, #4]
	str r0, [sp, #8]
	str r0, [sp, #0xc]
	ldr r0, [r4, #0x18]
	add r1, sp, #0x10
	mov r2, #0x80
	mov r3, #0x50
	bl PokepicManager_CreatePokepic
	str r0, [r4, #0x20]
	mov r1, #0xc
	mov r2, #0
	bl Pokepic_SetAttr
	ldr r0, [r4, #0x20]
	mov r1, #0xd
	mov r2, #0
	bl Pokepic_SetAttr
	add sp, #0x20
	pop {r3, r4, r5, pc}
	thumb_func_end sub_020771E8

	thumb_func_start sub_02077270
sub_02077270: ; 0x02077270
	push {r3, r4, r5, lr}
	add r4, r0, #0
	add r0, #0x75
	ldrb r2, [r0]
	add r0, r4, #0
	add r0, #0x73
	ldrb r1, [r0]
	add r0, r4, #0
	add r0, #0x72
	ldrb r0, [r0]
	mov r3, #0xff
	lsl r3, r3, #8
	lsl r0, r0, #8
	add r5, r0, #0
	add r0, r4, #0
	add r0, #0x74
	lsl r1, r1, #8
	and r1, r3
	ldrb r0, [r0]
	and r5, r3
	orr r1, r2
	orr r5, r0
	ldr r0, _020772EC ; =0x04000040
	strh r5, [r0]
	strh r1, [r0, #4]
	ldr r0, [r4, #0x18]
	bl PokepicManager_HandleLoadImgAndOrPltt
	add r0, r4, #0
	add r0, #0xb8
	ldr r0, [r0]
	cmp r0, #0
	beq _020772CE
	add r0, r4, #0
	add r0, #0xb0
	ldr r0, [r0]
	cmp r0, #0
	bne _020772C0
	bl GF_AssertFail
_020772C0:
	add r0, r4, #0
	add r0, #0xb0
	ldr r0, [r0]
	bl SpriteSystem_DrawSprites
	bl SpriteSystem_TransferOam
_020772CE:
	bl GF_RunVramTransferTasks
	ldr r0, [r4, #0x14]
	bl PaletteData_PushTransparentBuffers
	ldr r0, [r4]
	bl DoScheduledBgGpuUpdates
	ldr r3, _020772F0 ; =OS_IRQTable
	ldr r1, _020772F4 ; =0x00003FF8
	mov r0, #1
	ldr r2, [r3, r1]
	orr r0, r2
	str r0, [r3, r1]
	pop {r3, r4, r5, pc}
	.balign 4, 0
_020772EC: .word 0x04000040
_020772F0: .word OS_IRQTable
_020772F4: .word 0x00003FF8
	thumb_func_end sub_02077270

	thumb_func_start sub_020772F8
sub_020772F8: ; 0x020772F8
	push {r4, r5, lr}
	sub sp, #0xc
	add r4, r0, #0
	ldr r0, [r4, #8]
	bl NewString_ReadMsgData
	add r5, r0, #0
	ldr r0, [r4, #0xc]
	ldr r1, [r4, #0x10]
	add r2, r5, #0
	bl StringExpandPlaceholders
	add r0, r5, #0
	bl Heap_Free
	ldr r0, [r4, #4]
	mov r1, #0xff
	bl FillWindowPixelBuffer
	ldr r0, [r4, #0x2c]
	bl Options_GetTextFrameDelay
	mov r3, #0
	str r3, [sp]
	str r0, [sp, #4]
	ldr r0, _0207733C ; =sub_02077340
	mov r1, #1
	str r0, [sp, #8]
	ldr r0, [r4, #4]
	ldr r2, [r4, #0x10]
	bl AddTextPrinterParameterized
	add sp, #0xc
	pop {r4, r5, pc}
	.balign 4, 0
_0207733C: .word sub_02077340
	thumb_func_end sub_020772F8

	thumb_func_start sub_02077340
sub_02077340: ; 0x02077340
	push {r4, lr}
	mov r4, #0
	cmp r1, #5
	bhi _02077388
	add r0, r1, r1
	add r0, pc
	ldrh r0, [r0, #6]
	lsl r0, r0, #0x10
	asr r0, r0, #0x10
	add pc, r0
_02077354: ; jump table
	.short _02077388 - _02077354 - 2 ; case 0
	.short _02077360 - _02077354 - 2 ; case 1
	.short _02077368 - _02077354 - 2 ; case 2
	.short _02077370 - _02077354 - 2 ; case 3
	.short _02077378 - _02077354 - 2 ; case 4
	.short _02077380 - _02077354 - 2 ; case 5
_02077360:
	bl GF_IsAnySEPlaying
	add r4, r0, #0
	b _02077388
_02077368:
	bl IsFanfarePlaying
	add r4, r0, #0
	b _02077388
_02077370:
	ldr r0, _0207738C ; =0x000004A4
	bl PlayFanfare
	b _02077388
_02077378:
	ldr r0, _02077390 ; =0x000005E6
	bl PlaySE
	b _02077388
_02077380:
	mov r0, #0x4a
	lsl r0, r0, #4
	bl PlayFanfare
_02077388:
	add r0, r4, #0
	pop {r4, pc}
	.balign 4, 0
_0207738C: .word 0x000004A4
_02077390: .word 0x000005E6
	thumb_func_end sub_02077340

	thumb_func_start sub_02077394
sub_02077394: ; 0x02077394
	push {r4, lr}
	add r4, r0, #0
	ldr r0, _020773A8 ; =gOverlayTemplate_PokemonSummary
	ldr r1, [r4, #0x3c]
	ldr r2, [r4, #0x5c]
	bl OverlayManager_New
	str r0, [r4, #0x38]
	pop {r4, pc}
	nop
_020773A8: .word gOverlayTemplate_PokemonSummary
	thumb_func_end sub_02077394
