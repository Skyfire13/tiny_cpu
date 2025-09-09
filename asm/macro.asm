; addi ra ra 7   ; this is a comment
; addi rb rb 3   ; second line comment
; addi rc rc 69
; PUSH_RA        ; testing out a macro

%macro PUSH_RA push ra %end
%macro POP_RD pop rd %end

ldi ra 69
ldi rb 1
add ra rb

PUSH_RA
PUSH_RA
POP_RD

hlt
