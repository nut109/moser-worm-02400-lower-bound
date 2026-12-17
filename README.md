# A Zero-Float Computer-Assisted Lower Bound of 0.24 for Moser's Convex Worm Problem

[![License: MIT (Code)](https://img.shields.io/badge/Code-MIT-blue.svg)](LICENSE)
[![License: CC BY 4.0 (Manuscript)](https://img.shields.io/badge/Manuscript-CC%20BY%204.0-lightgrey.svg)](https://creativecommons.org/licenses/by/4.0/)
[![Verification: 100% Certified](https://img.shields.io/badge/Verification-100%25%20Certified%20(__int128)-brightgreen.svg)](logs/)
[![CI](https://github.com/nut109/moser-worm-02400-lower-bound/actions/workflows/verify.yml/badge.svg)](https://github.com/nut109/moser-worm-02400-lower-bound/actions/workflows/verify.yml)
[![Preprint DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25318279.svg)](https://doi.org/10.5281/zenodo.25318279)
[![Software DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25318256.svg)](https://doi.org/10.5281/zenodo.25318256)

**Authors:** Fashen Ren (`fren483@connect.hkust-gz.edu.cn`, ORCID: [0009-0006-4822-8620](https://orcid.org/0009-0006-4822-8620)), Shibo Zheng (`2023151610075@stu.scu.edu.cn`, ORCID: [0009-0006-4347-0098](https://orcid.org/0009-0006-4347-0098))  
**Repository:** [github.com/nut109/moser-worm-02400-lower-bound](https://github.com/nut109/moser-worm-02400-lower-bound)  
**Preprint (Zenodo DOI):** [10.5281/zenodo.25318279](https://doi.org/10.5281/zenodo.25318279)  
**Software Archive (Zenodo Concept DOI):** [10.5281/zenodo.25318256](https://doi.org/10.5281/zenodo.25318256)  
**Manuscript:** [paper/main.pdf](paper/main.pdf) (14 pages, LaTeX source in [paper/main.tex](paper/main.tex))

Mathematical manuscript, **two-layer zero-floating-point signed 128-bit integer (`__int128`) verification architecture** (prover/emitter `code/emit_cert.cpp` + standalone zero-float checker `code/verify_cert.cpp` containing **zero `double`/`float`/`<cmath>` and zero search heuristics**), online prover `code/seal_02400_exact.cpp`, a 6-suite ASan/UBSan test harness, independent Python sanity checks (`checks/`), static binary certificates (`MW24CERT` v1, 969 MB compressed across Release `v1.1.0`), and verbatim provenance-stamped certification logs proving that every convex subset $C \subset \mathbb{R}^2$ (no compactness, closedness, boundedness, or symmetry assumed) covering every unit-length rectifiable arc under $E(2) = \mathbb{R}^2 \rtimes O(2)$ has area $\lambda_2(C) \ge 0.24$, and hence

$$M_{+} \;\ge\; \alpha = M_{\pm} \;\ge\; \frac{240000000000}{1000000000000} \;=\; 0.240000000000$$

under the full Euclidean isometry group $E(2) = \mathbb{R}^2 \rtimes O(2)$ (allowing translations, rotations, and reflections), and immediately under the orientation-preserving subgroup $SE(2) = \mathbb{R}^2 \rtimes SO(2)$ as well (Corollary 1.2).

This crosses the $0.24$ barrier for Moser's convex worm problem, surpassing both Ethan Keller's September 2026 theorem ($\alpha \ge 0.239$, arXiv:2609.21968) and the area ($\approx 0.23943903$) of the best joint placement of Keller's four-worm witness family $\{L, T, U_{\mathrm{Keller}}, C_{\mathrm{Keller}}\}$ that Keller reports (found numerically, arXiv:2609.21968 Fig. 2), which caps what that family alone can certify. Building on Keller's placement-box framework and Mazur's mixed-area approach, the exhaustive certification spans **9 1D mixed-area slabs** and **$60{,}745{,}294$ exact `__int128` branch-and-bound leaves ($121{,}750{,}791$ tree nodes)** across all six regions, finishing in **$507.42\text{\,s}$** online and replayed from static `.bin.gz` certificates in **$255.40\text{\,s}$ ($4.26\text{\,min}$)** by the zero-float checker `code/verify_cert.cpp` on a 122-core AMD EPYC 9354 server.

---

## Static Certificate Replay (`code/verify_cert.cpp`)

To minimize the trusted computing base (TCB), every floating-point heuristic (convex-hull construction, Frank–Wolfe optimization, split-axis selection) is eliminated from the standalone checker **`code/verify_cert.cpp`** (SHA-256 `9dd8db18...fda20bb0`; zero `double`, zero `float`, zero `<cmath>`, compiles with `-Wall -Wextra -Werror -UNDEBUG`). The checker shares its exact `__int128` arithmetic kernel (fixed-point primitives, trigonometric enclosures, vertex setup) with the prover and re-checks every computational step of the proof. All five gzipped static certificates (`969 MB` total) are published as assets on **GitHub Release `v1.1.0`** (`cert_M0.bin.gz` is also tracked directly in `certs/`):

| Region | Static Certificate (`Release v1.1.0`) | Raw / `.gz` Size | Chunks | Verified Leaves | Zero-Float Replay | Verification Log |
| :--- | :--- | ---: | ---: | ---: | ---: | :--- |
| **M1** | *Direct 9-slab `__int128` grid* | — | — | `9` slabs ($\ge 0.2400444$) | `3.56s` | [`logs/verify_cert_M1.log`](logs/verify_cert_M1.log) |
| **M0** | [`certs/cert_M0.bin.gz`](certs/cert_M0.bin.gz) | `210 KB` / `23 KB` | `1,024` | `48,499` (3D) | `1.19s` | [`logs/verify_cert_M0.log`](logs/verify_cert_M0.log) |
| **L** | `cert_L.bin.gz` | `103 MB` / `40 MB` | `38,836` | `3,028,182` (9D+12D) | `7.38s` | [`logs/verify_cert_L.log`](logs/verify_cert_L.log) |
| **R1** | `cert_R1.bin.gz` | `1.3 GB` / `463 MB` | `98,946` | `27,608,045` (9D) | `128.56s` | [`logs/verify_cert_R1.log`](logs/verify_cert_R1.log) |
| **R2A** | `cert_R2A.bin.gz` | `604 MB` / `211 MB` | `48,151` | `13,422,348` (9D+12D) | `50.47s` | [`logs/verify_cert_R2A.log`](logs/verify_cert_R2A.log) |
| **R2B** | `cert_R2B.bin.gz` | `729 MB` / `255 MB` | `59,027` | `16,638,220` (9D+12D) | `64.25s` | [`logs/verify_cert_R2B.log`](logs/verify_cert_R2B.log) |
| **Total** | **All 6 Regions (`CERT_SHA256SUMS`)** | **`2.7 GB` / `969 MB`** | **`245,984`** | **`60,745,294` + 9 slabs** | **`255.40s`** | **100% PASS** |

---

## Theorem-to-Artifact Verification Map

Every lemma and computational partition in [`paper/main.pdf`](paper/main.pdf) maps 1-to-1 to verified source code and archived logs (`code/seal_02400_exact.cpp` SHA-256 `b76e68fea39b559e159a530cd16fbbccbda11923b656b7d0ea1e345b44dc3a40`):

| Paper Component | $\phi_T$ / Domain | Online Prover (`code/seal_02400_exact.cpp`) | Archived Log | Exact Certified Counts & Runtime |
| :--- | :--- | :--- | :--- | :--- |
| **Zero-float `__int128` primitives & trig** (App. A) | Scale $S = 10^{12}$, `-UNDEBUG` | `mul_dn/up`, `iv_*`, `cos_lo/hi_0_2`, `*_point_iv` (L60–142) | [`logs/verify_primitives_fuzz.log`](logs/verify_primitives_fuzz.log) | **PASS** (Suites 1–2, ASan+UBSan, 0 errors) |
| **Broadworm $W_{\mathrm{cal},24}$** (Sec. 2.2) | 25 vertices, 24 segments | `certify_W_cal24` (L148–188) | [`logs/seal_02400_M.log`](logs/seal_02400_M.log) + Fuzz Suite 3 | **Certified** (`len <= 0.999998`, `b_poly >= 0.438683098484`) |
| **Region M1** (Prop. 4.3, 9 cap-worms) | Folded $\theta \in [0.220, \pi/6]$ | `certify_region_M1` (L217–298, L654–665) | [`logs/seal_02400_M.log`](logs/seal_02400_M.log) | **Certified** (`>= 0.240044418305` across all 9 slabs, `2.68s`) |
| **Region M0** (Prop. 4.4, 3D joint octree) | Folded $\theta \in [0.170, 0.220]$ | `certify_region_M0_3D` (L303–646, L668–682) | [`logs/seal_02400_M.log`](logs/seal_02400_M.log) | **Certified** (`48,499` 3D leaves, `95,974` nodes, `3.84s`; Mode M `6.52s`) |
| **Shoelace & Lemma 5.2 Width-Deficit** | $m \le 5$ / fan / chord / width-deficit | `verify_list_geom_exact`, `build_cand_poly_exact` (L1186–1329) | [`logs/verify_primitives_fuzz.log`](logs/verify_primitives_fuzz.log) | **PASS** (`38,850` adversarial Lemma 5.2 checks $\to$ 0 violations) |
| **Region L** (Prop. 5.4, Left Sliver) | $[0,\; 0.170000000000]$ | `main` mode `L` (`1,024` roots) | [`logs/seal_02400_L.log`](logs/seal_02400_L.log) | **Certified** (`3,026,390` 9D + `45` HO $\to$ `1,792` 12D, `15.51s`) |
| **Region R1** (Prop. 5.4, Right-Inner) | $[0.877197551196,\; 0.962197551197]$ | `main` mode `R1` (`1,024` roots) | [`logs/seal_02400_R1.log`](logs/seal_02400_R1.log) | **Certified** (`27,608,045` 9D + `0` HO, `245.75s`) |
| **Region R2A** (Prop. 5.4, Valley-Core) | $[0.962197551196,\; 1.004697551197]$ | `main` mode `R2A` (`2,048` roots) | [`logs/seal_02400_R2A.log`](logs/seal_02400_R2A.log) | **Certified** (`8,776,227` 9D + `126,554` HO $\to$ `4,646,121` 12D, `101.04s`) |
| **Region R2B** (Prop. 5.4, Right-Edge) | $[1.004697551196,\; 1.047197551197]$ | `main` mode `R2B` (`2,048` roots) | [`logs/seal_02400_R2B.log`](logs/seal_02400_R2B.log) | **Certified** (`10,719,163` 9D + `140,772` HO $\to$ `5,919,057` 12D, `138.60s`) |
| **Global Total** | $[0,\; \pi/3] \subseteq [0,\; 1.047197551197]$ | All 5 modes (`M, L, R1, R2A, R2B`) | [`SHA256SUMS`](SHA256SUMS) | **$60{,}745{,}294$ exact leaves ($121{,}750{,}791$ nodes), `507.42s`** |

---

## Repository Layout

```text
moser-worm-02400-lower-bound/
├── paper/
│   ├── main.tex                       # Full LaTeX manuscript (with Appendices A & B)
│   └── main.pdf                       # Compiled manuscript PDF (0 errors, 0 warnings, 0 overfull hboxes)
├── code/
│   ├── verify_cert.cpp                # Standalone ZERO-FLOAT __int128 static certificate verifier (TCB; zero double/float/<cmath>)
│   ├── emit_cert.cpp                  # Layer-1 prover emitting topologically ordered MW24CERT v1 binary certificates
│   ├── seal_02400_exact.cpp           # Verbatim online zero-float __int128 C++17 prover (2,238 lines, pure <thread>)
│   └── verify_primitives_fuzz.cpp     # 6-suite ASan+UBSan test harness (#includes seal_02400_exact.cpp)
├── certs/
│   └── cert_M0.bin.gz                 # Compressed static MW24CERT v1 certificate for Region M0 (23 KB; L/R1/R2A/R2B on Release v1.1.0)
├── checks/                            # Independent Python checks of the witness data, Lemma 5.1(i) and Lemma 5.2 (see checks/README.md)
├── logs/
│   ├── verify_cert_{M1,M0,L,R1,R2A,R2B}.log  # Provenance-stamped standalone zero-float replay logs (255.40s total)
│   ├── seal_02400_{M,L,R1,R2A,R2B}.log       # Provenance-stamped online certification logs (507.42s total)
│   └── verify_primitives_fuzz.log     # Verbatim ASan/UBSan test-harness log (6/6 suites PASS)
├── .github/workflows/verify.yml       # Continuous integration (SHA-256 + zero-float check + ASan/UBSan + static M0 cert + smoke)
├── Makefile                           # One-command build, verify, static cert verification, full run, and PDF build
├── SHA256SUMS                         # Cryptographic manifest of verified code, certs/cert_M0.bin.gz, and all 12 logs
├── CERT_SHA256SUMS                    # Cryptographic manifest of emit_cert.cpp, verify_cert.cpp, and all 5 Release v1.1.0 .bin.gz certs
├── CITATION.cff                       # Machine-readable citation metadata (v1.1.2, with Zenodo DOIs)
├── .zenodo.json                       # Zenodo archive metadata
├── HISTORY.md                         # Development history (0.2396 -> 0.2400) and white-box audit log
└── LICENSE                            # MIT License (code & logs); manuscript under CC BY 4.0
```

---

## Quick Reproducibility

The verifier uses only standard C++17 (`<thread>`, `<atomic>`, `<mutex>`, `<cassert>`) with **zero external library or OpenMP dependencies** and compiles with **0 warnings** under both `g++` and `clang++` (`-Wall -Wextra -UNDEBUG`).

```bash
# 1. Verify SHA-256 checksums of source code, cert_M0.bin.gz, and all 12 archived logs
make sha256

# 2. Run the 6-suite test harness under ASan + UBSan (~5 s)
make verify-fuzz

# 3. Verify W_cal24 + Region M1 (9 slabs) + static Region M0 cert (+ tamper test) via zero-float verify_cert.cpp (~10 s)
make verify-cert-m

# 4. Replay ANY Release v1.1.0 static certificate stream (L, R1, R2A, R2B) via zero-float verify_cert.cpp
#    (after downloading cert_*.bin.gz from Release v1.1.0 and verifying against CERT_SHA256SUMS)
# gzip -dc cert_L.bin.gz   | ./build/verify_cert L -
# gzip -dc cert_R1.bin.gz  | ./build/verify_cert R1 -
# gzip -dc cert_R2A.bin.gz | ./build/verify_cert R2A -
# gzip -dc cert_R2B.bin.gz | ./build/verify_cert R2B -

# 5. Reproduce W_cal24 + Region M1 + Region M0 online (~6.5 s on 122 cores, ~20 s on 10 cores)
make verify-m

# 6. Run fast subtree smoke tests across Regions L, R1, R2A, and R2B (~3 s)
make verify-smoke

# 7. Re-run the ENTIRE exhaustive proof online (M + L + R1 + R2A + R2B) with provenance headers (~8.5 min on 122 cores)
make verify-all-logged

# 8. Recompile paper/main.pdf from source
make pdf

# 9. Run independent Python sanity checks of witness data, Lemma 5.1(i), and Lemma 5.2 (optional; requires numpy, scipy, sympy, mpmath)
python3 checks/check_witnesses.py
python3 checks/check_shoelace5.py
python3 checks/check_wdef.py
```

> **Note on archived log headers:** The five archived certification logs `logs/seal_02400_{M,L,R1,R2A,R2B}.log` were executed directly in the server's flat working directory on the 122-core AMD EPYC 9354 machine (binary compiled from the exact same SHA-256 `b76e68fe...4dc3a40` with `g++ 9.4.0 -std=c++17 -O3 -pthread -UNDEBUG -Wall -Wextra`), so their headers list `seal_02400_exact.cpp` without a separate `Flags` line. Running `make verify-all-logged` locally reproduces all five partitions into `logs_repro/` with the repository-relative path `code/seal_02400_exact.cpp` and explicit compiler flags. All five modes were also independently rebuilt and sealed from scratch on a second architecture (Apple M4, macOS, Apple clang 21 & GCC 16.2; see `HISTORY.md`).

---

## Key Architectural Highlights

1. **Zero-Float Trusted Computing Base (`-UNDEBUG`).** All certified arithmetic runs in signed 128-bit fixed-point integers (`__int128_t`, scale $S = 10^{12}$) with runtime overflow guards (`|a|, |b| < 10^{18}` $\implies |ab| < 10^{36} < \frac{1}{170}(2^{127}-1)$), exact negative-product floor/ceil rounding, and alternating Taylor trigonometric enclosures. Floating-point code acts strictly as an untrusted oracle proposing split axes, candidate rings, tilt angles, and Frank–Wolfe weights.
2. **Exact 3D Joint Mixed-Area Octree (Region M0).** Bridges the transition band $\theta \in [0.170, 0.220]$ where decoupled 1D $L$/$T$ mixed-area bounds dip below $0.2400$, using the joint support function $h_{C'}(u) \ge \max(0, \max_{k=0..4} P_k \cdot u)$ inside an adaptive 128-bin $\phi$-bisection over $1{,}024$ 3D roots ($48{,}499$ exact leaves in `3.84s`).
3. **Broadworm Width-Deficit Certificate (Lemma 5.2).** Directly couples $W_{\mathrm{cal},24}$'s certified width $b_{\mathrm{poly}} \ge 0.438683098484$ into the 9D multiaffine polynomial lower bound by adding $+\frac{c}{2}(b_{\mathrm{poly}} - (t_2 - b_2)\cdot u)$ whenever pairwise interior-disjoint top and bottom outer triangles exist in $C' \setminus P$. Near $\phi_T \approx 0.8825$ in Region R1, floating-point experiments indicate that the five-worm family $\{L, T, U_{\mathrm{Keller}}, C_{\mathrm{Keller}}, U_\square\}$ without broadworm width-deficit dips to about $0.239956 < 0.24$, whereas Lemma 5.2 certifies it in 9D (numerically $\ge 0.24021$) with zero 12D handoffs.
4. **Exact Binary-Tree Conservation.** Every partition enforces exact full-binary-tree conservation $N_9 = 2(L_9 + H_{12}) - R_9$ and $N_{12} = 2 L_{12} - H_{12}$ before exiting with status 0.

---

## License & Citation

- **Code and certification logs:** [MIT License](LICENSE).
- **Manuscript (`paper/main.tex`, `paper/main.pdf`):** [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

```bibtex
@misc{RenZheng2026Moser024,
  author       = {Ren, Fashen and Zheng, Shibo},
  title        = {A Zero-Float Computer-Assisted Lower Bound of 0.24 for Moser's Convex Worm Problem},
  year         = {2026},
  month        = dec,
  publisher    = {Zenodo},
  doi          = {10.5281/zenodo.25318279},
  note         = {Standalone preprint DOI 10.5281/zenodo.25318279; software archive Concept DOI 10.5281/zenodo.25318256 (two-layer zero-float \_\_int128 certificate checker, static MW24CERT v1 certificates on Release v1.1.0, independent Python checks, and complete certification logs)},
  howpublished = {\url{https://github.com/nut109/moser-worm-02400-lower-bound}}
}
```
