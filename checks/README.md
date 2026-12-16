# Independent checks (Python)

Three short scripts written during the review of 2026-12-17. They share no code with `code/`: they read
`code/seal_02400_exact.cpp` and `paper/main.tex` only as text, to compare the witness data in the two.
They are sanity checks of the hand-proved parts and of the data, not part of the certificate.

| Script | What it checks | Time (Apple M4) |
| :--- | :--- | :--- |
| `check_witnesses.py` | The 13 right-half vertices of $W_{\mathrm{cal},24}$ are the same in the code and the paper; the arc has length $< 1$; its closed 25-gon is strictly convex; its minimum width is $\ge b_{\mathrm{poly}} = 0.438683098484$ (50-digit `mpmath` over all edge normals, plus a $10^6$-direction scan). The 9 + 11 cap-worm parameter sets in the code equal Table 1 of the paper; each has $m + \sum w_j = 1$ exactly and $\pi/3 < \beta_1 < \dots < \beta_r < \pi/2$. | < 1 s |
| `check_shoelace5.py` | Lemma 5.1(i) for $m = 5$: the seven triangle identities, the pentagram normal form and its two triangle identities (`sympy`), and that the orbits of the eight cases cover all 24 orderings. A multistart search of $\max F/\mathrm{area}(\mathrm{conv})$ gives $1$ for $m = 5$ and about $2$ for $m = 6$, which is why rings with $m \ge 6$ need the fan or chord criteria. | ~35 s |
| `check_wdef.py` | Lemma 5.2 on random convex polygons and directions that satisfy hypotheses (1)–(3): the smallest extra area $\mathrm{area}(\mathrm{conv}(P \cup \{A_+, A_-\})) - \mathrm{area}(P)$ over points with $Y(A_+) - Y(A_-) = b > w_P(u)$ is never below $\frac{c}{2}(b - w_P(u))$. The relative slack reaches $0$ up to rounding, so the bound is sharp. | ~2 min |

Requirements: Python 3 with `numpy`, `scipy`, `sympy` and `mpmath`. Each script exits non-zero if a check fails.

```bash
python3 checks/check_witnesses.py
python3 checks/check_shoelace5.py
python3 checks/check_wdef.py
```

Output on the review machine (numpy 1.26.4, scipy 1.13.1, sympy 1.13.2, mpmath 1.3.0):

```text
W_cal24: length = 0.999985156048 < 1, strictly convex hull, min width = 0.438683098484998 >= b_poly = 0.438683098484 (direction scan 0.438683108921)
cap-worms: 9 + 11 parameter sets in the code equal Table 1; each has m + sum(w) = 1 exactly and pi/3 < beta_1 < ... < beta_r < pi/2
Lemma 5.1(i): 7 identities, orbit cover of all 24 orderings, and pentagram normal form verified symbolically
multistart max F/area(conv): m=5 -> 1.000000000, m=6 -> 1.993841
Lemma 5.2: 574 random configurations satisfying (1)-(3); min [extra area - c/2 (b-w)] / [c/2 (b-w)] = -7.12e-13 (>= 0 up to rounding)
```
