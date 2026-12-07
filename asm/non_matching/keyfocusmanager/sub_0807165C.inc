	.syntax unified
sub_0807165C:
	push {r4, r5, r6, r7, lr}
	adds r5, r0, #0
	bl get__16ObjEngineManager
	adds r7, r0, #0
	adds r0, r5, #0
	adds r0, #0x48
	bl block__9CCGHandle
	ldr r2, _080716C8
	ldr r1, [r5, #0x40]
	lsls r1, r1, #1
	adds r1, r1, r2
	ldrh r1, [r1]
	lsls r1, r1, #5
	adds r6, r0, r1
	movs r2, #0
	adds r0, r5, #0
	adds r0, #0x28
	ldrb r4, [r0]
	adds r0, #1
	ldrb r0, [r0]
	adds r0, r4, r0
	cmp r4, r0
	bge _080716B6
_0807168E:
	adds r0, r5, #0
	adds r0, #0x2a
	adds r0, r0, r4
	ldrb r2, [r0]
	lsls r2, r2, #7
	adds r2, r6, r2
	adds r0, r7, #0
	movs r1, #4
	bl addTiles__9ObjEngineUsPC6BgTile
	adds r2, r0, #0
	adds r4, #1
	adds r0, r5, #0
	adds r0, #0x28
	ldrb r1, [r0]
	adds r0, #1
	ldrb r0, [r0]
	adds r1, r1, r0
	cmp r4, r1
	blt _0807168E
_080716B6:
	adds r0, r5, #0
	adds r0, #0x29
	ldrb r0, [r0]
	subs r0, #1
	lsls r0, r0, #2
	subs r0, r2, r0
	pop {r4, r5, r6, r7}
	pop {r1}
	bx r1
	.align 2, 0
_080716C8: .4byte gUnknown_081032F0
	.syntax divided
