	.syntax unified
sub_08071268:
	push {r4, r5, r6, r7, lr}
	mov r7, r8
	push {r7}
	sub sp, #0x34
	adds r7, r0, #0
	bl __4Base
	ldr r0, _0807131C
	str r0, [r7, #0x1c]
	movs r5, #0
	movs r4, #0
	strh r4, [r7, #0x38]
	strh r4, [r7, #0x3a]
	adds r6, r7, #0
	adds r6, #0x48
	adds r0, r6, #0
	bl __9CCGHandle
	movs r0, #0x5c
	adds r0, r0, r7
	mov r8, r0
	bl __9CCLHandle
	str r4, [r7, #0x24]
	adds r0, r7, #0
	adds r0, #0x28
	strb r5, [r0]
	adds r0, #1
	strb r5, [r0]
	strh r4, [r7, #0x32]
	str r4, [r7, #0x40]
	str r4, [r7, #0x3c]
	str r4, [r7, #0x34]
	adds r1, r7, #0
	adds r1, #0x44
	movs r0, #1
	strb r0, [r1]
	add r0, sp, #4
	movs r1, #0
	bl sub_080706A0
	adds r0, r6, #0
	add r1, sp, #4
	bl init__9CCGHandleRC11ResPtrSized
	ldr r4, _08071320
	str r4, [sp, #0xc]
	ldr r1, _08071324
	add r0, sp, #4
	bl sub_080706A0
	mov r0, r8
	add r1, sp, #4
	bl init__9CCLHandleRC11ResPtrSized
	str r4, [sp, #0xc]
	bl get__12ClockManager
	adds r6, r0, #0
	add r0, sp, #0x10
	bl __4Base
	ldr r0, _08071328
	mov r8, r0
	ldr r0, _0807132C
	str r0, [sp, #0x2c]
	add r5, sp, #0x10
	ldr r0, _08071330
	ldr r3, [r0]
	ldr r4, [r0, #4]
	str r4, [sp]
	adds r0, r7, #0
	adds r1, r6, #0
	adds r2, r5, #0
	bl listen__4BasePvRC4BasePM4BaseFP4BaseR4Base_v
	mov r0, r8
	str r0, [sp, #0x2c]
	adds r0, r5, #0
	movs r1, #2
	bl _._4Base
	adds r0, r7, #0
	add sp, #0x34
	pop {r3}
	mov r8, r3
	pop {r4, r5, r6, r7}
	pop {r1}
	bx r1
	.align 2, 0
_0807131C: .4byte vt_09F80BB0
_08071320: .4byte _vt.11ResPtrSized
_08071324: .4byte 0x0000027B
_08071328: .4byte _vt.5Event
_0807132C: .4byte _vt.8AppClock
_08071330: .4byte callback_sub_080714E4
	.syntax divided
