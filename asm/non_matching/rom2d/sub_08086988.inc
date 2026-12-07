	.syntax unified
sub_08086988:
	push {r4, r5, lr}
	adds r4, r0, #0
	bl get__16ObjEngineManager
	adds r5, r0, #0
	ldr r0, [r4, #0x1c]
	adds r0, #0x90
	movs r2, #0
	ldrsh r1, [r0, r2]
	adds r4, r4, r1
	ldr r1, [r0, #4]
	adds r0, r4, #0
	bl _call_via_r1
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	bl sub_08036E90
	adds r2, r0, #0
	adds r0, r5, #0
	movs r1, #1
	bl addPalettes__9ObjEngineiPC11PaletteBank
	pop {r4, r5}
	pop {r1}
	bx r1
	.syntax divided
