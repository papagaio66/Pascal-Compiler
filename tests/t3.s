	.text
	.globl main
main:
	li $t4, 5
	li $t3, 10
	move $t1, $t4
	move $t0, $t3
	bge $t1, $t0, L1
L0:
	li $t2, 1
	j L2
L1:
	li $t2, 2
L2:
	move $t1, $t4
	move $t0, $t3
	bne $t1, $t0, L4
L3:
	li $t2, 3
L4:
	move $t1, $t4
	li $t0, 0
	ble $t1, $t0, L6
L7:
	move $t1, $t3
	li $t0, 0
	ble $t1, $t0, L6
L5:
	li $t2, 4
L6:
	move $t1, $t4
	move $t0, $t3
	ble $t1, $t0, L8
L10:
	move $t1, $t4
	li $t0, 0
	bne $t1, $t0, L9
L8:
	move $t1, $t2
	li $t0, 1
	add $t2, $t1, $t0
L9:
	move $t1, $t4
	li $t0, 5
	beq $t1, $t0, L12
L11:
	move $t1, $t3
	li $t0, 10
	bne $t1, $t0, L14
L13:
	li $t2, 100
	j L15
L14:
	li $t2, 200
L15:
L12:
	j L16
L16:
	move $t1, $t2
	li $t0, 1
	add $t2, $t1, $t0
L17:
	j L19
L18:
	li $t2, 0
L19:
	li $v0, 10
	syscall
