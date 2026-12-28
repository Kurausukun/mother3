.include "asm/macros.inc"

.syntax unified
.section .text

	thumb_func_start sub_080C0D50
sub_080C0D50: @ 0x080C0D50
	push {r4, r5, r6, r7, lr}
	mov r7, sl
	mov r6, sb
	mov r5, r8
	push {r5, r6, r7}
	adds r5, r0, #0
	adds r6, r1, #0
	ldrh r0, [r6]
	movs r7, #0
	strh r0, [r5]
	adds r4, r5, #4
	adds r0, r6, #4
	mov r8, r0
	ldr r0, [r4, #8]
	cmp r0, #0
	beq _080C0D74
	bl __builtin_vec_delete
_080C0D74:
	mov r1, r8
	ldr r0, [r1, #4]
	cmp r0, #0
	bgt _080C0D8E
	str r7, [r5, #4]
	str r7, [r4, #4]
	str r7, [r4, #8]
	adds r7, r5, #0
	adds r7, #0x18
	movs r2, #0x18
	adds r2, r2, r6
	mov sb, r2
	b _080C0DC0
_080C0D8E:
	str r0, [r5, #4]
	str r0, [r4, #4]
	lsls r0, r0, #1
	bl __builtin_vec_new
	str r0, [r4, #8]
	mov r7, r8
	ldr r3, [r7, #8]
	adds r2, r0, #0
	ldr r0, [r4, #4]
	adds r7, r5, #0
	adds r7, #0x18
	movs r1, #0x18
	adds r1, r1, r6
	mov sb, r1
	cmp r0, #0
	ble _080C0DC0
	adds r1, r0, #0
_080C0DB2:
	ldrh r0, [r3]
	strh r0, [r2]
	adds r3, #2
	adds r2, #2
	subs r1, #1
	cmp r1, #0
	bne _080C0DB2
_080C0DC0:
	ldrh r0, [r6, #0x10]
	movs r2, #0
	mov sl, r2
	strh r0, [r5, #0x10]
	ldrh r0, [r6, #0x12]
	strh r0, [r5, #0x12]
	ldrh r0, [r6, #0x14]
	strh r0, [r5, #0x14]
	ldrh r0, [r6, #0x16]
	strh r0, [r5, #0x16]
	adds r4, r7, #0
	mov r8, sb
	ldr r0, [r4, #8]
	cmp r0, #0
	beq _080C0DE2
	bl __builtin_vec_delete
_080C0DE2:
	mov r3, r8
	ldr r0, [r3, #4]
	cmp r0, #0
	bgt _080C0DF4
	mov r7, sl
	str r7, [r5, #0x18]
	str r7, [r4, #4]
	str r7, [r4, #8]
	b _080C0E2E
_080C0DF4:
	str r0, [r5, #0x18]
	str r0, [r7, #4]
	lsls r0, r0, #5
	bl __builtin_vec_new
	str r0, [r7, #8]
	mov r1, sb
	ldr r1, [r1, #8]
	mov r8, r1
	mov sb, r0
	ldr r0, [r7, #4]
	cmp r0, #0
	ble _080C0E2E
	adds r2, r0, #0
_080C0E10:
	mov r1, sb
	mov r0, r8
	ldm r0!, {r3, r4, r7}
	stm r1!, {r3, r4, r7}
	ldm r0!, {r3, r4, r7}
	stm r1!, {r3, r4, r7}
	ldm r0!, {r3, r4}
	stm r1!, {r3, r4}
	movs r7, #0x20
	add r8, r7
	movs r0, #0x20
	add sb, r0
	subs r2, #1
	cmp r2, #0
	bne _080C0E10
_080C0E2E:
	ldr r0, [r6, #0x24]
	str r0, [r5, #0x24]
	ldr r0, [r6, #0x28]
	str r0, [r5, #0x28]
	ldr r0, [r6, #0x2c]
	str r0, [r5, #0x2c]
	ldr r0, [r6, #0x30]
	str r0, [r5, #0x30]
	ldrh r0, [r6, #0x34]
	strh r0, [r5, #0x34]
	adds r0, r5, #0
	pop {r3, r4, r5}
	mov r8, r3
	mov sb, r4
	mov sl, r5
	pop {r4, r5, r6, r7}
	pop {r1}
	bx r1
	.align 2, 0

	thumb_func_start sub_080C0E54
sub_080C0E54: @ 0x080C0E54
	push {r4, r5, r6, r7, lr}
	mov r7, r8
	push {r7}
	adds r4, r0, #0
	adds r6, r1, #0
	ldrh r0, [r6]
	movs r2, #0
	strh r0, [r4]
	adds r5, r4, #4
	adds r7, r6, #4
	ldr r1, [r7, #4]
	cmp r1, #0
	bgt _080C0E7E
	str r2, [r4, #4]
	str r2, [r5, #4]
	str r2, [r5, #8]
	adds r7, r4, #0
	adds r7, #0x18
	adds r5, r6, #0
	adds r5, #0x18
	b _080C0EAE
_080C0E7E:
	ldr r0, [r6, #4]
	str r0, [r4, #4]
	str r1, [r5, #4]
	lsls r0, r1, #1
	bl __builtin_vec_new
	str r0, [r5, #8]
	ldr r3, [r7, #8]
	adds r2, r0, #0
	ldr r0, [r5, #4]
	adds r7, r4, #0
	adds r7, #0x18
	adds r5, r6, #0
	adds r5, #0x18
	cmp r0, #0
	ble _080C0EAE
	adds r1, r0, #0
_080C0EA0:
	ldrh r0, [r3]
	strh r0, [r2]
	adds r3, #2
	adds r2, #2
	subs r1, #1
	cmp r1, #0
	bne _080C0EA0
_080C0EAE:
	ldrh r0, [r6, #0x10]
	movs r2, #0
	strh r0, [r4, #0x10]
	ldrh r0, [r6, #0x12]
	strh r0, [r4, #0x12]
	ldrh r0, [r6, #0x14]
	strh r0, [r4, #0x14]
	ldrh r0, [r6, #0x16]
	strh r0, [r4, #0x16]
	ldr r1, [r5, #4]
	cmp r1, #0
	bgt _080C0ECE
	str r2, [r4, #0x18]
	str r2, [r7, #4]
	str r2, [r7, #8]
	b _080C0F08
_080C0ECE:
	ldr r0, [r6, #0x18]
	str r0, [r4, #0x18]
	str r1, [r7, #4]
	lsls r0, r1, #5
	bl __builtin_vec_new
	str r0, [r7, #8]
	ldr r5, [r5, #8]
	mov ip, r5
	mov r8, r0
	ldr r0, [r7, #4]
	cmp r0, #0
	ble _080C0F08
	adds r2, r0, #0
_080C0EEA:
	mov r1, r8
	mov r0, ip
	ldm r0!, {r3, r5, r7}
	stm r1!, {r3, r5, r7}
	ldm r0!, {r3, r5, r7}
	stm r1!, {r3, r5, r7}
	ldm r0!, {r3, r5}
	stm r1!, {r3, r5}
	movs r7, #0x20
	add ip, r7
	movs r0, #0x20
	add r8, r0
	subs r2, #1
	cmp r2, #0
	bne _080C0EEA
_080C0F08:
	ldr r0, [r6, #0x24]
	str r0, [r4, #0x24]
	ldr r0, [r6, #0x28]
	str r0, [r4, #0x28]
	ldr r0, [r6, #0x2c]
	str r0, [r4, #0x2c]
	ldr r0, [r6, #0x30]
	str r0, [r4, #0x30]
	ldrh r0, [r6, #0x34]
	strh r0, [r4, #0x34]
	adds r0, r4, #0
	pop {r3}
	mov r8, r3
	pop {r4, r5, r6, r7}
	pop {r1}
	bx r1

