import heapq

def dijkstra(G, start):
    distances = {node: float("inf") for node in G}
    predecessors = {node: None for node in G}
    distances[start] = 0
    queue = [(0, start)]

    while queue:
        distance, node = heapq.heappop(queue)

        # Ignore outdated entries in the heap
        if distance > distances[node]:
            continue

        for neighbor, weight in G[node].items():
            new_distance = distance + weight
            if new_distance < distances[neighbor]:
                distances[neighbor] = new_distance
                predecessors[neighbor] = node
                heapq.heappush(queue, (new_distance, neighbor))

    return distances, predecessors

with open("input.txt", "r") as f:
    data = f.readlines()

G = {}

def add_edge(G, start, end):
    start = int(start)
    end = int(end)
    if start not in G:
        G[start] = {}
    if end not in G[start]:
        G[start][end] = 1
    if end not in G:
        G[end] = {}
    if start not in G[end]:
        G[end][start] = 1 
    return G

for row in data:
    start, ends = row.split('-')
    for end in ends.split(','):
        G = add_edge(G, start, end)

print("Input:")
print(G)

corners = []
for node in G:
    if len(G[node].keys()) == 2:
        corners.append(node)

for node in G:
    if node not in corners:
        distances, predecessors = dijkstra(G, node)
        if distances[corners[0]] == distances[corners[1]] == distances[corners[2]] == distances[corners[3]]:
            print(f"Part I: {node}")
        
# PART II

target = 2026

# Find the orientation of the corners. We know that points 1, 2, 3 are oriented as:
#
#                   2                        
#    1 
#         3
#
# so if we progress a diagonal wave from the top-left it'll hit 1 first
# we can then find the relative diagonal that hits 2026.
for c in corners:
    distances, _ = dijkstra(G, c)
    if distances[1] < distances[2] < distances[3]:
        tl = c

distances, _ = dijkstra(G, tl)
d1 = distances[1]
d2 = distances[2]
d3 = distances[3]
dt = distances[2026]

d2026, _ = dijkstra(G, 2026)
t1, t2, t3 = d2026[1], d2026[2], d2026[3]

# we don't know the coords for the top-left corner though, but we can calibrate
# those using the coords of 1, 2, 3
distances_2026, _ = dijkstra(G, 2026)

# Calibrate using the coords of 1, 2, 3
# Note that we can't uniquely determine the coords of the top-left, there's multiple valid solutions
# based on the 1, 2, 3 coords but they will all give the same coords for 2026
for i in range(29):
    for j in range(56):
        if (abs(47-i) + abs(30-j)) == d1 and (abs(29-i) + abs(59-j)) == d2 and (abs(56-i) + abs(35-j)) == d3:            
            # Walk the exact Manhattan diamond of radius dt centered at (i, j)
            for di in range(i - dt, i + dt + 1):
                rem = dt - abs(di - i)
                for dj in ({j - rem, j + rem}):
                    if (abs(47-di) + abs(30-dj)) == distances_2026[1] and (abs(29-di) + abs(59-dj)) == distances_2026[2] and (abs(56-di) + abs(35-dj)) == distances_2026[3]:            
                        print(di, dj)
                else:
                    continue
    else:
        continue