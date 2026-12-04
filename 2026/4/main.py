with open("input.txt", "r") as f:
    barcodes = f.readlines()

total = 0

# PART I

for b in barcodes:
    b = b.strip('\n')
    # minimum length of instructions is unique symbols in barcode (minus ?)
    uniques = set(b) - {'?'}
    min_length = len(uniques)
    # for each length we can check if it's possible to complete the barcode because the non-? entries force constraints on the instructions
    found = False
    l = min_length
    if l == 0:
        total += 1
    else:
        while not found:
            mask = ['?'] * l
            for (i, ch) in enumerate(b):
                if ch != '?':
                    if mask[i % l] == '?' or mask[i % l] == ch:
                        mask[i % l] = ch
                        found = True
                    else:
                        found = False
                        break
            if found:
                total += l
                continue
            l += 1

print(total)

# PART II

total = 0

b = ''
for bc in barcodes:
    b = b + bc.strip('\n')

# minimum length of instructions is unique symbols in barcode (minus ?)
uniques = set(b) - {'?'}
min_length = len(uniques)
# for each length we can check if it's possible to complete the barcode because the non-? entries force constraints on the instructions
found = False
l = min_length
if l == 0:
    total += 1
else:
    while not found:
        mask = ['?'] * l
        for (i, ch) in enumerate(b):
            if ch != '?':
                if mask[i % l] == '?' or mask[i % l] == ch:
                    mask[i % l] = ch
                    found = True
                else:
                    found = False
                    break
        if found:
            total += l
            continue
        l += 1

print(total)
