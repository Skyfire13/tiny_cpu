;;; Testing the call instruction
;;; Written by Alan Fuller, 2025.09.05

ldi ra 13	; load JMP instruction to 0xff00
st 0xff00 ra

ldi ra 14
st 0xff01 ra

call 0xff00
ldi rd 420
hlt
