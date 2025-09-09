;;; File to test the CMP instruction
;;; Written by Alan Fuller, 2025.09.05

ldi ra 69
ldi rb 13
; cmp ra rb
; cmp ra ra
cmp rb ra
hlt
