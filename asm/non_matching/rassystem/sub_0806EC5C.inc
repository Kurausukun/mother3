	.syntax unified
__9RasSystem:
	push {r4, r5, r6, lr}
	sub sp, #8
	adds r6, r0, #0
	bl __4Base
	ldr r0, _0806ECFC
	str r0, [r6, #0x1c]
	adds r0, r6, #0
	adds r0, #0x30
	bl __6ResPtr
	movs r0, #0
	strh r0, [r6, #0x20]
	strh r0, [r6, #0x28]
	bl makeInstance__15BGEngineManager
	adds r4, r0, #0
	mov r1, sp
	movs r5, #0x80
	lsls r5, r5, #1
	mov r0, sp
	strh r5, [r0]
	strh r5, [r1, #2]
	adds r0, r4, #0
	movs r1, #2
	mov r2, sp
	bl sub_0806B2CC
	adds r0, r4, #0
	movs r1, #2
	adds r2, r5, #0
	bl sub_0806B698
	adds r0, r4, #0
	movs r1, #2
	movs r2, #2
	bl sub_0806B850
	adds r0, r4, #0
	movs r1, #2
	movs r2, #1
	bl setVisible__8BGEngineUsb
	adds r0, r4, #0
	movs r1, #2
	movs r2, #6
	bl setPriority__8BGEngineUsi
	add r2, sp, #4
	strh r5, [r2]
	strh r5, [r2, #2]
	adds r0, r4, #0
	movs r1, #3
	bl sub_0806B2CC
	adds r0, r4, #0
	movs r1, #3
	adds r2, r5, #0
	bl sub_0806B698
	adds r0, r4, #0
	movs r1, #3
	movs r2, #2
	bl sub_0806B850
	adds r0, r4, #0
	movs r1, #3
	movs r2, #1
	bl setVisible__8BGEngineUsb
	adds r0, r4, #0
	movs r1, #3
	movs r2, #6
	bl setPriority__8BGEngineUsi
	adds r0, r6, #0
	add sp, #8
	pop {r4, r5, r6}
	pop {r1}
	bx r1
	.align 2, 0
_0806ECFC: .4byte _vt.9RasSystem
	.syntax divided
