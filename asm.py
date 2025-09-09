#!/usr/bin/python3

# asm.py    -   assembler for this small cpu emulator

import sys

def is_digit(n):
    try:
        int(n)
        return True
    except ValueError:
        return False
    except TypeError:
        return False


# Maybe combine this with is_digit()?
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
tokens = ['jmp', 'start']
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

if body.find('start:') == -1:
    print('Error: "start" label not found')
    exit()


# Macro Substitution
macros = def_macros(body)
for macro in macros.keys():
    body = body.replace(macro, macros[macro])

body_without_macros = ''
for line in body.split("\n"):
    if line.find('%macro') == -1:
        body_without_macros += line + ' '

for token in body_without_macros.split():
    tokens.append(token)

# store address labels and corresponding addresses
i = 0
for tok in tokens:
    if tok[-1] == ':':
        labels[tok] = i
        tokens.pop(i)
    i += 1

# append each known label to the known_symbols lookup table
for label in labels:
    known_symbols[label[0:-1]] = labels[label]

# remove all instances of label definitions from tokens
for tok in tokens:
    if tok[-1] == ':':
        tokens.remove(tok)

# print('Loaded Program: ')
# for i in range(len(tokens)):
#     print(f'{hex(i)}: {tokens[i]}')
# print()
# 
# print('Known Symbols: ')
# for symbol in known_symbols:
#     print(f'{symbol}: {known_symbols[symbol]}')
# print()
# print('Macros: ')
# print(macros)
# exit()

# Converting symbols and immediates into bytecode
bytecode = []
for tok in tokens:
    if is_digit(tok):
        bytecode.append(int(tok).to_bytes(4, 'little'))
    elif is_addr(tok):
        bytecode.append(int(tok, 16).to_bytes(4, 'little'))
    else:
        bytecode.append(known_symbols[tok].to_bytes(4, 'little'))

# Appending a halt if the final op isn't already a HLT
if bytecode[len(bytecode) - 1] != 0:
    bytecode.append(bytes(0))

# Writing bytecode to a file
with open('prog.bin', 'wb') as f:
    #f.write(bytes(bytecode))
    for symbol in bytecode:
        f.write(symbol)

