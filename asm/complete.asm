;;; For testing how asm.py handles subroutine labels along with macros
;;; Written by: Alan Fuller 2025.09.08

%macro FOO ldi rb 69 %end
%macro BAR ldi rd 101 %end

func:
	FOO
	ret

start:
	ldi ra 13
	call func
	call apple
	ldi rc 420
	hlt

apple:
	BAR
	ret


