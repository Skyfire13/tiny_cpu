;;; For testing how asm.py handles subroutine labels
;;; Written by: Alan Fuller 2025.09.07

func:
	ldi rb 69
	ret

start:
	ldi ra 13
	call func
	call apple
	ldi rc 420
	hlt

apple:
	ldi rd 101
	ret


