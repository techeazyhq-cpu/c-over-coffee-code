"""Damage the sample files in random ways and check the sanitizer build copes."""
import random, subprocess, sys, pathlib

program = sys.argv[1]
runs = int(sys.argv[2])
random.seed(52)
menu = pathlib.Path("data/menu.txt").read_bytes()
sales = pathlib.Path("data/sales.txt").read_bytes()

def damage(data):
    data = bytearray(data)
    for _ in range(random.randint(1, 6)):
        kind = random.choice(["flip", "delete", "insert", "truncate", "repeat"])
        at = random.randrange(len(data)) if data else 0
        if kind == "flip" and data:
            data[at] = random.randrange(256)
        elif kind == "delete" and data:
            del data[at:at + random.randint(1, 10)]
        elif kind == "insert":
            data[at:at] = bytes(random.randrange(256) for _ in range(random.randint(1, 8)))
        elif kind == "truncate" and data:
            del data[at:]
        elif kind == "repeat" and data:
            data[at:at] = data[at:at + 40] * random.randint(1, 8)
    return bytes(data)

exits = {}
for n in range(runs):
    pathlib.Path("/tmp/m.txt").write_bytes(damage(menu) if n % 2 == 0 else menu)
    pathlib.Path("/tmp/s.txt").write_bytes(damage(sales))
    run = subprocess.run([program, "/tmp/m.txt", "/tmp/s.txt"],
                         capture_output=True, timeout=10)
    exits[run.returncode] = exits.get(run.returncode, 0) + 1
    found_problem = b"Sanitizer" in run.stderr or b"runtime error" in run.stderr
    if found_problem or run.returncode not in (0, 1, 2, 3, 4):
        print("PROBLEM in run", n, "exit", run.returncode)
        print(run.stderr.decode(errors="replace")[:600])
        pathlib.Path(f"/tmp/problem_{n}_m.txt").write_bytes(pathlib.Path("/tmp/m.txt").read_bytes())
        pathlib.Path(f"/tmp/problem_{n}_s.txt").write_bytes(pathlib.Path("/tmp/s.txt").read_bytes())
        sys.exit(1)
print(runs, "damaged runs, no crash. Exit codes seen:", dict(sorted(exits.items())))
