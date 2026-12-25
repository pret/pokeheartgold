#include "constants/sndseq.h"
#include "constants/moves.h"
#include "constants/std_script.h"
#include "constants/species.h"
#include "constants/sprites.h"
#include "constants/maps.h"
#include "constants/mmodel.h"
#include "constants/items.h"
#include "msgdata/msg/msg_0096_D31R0201.h"
#include "msgdata/msg/msg_0066_D23R0102.h"
	.include "macros.inc"
	.include "overlay_01_021EA8E0.inc"
	.include "global.inc"

	.text

	thumb_func_start ModelAttributes_SetLightVector
ModelAttributes_SetLightVector: ; 0x021EAAB8
	push {r4, r5, r6, lr}
	add r5, r0, #0
	mov r0, #6
	add r4, r1, #0
	mul r4, r0
	strh r2, [r5, r4]
	add r2, r5, #2
	strh r3, [r2, r4]
	add r6, sp, #0
	mov r0, #0x10
	ldrsh r0, [r6, r0]
	add r3, r5, #4
	strh r0, [r3, r4]
	add r0, r1, #0
	ldrsh r1, [r5, r4]
	ldrsh r2, [r2, r4]
	ldrsh r3, [r3, r4]
	bl NNS_G3dGlbLightVector
	pop {r4, r5, r6, pc}
	thumb_func_end ModelAttributes_SetLightVector

	thumb_func_start ModelAttributes_SetLightColor
ModelAttributes_SetLightColor: ; 0x021EAAE0
	push {r4, lr}
	add r4, r0, #0
	add r4, #0x18
	lsl r3, r1, #1
	strh r2, [r4, r3]
	add r0, r1, #0
	ldrh r1, [r4, r3]
	bl NNS_G3dGlbLightColor
	pop {r4, pc}
	thumb_func_end ModelAttributes_SetLightColor

	thumb_func_start ModelAttributes_SetDiffuseReflection
ModelAttributes_SetDiffuseReflection: ; 0x021EAAF4
	push {r3, lr}
	strh r1, [r0, #0x20]
	str r2, [r0, #0x28]
	cmp r3, #1
	bne _021EAB06
	mov r1, #1
	lsl r1, r1, #8
	bl ModelAttributes_ApplyGlobal
_021EAB06:
	pop {r3, pc}
	thumb_func_end ModelAttributes_SetDiffuseReflection

	thumb_func_start ModelAttributes_SetAmbientReflection
ModelAttributes_SetAmbientReflection: ; 0x021EAB08
	push {r3, lr}
	strh r1, [r0, #0x22]
	cmp r2, #1
	bne _021EAB18
	mov r1, #2
	lsl r1, r1, #8
	bl ModelAttributes_ApplyGlobal
_021EAB18:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetAmbientReflection

	thumb_func_start ModelAttributes_SetSpecularReflection
ModelAttributes_SetSpecularReflection: ; 0x021EAB1C
	push {r3, lr}
	strh r1, [r0, #0x24]
	str r2, [r0, #0x2c]
	cmp r3, #1
	bne _021EAB2E
	mov r1, #1
	lsl r1, r1, #0xa
	bl ModelAttributes_ApplyGlobal
_021EAB2E:
	pop {r3, pc}
	thumb_func_end ModelAttributes_SetSpecularReflection

	thumb_func_start ModelAttributes_SetEmissionColor
ModelAttributes_SetEmissionColor: ; 0x021EAB30
	push {r3, lr}
	strh r1, [r0, #0x26]
	cmp r2, #1
	bne _021EAB40
	mov r1, #2
	lsl r1, r1, #0xa
	bl ModelAttributes_ApplyGlobal
_021EAB40:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetEmissionColor

	thumb_func_start ModelAttributes_SetPolygonMode
ModelAttributes_SetPolygonMode: ; 0x021EAB44
	push {r3, lr}
	str r1, [r0, #0x34]
	cmp r2, #1
	bne _021EAB54
	mov r1, #2
	lsl r1, r1, #0xc
	bl ModelAttributes_ApplyGlobal
_021EAB54:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetPolygonMode

	thumb_func_start ModelAttributes_SetCullMode
ModelAttributes_SetCullMode: ; 0x021EAB58
	push {r3, lr}
	str r1, [r0, #0x38]
	cmp r2, #1
	bne _021EAB68
	mov r1, #1
	lsl r1, r1, #0xe
	bl ModelAttributes_ApplyGlobal
_021EAB68:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetCullMode

	thumb_func_start ModelAttributes_SetAlpha
ModelAttributes_SetAlpha: ; 0x021EAB6C
	push {r3, lr}
	str r1, [r0, #0x40]
	cmp r2, #1
	bne _021EAB7C
	mov r1, #1
	lsl r1, r1, #0x10
	bl ModelAttributes_ApplyGlobal
_021EAB7C:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetAlpha

	thumb_func_start ModelAttributes_SetMiscAttrEnabled
ModelAttributes_SetMiscAttrEnabled: ; 0x021EAB80
	push {r3, lr}
	cmp r2, #1
	ldr r2, [r0, #0x44]
	bne _021EAB8E
	tst r2, r1
	beq _021EAB92
	pop {r3, pc}
_021EAB8E:
	tst r2, r1
	beq _021EABA4
_021EAB92:
	ldr r2, [r0, #0x44]
	eor r1, r2
	str r1, [r0, #0x44]
	cmp r3, #1
	bne _021EABA4
	mov r1, #1
	lsl r1, r1, #0xc
	bl ModelAttributes_ApplyGlobal
_021EABA4:
	pop {r3, pc}
	.balign 4, 0
	thumb_func_end ModelAttributes_SetMiscAttrEnabled
