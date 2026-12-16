"""Independent checks of the witness data (Python; shares no code with code/*.cpp).

1. W_cal24: the vertices in the code equal those in the paper; length < 1, strictly convex hull,
   and minimum width >= b_poly = 0.438683098484.
2. The 20 cap-worms: the parameters in code/seal_02400_exact.cpp equal Table 1 of paper/main.tex,
   m + sum(w) = 1 exactly, and pi/3 < beta_1 < ... < beta_r < pi/2.
Run from anywhere:  python3 checks/check_witnesses.py
"""
import os, re
import mpmath as mp
import numpy as np

mp.mp.dps = 50
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(ROOT, "code", "seal_02400_exact.cpp")).read()
tex = open(os.path.join(ROOT, "paper", "main.tex")).read()

# ---- 1. W_cal24: read the 13 right-half points from the code and from Section 2.2 of the paper ----
pt = lambda text: [(int(a), int(b)) for a, b in re.findall(r"\((\d+),\s*(\d+)\)", text.replace("{", "(").replace("}", ")"))]
code_pts = pt(src[src.index("right_pts = {"):src.index("std::vector<std::pair<i128, i128>> H;")])
tex_pts = pt(tex[tex.index("right-half lattice points"):tex.index("Form the mirror-symmetric")])
assert len(code_pts) == 13 and code_pts == tex_pts, "W_cal24 vertices differ between code and paper"
R = code_pts
H = [(-x, y) for (x, y) in R[12:0:-1]] + R          # p_0 .. p_24, coordinates in units of 1e-6
assert len(H) == 25
length = sum(mp.sqrt((H[i + 1][0] - H[i][0]) ** 2 + (H[i + 1][1] - H[i][1]) ** 2) for i in range(24)) / 10 ** 6
assert length < 1
n = len(H)
for k in range(n):                                   # closed 25-gon is strictly convex and CCW
    A, B, C = H[k], H[(k + 1) % n], H[(k + 2) % n]
    assert (B[0] - A[0]) * (C[1] - B[1]) - (B[1] - A[1]) * (C[0] - B[0]) > 0
width = min(mp.mpf(max(d) - min(d)) / mp.sqrt(ex * ex + ey * ey) / 10 ** 6
            for ex, ey, d in ((H[(k + 1) % n][0] - H[k][0], H[(k + 1) % n][1] - H[k][1],
                               [x * (H[(k + 1) % n][1] - H[k][1]) - y * (H[(k + 1) % n][0] - H[k][0]) for (x, y) in H])
                              for k in range(n)))
assert width >= mp.mpf("0.438683098484")
P = np.array(H, dtype=float) / 1e6                   # dense scan over all directions as a sanity check
ang = np.linspace(0, np.pi, 1000001)
proj = np.cos(ang)[:, None] * P[:, 0] + np.sin(ang)[:, None] * P[:, 1]
scan = (proj.max(1) - proj.min(1)).min()
assert -1e-12 < scan - float(width) < 1e-7          # a sampled direction can only overshoot the minimum
print(f"W_cal24: length = {mp.nstr(length, 12)} < 1, strictly convex hull, "
      f"min width = {mp.nstr(width, 15)} >= b_poly = 0.438683098484 (direction scan {scan:.12f})")

# ---- 2. cap-worms: code vs paper table, unit length, angle constraints ----
def parse_code(block):
    out = []
    for m in re.finditer(r"\{sc6\((\d+)\), \{([^}]*)\}, \{([^}]*)\}", block):
        out.append((int(m.group(1)), [int(x) for x in re.findall(r"sc3\((\d+)\)", m.group(2))],
                    [int(x) for x in re.findall(r"sc6\((\d+)\)", m.group(3))]))
    return out
m1 = parse_code(src[src.index("std::vector<CapWorm> m1_worms"):src.index("for (auto& w : m1_worms)")])
m0 = parse_code(src[src.index("std::vector<CapWorm> m0_pool"):src.index("for (auto& w : m0_pool)")])
assert (len(m1), len(m0)) == (9, 11)
tab = {}
for kind, idx, mm, b, w in re.findall(r"\$([KJ])\^\{\((\d+)\)\}\$ & \$(\d+)\$ & \$([\d, ]+)\$ & \$([\d, ]+)\$", tex):
    tab[(kind, int(idx))] = (int(mm), [int(x) for x in b.split(",")], [int(x) for x in w.split(",")])
assert len(tab) == 20
for i, wm in enumerate(m1):
    assert tab[("K", i + 1)] == wm, ("K", i + 1)
for i, wm in enumerate(m0):
    assert tab[("J", i + 1)] == wm, ("J", i + 1)
for mm, b, w in m1 + m0:
    assert mm + sum(w) == 10 ** 6 and len(b) == len(w) and all(x > 0 for x in w)
    assert b == sorted(set(b)) and all(mp.pi / 3 < mp.mpf(x) / 1000 < mp.pi / 2 for x in b)
print("cap-worms: 9 + 11 parameter sets in the code equal Table 1; each has m + sum(w) = 1 exactly "
      "and pi/3 < beta_1 < ... < beta_r < pi/2")
