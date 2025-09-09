def define_macros(text):
    macros = {}
    curr_key = None
    new_key = False

    for word in text.split():
        if word == '%macro':
            new_key = True
            continue
        if new_key == True:
            curr_key = word
            macros[curr_key] = ''
            new_key = False
            continue

        if word == '%end':
            curr_key = None

        if curr_key != None:
            macros[curr_key] += ' ' + word
    return macros

text = """%macro PUSH_RA push ra %end
%macro JUMP_RD jmp rd %end"""

result = define_macros(text)
print(result)

