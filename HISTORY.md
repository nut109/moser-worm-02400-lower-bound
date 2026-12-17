# Development & Verification History

## `v1.1.2` (2026-12-17) — Embed Zenodo Software Archive & Standalone Preprint DOIs

- **Zenodo permanent DOIs minted & cross-linked:**
  - **Software Archive Concept DOI:** `10.5281/zenodo.25318256` (initially minted on Release `v1.1.1` as version DOI `10.5281/zenodo.25318257`; resolves automatically to latest release `v1.1.2`).
  - **Standalone Preprint DOI:** `10.5281/zenodo.25318279` (`paper/main.pdf`, CC BY 4.0).
  - Embedded both DOIs into `paper/main.tex` (Appendix B `Code and data availability`), `paper/main.pdf`, `README.md` (badges + metadata + BibTeX), `CITATION.cff`, and `.zenodo.json` (`related_identifiers`), with zero changes to SHA-pinned `code/`, `certs/`, or `logs/`.

## `v1.1.1` (2026-12-17) — Pre-Submission Manuscript Refinements (PR #2, by `87Bond`) & Doc Alignment
- **Framework attribution & prior-work accuracy (`paper/main.tex`):** Explicitly credited Keller (`arXiv:2609.21968`, §3.2–3.5, Lemmas 3.2–3.6, eq. (3.5), App. A) across Lemmas 3.1, 3.2, 5.1, 5.3 and the box-subdivision framework, separated prior framework vs. new contributions before Theorem 1.1, corrected the convex upper-bound chain (NPL 1992 `0.27524` $\to$ Wang 2006 `0.270912` $\to$ Wetzel $\pi/12$ $\to$ Keller `0.24633...`; noting Norwood–Poole 2003 `0.260437` is non-convex), tightened the Abstract, scoped `[0.24, 0.24633...]` to $\alpha = M_\pm$ only, marked floating-point observations explicitly, added Appendix B's `Code and data availability` paragraph and `verify_cert.cpp` function map, and clarified that `verify_cert.cpp` shares its exact `__int128` arithmetic kernel with the prover.
- **Repository metadata alignment:** Aligned `README.md`, `.zenodo.json`, `HISTORY.md`, `Makefile`, and `.github/workflows/verify.yml` wording with the merged PR #2 manuscript (zero changes to SHA-pinned `code/`, `certs/`, or `logs/`).

## `v1.1.0` (2026-12-17) — Two-Layer Static Certificate Architecture, Standalone Zero-Float Checker & Formal Definition Tightening

- **Two-layer verification split (`code/emit_cert.cpp` + `code/verify_cert.cpp`):**
  - Added Layer-2 standalone checker `code/verify_cert.cpp` (SHA-256 `9dd8db18ff811d26cdf6a986cf00b16f4ce5361a6d19328e0fdceaecfda20bb0`): pure ISO C++17 (`-Wall -Wextra -Werror -UNDEBUG`), containing **zero `double`/`float` types, zero `<cmath>` calls, zero convex-hull/Frank–Wolfe heuristics, and zero external dependencies** (enforced in `Makefile` and GitHub Actions CI), sharing its exact `__int128` arithmetic kernel with the prover.
  - Added Layer-1 prover/emitter `code/emit_cert.cpp` (SHA-256 `9851d754cc743d455f07e67ac6eb3e1619cd3fde3bcfde3ba033d36912798400`) serializing compact, parent-before-child topologically ordered binary proof certificates (`MW24CERT` v1).
  - Generated and compressed all five static binary certificates on the 122-core AMD EPYC 9354 server (`969 MB` total `.bin.gz`: `cert_M0.bin.gz` 23 KB, `cert_L.bin.gz` 40 MB, `cert_R1.bin.gz` 463 MB, `cert_R2A.bin.gz` 211 MB, `cert_R2B.bin.gz` 255 MB; all five published on Release `v1.1.0` with full hashes in `CERT_SHA256SUMS`, and `certs/cert_M0.bin.gz` tracked in-repo).
  - Replayed **100% of all six regions** from gzip streams (`gzip -dc cert_*.bin.gz | ./verify_cert * -`) in **`255.40s` (`4.26 min`)** (`M1` 3.56s, `M0` 1.19s, `L` 7.38s, `R1` 128.56s, `R2A` 50.47s, `R2B` 64.25s), confirming bit-for-bit identical leaf and node counts (`60,745,294` leaves, `121,750,791` nodes + 9 slabs), zero missing/orphan/duplicate chunks, and instant rejection under single-byte tamper tests.
