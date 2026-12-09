	.syntax unified
sub_08071A78:
	push {r4, r5, r6, lr}
	adds r4, r0, #0
	bl get__17ObjPltPoolManager
	adds r6, r0, #0
	adds r4, #0x58
	adds r0, r4, #0
	bl block__9CCLHandle
	adds r5, r0, #0
	adds r0, r6, #0
	adds r1, r5, #0
	bl acquire__10ObjPltPooli
	lsls r0, r0, #0x10
	lsrs r4, r0, #0x10
	ldr r0, _08071AC0
	cmp r4, r0
	bne _08071AB8
	bl get__16ObjEngineManager
	movs r1, #1
	adds r2, r5, #0
	bl addPalettes__9ObjEngineiPC11PaletteBank
	lsls r0, r0, #0x10
	lsrs r4, r0, #0x10
	adds r0, r6, #0
	adds r1, r4, #0
	adds r2, r5, #0
	bl add__10ObjPltPooliUi
_08071AB8:
	adds r0, r4, #0
	pop {r4, r5, r6}
	pop {r1}
	bx r1
	.align 2, 0
_08071AC0: .4byte 0x0000FFFF
	.syntax divided
