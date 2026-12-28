	.syntax unified
sub_080655D4:
	push {r4, r5, lr}
	adds r4, r0, #0
	bl get__16ObjEngineManager
	adds r5, r0, #0
	movs r0, #0x88
	lsls r0, r0, #1
	adds r4, r4, r0
	adds r0, r4, #0
	bl block__9CCLHandle
	adds r2, r0, #0
	adds r0, r5, #0
	movs r1, #1
	bl addPalettes__9ObjEngineiPC11PaletteBank
	pop {r4, r5}
	pop {r1}
	bx r1
	.align 2, 0
	.syntax divided
