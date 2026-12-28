	.syntax unified
sub_0806D8EC:
	push {r4, r5, r6, r7, lr}
	sub sp, #0x30
	adds r7, r0, #0
	bl __4Base
	ldr r0, _0806D990
	str r0, [r7, #0x1c]
	movs r4, #0
	strh r4, [r7, #0x24]
	strh r4, [r7, #0x26]
	strh r4, [r7, #0x2c]
	movs r5, #0x80
	lsls r5, r5, #1
	strh r5, [r7, #0x30]
	strh r5, [r7, #0x32]
	adds r0, r7, #0
	adds r0, #0x38
	bl sub_080887B0
	adds r0, r7, #0
	adds r0, #0x54
	bl __9CCGHandle
	adds r0, r7, #0
	adds r0, #0x68
	bl __9CCLHandle
	adds r0, r7, #0
	adds r0, #0x74
	bl sub_08088628
	adds r0, r7, #0
	adds r0, #0x7c
	bl sub_080888B4
	strh r4, [r7, #0x20]
	add r0, sp, #0x28
	strh r4, [r0]
	strh r4, [r0, #2]
	ldr r0, [sp, #0x28]
	str r0, [r7, #0x24]
	str r4, [r7, #0x28]
	ldr r0, _0806D994
	ands r6, r0
	str r6, [r7, #0x2c]
	add r0, sp, #0x2c
	strh r5, [r0]
	strh r5, [r0, #2]
	ldr r0, [sp, #0x2c]
	str r0, [r7, #0x30]
	adds r1, r7, #0
	adds r1, #0x34
	movs r0, #2
	strb r0, [r1]
	bl get__12ClockManager
	adds r5, r0, #0
	add r0, sp, #4
	bl __4Base
	ldr r6, _0806D998
	ldr r0, _0806D99C
	str r0, [sp, #0x20]
	ldr r0, _0806D9A0
	ldr r3, [r0]
	ldr r4, [r0, #4]
	str r4, [sp]
	adds r0, r7, #0
	adds r1, r5, #0
	add r2, sp, #4
	bl listen__4BasePvRC4BasePM4BaseFP4BaseR4Base_v
	str r6, [sp, #0x20]
	add r0, sp, #4
	movs r1, #2
	bl _._4Base
	adds r0, r7, #0
	add sp, #0x30
	pop {r4, r5, r6, r7}
	pop {r1}
	bx r1
	.align 2, 0
_0806D990: .4byte vt_09F7FD18
_0806D994: .4byte 0xFFFF0000
_0806D998: .4byte _vt.5Event
_0806D99C: .4byte _vt.8AppClock
_0806D9A0: .4byte callback_sub_0806DBF8
	.syntax divided
