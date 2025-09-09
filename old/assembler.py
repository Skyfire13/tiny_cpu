#!/usr/bin/python3

# asm.py    -   assembler for this small cpu emulator

import sys

"""
Pre-Processing

1. Remove comments

2. Macros
- Will need to ensure macro preprocessor words aren't matched against as
  known symbols
    - Build macro dictionary from preprocessor words
    - Substitute recognized macros with macro contents
"""

def is_digit(n):
    try:
        int(n)
        return True
    except ValueError:
        return False
    except TypeError:
        return False


# Maybe combine this with is_digit()
def is_addr(n):
    if n[0:2] != '0x':       # to catch technically valid hex numbers like ADD
        return False

    try:
        int(n, 16)
        return True
    except ValueError:
        return False
    except TypeError:
        return False


def def_macros(text):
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

known_symbols = {
        'hlt':   0,     # OPs
        'add':   1,
        'addi':  2,
        'mult':  3,
        'multi': 4,
        'push':  5,
        'pop':   6,
        'ld':    7,
        'ldi':   8,
        'st':    9,
        'cmp':  10,
        'cmpi': 11,
        'exch': 12,
        'jmp':  13,
        'jg':   14,
        'jl':   15,
        'je':   16,
        'call': 17,
        'ret':  18,
        'nop':  19,

        'sp':    0,     # registers
        'rp':    1,
        'ra':    2,
        'rb':    3,
        'rc':    4,
        'rd':    5,
        }

body = ''
labels = {}

file_name = sys.argv[1]
if file_name == None:
    print('Error: no file provided')
    exit()

# Load program source and remove comments
with open(file_name, "r") as input_program:
    for line in input_program:
        line = line.split(';')[0]
        body +=  line.strip() + "\n"

# Macro Substitution
macros = def_macros(body)
for macro in macros.keys():
    body = body.replace(macro, macros[macro])

# Converting symbols and immediates into bytecode
bytecode = []
parsing = True
tokens = body.split()
curr_addr = 0x0002

# first instructions should always be: jmp start_addr
bytecode[0] = known_symbols['jmp'].to_bytes(4, 'little')
bytecode[1] = 0.to_bytes(4, 'little')

for tok in tokens:
    if parsing == False and tok == '%end':
        parsing = True
        continue
    if tok == '%macro':
        parsing = False
        continue

    if parsing:
        if tok.find(':') != -1:     # label found
            # labels[tok[0:-1]] = curr_addr
            # Needs to append labels to known symbols
            if tok[0:-1] == 'start':
                # start_addr = curr_addr
                bytecode[1] = curr_addr.to_bytes(4, 'little')
            known_symbols[tok[0:-1]] = curr_addr
        elif is_digit(tok):
            bytecode.append(int(tok).to_bytes(4, 'little'))
        elif is_addr(tok):
            bytecode.append(int(tok, 16).to_bytes(4, 'little'))
        else:
            bytecode.append(known_symbols[tok].to_bytes(4, 'little'))
        curr_addr += 1

# Appending a halt if the final op isn't already a HLT
if bytecode[len(bytecode) - 1] != 0:
    bytecode.append(bytes(0))

# Writing bytecode to a file
with open('prog.bin', 'wb') as f:
    #f.write(bytes(bytecode))
    for symbol in bytecode:
        f.write(symbol)

print(known_symbols)