- **Unconditional definitions & continuous-to-finite rigor in `paper/main.tex`:**
  - Formalized $\mathcal{A}_1$, $\lambda_2$, $M_\pm$, and $M_+$ with explicit set-theoretic quantifiers in the Abstract, Introduction, and Theorem 1.1 (no compactness, closedness, boundedness, or symmetry assumed; arbitrary convex covers reduced to compact closures via Lemma 3.2 and $\lambda_2(\partial C)=0$).
  - Added explicit continuous-to-finite monotonicity/inclusion proofs for Region M0 (Proposition 4.4) and box-uniform geometric soundness for Regions L/R (Section 5), plus Table 5 and full SHA-256 manifest in Appendix B (14-page `paper/main.pdf`, 0 warnings / 0 overfulls).

## `v1.0.2` (2026-12-17) — Coauthor Metadata, Manuscript Polish & TikZ Geometric Figures

- **Coauthor attribution:** Added coauthor **Shibo Zheng** (`2023151610075@stu.scu.edu.cn`, ORCID `0009-0006-4347-0098`) across `paper/main.tex` (`\author` and `pdfauthor`), `CITATION.cff`, `.zenodo.json`, and `README.md` (already present in `LICENSE`).
- **Manuscript writing & notation polish (zero changes to SHA-pinned `code/` or `logs/`):**
  - Tightened the Abstract and replaced the fixed-point floor slip `+\lfloor c_{\mathrm{lo}}/2\rfloor` with the exact real-valued surplus `+\frac{c}{2}(b_{\mathrm{poly}} - w_P(u))`.
  - Standardized semidirect product notation to $\mathbb{R}^2 \rtimes O(2)$ / $\mathbb{R}^2 \rtimes SO(2)$, introduced $M_+$ alongside $M_\pm$ in the opening paragraph, and unified norm and worm-index notation.
  - Eliminated symbol overloads in Lemma 5.1 (pentagon vertices $A_0, \dots, A_4$) and Lemma 5.3 (normalized multiaffine coordinates $z \in [-1,1]^{4N_B}$, pre-rotated vertices $v_a^{(0)}$, explicit vertex indices $P_{t_{2,i}}, P_{b_{2,i}}$), and introduced the three sound branch-and-bound operations (leaf certification, closed-overlap contraction, exact bisection) directly before Proposition 5.4.
  - Added two pure-TikZ vector figures (**Figure 1**: exact-scale witness gallery + six-region $\phi_T$ partition bar; **Figure 2**: geometry of the Broadworm Width-Deficit Certificate, Lemma 5.2), added **Section 6 (Concluding Remarks)**, and refined Tables 1, 2, and 4.
  - Rebuilt 13-page `paper/main.pdf` (`0 errors, 0 warnings, 0 overfull hboxes`) with `make sha256` unchanged (8/8 OK).

## `v1.0.1` (2026-12-17) — Independent Second-Machine Reproduction, Review Refinements & `M_+` Corollary

### Independent Audit & Second-Machine Reproduction (PR #1, by `87Bond`)
- **Full cross-architecture reproduction:** `code/seal_02400_exact.cpp` was audited in full, compiled with 0 warnings under both Apple clang 21 and GCC 16.2 on Apple M4 (10 cores, macOS), and re-run across all five certification modes (`M`, `L`, `R2A`, `R2B`, `R1`) — **all 5 modes sealed with exit 0, exact tree-conservation assertions, and zero soundness errors** (Mode M identical to the archived server log; sliver leaf counts within ~0.1–0.3% as expected from untrusted floating-point heuristic differences across ARM64 vs x86_64).
- **Manuscript & credit refinements:** Credited **Lech Mazur** (`Mazur2026`, Sept 2026 preprint proving $M_\pm, M_+ > 0.23743658$) in the bibliography, Introduction, and Section 4; corrected the KPS (2013) witness summary; clarified that `0.23943903` is Keller's best numerically found four-worm placement (arXiv:2609.21968, Fig. 2); accurately re-labeled `code/verify_primitives_fuzz.cpp` as a test harness (since it `#include`s the verifier); and scoped Introduction item (1) around $H^*$ with an explicit cross-reference to Remark 5.5.
- **Zero-shared-code Python checks (`checks/`):** Added `checks/check_witnesses.py` (50-digit `mpmath` audit of $W_{\mathrm{cal},24}$ and all 20 cap-worms), `checks/check_shoelace5.py` (`sympy` symbolic proof of Lemma 5.1(i) + 24-ordering orbit cover + $m=5$ vs $m=6$ ratio search), and `checks/check_wdef.py` (574 random convex polygons confirming sharpness of Lemma 5.2 to $-7.12 \times 10^{-13}$).

