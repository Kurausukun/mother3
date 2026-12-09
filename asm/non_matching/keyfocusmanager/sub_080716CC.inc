	.syntax unified
sub_080716CC:
	push {r4, r5, r6, lr}
	adds r4, r0, #0
	bl get__17ObjPltPoolManager
	adds r6, r0, #0
	adds r4, #0x5c
	adds r0, r4, #0
	bl block__9CCLHandle
	adds r5, r0, #0
	adds r0, r6, #0
	adds r1, r5, #0
	bl acquire__10ObjPltPooli
	adds r4, r0, #0
	ldr r0, _08071710
	cmp r4, r0
	bne _08071708
	bl get__16ObjEngineManager
	movs r1, #1
	adds r2, r5, #0
	bl addPalettes__9ObjEngineiPC11PaletteBank
	adds r4, r0, #0
	adds r0, r6, #0
	adds r1, r4, #0
	adds r2, r5, #0
	bl add__10ObjPltPooliUi
_08071708:
	adds r0, r4, #0
	pop {r4, r5, r6}
	pop {r1}
	bx r1
	.align 2, 0
_08071710: .4byte 0x0000FFFF
	.syntax divided
