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
distances, predecessors = dijkstra(G, target)
d1 = distances[1]
d2 = distances[2]
d3 = distances[3]

for i in range(29, 57):
    for j in range(30, 60):
        if (abs(47-i) + abs(30-j)) == d1 and (abs(29-i) + abs(59-j)) == d2 and (abs(56-i) + abs(35-j)) == d3:
            print(i, j)