from functools import lru_cache
from math import floor
import sys

sys.setrecursionlimit(100000)

with open("input.txt", "r") as f:
    input = f.readlines()[0]
# input = '[9] [*9] [/2] [1->9] [oct] [bksp]\n'

input = input.strip('\n').split('[')
input = input[1:]
input = [i.strip(' ').strip(']') for i in input]

@lru_cache
def to_digits(s):
    num = 0
    for (i, c) in enumerate(reversed(s)):
        num += (10**i) * int(c)
    return num

@lru_cache
def append(s, c):
    if s == '0':
        s = c
    else:
        s += c
    return s

@lru_cache
def mult(s, ins):
    m = ins[1:]
    if s == '0':
        return s
    else:
        return str(to_digits(s) * to_digits(m))

@lru_cache
def div(s, ins):
    m = ins[1:]
    if s == '0':
        return s
    else:
        return str(floor(to_digits(s) / to_digits(m)))

@lru_cache
def replace(s, ins):
    s = list(s)
    for (i, c) in enumerate(s):
        if c == ins[0]:
            s[i] = ins[-1]
    return ''.join(s)

@lru_cache
def to_oct(s):
    return oct(to_digits(s))[2:]

@lru_cache
def bksp(s):
    if len(s) == 1:
        return '0'
    else:
        return s[:-1]

@lru_cache
def apply_ins(s, i):
    if len(i) == 1:
        s = append(s, i)
    elif i[0] == '*':
        s = mult(s, i)
    elif i[0] == '/':
        s = div(s, i)
    elif i[1] == '-':
        s = replace(s, i)
    elif i[0] == 'o':
        s = to_oct(s)
    elif i[0] == 'b':
        s = bksp(s)
    return s

# PART I

seen = []
n = len(input)
for i1 in range(n):
    if input[i1][0] in ['*', '/', 'b', 'o']:
        continue
    for i2 in range(n):
        for i3 in range(n):
            out = apply_ins('0', input[i1])
            out = apply_ins(out, input[i2])
            out = apply_ins(out, input[i3])
            # print(input[i1], input[i2], input[i3], out)
            if out not in seen:
                seen.append(to_digits(out))

total = sum(list(set(seen)))
print(total)

# PART II

def get_next(s, instructions, visited, seen):
    for ins in instructions:
        if (s, ins) not in visited:
            visited.add((s, ins))
            out = apply_ins(s, ins)
            if len(out) <= 4:
                seen.add(to_digits(out))
                get_next(out, instructions, visited, seen)

seen = {0}
get_next('0', input, set(), seen)
print(sum(seen))