	.text
	.globl main
main:
	addiu $sp, $sp, -72
	addiu $fp, $sp, 7
	srl $fp, $fp, 3
	sll $fp, $fp, 3
	l.d $f26, __fc0
	s.d $f26, 16($fp)
	l.d $f26, __fc1
	s.d $f26, 8($fp)
	l.d $f26, __fc2
	s.d $f26, 24($fp)
	l.d $f26, __fc3
	s.d $f26, 32($fp)
	l.d $f26, __fc4
	s.d $f26, 40($fp)
	l.d $f26, __fc5
	s.d $f26, 48($fp)
	l.d $f26, __fc6
	s.d $f26, 56($fp)
	l.d $f26, __fc7
	s.d $f26, 0($fp)
	l.d $f22, __fc8
	l.d $f20, __fc9
	l.d $f18, __fc10
	l.d $f16, __fc11
	l.d $f14, __fc12
	l.d $f10, __fc13
	l.d $f8, __fc14
	l.d $f6, __fc15
	l.d $f28, 16($fp)
	mov.d $f4, $f28
	l.d $f28, 16($fp)
	mov.d $f2, $f28
	mul.d $f24, $f4, $f2
	l.d $f28, 8($fp)
	mov.d $f4, $f28
	l.d $f28, 8($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f24, $f24, $f2
	l.d $f28, 24($fp)
	mov.d $f4, $f28
	l.d $f28, 24($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f24, $f24, $f2
	l.d $f28, 32($fp)
	mov.d $f4, $f28
	l.d $f28, 32($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f24, $f24, $f2
	l.d $f28, 40($fp)
	mov.d $f4, $f28
	l.d $f28, 40($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f24, $f24, $f2
	l.d $f28, 48($fp)
	mov.d $f4, $f28
	l.d $f28, 48($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f24, $f24, $f2
	l.d $f28, 56($fp)
	mov.d $f4, $f28
	l.d $f28, 56($fp)
	mov.d $f2, $f28
	mul.d $f2, $f4, $f2
	add.d $f4, $f24, $f2
	l.d $f28, 0($fp)
	mov.d $f24, $f28
	l.d $f28, 0($fp)
	mov.d $f2, $f28
	mul.d $f2, $f24, $f2
	add.d $f4, $f4, $f2
	mov.d $f22, $f22
	mov.d $f2, $f22
	mul.d $f2, $f22, $f2
	add.d $f4, $f4, $f2
	mov.d $f20, $f20
	mov.d $f2, $f20
	mul.d $f2, $f20, $f2
	add.d $f4, $f4, $f2
	mov.d $f18, $f18
	mov.d $f2, $f18
	mul.d $f2, $f18, $f2
	add.d $f4, $f4, $f2
	mov.d $f16, $f16
	mov.d $f2, $f16
	mul.d $f2, $f16, $f2
	add.d $f4, $f4, $f2
	mov.d $f14, $f14
	mov.d $f2, $f14
	mul.d $f2, $f14, $f2
	add.d $f4, $f4, $f2
	mov.d $f10, $f10
	mov.d $f2, $f10
	mul.d $f2, $f10, $f2
	add.d $f4, $f4, $f2
	mov.d $f8, $f8
	mov.d $f2, $f8
	mul.d $f2, $f8, $f2
	add.d $f4, $f4, $f2
	mov.d $f6, $f6
	mov.d $f2, $f6
	mul.d $f2, $f6, $f2
	add.d $f2, $f4, $f2
	mov.d $f2, $f2
	mov.d $f12, $f2
	li $v0, 3
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	l.d $f28, 16($fp)
	mov.d $f2, $f28
	l.d $f28, 8($fp)
	mov.d $f4, $f28
	add.d $f2, $f2, $f4
	l.d $f28, 24($fp)
	mov.d $f4, $f28
	add.d $f2, $f2, $f4
	l.d $f28, 32($fp)
	mov.d $f4, $f28
	add.d $f2, $f2, $f4
	l.d $f28, 40($fp)
	mov.d $f4, $f28
	add.d $f2, $f2, $f4
	l.d $f28, 48($fp)
	mov.d $f4, $f28
	add.d $f2, $f2, $f4
	l.d $f28, 56($fp)
	mov.d $f4, $f28
	add.d $f4, $f2, $f4
	l.d $f28, 0($fp)
	mov.d $f2, $f28
	add.d $f4, $f4, $f2
	mov.d $f2, $f22
	add.d $f4, $f4, $f2
	mov.d $f2, $f20
	add.d $f4, $f4, $f2
	mov.d $f2, $f18
	add.d $f4, $f4, $f2
	mov.d $f2, $f16
	add.d $f4, $f4, $f2
	mov.d $f2, $f14
	add.d $f4, $f4, $f2
	mov.d $f2, $f10
	add.d $f4, $f4, $f2
	mov.d $f2, $f8
	add.d $f4, $f4, $f2
	mov.d $f2, $f6
	add.d $f2, $f4, $f2
	mov.d $f12, $f2
	li $v0, 3
	syscall
	li $a0, 10
	li $v0, 11
	syscall
	li $v0, 10
	syscall

	.data
	.align 3
__fc0:	.double 0.5
__fc1:	.double 1.5
__fc2:	.double 2.5
__fc3:	.double 3.5
__fc4:	.double 4.5
__fc5:	.double 5.5
__fc6:	.double 6.5
__fc7:	.double 7.5
__fc8:	.double 8.5
__fc9:	.double 9.5
__fc10:	.double 10.5
__fc11:	.double 11.5
__fc12:	.double 12.5
__fc13:	.double 13.5
__fc14:	.double 14.5
__fc15:	.double 15.5
