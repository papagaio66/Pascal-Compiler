	.text
	.globl main
main:
	li $v0, 5
	syscall
	move $t3, $v0
	li $v0, 5
	syscall
	move $t2, $v0
	li $t1, 0
	move $t1, $t3
	move $t0, $t2
	add $t1, $t1, $t0
	move $t1, $t1
	li $t0, 2
	mul $t1, $t1, $t0
	move $t1, $t1
	li $t0, 5
	sub $t1, $t1, $t0
	move $t1, $t1
	li $t0, 2
	div $t1, $t1, $t0
	l.d $f6, __fc0
	mov.d $f4, $f6
	l.d $f2, __fc1
	mul.d $f4, $f4, $f2
	mov.d $f4, $f4
	l.d $f2, __fc2
	add.d $f4, $f4, $f2
	mov.d $f4, $f4
	l.d $f2, __fc3
	div.d $f4, $f4, $f2
	move $t0, $t3
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t2
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t1
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	mov.d $f2, $f6
	mov.d $f12, $f2
	li $v0, 3
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	mov.d $f2, $f4
	mov.d $f12, $f2
	li $v0, 3
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t3, $t3
	move $t1, $t2
	li $t0, 2
	mul $t0, $t1, $t0
	add $t0, $t3, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $t3
	move $t0, $t2
	ble $t1, $t0, L1
L0:
	move $t0, $t3
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L2
L1:
	move $t0, $t2
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L2:
	move $t1, $t3
	li $t0, 0
	ble $t1, $t0, L4
L6:
	move $t1, $t2
	li $t0, 0
	ble $t1, $t0, L4
L3:
	li $t0, 1
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L5
L4:
	li $t0, 0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L5:
	move $t1, $t3
	move $t0, $t2
	beq $t1, $t0, L7
L10:
	move $t1, $t3
	li $t0, 0
	bge $t1, $t0, L8
L7:
	li $t0, 100
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L9
L8:
	li $t0, 200
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L9:
	li $t1, 0
L11:
	move $t1, $t1
	li $t0, 5
	bge $t1, $t0, L13
L12:
	move $t0, $t1
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $t1
	li $t0, 1
	add $t1, $t1, $t0
	j L11
L13:
	move $t1, $t3
	li $t0, 10
	blt $t1, $t0, L15
L14:
	move $t1, $t2
	li $t0, 20
	bgt $t1, $t0, L18
L17:
	move $t1, $t3
	move $t0, $t2
	add $t0, $t1, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L19
L18:
	move $t1, $t3
	move $t0, $t2
	sub $t0, $t1, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L19:
	j L16
L15:
	li $t0, 0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L16:
	mov.d $f4, $f6
	l.d $f2, __fc4
	add.d $f6, $f4, $f2
	l.d $f4, __fc5
	l.d $f2, __fc6
	sub.d $f2, $f4, $f2
	mul.d $f4, $f6, $f2
	mov.d $f2, $f4
	mov.d $f12, $f2
	li $v0, 3
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L20
L20:
	li $t1, 1
	j L22
L21:
	li $t1, 0
L22:
	li $t0, 0
	beq $t1, $t0, L24
L23:
	li $t0, 999
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	j L25
L24:
	li $t0, 0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
L25:
	li $v0, 10
	syscall

	.data
	.align 3
__fc0:	.double 12.5
__fc1:	.double 3.0
__fc2:	.double 7.5
__fc3:	.double 2.0
__fc4:	.double 2.5
__fc5:	.double 3.0
__fc6:	.double 1.0
