;;; Testing the call and return instructions
;;; Written by Alan Fuller, 2025.09.05

;;; Load this code starting at 0xff00: ldi rd 69 ret

ldi ra 8	; Store the LDI instruction
st 0xff00 ra

ldi ra 5	; Store RD indicator
st 0xff01

ldi ra 69	; Store 69
st 0xff02

ldi ra 18	; Load the RET instruction to 0xff
st 0xff03 ra

call 0xff00

ldi rb 420

hlt
