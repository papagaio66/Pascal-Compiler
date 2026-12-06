	.text
	.globl main
main:
	li $t1, 3
	li $t3, 2
	li $t5, 1
	li $t6, 2
	add $t4, $t5, $t6
	mul $t2, $t3, $t4
	add $t0, $t1, $t2
	li $v0, 10
	syscall
