	.syntax unified
sub_0807D360:
	push {r4, r5, r6, lr}
	sub sp, #4
	adds r4, r0, #0
	bl get__16ObjEngineManager
	adds r6, r0, #0
	bl get__15BGEngineManager
	adds r5, r0, #0
	adds r4, #0x34
	mov r0, sp
	adds r1, r4, #0
	bl sub_080711BC
	adds r0, r5, #0
	movs r1, #0
	mov r2, sp
	bl getMapIndex__8BGEngineUsRC5Point
	adds r2, r0, #0
	adds r0, r5, #0
	movs r1, #0
	bl getTileAddr__8BGEngineUsi
	adds r2, r0, #0
	adds r0, r6, #0
	movs r1, #8
	bl addTiles__9ObjEngineUsPC6BgTile
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	add sp, #4
	pop {r4, r5, r6}
	pop {r1}
	bx r1
	.align 2, 0
	.syntax divided
