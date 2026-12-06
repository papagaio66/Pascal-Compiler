	.text
	.globl main
main:
	li $t3, 3
	li $t2, 2
	li $t1, 1
	li $t0, 2
	add $t0, $t1, $t0
	mul $t0, $t2, $t0
	add $t0, $t3, $t0
	li $v0, 10
	syscall
