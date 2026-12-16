"""Independent check of Lemma 5.1(i): for any 5 points Q_0..Q_4, F(Q) <= area(conv Q).

Symbolic part: the 7 positive-triangle identities, the orbit count (8 orbits cover all 24
directed 5-cycles), and the pentagram normal form 2(area - F) = uv - av - bu + a + b with
Delta_123 = uv - av - bu + u and Delta_234 = uv - av - bu + v.
Numeric part: a multistart search for max F/area(conv) finds 1 for m = 5 and 2 for m = 6
(the reason rings with m >= 6 need the fan or chord criteria).
"""
import itertools
import numpy as np
import sympy as sp
from scipy.optimize import minimize
from scipy.spatial import ConvexHull

xs, ys = sp.symbols("x0:5"), sp.symbols("y0:5")
P = list(zip(xs, ys))
def tri(i, j, k):
    (a, b), (c, d), (e, f) = P[i], P[j], P[k]
    return sp.Rational(1, 2) * ((c - a) * (f - b) - (d - b) * (e - a))
def F(o):
    return sp.Rational(1, 2) * sum(P[o[r]][0] * P[o[(r + 1) % 5]][1] - P[o[r]][1] * P[o[(r + 1) % 5]][0] for r in range(5))
area = F((0, 1, 2, 3, 4))
claims = {
    (0, 1, 2, 3, 4): 0,
    (0, 4, 3, 2, 1): 2 * area,
    (0, 1, 2, 4, 3): tri(0, 3, 4) + tri(2, 3, 4),
    (0, 1, 3, 4, 2): tri(0, 2, 4) + tri(1, 2, 3),
    (0, 1, 4, 3, 2): tri(0, 2, 3) + tri(0, 3, 4) + tri(1, 2, 4) + tri(2, 3, 4),
    (0, 2, 1, 4, 3): tri(0, 1, 2) + tri(0, 3, 4) + tri(1, 2, 4) + tri(2, 3, 4),
    (0, 3, 1, 4, 2): tri(0, 1, 2) + tri(0, 2, 3) + tri(0, 2, 4) + tri(1, 3, 4),
}
for order, rhs in claims.items():
    assert sp.expand(area - F(order) - rhs) == 0, order
canon = lambda o: tuple(o[o.index(0):] + o[:o.index(0)])
covered = {canon(tuple((v + s) % 5 for v in rep)) for rep in list(claims) + [(0, 2, 4, 1, 3)] for s in range(5)}
assert all(canon((0,) + p) in covered for p in itertools.permutations(range(1, 5)))
x2, y2, x3, y3 = sp.symbols("x2 y2 x3 y3")
sub = {xs[0]: 0, ys[0]: 0, xs[1]: 1, ys[1]: 0, xs[4]: 0, ys[4]: 1, xs[2]: x2, ys[2]: y2, xs[3]: x3, ys[3]: y3}
a, b, u, v = y2, x3, x2 + y2 - 1, x3 + y3 - 1
assert sp.expand(2 * (area - F((0, 2, 4, 1, 3))).subs(sub) - (u * v - a * v - b * u + a + b)) == 0
assert sp.expand(2 * tri(1, 2, 3).subs(sub) - (u * v - a * v - b * u + u)) == 0
assert sp.expand(2 * tri(2, 3, 4).subs(sub) - (u * v - a * v - b * u + v)) == 0
print("Lemma 5.1(i): 7 identities, orbit cover of all 24 orderings, and pentagram normal form verified symbolically")

def ratio(z, m):
    Q = z.reshape(m, 2)
    try:
        A = ConvexHull(Q).volume
    except Exception:
        return 0.0
    Fq = 0.5 * sum(Q[r, 0] * Q[(r + 1) % m, 1] - Q[r, 1] * Q[(r + 1) % m, 0] for r in range(m))
    return Fq / A if A > 1e-9 else 0.0
rng = np.random.default_rng(1)
best = {}
for m in (5, 6):
    best[m] = max(-minimize(lambda z: -ratio(z, m), rng.normal(size=2 * m), method="Nelder-Mead",
                            options={"maxiter": 4000, "xatol": 1e-10, "fatol": 1e-12}).fun for _ in range(150))
assert best[5] <= 1 + 1e-9 and best[6] > 1.5
print(f"multistart max F/area(conv): m=5 -> {best[5]:.9f}, m=6 -> {best[6]:.6f}")
