;;; nested_calls.asm	- for testing nested function calls
;;; Written By: Alan Fuller, 2025.09.08

a:
	ldi ra 69
	ret

b:
	call a
	ldi rb 13
	ret

c:
	call b
	ldi rc 420
	ret
	
start:
	ldi rd 99
	call c
	hlt
