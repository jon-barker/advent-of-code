with open("input.txt", "r") as f:
    data = f.readlines()

# data = ['#.###\n', '.##.#\n', '##.##\n', '.#.#.\n', '.##.#\n']
# data = ['#######\n','#######\n', '#######\n', '#######\n', '#######\n', '#######\n', '#######\n']
data = [list(d.strip('\n')) for d in data]

for i, row in enumerate(data):
    for j, ch in enumerate(row):
        if ch == '.':
            data[i][j] = 0
        elif ch == '#':
            data[i][j] = 1
        else:
            data[i][j] = ''

rows = len(data)
cols = len(data[0])
    
# PART I

num_squares = 0
for r0 in range(rows):
    for c0 in range(cols):
        if data[r0][c0] == 1:
            for r1 in range(r0 + 1, rows):
                for c1 in range(c0 + 1, cols):
                    if (r1 - r0 == c1 - c0):
                        if (data[r0][c1] == 1 and data[r1][c0] == 1 and data[r1][c1] == 1):
                            num_squares += 1

print(num_squares)

# PART II

num_squares = 0
# For each starting position
for r0 in range(rows):
    for c0 in range(cols):
        # For each square size
        for s in range(cols - c0):
            if (r0 + s < rows and c0 + s < cols):
                # For each possible rotation
                for rot in range(0, s):
                    # Check if there's a square
                    if data[r0][c0 + rot] == 1:
                        if data[r0 + rot][c0 + s] == 1:
                            if data[r0 + s][c0 + s - rot] == 1:
                                if data[r0 + s - rot][c0] == 1:
                                    num_squares += 1

print(num_squares)