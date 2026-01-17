import random
import os

def write_test(filename, n, m, edges):
    with open(filename, 'w') as f:
        f.write(f"{n} {m}\n")
        for u, v in edges:
            f.write(f"{u} {v}\n")

def generate_random(n, density):
    edges = set()
    max_edges = n * (n - 1) // 2
    target_m = int(max_edges * density)
    
    # Pentru grafuri rare (sparse), generăm muchii direct
    if density < 0.5:
        while len(edges) < target_m:
            u = random.randint(0, n - 1)
            v = random.randint(0, n - 1)
            if u != v:
                if u > v: u, v = v, u
                edges.add((u, v))
    else:
        # Pentru grafuri dense, ștergem din total
        # (Simplificat pentru script: facem tot random pt tema asta)
        for _ in range(target_m):
             u = random.randint(0, n - 1)
             v = random.randint(0, n - 1)
             if u != v:
                if u > v: u, v = v, u
                edges.add((u, v))
    return list(edges)

def generate_star(n):
    edges = []
    center = 0
    for i in range(1, n):
        edges.append((center, i))
    return edges

if not os.path.exists("tests"):
    os.makedirs("tests")

# 1. SMALL (Pt Backtracking) - 5 teste
for i in range(5):
    n = random.randint(15, 35)
    edges = generate_random(n, 0.3) # 30% densitate
    write_test(f"tests/test_small_{i}.in", n, len(edges), edges)

# 2. MEDIUM - 5 teste
for i in range(5):
    n = random.randint(100, 500)
    edges = generate_random(n, 0.1) 
    write_test(f"tests/test_medium_{i}.in", n, len(edges), edges)

# 3. LARGE - 5 teste
for i in range(5):
    n = random.randint(1000, 5000)
    edges = generate_random(n, 0.01) # Grafuri rare ca sa nu avem mil. muchii
    write_test(f"tests/test_large_{i}.in", n, len(edges), edges)

# 4. HUGE - 5 teste
for i in range(5):
    n = random.randint(10000, 20000)
    edges = generate_random(n, 0.001) 
    write_test(f"tests/test_huge_{i}.in", n, len(edges), edges)

# 5. SPECIAL - 5 teste
# Star
edges = generate_star(100)
write_test("tests/test_special_star.in", 100, len(edges), edges)

# Path (Lant)
edges_path = [(i, i+1) for i in range(199)]
write_test("tests/test_special_path.in", 200, len(edges_path), edges_path)

print("25 de teste generate in folderul 'tests/'")