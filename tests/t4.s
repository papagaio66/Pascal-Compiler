	.text
	.globl main
main:
	li $t0, 1
	li $t1, 0
L0:
	move $t2, $t0
	li $t3, 10
	bgt $t2, $t3, L2
L1:
	move $t4, $t1
	move $t5, $t0
	add $t1, $t4, $t5
	move $t6, $t0
	li $t7, 1
	add $t0, $t6, $t7
	j L0
L2:
	li $s0, 5
	li $s1, 1
L3:
	move $s2, $s0
	li $s3, 1
	ble $s2, $s3, L5
L4:
	move $s4, $s1
	move $s5, $s0
	mul $s1, $s4, $s5
	move $s6, $s0
	li $s7, 1
	sub $s0, $s6, $s7
	j L3
L5:
	li $t8, 0
	li $t0, 1
L6:
	move $t9, $t0
