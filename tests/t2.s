	.text
	.globl main
main:
	li $t2, 7
	li $t3, 3
	move $t2, $t2
	move $t1, $t3
	li $t0, 2
	mul $t0, $t1, $t0
	add $t0, $t2, $t0
	move $t1, $t2
	move $t0, $t3
	add $t1, $t1, $t0
	li $t0, 2
	mul $t0, $t1, $t0
	move $t1, $t2
	move $t0, $t3
	div $t0, $t1, $t0
	move $t1, $t2
	move $t0, $t3
	rem $t0, $t1, $t0
	li $t1, 0
	move $t0, $t2
	sub $t1, $t1, $t0
	move $t0, $t3
	add $t0, $t1, $t0
	move $t0, $t2
	mtc1 $t0, $f4
	cvt.d.w $f4, $f4
	move $t0, $t3
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	div.d $f2, $f4, $f2
	l.d $f4, __fc0
	li $t0, 2
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	add.d $f2, $f4, $f2
	l.d $f4, __fc1
	li $t0, 2
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	mul.d $f2, $f4, $f2
	li $v0, 10
	syscall

	.data
	.align 3
__fc0:	.double 1.5
__fc1:	.double 25.0
