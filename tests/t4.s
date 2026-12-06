	.text
	.globl main
main:
	li $t4, 1
	li $t2, 0
L0:
	move $t1, $t4
	li $t0, 10
	bgt $t1, $t0, L2
L1:
	move $t1, $t2
	move $t0, $t4
	add $t2, $t1, $t0
	move $t1, $t4
	li $t0, 1
	add $t4, $t1, $t0
	j L0
L2:
	li $t3, 5
	li $t2, 1
L3:
	move $t1, $t3
	li $t0, 1
	ble $t1, $t0, L5
L4:
	move $t1, $t2
	move $t0, $t3
	mul $t2, $t1, $t0
	move $t1, $t3
	li $t0, 1
	sub $t3, $t1, $t0
	j L3
L5:
	li $t3, 0
	li $t4, 1
L6:
	move $t1, $t4
	li $t0, 3
	bgt $t1, $t0, L8
L7:
	li $t2, 1
L9:
	move $t1, $t2
	li $t0, 3
	bgt $t1, $t0, L11
L10:
	move $t1, $t3
	li $t0, 1
	add $t3, $t1, $t0
	move $t1, $t2
	li $t0, 1
	add $t2, $t1, $t0
	j L9
L11:
	move $t1, $t4
	li $t0, 1
	add $t4, $t1, $t0
	j L6
L8:
	li $v0, 10
	syscall
