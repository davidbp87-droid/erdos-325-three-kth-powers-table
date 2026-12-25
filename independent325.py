#!/usr/bin/env python3
"""Independent Python implementation at base 200 (the July 2026
frontier) for Erdős #325: exact f_{k,3}(200^k) for k=4,5,6 by set
construction, distinctness of triple sums for k=7 by exact integer
sets, and the known collision identities as positive controls.
Must agree with `./triples325 200 4 5 6 7`."""
from collections import Counter

B = 200
for k in (4, 5, 6):
    pw = [a ** k for a in range(B + 1)]
    limit = B ** k
    sums = []
    for a in range(B + 1):
        for b in range(a, B + 1):
            ab = pw[a] + pw[b]
            if ab > limit: break
            for c in range(b, B + 1):
                s = ab + pw[c]
                if s > limit: break
                sums.append(s)
    hist = Counter(Counter(sums).values())
    print(f"k={k} base={B} admissible={len(sums)} f={len(set(sums))} "
          f"maxmult={max(hist)} hist={dict(sorted(hist.items()))}")

k = 7
pw = [a ** k for a in range(B + 1)]
sums = set()
n = 0
for a in range(B + 1):
    for b in range(a, B + 1):
        ab = pw[a] + pw[b]
        for c in range(b, B + 1):
            sums.add(ab + pw[c]); n += 1
print(f"k=7 base={B} triples={n} distinct_exact={len(sums)}")
assert len(sums) == n

# positive controls: known collisions must be detected as equal
assert 3**5 + 54**5 + 62**5 == 24**5 + 28**5 + 67**5
assert 3**6 + 19**6 + 22**6 == 10**6 + 15**6 + 23**6
# negative control: a planted false collision is rejected
assert 3**5 + 54**5 + 63**5 != 24**5 + 28**5 + 67**5
print("collision controls passed")
print("PASS independent325")
