;;; Program to compute fibonacci numbers
;;; Written by Alan Fuller
;;; 2025.02.02
ldi ra 0    ; accumulator to compare to
ldi rb 0
ldi rc 1

exch rb rc
add rb rc
push rb

addi ra 1
cmpi ra 10
jl 9

