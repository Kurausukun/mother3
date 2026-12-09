	.syntax unified
sub_08071A5C:
	push {r4, lr}
	adds r4, r0, #0
	bl get__16ObjEngineManager
	adds r4, #0x64
	movs r1, #4
	adds r2, r4, #0
	bl addTiles__9ObjEngineUsPC6BgTile
	lsls r0, r0, #0x10
	lsrs r0, r0, #0x10
	pop {r4}
	pop {r1}
	bx r1
	.syntax divided
