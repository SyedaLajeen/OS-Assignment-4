#!/usr/bin/env python3
import sys, random

if len(sys.argv) != 4:
    print("Usage: python3 gen_matrix.py <rows> <cols> <output_file>")
    sys.exit(1)

rows = int(sys.argv[1])
cols = int(sys.argv[2])
filename = sys.argv[3]

with open(filename, "w") as f:
    # First line: rows cols
    f.write(f"{rows} {cols}\n")
    # Data lines: space-separated floats
    for _ in range(rows):
        row = " ".join(f"{random.uniform(0, 9999):.4f}" for _ in range(cols))
        f.write(row + "\n")
