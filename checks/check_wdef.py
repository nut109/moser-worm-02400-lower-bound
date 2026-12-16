"""Independent adversarial test of Lemma 5.2 (broadworm width-deficit certificate).

For random convex polygons P and directions u that satisfy hypotheses (1)-(3), minimise
area(conv(P u {A+, A-})) - area(P) over points A+, A- with Y(A+) - Y(A-) = b > w_P(u), and
compare with the lemma's bound c/2 (b - w_P(u)), c = min(c+, c-). The ratio
[extra area - c/2 (b - w)] / [c/2 (b - w)] must be >= 0; it reaches 0 (the bound is sharp)
when A+ or A- lies on the extension of a cap edge.
"""
import numpy as np
from scipy.optimize import minimize
from scipy.spatial import ConvexHull

rng = np.random.default_rng(7)
area = lambda Q: ConvexHull(Q).volume
worst, tested = np.inf, 0
for trial in range(3000):
    Q = rng.normal(size=(rng.integers(4, 11), 2)) * rng.uniform(0.05, 1.0, size=2)
    if rng.random() < 0.5:
        Q[:, 1] *= rng.uniform(0.05, 0.4)
    try:
        P = Q[ConvexHull(Q).vertices]                 # CCW hull ring, so F(P) = area(P)
    except Exception:
        continue
    n = len(P)
    g = rng.uniform(0, 2 * np.pi)
    u, tau = np.array([np.cos(g), np.sin(g)]), np.array([np.sin(g), -np.cos(g)])
    X, Y = (lambda p: p @ tau), (lambda p: p @ u)
    k, j = int(np.argmax(P @ u)), int(np.argmin(P @ u))
    t1, t2, t3, b1, b2, b3 = P[(k - 1) % n], P[k], P[(k + 1) % n], P[(j - 1) % n], P[j], P[(j + 1) % n]
    dRt, dLt, hRt, hLt = X(t1) - X(t2), X(t2) - X(t3), Y(t2) - Y(t1), Y(t2) - Y(t3)
    dLb, dRb, hLb, hRb = X(b2) - X(b1), X(b3) - X(b2), Y(b1) - Y(b2), Y(b3) - Y(b2)
    if min(dRt, dLt, dLb, dRb) < 0 or min(hRt, hLt, hLb, hRb) <= 1e-9:
        continue
    sep = (Y(t1) >= Y(b1) or X(t2) >= X(b2)) and Y(t1) >= Y(b3) and Y(t3) >= Y(b1) and (Y(t3) >= Y(b3) or X(b2) >= X(t2))
    c = min(dLt + hLt * dRt / hRt, dRt + hRt * dLt / hLt, dRb + hRb * dLb / hLb, dLb + hLb * dRb / hRb)
    if not sep or c <= 0:
        continue
    w = Y(t2) - Y(b2)
    b = w + rng.uniform(0.001, 0.6) * max(w, 0.05)
    A0 = area(P)
    def slack(z):                                     # z = (X(A+), X(A-), share s of the deficit above t2)
        s = min(max(z[2], 0.0), 1.0)
        Ap = z[0] * tau + (Y(t2) + s * (b - w)) * u
        Am = z[1] * tau + (Y(b2) - (1 - s) * (b - w)) * u
        return area(np.vstack([P, Ap, Am])) - A0 - 0.5 * c * (b - w)
    best = np.inf
    for _ in range(6):
        z0 = np.array([X(t2) + 0.3 * rng.normal(), X(b2) + 0.3 * rng.normal(), rng.random()])
        best = min(best, minimize(slack, z0, method="Nelder-Mead",
                                  options={"xatol": 1e-11, "fatol": 1e-13, "maxiter": 3000}).fun)
    for s in (0.0, 0.5, 1.0):                         # the analytic minimisers: A+- on extended cap edges
        for xp in (X(t2) - dRt / hRt * s * (b - w), X(t2) + dLt / hLt * s * (b - w)):
            for xm in (X(b2) + dLb / hLb * (1 - s) * (b - w), X(b2) - dRb / hRb * (1 - s) * (b - w)):
                best = min(best, slack(np.array([xp, xm, s])))
    worst = min(worst, best / (0.5 * c * (b - w)))
    tested += 1
assert tested >= 300 and worst > -1e-9
print(f"Lemma 5.2: {tested} random configurations satisfying (1)-(3); "
      f"min [extra area - c/2 (b-w)] / [c/2 (b-w)] = {worst:.2e} (>= 0 up to rounding)")
