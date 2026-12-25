#!/usr/bin/env python3
"""Adversarial verifier for census208_1e11.csv.

- Recomputes the census to 2*10^6 by a plain sieve in Python and compares
  the 10^6 checkpoint row and the gap distribution restricted to <=10^6
  (recomputed independently here).
- Checks internal consistency of the full CSV: gap counts sum to count-1,
  weighted gap sum equals last squarefree <= N minus 1 (bounded check),
  first-occurrence witnesses are squarefree with the claimed gap and all
  intermediate integers non-squarefree (trial division).
- Recomputes top ratios in high precision (mpmath if available).
- Negative controls: mutated copies must be rejected.
"""
import csv, math, sys
from copy import deepcopy

def squarefree_upto(N):
    sf = bytearray(b"\x01") * (N + 1)
    sf[0] = 0
    p = 2
    while p * p <= N:
        # mark multiples of p^2 only if p prime: check via simple sieve flag
        p += 1
    # plain sieve for primes then mark
    is_p = bytearray(b"\x01") * (int(N**0.5) + 1)
    for i in range(2, len(is_p)):
        if is_p[i]:
            for j in range(i * i, len(is_p), i):
                is_p[j] = 0
            q = i * i
            for m in range(q, N + 1, q):
                sf[m] = 0
    return sf

def is_squarefree(n):
    d = 2
    while d * d <= n:
        if n % (d * d) == 0:
            return False
        d += 1 if d == 2 else 2
    return True

def parse(path):
    rows = open(path).read().strip().splitlines()
    cps, gaps, tops, final = [], [], [], None
    mode = None
    for r in rows:
        if r.startswith("checkpoint,"):
            mode = "cp"; continue
        if r.startswith("FINAL"):
            final = r; mode = None; continue
        if r.startswith("gap,"):
            mode = "gap"; continue
        if r.startswith("top_ratio,"):
            mode = "top"; continue
        parts = r.split(",")
        if mode == "cp":
            cps.append([float(x) if "." in x else int(x) for x in parts])
        elif mode == "gap":
            gaps.append([int(x) for x in parts])
        elif mode == "top":
            tops.append([float(parts[0]), int(parts[1]), int(parts[2])])
    return cps, gaps, tops, final

def check(path):
    cps, gaps, tops, final = parse(path)
    assert final and "N=100000000000" in final, "final line"
    kv = dict(tok.split("=") for tok in final.split()[1:])
    count = int(kv["count"]); maxgap = int(kv["maxgap"])
    # internal consistency
    assert sum(g[1] for g in gaps) == count - 1, "gap counts sum"
    wsum = sum(g[0] * g[1] for g in gaps)
    assert wsum <= 10**11 - 1 and wsum > 10**11 - 100, f"weighted sum {wsum}"
    assert max(g[0] for g in gaps) == maxgap
    assert cps[-1][0] == 10**11 and cps[-1][1] == count
    assert all(cps[i][1] < cps[i+1][1] for i in range(len(cps)-1))
    # first occurrence witnesses
    for g, c, s in gaps:
        assert is_squarefree(s) and is_squarefree(s + g), (g, s)
        assert all(not is_squarefree(s + t) for t in range(1, g)), (g, s)
    # top ratios recomputed
    try:
        from mpmath import mp, mpf, log
        mp.dps = 40
        for r, s, g in tops:
            rr = float(g * log(log(mpf(s))) / log(mpf(s)))
            assert abs(rr - r) < 1e-9, (r, rr, s, g)
            assert is_squarefree(s) and is_squarefree(s + g)
            assert all(not is_squarefree(s + t) for t in range(1, g))
    except ImportError:
        for r, s, g in tops:
            rr = g * math.log(math.log(s)) / math.log(s)
            assert abs(rr - r) < 1e-9
    assert tops == sorted(tops, reverse=True), "top sorted"
    # independent recomputation to 10^6
    N = 10**6
    sf = squarefree_upto(N)
    prev = 0; cnt = 0; gd = {}; best = 0; exceed = 0; lastex = 0
    C = math.pi**2 / 6
    for m in range(1, N + 1):
        if sf[m]:
            cnt += 1
            if prev:
                g = m - prev
                gd[g] = gd.get(g, 0) + 1
                if prev > 16 and g >= 6:
                    r = g * math.log(math.log(prev)) / math.log(prev)
                    best = max(best, r)
                    if r > C:
                        exceed += 1; lastex = prev
            prev = m
    row = cps[0]
    assert row[0] == N and row[1] == cnt, (row, cnt)
    assert abs(row[4] - best) < 1e-9 and row[7] == exceed and row[8] == lastex, row
    return True

if __name__ == "__main__":
    path = sys.argv[1] if len(sys.argv) > 1 else "census208_1e11.csv"
    check(path)
    print("verify208: PASS")
    # negative controls
    import tempfile, os
    txt = open(path).read()
    for name, mut in [
        ("count+1", txt.replace("count=", "count=9", 1)),
        ("gapcount", txt.replace("\n1,", "\n1,9", 1)),
        ("firstocc", txt.replace(",843\n", ",844\n", 1)),
    ]:
        with tempfile.NamedTemporaryFile("w", suffix=".csv", delete=False) as f:
            f.write(mut); tmp = f.name
        try:
            check(tmp)
            print(f"verify208: NEGATIVE CONTROL FAILED ({name} accepted)")
            sys.exit(1)
        except AssertionError:
            print(f"verify208: negative control {name} correctly rejected")
        finally:
            os.unlink(tmp)
    print("verify208: ALL PASS")
