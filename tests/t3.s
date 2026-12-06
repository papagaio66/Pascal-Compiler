	.text
	.globl main
main:
	li $t0, 5
	li $t1, 10
	move $t2, $t0
	move $t3, $t1
	bge $t2, $t3, L1
L0:
	li $t4, 1
	j L2
L1:
	li $t4, 2
L2:
	move $t5, $t0
	move $t6, $t1
	bne $t5, $t6, L4
L3:
	li $t4, 3
L4:
	move $t7, $t0
	li $s0, 0
	ble $t7, $s0, L6
L7:
	move $s1, $t1
	li $s2, 0
	ble $s1, $s2, L6
L5:
	li $t4, 4
L6:
	move $s3, $t0
	move $s4, $t1
	ble $s3, $s4, L8
L10:
	move $s5, $t0
	li $s6, 0
	bne $s5, $s6, L9
L8:
	move $s7, $t4
	li $t8, 1
	add $t4, $s7, $t8
L9:
	move $t9, $t0