### Follow-Up Polish (Zero Changes to SHA-Pinned `code/` or `logs/`)
- Added **Corollary 1.2** ($M_+ \ge M_\pm \ge 0.240000000000$ for orientation-preserving $SE(2)$ convex universal covers) to `paper/main.tex` and `README.md`.
- Updated `README.md` badges (linking `Verification: 100% Certified` to `logs/` and adding the GitHub Actions CI badge) and added an explicit provenance note documenting the archived server log headers vs `make verify-all-logged`.
- Recompiled `paper/main.pdf` (0 errors, 0 warnings, 0 overfull hboxes) with `SHA256SUMS` completely unchanged (8/8 OK).

## `v1.0.0` (2026-12-16) — Complete Exhaustive Certification of $\alpha = M_{\pm} \ge 0.240000000000$

### Final Certification Summary (122-Core AMD EPYC 9354, `g++ 9.4.0`, `-O3 -UNDEBUG`)
All six regions covering $[0, \pi/3] \subseteq [0, 1.047197551197]$ were certified by the single verbatim binary compiled from `code/seal_02400_exact.cpp` (SHA-256 `b76e68fea39b559e159a530cd16fbbccbda11923b656b7d0ea1e345b44dc3a40`):

- **Region M** (`logs/seal_02400_M.log`, `6.52s`): `W_cal24` (`len <= 999998/1000000`, `b_poly >= 0.438683098484`), Region M1 (9 1D slabs $\ge 0.240044418305$), Region M0 (3D octree: `48,499` leaves, `95,974` nodes, `1,024` roots, `3.84s`).
- **Region L** (`logs/seal_02400_L.log`, `15.51s`, `HO_A0=0.00100 HO_REM=0.00150`): `3,026,390` 9D leaves (`6,051,846` nodes, `1,024` roots) + `45` 12D handoffs $\to$ `1,792` 12D leaves (`3,539` nodes).
- **Region R1** (`logs/seal_02400_R1.log`, `245.75s`, `HO_A0=-0.00500 HO_REM=0.00020`): `27,608,045` 9D leaves (`55,215,066` nodes, `1,024` roots) + `0` 12D handoffs.
- **Region R2A** (`logs/seal_02400_R2A.log`, `101.04s`, `HO_A0=0.00100 HO_REM=0.00150`): `8,776,227` 9D leaves (`17,803,514` nodes, `2,048` roots) + `126,554` 12D handoffs $\to$ `4,646,121` 12D leaves (`9,165,688` nodes).
- **Region R2B** (`logs/seal_02400_R2B.log`, `138.60s`, `HO_A0=0.00100 HO_REM=0.00150`): `10,719,163` 9D leaves (`21,717,822` nodes, `2,048` roots) + `140,772` 12D handoffs $\to$ `5,919,057` 12D leaves (`11,697,342` nodes).
- **Grand Total:** **$60{,}745{,}294$ exact `__int128` leaves ($121{,}750{,}791$ tree nodes) + 9 1D slabs in `507.42s` (`8.46` minutes)**. Every partition verified full-binary-tree conservation ($N_9 = 2(L_9 + H_{12}) - R_9$, $N_{12} = 2L_{12} - H_{12}$).

