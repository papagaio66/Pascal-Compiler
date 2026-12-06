	.text
	.globl main
main:
	addiu $sp, $sp, -40
	li $t1, 1
	li $t0, 2
	li $t7, 3
	sw $t7, 0($sp)
	li $t7, 4
	sw $t7, 8($sp)
	li $t7, 5
	sw $t7, 16($sp)
	li $t7, 6
	sw $t7, 24($sp)
	li $t7, 7
	sw $t7, 32($sp)
	li $s7, 8
	li $s6, 9
	li $s5, 10
	li $s4, 11
	li $s3, 12
	li $s2, 13
	li $s1, 14
	li $s0, 15
	li $t6, 16
	li $t5, 17
	li $t4, 18
	li $t3, 19
	li $t2, 20
	move $t1, $t1
	move $t0, $t0
	add $t0, $t1, $t0
	lw $t8, 0($sp)
	move $t1, $t8
	add $t0, $t0, $t1
	lw $t8, 8($sp)
	move $t1, $t8
	add $t0, $t0, $t1
	lw $t8, 16($sp)
	move $t1, $t8
	add $t0, $t0, $t1
	lw $t8, 24($sp)
	move $t1, $t8
	add $t0, $t0, $t1
	lw $t8, 32($sp)
	move $t1, $t8
	add $t1, $t0, $t1
	move $t0, $s7
	add $t1, $t1, $t0
	move $t0, $s6
	add $t1, $t1, $t0
	move $t0, $s5
	add $t1, $t1, $t0
	move $t0, $s4
	add $t1, $t1, $t0
	move $t0, $s3
	add $t1, $t1, $t0
	move $t0, $s2
	add $t1, $t1, $t0
	move $t0, $s1
	add $t1, $t1, $t0
	move $t0, $s0
	add $t1, $t1, $t0
	move $t0, $t6
	add $t1, $t1, $t0
	move $t0, $t5
	add $t1, $t1, $t0
	move $t0, $t4
	add $t1, $t1, $t0
	move $t0, $t3
	add $t1, $t1, $t0
	move $t0, $t2
	add $t3, $t1, $t0
	move $t1, $t3
	li $t0, 0
	ble $t1, $t0, L1
L0:
	move $t1, $t3
	li $t0, 1
	add $t3, $t1, $t0
	j L2
L1:
	move $t1, $t3
	li $t0, 1
	sub $t3, $t1, $t0
L2:
	li $t2, 0
L3:
	move $t1, $t2
	li $t0, 3
	bge $t1, $t0, L5
L4:
	move $t1, $t3
	move $t0, $t2
	add $t3, $t1, $t0
	move $t1, $t2
	li $t0, 1
	add $t2, $t1, $t0
	j L3
L5:
	li $v0, 10
	syscall
