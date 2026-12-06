	.text
	.globl main
main:
	addiu $sp, $sp, -48
	addiu $fp, $sp, 7
	srl $fp, $fp, 3
	sll $fp, $fp, 3
	li $v0, 5
	syscall
	move $s7, $v0
	li $v0, 5
	syscall
	move $s6, $v0
	li $v0, 5
	syscall
	move $s5, $v0
	li $v0, 5
	syscall
	move $s4, $v0
	li $v0, 5
	syscall
	move $s3, $v0
	li $v0, 5
	syscall
	move $s2, $v0
	li $v0, 5
	syscall
	move $s1, $v0
	li $v0, 5
	syscall
	move $t0, $v0
	li $v0, 5
	syscall
	move $t7, $v0
	sw $t7, 0($fp)
	li $v0, 5
	syscall
	move $t7, $v0
	sw $t7, 8($fp)
	li $v0, 5
	syscall
	move $t7, $v0
	sw $t7, 16($fp)
	li $v0, 5
	syscall
	move $t7, $v0
	sw $t7, 24($fp)
	li $v0, 5
	syscall
	move $t7, $v0
	sw $t7, 32($fp)
	li $v0, 5
	syscall
	move $s0, $v0
	li $v0, 5
	syscall
	move $t6, $v0
	li $v0, 5
	syscall
	move $t5, $v0
	li $v0, 5
	syscall
	move $t4, $v0
	li $v0, 5
	syscall
	move $t3, $v0
	li $v0, 5
	syscall
	move $t2, $v0
	li $v0, 5
	syscall
	move $t1, $v0
	move $s7, $s7
	move $a0, $s7
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s6, $s6
	move $a0, $s6
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s5, $s5
	move $a0, $s5
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s4, $s4
	move $a0, $s4
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s3, $s3
	move $a0, $s3
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s2, $s2
	move $a0, $s2
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $s1, $s1
	move $a0, $s1
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	lw $t8, 0($fp)
	move $t0, $t8
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	lw $t8, 8($fp)
	move $t0, $t8
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	lw $t8, 16($fp)
	move $t0, $t8
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	lw $t8, 24($fp)
	move $t0, $t8
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	lw $t8, 32($fp)
	move $t0, $t8
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $s0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t6
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t5
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $t4
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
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
	move $t1, $s7
	move $t0, $s6
	add $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	sub $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	mul $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	div $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	rem $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	li $t1, 0
	move $t0, $s7
	sub $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t0, $s6
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t2, $s7
	move $t1, $s6
	move $t0, $s5
	mul $t0, $t1, $t0
	add $t0, $t2, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	add $t2, $t1, $t0
	move $t1, $s5
	move $t0, $s4
	sub $t0, $t1, $t0
	mul $t0, $t2, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s6
	sub $t1, $t1, $t0
	move $t0, $s5
	sub $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t1, $s7
	move $t0, $s5
	div $t1, $t1, $t0
	move $t0, $s6
	rem $t0, $t1, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	move $t2, $s7
	move $t1, $s6
	move $t0, $s5
	mul $t0, $t1, $t0
	add $t2, $t2, $t0
	move $t1, $s4
	move $t0, $s3
	div $t0, $t1, $t0
	sub $t2, $t2, $t0
	move $t1, $s2
	move $t0, $s1
	rem $t0, $t1, $t0
	add $t0, $t2, $t0
	move $t0, $t0
	move $a0, $t0
	li $v0, 1
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	li $v0, 10
	syscall
