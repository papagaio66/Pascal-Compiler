	.text
	.globl main
main:
	li $t3, 48
	li $t2, 18
L0:
	move $t1, $t2
	li $t0, 0
	beq $t1, $t0, L2
L1:
	move $t1, $t3
	move $t0, $t2
	rem $t0, $t1, $t0
	move $t3, $t2
	move $t2, $t0
	j L0
L2:
	l.d $f2, __fc0
	mov.d $f4, $f2
	move $t0, $t3
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	add.d $f2, $f4, $f2
	mov.d $f4, $f2
	li $t0, 4
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	div.d $f2, $f4, $f2
	mov.d $f4, $f2
	li $t0, 1
	mtc1 $t0, $f2
	cvt.d.w $f2, $f2
	c.lt.d $f2, $f4
	bc1f L7
L6:
	move $t1, $t3
	li $t0, 0
	blt $t1, $t0, L4
	j L3
L7:
	move $t1, $t3
	li $t0, 0
	bge $t1, $t0, L4
L3:
	move $t1, $t3
	li $t0, 2
	mul $t3, $t1, $t0
	li $t2, 1
	j L5
L4:
	li $t2, 2
L5:
	li $v0, 10
	syscall

	.data
	.align 3
__fc0:	.double 0.0
