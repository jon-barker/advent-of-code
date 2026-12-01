with open("input.txt", "r", encoding="utf-8") as file:
    content = file.readlines()

count = {}

for c in content:
    c = int(c.rstrip('\n'))
    if c in count:
        count[c] += 1
    else:
        count[c] = 1

sorted_count = dict(sorted(count.items(), key=lambda item: item[1]))

keys = list(sorted_count.keys())

# PART I
print(keys[-1] * keys[-2] * keys[-3])

# PART II
print(keys[0] * keys[1] * keys[2])