### Key Operational Finding During `v1.0.0` Server Runs
Environment-variable tuning of `HO_A0` / `HO_REM` (read at L1936–1937 without altering a single byte of code) revealed a sharp geometric complementarity between **Lemma 5.2 (Broadworm Width-Deficit)** and **12D $U_\square$ lifting**:
- Under default `HO_A0 = -0.00500`, `R2A` stayed purely in 9D (`ho=0`) for `383.75M` leaves (`67` min) inside Keller's valley near $\phi_T \approx 0.996$; enabling `HO_A0=0.00100 HO_REM=0.00150` dropped `R2A` to **`101.04s`** (`36.7` 12D leaves/handoff) and `R2B` to **`138.60s`** (`42.0` 12D leaves/handoff).
- Conversely, in `R1` near $\phi_T \approx 0.8825$, the five-worm hull $\{L, T, U_{\mathrm{Keller}}, C_{\mathrm{Keller}}, U_\square\}$ without broadworm width-deficit has a genuine local minimum at $0.2399556 < 0.24$, so premature lifting to 12D (where Lemma 5.2 is disabled) fails to clear $0.24$; keeping `R1` at default `HO_A0=-0.00500 HO_REM=0.00020` allows Lemma 5.2 to exploit the $+0.00129$ width deficit against $b_{\mathrm{poly}}$ and seal `R1` in 9D (`245.75s`, `0` handoffs).

### Mathematical & Algorithmic Upgrades over the `0.2396` Milestone
The prior `0.2396` proof (`seal_023960_exact.cpp`, 13 worms, 7 cap-worms, $\theta_{\mathrm{cut}} = 0.155$, $34{,}811{,}146$ total nodes) went past the area ($\approx 0.23943903$) of Keller's best four-worm placement using $U_\square$. Crossing $0.240000000000$ introduced four advances in `code/seal_02400_exact.cpp`:
1. **26-Worm Witness Family $\mathcal{W}_{26}$:** 5 core worms + $W_{\mathrm{cal},24}$ + 9 Region M1 cap-worms + 11 Region M0 cap-worms.
2. **Region M0 3D Joint Mixed-Area Octree (`certify_region_M0_3D`, L303–646):** Certifies $\theta \in [0.170, 0.220]$ via joint support $h_{C'}(u) \ge \max(0, \max_{k=0..4} P_k\cdot u)$ in `48,499` exact 3D leaves (`3.84s`).
3. **Broadworm Width-Deficit Certificate (`build_cand_poly_exact`, L1251–1329, Lemma 5.2):** Adds exact multiaffine linear surplus $+\lfloor c_{\mathrm{lo}}/2\rfloor(b_{\mathrm{poly}} - (t_2 - b_2)\cdot u)$ whenever pairwise interior-disjoint outer triangles exist in $C' \setminus P$.
4. **Dependency-Free C++17 Work-Stealing Scheduler (L2118–2214):** Pure `<thread>` / `<mutex>` / `<condition_variable>` work-stealing over a shared `std::vector<Box9>` with exact binary-tree conservation assertions.

### White-Box Soundness Audit & Cross-Check (2026-12-16)
Full 2,238-line white-box audit + 6-suite ASan/UBSan test harness (`code/verify_primitives_fuzz.cpp`, `logs/verify_primitives_fuzz.log`; it `#include`s the online prover and tests its functions directly) confirmed **zero soundness defects** (including `38,850` adversarial $(A_+, A_-)$ checks on Lemma 5.2 with 0 violations).

#### Transparent Record of Cosmetic Stale Comments in `code/seal_02400_exact.cpp`
Archived **verbatim** so SHA-256 matches all five certification logs byte-for-byte; three non-functional comments carry legacy wording:
1. **Lines 7–25 (file header):** Mentions the earlier `0.2396` 13-worm / `[0.155, 0.892]` split, whereas the compiled code implements `TARGET_MILLI_MICRO = 240000000000LL`, `cut = 0.170`, 9 M1 cap-worms, and 11 M0 cap-worms.
2. **Line 300 (above `certify_region_M0_3D`):** Reads `theta in [0.155, 0.220]`, whereas lines 569 & 643 certify `[170000000000LL, 220000000000LL]`.
3. **Line 667 (above `m0_pool`):** Reads `10 dedicated rational cap-worms`, whereas `m0_pool` (L668–680) defines **11** dedicated worms (making $5 + 1 + 9 + 11 = 26$ distinct worms).
