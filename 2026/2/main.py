with open("input.txt", "r", encoding="utf-8") as file:
    program = file.readlines()[0]

steps = {'r': 0, 'o': 1, 'y': 2, 'g': 3, 'b': 4, 'v': 5}

# PART I

pointer = 0
distance = 0

for inst in program:
    if steps[inst] == pointer:
        distance += 6
    elif steps[inst] < pointer:
        distance = distance + (6 - pointer) + steps[inst]
        pointer = steps[inst]
    else:
        distance = distance + (steps[inst] - pointer)
        pointer = steps[inst]

print(distance)

# PART II

pointer = 0
distance = 0
base = 'roygbv'

def where(s, c):
    for (i, ch) in enumerate(s):
        if ch == c:
            return i
    return -1

while len(program) > 0:
    for p in range(pointer, pointer-6, -1):
        p = p % 6
        i = where(program, base[p])
        if i > -1:
            program = program[:i] + program[i+1:]
            if p == pointer:
                distance += 6
            elif p < pointer:
                distance = distance + (6 - pointer) + p
                pointer = p
            else:
                distance = distance + (p - pointer)
                pointer = p
            break
print(distance) 