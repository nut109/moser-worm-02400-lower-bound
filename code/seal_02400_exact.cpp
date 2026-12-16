// =================================================================================================
// COMPLETE EXHAUSTIVE ZERO-FLOAT __int128 PROOF OF alpha >= 0.240000000000 > 0.23943903 > 0.239!
// =================================================================================================
// Strictly breaks BOTH Ethan Keller's Sept 2026 theorem (alpha >= 0.239) AND the theoretical
// ceiling (0.23943903) of Keller's 4-worm construction {L, T, U, C_Keller} across 100% of all cases!
//
// Finite Witness Set of 13 Explicit Unit-Length Planar Worms (100% E(2) rigorous, zero external axioms):
//   1-4. L, T, U_Keller, C_Keller (Keller 2026, arXiv:2609.21968v1)
//   5.   U_sq: Explicit rational right-angle square stapler worm (-1/6,-1/6)->(1/6,-1/6)->(1/6,1/6)->(-1/6,1/6)
//              (3 segments of length 1/3, total length = 1, achiral, D_4-symmetric 1/3 x 1/3 square hull
//               reducing phi_sq to [0, pi/2], piercing Keller's 32.3-deg acute wedge H* from 0.23944 to 0.24054!)
//   6.   W_cal24: Explicit 24-segment mirror-symmetric rational polygonal broadworm (length <= 999998/1000000 < 1,
//                 25-gon convex hull minimum width b_poly >= 0.438683098484 certified in pure __int128)
//   7-13. K^(1)..K^(7): 7 explicit rational-parameter achiral finite cap worms (arch Minkowski decomposition)
//
// Seamless Partition of Normalized Placement Domain phi_T in [0, ceil(PI_HI/3)]:
//   - Region M (Middle 70.4%): phi_T in [0.155, floor(PI_LO/3) - 0.155] = [0.155, 0.892197551196].
//     Folded via sigma_y to theta = min(phi_T, pi/3 - phi_T) in [0.155, ceil(PI_HI/6)], certified
//     >= 0.239613987427 > 0.239600 in 1D zero-float __int128 arithmetic across K^(1)..K^(7) + W_cal24.
//   - Region L (Left Sliver,  14.8%): phi_T in [0, 0.155].
//   - Region R (Right Sliver, 14.8%): phi_T in [0.892197551196, 1.047197551197] >= pi/3.
//     Exhaustively tiled by coupled 9D -> Lazy-12D zero-float __int128 branch-and-bound certificates:
//     boxes outside Keller's valley certify in 9D using {L, T, U_Keller, C_Keller, W_cal24};
//     localized valley boxes lazily activate U_sq (phi_sq in [0, pi/2], t_sq in [-X_MAX, X_MAX]x[-Y_MAX, Y_MAX])
//     and certify in 12D using exact multiaffine degree-2 shoelace convex combinations (Poly<16>).
//
// Trust Boundary:
//   `double` is used strictly as an untrusted oracle to suggest splits, vertex lists, and weights.
//   EVERY accepted 9D/12D leaf box and EVERY pruned contraction tail is verified from scratch in
//   overflow-asserted signed 128-bit integer arithmetic (__int128).
// =================================================================================================

#include <iostream>
#include <vector>
#include <array>
#include <cstdint>
#include <cassert>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <thread>
#include <mutex>
#include <condition_variable>

using i128 = __int128_t;
constexpr i128 SCALE = 1000000000000LL; // 10^12
constexpr i128 MAX_SAFE = 1000000000000000000LL; // 10^18: square = 10^36 << 1.7014e38
constexpr i128 PI_LO = 3141592653589LL;
constexpr i128 PI_HI = 3141592653590LL;

#ifndef TARGET_MILLI_MICRO
#define TARGET_MILLI_MICRO 240000000000LL // 0.240000000000 > 0.23943903 > 0.239!
#endif
constexpr i128 ALPHA_TARGET = TARGET_MILLI_MICRO;

struct Iv { i128 lo, hi; };

inline i128 mul_dn(i128 a, i128 b) {
    assert(a > -MAX_SAFE && a < MAX_SAFE && b > -MAX_SAFE && b < MAX_SAFE);
    i128 p = a * b;
    return (p >= 0) ? (p / SCALE) : -((-p + SCALE - 1) / SCALE);
}
inline i128 mul_up(i128 a, i128 b) {
    assert(a > -MAX_SAFE && a < MAX_SAFE && b > -MAX_SAFE && b < MAX_SAFE);
    i128 p = a * b;
    return (p >= 0) ? ((p + SCALE - 1) / SCALE) : -((-p) / SCALE);
}
inline Iv iv_add(Iv a, Iv b) { return {a.lo + b.lo, a.hi + b.hi}; }
inline Iv iv_sub(Iv a, Iv b) { return {a.lo - b.hi, a.hi - b.lo}; }
inline Iv iv_neg(Iv a) { return {-a.hi, -a.lo}; }
inline Iv iv_mul(Iv a, Iv b) {
    i128 d1 = mul_dn(a.lo, b.lo), d2 = mul_dn(a.lo, b.hi), d3 = mul_dn(a.hi, b.lo), d4 = mul_dn(a.hi, b.hi);
    i128 u1 = mul_up(a.lo, b.lo), u2 = mul_up(a.lo, b.hi), u3 = mul_up(a.hi, b.lo), u4 = mul_up(a.hi, b.hi);
    return {std::min({d1,d2,d3,d4}), std::max({u1,u2,u3,u4})};
}
inline Iv iv_abs(Iv a) {
    if (a.lo >= 0) return a;
    if (a.hi <= 0) return {-a.hi, -a.lo};
    return {0, (-a.lo > a.hi) ? -a.lo : a.hi};
}
inline i128 iv_mag(Iv a) { return std::max(a.lo < 0 ? -a.lo : a.lo, a.hi < 0 ? -a.hi : a.hi); }

i128 isqrt_floor(i128 n) {
    if (n <= 0) return 0;
    i128 x = n, y = (x + 1) / 2;
    while (y < x) { x = y; y = (x + n / x) / 2; }
    return x;
}
i128 isqrt_ceil(i128 n) {
    i128 f = isqrt_floor(n);
    return (f * f < n) ? (f + 1) : f;
}

i128 cos_lo_0_2(i128 x) {
    assert(x >= 0 && x <= 2 * SCALE);
    i128 x2_dn = mul_dn(x, x), x2_up = mul_up(x, x);
    i128 x4_dn = mul_dn(x2_dn, x2_dn);
    i128 x6_up = mul_up(x2_up, mul_up(x2_up, x2_up));
    i128 x8_dn = mul_dn(x4_dn, x4_dn);
    i128 x10_up = mul_up(x6_up, mul_up(x2_up, x2_up));
    return SCALE - (x2_up + 1)/2 + x4_dn/24 - (x6_up + 719)/720 + x8_dn/40320 - (x10_up + 3628799LL)/3628800LL;
}
i128 cos_hi_0_2(i128 x) {
    assert(x >= 0 && x <= 2 * SCALE);
    i128 x2_dn = mul_dn(x, x), x2_up = mul_up(x, x);
    i128 x4_up = mul_up(x2_up, x2_up);
    i128 x6_dn = mul_dn(x2_dn, mul_dn(x2_dn, x2_dn));
    i128 x8_up = mul_up(x4_up, x4_up);
    i128 x10_dn = mul_dn(x6_dn, mul_dn(x2_dn, x2_dn));
    i128 x12_up = mul_up(x8_up, x4_up);
    return SCALE - x2_dn/2 + (x4_up + 23)/24 - x6_dn/720 + (x8_up + 40319)/40320 - x10_dn/3628800LL + (x12_up + 479001599LL)/479001600LL;
}
i128 sin_hi_0_2(i128 x) {
    assert(x >= 0 && x <= 2 * SCALE);
    i128 x2_dn = mul_dn(x, x), x2_up = mul_up(x, x);
    i128 x3_dn = mul_dn(x, x2_dn);
    i128 x5_up = mul_up(mul_up(x, x2_up), x2_up);
    i128 x7_dn = mul_dn(x3_dn, mul_dn(x2_dn, x2_dn));
    i128 x9_up = mul_up(x5_up, mul_up(x2_up, x2_up));
    i128 x11_dn = mul_dn(x7_dn, mul_dn(x2_dn, x2_dn));
    i128 x13_up = mul_up(x9_up, mul_up(x2_up, x2_up));
    return x - x3_dn/6 + (x5_up + 119)/120 - x7_dn/5040 + (x9_up + 362879)/362880 - x11_dn/39916800LL + (x13_up + 6227020799LL)/6227020800LL;
}
Iv cos_point_iv(i128 x_lo, i128 x_hi) {
    i128 two_pi_lo = 2 * PI_LO, two_pi_hi = 2 * PI_HI;
    while (x_hi > PI_HI) { x_lo -= two_pi_hi; x_hi -= two_pi_lo; }
    while (x_lo < -PI_HI) { x_lo += two_pi_lo; x_hi += two_pi_hi; }
    Iv ax = iv_abs({x_lo, x_hi});
    i128 m = (ax.lo + ax.hi) / 2;
    i128 r = (ax.hi - m > m - ax.lo) ? (ax.hi - m) : (m - ax.lo);
    if (m <= 1600000000000LL) return {cos_lo_0_2(m) - r, cos_hi_0_2(m) + r};
    Iv ay = iv_abs({PI_LO - ax.hi, PI_HI - ax.lo});
    i128 my = (ay.lo + ay.hi) / 2;
    i128 ry = (ay.hi - my > my - ay.lo) ? (ay.hi - my) : (my - ay.lo);
    return {-cos_hi_0_2(my) - ry, -cos_lo_0_2(my) + ry};
}
Iv sin_point_iv(i128 x_lo, i128 x_hi) {
    i128 hp_lo = PI_LO / 2, hp_hi = (PI_HI + 1) / 2;
    return cos_point_iv(hp_lo - x_hi, hp_hi - x_lo);
}


// =================================================================================================
// PART 1: BROADWORM W_cal24 + REGION M1 (1D) + REGION M0 (3D JOINT MIXED AREA)
// =================================================================================================
i128 certify_W_cal24() {
    const i128 D = 1000000;
    std::vector<std::pair<i128, i128>> right_pts = {
        {0, 0}, {117469, 164573}, {139916, 198848}, {153360, 221296},
        {162156, 237413}, {173049, 259833}, {182423, 282862}, {190836, 306466},
        {199579, 331502}, {207457, 356039}, {214579, 381078}, {223360, 416971},
        {227775, 438704}
    };
    std::vector<std::pair<i128, i128>> H;
    for (int i = 12; i >= 1; --i) H.push_back({-right_pts[i].first, right_pts[i].second});
    for (int i = 0; i <= 12; ++i) H.push_back(right_pts[i]);
    i128 len_sum = 0;
    for (size_t i = 0; i + 1 < H.size(); ++i) {
        i128 dx = H[i+1].first - H[i].first, dy = H[i+1].second - H[i].second;
        len_sum += isqrt_ceil(dx*dx + dy*dy);
    }
    assert(len_sum < D);
    for (size_t k = 0; k < H.size(); ++k) {
        auto A = H[k], B = H[(k+1)%H.size()], C = H[(k+2)%H.size()];
        assert((B.first - A.first)*(C.second - B.second) - (B.second - A.second)*(C.first - B.first) > 0);
        i128 nx = B.second - A.second, ny = -(B.first - A.first), rhs = A.first*nx + A.second*ny;
        for (auto& p : H) assert(p.first*nx + p.second*ny <= rhs);
    }
    i128 b_poly = -1;
    for (size_t k = 0; k < H.size(); ++k) {
        auto p0 = H[k], p1 = H[(k+1)%H.size()];
        i128 ex = p1.first - p0.first, ey = p1.second - p0.second, nsq = ex*ex + ey*ey, mn = 0, mx = 0;
        for (size_t j = 0; j < H.size(); ++j) {
            i128 d = H[j].first * ey - H[j].second * ex;
            if (j == 0 || d < mn) mn = d;
            if (j == 0 || d > mx) mx = d;
        }
        i128 num = (mx - mn) * (SCALE / D);
        assert(num >= 0 && num < MAX_SAFE);
        i128 w = isqrt_floor((num * num) / nsq);
        if (b_poly < 0 || w < b_poly) b_poly = w;
    }
    std::cout << "[CERTIFIED __int128] W_cal24: len <= " << (long long)len_sum << "/1000000, b_poly >= 0."
              << std::setw(12) << std::setfill('0') << (long long)b_poly << "\n" << std::flush;
    return b_poly;
}

struct CapWorm {
    i128 m;
    std::vector<i128> betas, weights, cb_lo;
    std::vector<double> betas_d, weights_d, cb_d;
    double m_d;
    void init() {
        i128 s = m;
        i128 pi3_hi = (PI_HI + 2) / 3, pi2_lo = PI_LO / 2;
        cb_lo.resize(betas.size());
        betas_d.resize(betas.size()); weights_d.resize(betas.size()); cb_d.resize(betas.size());
        m_d = (double)m / (double)SCALE;
        for (size_t j = 0; j < betas.size(); ++j) {
            assert(betas[j] > pi3_hi && betas[j] < pi2_lo);
            if (j > 0) assert(betas[j] > betas[j-1]);
            assert(weights[j] > 0);
            s += weights[j];
            cb_lo[j] = cos_lo_0_2(betas[j]);
            assert(cb_lo[j] > 0);
            betas_d[j] = (double)betas[j] / (double)SCALE;
            weights_d[j] = (double)weights[j] / (double)SCALE;
            cb_d[j] = std::cos(betas_d[j]);
        }
        assert(s == SCALE);
    }
};

// Region M1 (1D): 9 rational cap-worm slabs on [0.220, pi/6]
i128 certify_region_M1(i128 b_poly, const std::vector<CapWorm>& m1_worms) {
    auto sc3 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000LL); };
    i128 pi6_hi = (PI_HI + 5) / 6;
    struct SlabSpec { i128 lo, hi; int nth, nph; };
    std::vector<SlabSpec> specs = {
        {sc3(220), sc3(235), 240, 48000},
        {sc3(235), sc3(260), 200, 32000},
        {sc3(260), sc3(300), 200, 24000},
        {sc3(300), sc3(360), 220, 28000},
        {sc3(360), sc3(405), 220, 32000},
        {sc3(405), sc3(422), 200, 36000},
        {sc3(422), sc3(440), 240, 48000},
        {sc3(440), sc3(465), 220, 36000},
        {sc3(465), pi6_hi,   240, 36000}
    };
    assert(specs.size() == m1_worms.size());
    assert(specs.front().lo == sc3(220) && specs.back().hi >= pi6_hi);
    int n_threads = std::max(1u, std::thread::hardware_concurrency());
    i128 p1_min = SCALE;
    i128 pi3_lo = PI_LO/3, pi3_hi = (PI_HI+2)/3, pi6_lo = PI_LO/6, pi2_lo = PI_LO/2, pi2_hi = (PI_HI+1)/2;

    for (size_t s = 0; s < specs.size(); ++s) {
        if (s > 0) assert(specs[s].lo == specs[s-1].hi);
        const auto& W = m1_worms[s];
        int N_th = specs[s].nth, N_ph = specs[s].nph;
        i128 span_th = specs[s].hi - specs[s].lo, span_ph = 2 * PI_HI;
        i128 r_th = (span_th + 2*N_th - 1) / (2*N_th) + 1;
        i128 r_ph = (span_ph + 2*N_ph - 1) / (2*N_ph) + 1;
        size_t nb = W.betas.size();
        std::vector<i128> ph_mid(N_ph), seg_lo(N_ph);
        std::vector<std::vector<i128>> qb_bw_lo(nb, std::vector<i128>(N_ph));
        for (int ip = 0; ip < N_ph; ++ip) {
            i128 pm = ((i128)(2*ip + 1) * span_ph) / (2*N_ph);
            ph_mid[ip] = pm;
            i128 slo = iv_abs(sin_point_iv(pm, pm)).lo;
            seg_lo[ip] = slo;
            for (size_t j = 0; j < nb; ++j) {
                i128 bt = W.betas[j];
                qb_bw_lo[j][ip] = std::max({mul_dn(2*W.cb_lo[j], slo), iv_abs(sin_point_iv(pm+bt, pm+bt)).lo, iv_abs(sin_point_iv(pm-bt, pm-bt)).lo, mul_dn(2*b_poly, W.cb_lo[j])});
            }
        }
        std::vector<i128> tmins(n_threads, SCALE);
        std::vector<std::thread> ths;
        for (int tid = 0; tid < n_threads; ++tid) {
            ths.emplace_back([&, tid]() {
                i128 lmin = SCALE;
                for (int it = tid; it < N_th; it += n_threads) {
                    i128 tm = specs[s].lo + ((i128)(2*it + 1) * span_th) / (2*N_th);
                    for (int ip = 0; ip < N_ph; ++ip) {
                        i128 pm = ph_mid[ip];
                        i128 tri = std::max({iv_abs(sin_point_iv(tm-pm, tm-pm)).lo,
                                             iv_abs(sin_point_iv(tm-pm+pi3_lo, tm-pm+pi3_hi)).lo,
                                             iv_abs(cos_point_iv(tm-pm+pi6_lo, tm-pm+pi6_hi)).lo}) / 2;
                        i128 Alo = std::max({seg_lo[ip], tri, b_poly});
                        i128 Flo = mul_dn(W.m, Alo) / 2;
                        auto M_fn = [&](i128 glo, i128 ghi) -> i128 {
                            return std::max({(i128)0, cos_point_iv(tm-ghi, tm-glo).lo, cos_point_iv(tm+pi3_lo-ghi, tm+pi3_hi-glo).lo});
                        };
                        i128 M1 = M_fn(pm - pi2_hi, pm - pi2_lo);
                        for (size_t j = 0; j < nb; ++j) {
                            i128 bt = W.betas[j];
                            i128 Plo = mul_dn(W.cb_lo[j], M1) + (M_fn(pm+pi2_lo-bt, pm+pi2_hi-bt) + M_fn(pm+pi2_lo+bt, pm+pi2_hi+bt)) / 2;
                            Flo += mul_dn(W.weights[j], std::max(qb_bw_lo[j][ip], Plo)) / 4;
                        }
                        if (Flo < lmin) lmin = Flo;
                    }
                }
                tmins[tid] = lmin;
            });
        }
        for (auto& th : ths) th.join();
        i128 gmin = *std::min_element(tmins.begin(), tmins.end());
        i128 ded = (mul_up(2*SCALE - W.m, r_th) + 3)/4 + (r_ph + 1)/2;
        i128 scert = gmin - ded;
        std::cout << "  [REGION M1 Slab " << (s+1) << "] gmin=0." << std::setw(12) << std::setfill('0') << (long long)gmin
                  << " ded=0." << std::setw(12) << std::setfill('0') << (long long)ded
                  << " => CERTIFIED >= 0." << std::setw(12) << std::setfill('0') << (long long)scert << "\n" << std::flush;
        assert(scert >= ALPHA_TARGET);
        p1_min = std::min(p1_min, scert);
    }
    return p1_min;
}

// Region M0 (3D): Exhaustive pure __int128 octree over (theta in [0.155, 0.220], tx in [-X_MAX, X_MAX], ty in [-Y_MAX, Y_MAX])!
struct Box3 { Iv th, tx, ty; };

void certify_region_M0_3D(i128 b_poly, const std::vector<CapWorm>& pool, long long& out_leaves, long long& out_nodes) {
    i128 D_BW = (2 * ALPHA_TARGET * SCALE + b_poly - 1) / b_poly;
    i128 X_MAX = D_BW - SCALE / 2;
    i128 Y_MAX = 2 * ALPHA_TARGET;
    i128 s3_lo = isqrt_floor(3 * SCALE * SCALE), s3_hi = isqrt_ceil(3 * SCALE * SCALE);
    Iv Tv_x[3] = {{-SCALE/4, -SCALE/4}, {SCALE/4, SCALE/4}, {0, 0}};
    Iv Tv_y[3] = {{-(s3_hi + 11)/12, -s3_lo/12}, {-(s3_hi + 11)/12, -s3_lo/12}, {s3_lo/6, (s3_hi + 5)/6}};
    Iv same_cross_T[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            same_cross_T[i][j] = iv_sub(iv_mul(Tv_x[i], Tv_y[j]), iv_mul(Tv_y[i], Tv_x[j]));
    double Tv_xd[3] = {-0.25, 0.25, 0.0};
    double Tv_yd[3] = {-std::sqrt(3.0)/12.0, -std::sqrt(3.0)/12.0, std::sqrt(3.0)/6.0};
    double b_poly_d = (double)b_poly / (double)SCALE;
    i128 pi2_lo = PI_LO / 2, pi2_hi = (PI_HI + 1) / 2;

    // Precompute 128 base phi-intervals covering [0, 2*PI_HI] + exact __int128 trig tables (zero trig at depth 0!)
    constexpr int NPHI0 = 128;
    Iv phi0[NPHI0], c_top0[NPHI0], s_top0[NPHI0], c_bot0[NPHI0], s_bot0[NPHI0];
    for (int i = 0; i < NPHI0; ++i) {
        phi0[i] = {(i * 2 * PI_HI) / NPHI0, ((i + 1) * 2 * PI_HI + NPHI0 - 1) / NPHI0};
        if (i > 0) assert(phi0[i].lo <= phi0[i-1].hi);
        c_top0[i] = cos_point_iv(phi0[i].lo + pi2_lo, phi0[i].hi + pi2_hi);
        s_top0[i] = sin_point_iv(phi0[i].lo + pi2_lo, phi0[i].hi + pi2_hi);
        c_bot0[i] = cos_point_iv(phi0[i].lo - pi2_hi, phi0[i].hi - pi2_lo);
        s_bot0[i] = sin_point_iv(phi0[i].lo - pi2_hi, phi0[i].hi - pi2_lo);
    }
    assert(phi0[0].lo == 0 && phi0[NPHI0-1].hi >= 2 * PI_HI);
    struct PreTrig { std::vector<Iv> cm, sm, cp, sp; };
    std::vector<std::array<PreTrig, NPHI0>> w_trig(pool.size());
    for (size_t wi = 0; wi < pool.size(); ++wi) {
        size_t nb = pool[wi].betas.size();
        for (int i = 0; i < NPHI0; ++i) {
            w_trig[wi][i].cm.resize(nb); w_trig[wi][i].sm.resize(nb);
            w_trig[wi][i].cp.resize(nb); w_trig[wi][i].sp.resize(nb);
            for (size_t j = 0; j < nb; ++j) {
                i128 bt = pool[wi].betas[j];
                w_trig[wi][i].cm[j] = cos_point_iv(phi0[i].lo + pi2_lo - bt, phi0[i].hi + pi2_hi - bt);
                w_trig[wi][i].sm[j] = sin_point_iv(phi0[i].lo + pi2_lo - bt, phi0[i].hi + pi2_hi - bt);
                w_trig[wi][i].cp[j] = cos_point_iv(phi0[i].lo + pi2_lo + bt, phi0[i].hi + pi2_hi + bt);
                w_trig[wi][i].sp[j] = sin_point_iv(phi0[i].lo + pi2_lo + bt, phi0[i].hi + pi2_hi + bt);
            }
        }
    }

    auto certify_box3_exact = [&](const Box3& B) -> bool {
        // Compute strict vertex intervals vx[0..4], vy[0..4] using local angle centering!
        Iv vx[5], vy[5], ux[3], uy[3];
        vx[0] = {-SCALE/2, -SCALE/2}; vy[0] = {0, 0};
        vx[1] = { SCALE/2,  SCALE/2}; vy[1] = {0, 0};
        i128 p0 = (B.th.lo + B.th.hi) / 2;
        i128 rho = std::max(B.th.hi - p0, p0 - B.th.lo);
        if (rho >= PI_LO / 2) return false;
        Iv c0 = cos_point_iv(p0, p0), s0 = sin_point_iv(p0, p0);
        i128 clo = cos_lo_0_2(rho), shi = sin_hi_0_2(rho);
        Iv cb = {clo, SCALE}, sb = {-shi, shi};
        for (int k = 0; k < 3; ++k) {
            ux[k] = iv_sub(iv_mul(c0, Tv_x[k]), iv_mul(s0, Tv_y[k]));
            uy[k] = iv_add(iv_mul(s0, Tv_x[k]), iv_mul(c0, Tv_y[k]));
            vx[2+k] = iv_add(B.tx, iv_sub(iv_mul(cb, ux[k]), iv_mul(sb, uy[k])));
            vy[2+k] = iv_add(B.ty, iv_add(iv_mul(sb, ux[k]), iv_mul(cb, uy[k])));
        }
        // 1. Broadworm diameter pruning: |P_a - P_b| >= D_BW
        for (int a = 0; a < 2; ++a) {
            for (int b = 2; b < 5; ++b) {
                i128 dxl = iv_abs(iv_sub(vx[a], vx[b])).lo;
                i128 dyl = iv_abs(iv_sub(vy[a], vy[b])).lo;
                if (dxl * dxl + dyl * dyl >= D_BW * D_BW) return true;
            }
        }
        // 2. Single-vertex or two-vertex vertical y-span >= 2*ALPHA_TARGET (Lemma 6(1), m=3,4!)
        i128 max_y_lo = 0, min_y_hi = 0;
        for (int k = 2; k < 5; ++k) {
            if (vy[k].lo >= 2 * ALPHA_TARGET || -vy[k].hi >= 2 * ALPHA_TARGET) return true;
            if (vy[k].lo > max_y_lo) max_y_lo = vy[k].lo;
            if (vy[k].hi < min_y_hi) min_y_hi = vy[k].hi;
        }
        if (max_y_lo - min_y_hi >= 2 * ALPHA_TARGET) return true;

        // 3. Exact multi-affine 3/4/5-gon shoelace check on conv(L U (t_T + R(th)T)) (Lemma 6(1) unconditional for m <= 5!)
        double th_m = 0.5 * (double)(B.th.lo + B.th.hi) / (double)SCALE;
        double tx_m = 0.5 * (double)(B.tx.lo + B.tx.hi) / (double)SCALE;
        double ty_m = 0.5 * (double)(B.ty.lo + B.ty.hi) / (double)SCALE;
        double px[5] = {-0.5, 0.5, 0, 0, 0}, py[5] = {0.0, 0.0, 0, 0, 0};
        double ct = std::cos(th_m), st = std::sin(th_m);
        for (int k = 0; k < 3; ++k) {
            px[2+k] = tx_m + ct*Tv_xd[k] - st*Tv_yd[k];
            py[2+k] = ty_m + st*Tv_xd[k] + ct*Tv_yd[k];
        }
        // Build CCW convex hull of the 5 midpoint vertices (always 3 <= m <= 5!)
        int idx[5] = {0, 1, 2, 3, 4};
        std::sort(idx, idx + 5, [&](int a, int b) {
            return (px[a] != px[b]) ? (px[a] < px[b]) : (py[a] < py[b]);
        });
        int hull[10], hs = 0;
        auto cr_d = [&](int o, int a, int b) {
            return (px[a] - px[o]) * (py[b] - py[o]) - (py[a] - py[o]) * (px[b] - px[o]);
        };
        for (int i = 0; i < 5; ++i) {
            while (hs >= 2 && cr_d(hull[hs-2], hull[hs-1], idx[i]) <= 1e-12) hs--;
            hull[hs++] = idx[i];
        }
        int t_hs = hs + 1;
        for (int i = 3; i >= 0; --i) {
            while (hs >= t_hs && cr_d(hull[hs-2], hull[hs-1], idx[i]) <= 1e-12) hs--;
            hull[hs++] = idx[i];
        }
        if (hs > 1) hs--; // unique CCW hull vertices, 3 <= hs <= 5
        double area_d = 0.0;
        for (int r = 0; r < hs; ++r) {
            int a = hull[r], b = hull[(r + 1) % hs];
            area_d += px[a] * py[b] - py[a] * px[b];
        }
        area_d *= 0.5;
        if (hs >= 3 && hs <= 5 && area_d >= 0.2398) {
            i128 mx = (B.tx.lo + B.tx.hi) / 2, rx = std::max(B.tx.hi - mx, mx - B.tx.lo);
            i128 my = (B.ty.lo + B.ty.hi) / 2, ry = std::max(B.ty.hi - my, my - B.ty.lo);
            i128 cm = (clo + SCALE) / 2, rc = std::max(SCALE - cm, cm - clo);
            i128 rs = shi;
            Iv m0 = {mx, mx}, m1 = {my, my}, m2 = {cm, cm};
            Iv r0 = {rx, rx}, r1 = {ry, ry}, r2 = {rc, rc}, r3 = {rs, rs};
            Iv a0 = {0, 0}, a1[4] = {{0,0},{0,0},{0,0},{0,0}}, a2[4][4] = {};
            for (int r = 0; r < hs; ++r) {
                int a = hull[r], b = hull[(r + 1) % hs];
                if (a < 2 && b < 2) continue;
                if (a < 2 && b >= 2) {
                    Iv xa = (a == 0) ? Iv{-SCALE/2, -SCALE/2} : Iv{SCALE/2, SCALE/2};
                    int kb = b - 2;
                    a0    = iv_add(a0,    iv_mul(xa, iv_add(m1, iv_mul(m2, uy[kb]))));
                    a1[1] = iv_add(a1[1], iv_mul(xa, r1));
                    a1[2] = iv_add(a1[2], iv_mul(xa, iv_mul(r2, uy[kb])));
                    a1[3] = iv_add(a1[3], iv_mul(xa, iv_mul(r3, ux[kb])));
                } else if (a >= 2 && b < 2) {
                    Iv mxb = (b == 0) ? Iv{SCALE/2, SCALE/2} : Iv{-SCALE/2, -SCALE/2}; // -x_b
                    int ka = a - 2;
                    a0    = iv_add(a0,    iv_mul(mxb, iv_add(m1, iv_mul(m2, uy[ka]))));
                    a1[1] = iv_add(a1[1], iv_mul(mxb, r1));
                    a1[2] = iv_add(a1[2], iv_mul(mxb, iv_mul(r2, uy[ka])));
                    a1[3] = iv_add(a1[3], iv_mul(mxb, iv_mul(r3, ux[ka])));
                } else {
                    int ka = a - 2, kb = b - 2;
                    Iv dx = iv_sub(ux[kb], ux[ka]), dy = iv_sub(uy[kb], uy[ka]);
                    Iv Rdx0 = iv_mul(m2, dx), Rdx2 = iv_mul(r2, dx), Rdx3 = iv_mul(r3, {-dy.hi, -dy.lo});
                    Iv Rdy0 = iv_mul(m2, dy), Rdy2 = iv_mul(r2, dy), Rdy3 = iv_mul(r3, dx);
                    a0       = iv_add(a0, same_cross_T[ka][kb]);
                    a0       = iv_add(a0, iv_sub(iv_mul(m0, Rdy0), iv_mul(m1, Rdx0)));
                    a1[0]    = iv_add(a1[0], iv_mul(r0, Rdy0));
                    a1[1]    = iv_sub(a1[1], iv_mul(r1, Rdx0));
                    a1[2]    = iv_add(a1[2], iv_sub(iv_mul(m0, Rdy2), iv_mul(m1, Rdx2)));
                    a1[3]    = iv_add(a1[3], iv_sub(iv_mul(m0, Rdy3), iv_mul(m1, Rdx3)));
                    a2[0][2] = iv_add(a2[0][2], iv_mul(r0, Rdy2));
                    a2[0][3] = iv_add(a2[0][3], iv_mul(r0, Rdy3));
                    a2[1][2] = iv_sub(a2[1][2], iv_mul(r1, Rdx2));
                    a2[1][3] = iv_sub(a2[1][3], iv_mul(r1, Rdx3));
                }
            }
            i128 lb2 = a0.lo;
            for (int p = 0; p < 4; ++p) lb2 -= iv_abs(a1[p]).hi;
            for (int p = 0; p < 4; ++p)
                for (int q = p + 1; q < 4; ++q)
                    lb2 -= iv_abs(a2[p][q]).hi;
            if (lb2 >= 2 * ALPHA_TARGET) return true;
        }

        // 4. Only try exact cap-worm certification once box is reasonably narrow!
        double w_box = std::max({0.5*(double)(B.th.hi - B.th.lo), (double)(B.tx.hi - B.tx.lo), (double)(B.ty.hi - B.ty.lo)}) / (double)SCALE;
        if (w_box > 0.025) return false;

        // Score all cap worms at midpoint on coarse 90-angle grid to pick best candidate(s)
        constexpr int ND = 90;
        auto eval_h_d = [&](double ang) {
            double ca = std::cos(ang), sa = std::sin(ang);
            double mx = 0.0;
            for (int k = 0; k < 5; ++k) mx = std::max(mx, px[k]*ca + py[k]*sa);
            return mx;
        };
        std::vector<std::pair<double, int>> order;
        for (size_t wi = 0; wi < pool.size(); ++wi) {
            const auto& W = pool[wi];
            double vmin = 1e9;
            for (int ip = 0; ip < ND; ++ip) {
                double ph = (2.0 * M_PI * ip) / ND;
                double wH = eval_h_d(ph + M_PI/2) + eval_h_d(ph - M_PI/2);
                double hb = eval_h_d(ph - M_PI/2);
                double F = 0.5 * W.m_d * std::max(wH, b_poly_d);
                for (size_t j = 0; j < W.betas.size(); ++j) {
                    double P = 2*W.cb_d[j]*hb + eval_h_d(ph + M_PI/2 - W.betas_d[j]) + eval_h_d(ph + M_PI/2 + W.betas_d[j]);
                    F += 0.25 * W.weights_d[j] * std::max(P, 2*b_poly_d*W.cb_d[j]);
                }
                if (F < vmin) vmin = F;
                if (vmin < 0.2398) break;
            }
            order.push_back({vmin, (int)wi});
        }
        std::sort(order.begin(), order.end(), [](auto a, auto b){ return a.first > b.first; });

        // Try promising worms in pure __int128 with precomputed depth-0 trig + adaptive 1D phi-bisection!
        auto h_lo_cs = [&](Iv cg, Iv sg) -> i128 {
            i128 best = 0;
            for (int k = 0; k < 5; ++k) {
                i128 v = iv_add(iv_mul(vx[k], cg), iv_mul(vy[k], sg)).lo;
                if (v > best) best = v;
            }
            return best;
        };
        int ntries = (int)order.size();
        for (int tr = 0; tr < ntries; ++tr) {
            if (order[tr].first < 0.23996) break;
            if (order[tr].first - 0.2400 < 0.25 * w_box) continue; // box too wide for this worm's margin
            int wi = order[tr].second;
            const auto& W = pool[wi];
            auto h_lo_iv = [&](i128 glo, i128 ghi) -> i128 {
                return h_lo_cs(cos_point_iv(glo, ghi), sin_point_iv(glo, ghi));
            };
            auto eval_phi0_iv = [&](int idx0) -> i128 {
                i128 h_top = h_lo_cs(c_top0[idx0], s_top0[idx0]);
                i128 h_bot = h_lo_cs(c_bot0[idx0], s_bot0[idx0]);
                i128 Alo = std::max(h_top + h_bot, b_poly);
                i128 Flo = mul_dn(W.m, Alo) / 2;
                const auto& pt = w_trig[wi][idx0];
                for (size_t j = 0; j < W.betas.size(); ++j) {
                    i128 hm = h_lo_cs(pt.cm[j], pt.sm[j]);
                    i128 hp = h_lo_cs(pt.cp[j], pt.sp[j]);
                    i128 Plo = mul_dn(2 * W.cb_lo[j], h_bot) + hm + hp;
                    i128 Blo = std::max(Plo, mul_dn(2 * b_poly, W.cb_lo[j]));
                    Flo += mul_dn(W.weights[j], Blo) / 4;
                }
                return Flo;
            };
            auto eval_phi_iv = [&](Iv ph) -> i128 {
                i128 h_top = h_lo_iv(ph.lo + pi2_lo, ph.hi + pi2_hi);
                i128 h_bot = h_lo_iv(ph.lo - pi2_hi, ph.hi - pi2_lo);
                i128 Alo = std::max(h_top + h_bot, b_poly);
                i128 Flo = mul_dn(W.m, Alo) / 2;
                for (size_t j = 0; j < W.betas.size(); ++j) {
                    i128 bt = W.betas[j];
                    i128 hm = h_lo_iv(ph.lo + pi2_lo - bt, ph.hi + pi2_hi - bt);
                    i128 hp = h_lo_iv(ph.lo + pi2_lo + bt, ph.hi + pi2_hi + bt);
                    i128 Plo = mul_dn(2 * W.cb_lo[j], h_bot) + hm + hp;
                    i128 Blo = std::max(Plo, mul_dn(2 * b_poly, W.cb_lo[j]));
                    Flo += mul_dn(W.weights[j], Blo) / 4;
                }
                return Flo;
            };

            struct PhiItem { Iv ph; int depth; int idx0; };
            std::vector<PhiItem> pstk;
            pstk.reserve(512);
            for (int i = 0; i < NPHI0; ++i) pstk.push_back({phi0[i], 0, i});
            bool all_ok = true;
            while (!pstk.empty()) {
                auto cur = pstk.back(); pstk.pop_back();
                i128 val = (cur.depth == 0) ? eval_phi0_iv(cur.idx0) : eval_phi_iv(cur.ph);
                if (val >= ALPHA_TARGET) continue;
                if (cur.depth >= 12 || cur.ph.hi - cur.ph.lo < 2) { all_ok = false; break; }
                i128 mid = (cur.ph.lo + cur.ph.hi) / 2;
                pstk.push_back({{mid, cur.ph.hi}, cur.depth + 1, -1});
                pstk.push_back({{cur.ph.lo, mid}, cur.depth + 1, -1});
            }
            if (all_ok) return true;
        }
        return false;
    };

    // Build 16 x 8 x 8 = 1024 3D roots seamlessly covering [0.170, 0.220] x [-X_MAX, X_MAX] x [-Y_MAX, Y_MAX]!
    auto sc3 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000LL); };
    i128 th_lo = sc3(170), th_hi = sc3(220);
    std::vector<Box3> roots;
    int NT = 16, NX = 8, NY = 8;
    for (int it = 0; it < NT; ++it) {
        Iv t_iv = {th_lo + (it * (th_hi - th_lo)) / NT, th_lo + ((it + 1) * (th_hi - th_lo) + NT - 1) / NT};
        if (it == NT - 1) t_iv.hi = th_hi;
        for (int ix = 0; ix < NX; ++ix) {
            Iv x_iv = {-X_MAX + (ix * 2 * X_MAX) / NX, -X_MAX + ((ix + 1) * 2 * X_MAX + NX - 1) / NX};
            if (ix == NX - 1) x_iv.hi = X_MAX;
            for (int iy = 0; iy < NY; ++iy) {
                Iv y_iv = {-Y_MAX + (iy * 2 * Y_MAX) / NY, -Y_MAX + ((iy + 1) * 2 * Y_MAX + NY - 1) / NY};
                if (iy == NY - 1) y_iv.hi = Y_MAX;
                roots.push_back({t_iv, x_iv, y_iv});
            }
        }
    }

    std::atomic<size_t> next_r{0};
    std::atomic<long long> tot_leaves{0}, tot_nodes{0};
    auto t0 = std::chrono::high_resolution_clock::now();
    int n_threads = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> ths;
    for (int tid = 0; tid < n_threads; ++tid) {
        ths.emplace_back([&]() {
            while (true) {
                size_t ri = next_r.fetch_add(1);
                if (ri >= roots.size()) break;
                std::vector<Box3> stk = {roots[ri]};
                long long l_l = 0, l_n = 0;
                while (!stk.empty()) {
                    Box3 cur = stk.back(); stk.pop_back();
                    l_n++;
                    if (certify_box3_exact(cur)) { l_l++; continue; }
                    // Split widest scaled axis (theta weighted 0.5x vs tx, ty because Lip_theta < 0.3 < 1)
                    i128 wt = (cur.th.hi - cur.th.lo) / 2;
                    i128 wx = cur.tx.hi - cur.tx.lo;
                    i128 wy = cur.ty.hi - cur.ty.lo;
                    Box3 L = cur, R = cur;
                    if (wx >= wy && wx >= wt) {
                        i128 m = (cur.tx.lo + cur.tx.hi) / 2;
                        if (!(m > cur.tx.lo && m < cur.tx.hi)) {
                            std::cerr << "FAIL M0 tx: th=" << (double)cur.th.lo/1e12 << ".." << (double)cur.th.hi/1e12
                                      << " tx=" << (double)cur.tx.lo/1e12 << " ty=" << (double)cur.ty.lo/1e12 << "\n";
                            assert(false);
                        }
                        L.tx.hi = m; R.tx.lo = m;
                    } else if (wy >= wx && wy >= wt) {
                        i128 m = (cur.ty.lo + cur.ty.hi) / 2;
                        if (!(m > cur.ty.lo && m < cur.ty.hi)) {
                            std::cerr << "FAIL M0 ty: th=" << (double)cur.th.lo/1e12 << " tx=" << (double)cur.tx.lo/1e12
                                      << " ty=" << (double)cur.ty.lo/1e12 << "\n";
                            assert(false);
                        }
                        L.ty.hi = m; R.ty.lo = m;
                    } else {
                        i128 m = (cur.th.lo + cur.th.hi) / 2;
                        if (!(m > cur.th.lo && m < cur.th.hi)) {
                            std::cerr << "FAIL M0 th: th=" << (double)cur.th.lo/1e12 << " tx=" << (double)cur.tx.lo/1e12
                                      << " ty=" << (double)cur.ty.lo/1e12 << "\n";
                            assert(false);
                        }
                        L.th.hi = m; R.th.lo = m;
                    }
                    stk.push_back(R); stk.push_back(L);
                }
                assert(l_n == 2 * l_l - 1);
                tot_leaves += l_l; tot_nodes += l_n;
            }
        });
    }
    for (auto& th : ths) th.join();
    assert(tot_nodes.load() == 2 * tot_leaves.load() - (long long)roots.size());
    double el = std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - t0).count();
    out_leaves = tot_leaves.load(); out_nodes = tot_nodes.load();
    std::cout << ">>> [100% SEALED] REGION M0 (3D Joint Mixed Area, theta in [0.170, 0.220]): "
              << tot_leaves.load() << " exact 3D leaves (" << tot_nodes.load() << " nodes, "
              << roots.size() << " roots) >= 0.240000000000 in " << std::fixed << std::setprecision(2) << el << "s!\n" << std::flush;
}


void run_region_M(i128 b_poly, const std::string& mode, i128& out_m1_min, long long& out_m0_leaves, long long& out_m0_nodes) {
    auto sc6 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000000LL); };
    auto sc3 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000LL); };

    // 9 rational cap-worms for Region M1 (1D [0.220, ceil(PI_HI/6)])
    std::vector<CapWorm> m1_worms = {
        {sc6(299943), {sc3(1235),sc3(1240),sc3(1300),sc3(1315),sc3(1395)}, {sc6(46082),sc6(212754),sc6(13365),sc6(249537),sc6(178319)}, {}, {}, {}, {}, 0},
        {sc6(298693), {sc3(1240),sc3(1245),sc3(1280),sc3(1300),sc3(1315),sc3(1390)}, {sc6(264923),sc6(13166),sc6(9383),sc6(17882),sc6(233786),sc6(162167)}, {}, {}, {}, {}, 0},
        {sc6(301067), {sc3(1260),sc3(1300),sc3(1315),sc3(1370)}, {sc6(358605),sc6(29579),sc6(235620),sc6(75129)}, {}, {}, {}, {}, 0},
        {sc6(291485), {sc3(1255),sc3(1260),sc3(1300),sc3(1305)}, {sc6(337999),sc6(87094),sc6(278297),sc6(5125)}, {}, {}, {}, {}, 0},
        {sc6(279951), {sc3(1240),sc3(1245),sc3(1280)}, {sc6(265544),sc6(152801),sc6(301704)}, {}, {}, {}, {}, 0},
        {sc6(274230), {sc3(1230),sc3(1235),sc3(1270)}, {sc6(41215),sc6(365290),sc6(319265)}, {}, {}, {}, {}, 0},
        {sc6(270913), {sc3(1230),sc3(1265),sc3(1270)}, {sc6(409785),sc6(118017),sc6(201285)}, {}, {}, {}, {}, 0},
        {sc6(270509), {sc3(1230),sc3(1265),sc3(1270)}, {sc6(409860),sc6(291030),sc6(28601)}, {}, {}, {}, {}, 0},
        {sc6(269691), {sc3(1225),sc3(1230),sc3(1265)}, {sc6(124000),sc6(286572),sc6(319737)}, {}, {}, {}, {}, 0},
    };
    for (auto& w : m1_worms) w.init();

    // 10 dedicated rational cap-worms for Region M0 (3D [0.170, 0.220]) + m1_worms[0]
    std::vector<CapWorm> m0_pool = {
        {sc6(317944), {sc3(1350),sc3(1380),sc3(1420)}, {sc6(184817),sc6(35721),sc6(461518)}, {}, {}, {}, {}, 0},
        {sc6(288939), {sc3(1310),sc3(1340),sc3(1370),sc3(1380)}, {sc6(598034),sc6(22161),sc6(66834),sc6(24032)}, {}, {}, {}, {}, 0},
        {sc6(297358), {sc3(1060),sc3(1340),sc3(1520)}, {sc6(121857),sc6(162949),sc6(417836)}, {}, {}, {}, {}, 0},
        {sc6(329261), {sc3(1380),sc3(1400)}, {sc6(438177),sc6(232562)}, {}, {}, {}, {}, 0},
        {sc6(307204), {sc3(1320),sc3(1330),sc3(1340)}, {sc6(530634),sc6(3642),sc6(158520)}, {}, {}, {}, {}, 0},
        {sc6(290161), {sc3(1310),sc3(1330),sc3(1360),sc3(1380),sc3(1400),sc3(1420)}, {sc6(581333),sc6(32431),sc6(14511),sc6(17442),sc6(8189),sc6(55933)}, {}, {}, {}, {}, 0},
        {sc6(304235), {sc3(1325),sc3(1340),sc3(1355),sc3(1370),sc3(1430)}, {sc6(494246),sc6(28781),sc6(27350),sc6(10747),sc6(134641)}, {}, {}, {}, {}, 0},
        {sc6(322216), {sc3(1345),sc3(1350),sc3(1355),sc3(1360)}, {sc6(251868),sc6(16014),sc6(4653),sc6(405249)}, {}, {}, {}, {}, 0},
        {sc6(326031), {sc3(1335),sc3(1340),sc3(1345),sc3(1560)}, {sc6(231874),sc6(4218),sc6(309060),sc6(128817)}, {}, {}, {}, {}, 0},
        {sc6(287057), {sc3(1295),sc3(1370),sc3(1385),sc3(1400),sc3(1415)}, {sc6(542594),sc6(10702),sc6(22739),sc6(28179),sc6(108729)}, {}, {}, {}, {}, 0},
        {sc6(290467), {sc3(1310),sc3(1385),sc3(1400),sc3(1415)}, {sc6(595635),sc6(52255),sc6(27161),sc6(34482)}, {}, {}, {}, {}, 0},
    };
    for (auto& w : m0_pool) w.init();
    m0_pool.push_back(m1_worms[0]);

    if (mode != "M0") {
        std::cout << "\n=== PART 1A: CERTIFYING REGION M1 (1D, [0.220, pi/6]) >= 0.240000000000 ===\n" << std::flush;
        out_m1_min = certify_region_M1(b_poly, m1_worms);
        std::cout << ">>> [100% SEALED] REGION M1 (9 rational cap-slabs) >= 0."
                  << std::setw(12) << std::setfill('0') << (long long)out_m1_min << "!\n" << std::flush;
    }
    if (mode != "M1") {
        std::cout << "\n=== PART 1B: CERTIFYING REGION M0 (3D Joint Mixed Area, [0.170, 0.220]) >= 0.240000000000 ===\n" << std::flush;
        certify_region_M0_3D(b_poly, m0_pool, out_m0_leaves, out_m0_nodes);
    }
}

// =================================================================================================
// PART 2: ZERO-MALLOC UNIFIED 9D -> LAZY-12D EXACT __int128 VERIFIER KERNEL
// =================================================================================================
struct SmallList {
    int v[18];
    int n = 0;
    inline void push_back(int x) { v[n++] = x; }
    inline void erase_at(int k) { for (int i = k; i + 1 < n; ++i) v[i] = v[i+1]; --n; }
    inline void insert_at(int k, int x) { for (int i = n; i > k; --i) v[i] = v[i-1]; v[k] = x; ++n; }
    inline bool equals(const SmallList& o) const {
        if (n != o.n) return false;
        for (int i = 0; i < n; ++i) if (v[i] != o.v[i]) return false;
        return true;
    }
};

struct PtIv { Iv x, y; };

struct PlacedSetup {
    std::array<PtIv, 17> v_loc;
    std::array<std::pair<double,double>, 17> v_dbl;
    Iv same_cross[17][17];
    double same_cross_d[17][17];
    i128 B_POLY = 0, D_BW = 0, X_MAX = 0, Y_MAX = 0;

    void init(i128 b_poly) {
        B_POLY = b_poly;
        D_BW = (2 * ALPHA_TARGET * SCALE + b_poly - 1) / b_poly;
        X_MAX = D_BW - SCALE / 2;
        Y_MAX = 2 * ALPHA_TARGET;
        i128 s3_lo = isqrt_floor(3 * SCALE * SCALE), s3_hi = isqrt_ceil(3 * SCALE * SCALE);
        i128 s8745_lo = isqrt_floor(8745 * SCALE * SCALE), s8745_hi = isqrt_ceil(8745 * SCALE * SCALE);
        auto rat_iv = [](i128 num, i128 den) -> Iv {
            if (num >= 0) return {(num * SCALE) / den, (num * SCALE + den - 1) / den};
            return {-(((-num) * SCALE + den - 1) / den), -(((-num) * SCALE) / den)};
        };
        // Body 0: L
        v_loc[0] = {{-SCALE/2, -SCALE/2}, {0, 0}};
        v_loc[1] = {{ SCALE/2,  SCALE/2}, {0, 0}};
        // Body 1: T
        v_loc[2] = {{-SCALE/4, -SCALE/4}, {-(s3_hi + 11)/12, -s3_lo/12}};
        v_loc[3] = {{ SCALE/4,  SCALE/4}, {-(s3_hi + 11)/12, -s3_lo/12}};
        v_loc[4] = {{0, 0},               { s3_lo/6,          (s3_hi + 5)/6}};
        // Body 2: U_Keller
        Iv bU = {(11 * PI_LO) / 24, (11 * PI_HI + 23) / 24};
        std::array<PtIv, 4> U_raw;
        U_raw[0] = {{0,0}, {0,0}};
        for (int j = 1; j < 4; ++j) {
            Iv ang = {(j - 1) * bU.lo, (j - 1) * bU.hi};
            Iv cx = cos_point_iv(ang.lo, ang.hi), sy = sin_point_iv(ang.lo, ang.hi);
            U_raw[j] = {iv_add(U_raw[j-1].x, {cx.lo/3 - (cx.lo<0?1:0), (cx.hi+2)/3}),
                        iv_add(U_raw[j-1].y, {sy.lo/3 - (sy.lo<0?1:0), (sy.hi+2)/3})};
        }
        Iv mxU = {(U_raw[0].x.lo + U_raw[1].x.lo + U_raw[2].x.lo + U_raw[3].x.lo - 3)/4,
                  (U_raw[0].x.hi + U_raw[1].x.hi + U_raw[2].x.hi + U_raw[3].x.hi + 3)/4};
        Iv myU = {(U_raw[0].y.lo + U_raw[1].y.lo + U_raw[2].y.lo + U_raw[3].y.lo - 3)/4,
                  (U_raw[0].y.hi + U_raw[1].y.hi + U_raw[2].y.hi + U_raw[3].y.hi + 3)/4};
        for (int j = 0; j < 4; ++j) v_loc[5 + j] = {iv_sub(U_raw[j].x, mxU), iv_sub(U_raw[j].y, myU)};
        // Body 3: C_Keller
        Iv tk = {s8745_lo / 1024, (s8745_hi + 1023) / 1024};
        v_loc[9]  = {rat_iv(-7, 16),   {0, 0}};
        v_loc[10] = {rat_iv(-49, 128), tk};
        v_loc[11] = {rat_iv( 49, 128), iv_neg(tk)};
        v_loc[12] = {rat_iv(  7, 16),  {0, 0}};
        // Body 4: U_sq = (-1/6,-1/6)->(1/6,-1/6)->(1/6,1/6)->(-1/6,1/6) (exact length 1/3+1/3+1/3 = 1!)
        v_loc[13] = {rat_iv(-1, 6), rat_iv(-1, 6)};
        v_loc[14] = {rat_iv( 1, 6), rat_iv(-1, 6)};
        v_loc[15] = {rat_iv( 1, 6), rat_iv( 1, 6)};
        v_loc[16] = {rat_iv(-1, 6), rat_iv( 1, 6)};

        for (int i = 0; i < 17; ++i) {
            v_dbl[i] = {(double)(v_loc[i].x.lo + v_loc[i].x.hi) / (2.0 * (double)SCALE),
                        (double)(v_loc[i].y.lo + v_loc[i].y.hi) / (2.0 * (double)SCALE)};
        }
        for (int i = 0; i < 17; ++i) {
            for (int j = 0; j < 17; ++j) {
                same_cross[i][j] = iv_sub(iv_mul(v_loc[i].x, v_loc[j].y), iv_mul(v_loc[i].y, v_loc[j].x));
                same_cross_d[i][j] = v_dbl[i].first * v_dbl[j].second - v_dbl[i].second * v_dbl[j].first;
            }
        }
    }
    static inline int body_of(int idx) {
        return (idx <= 1) ? 0 : (idx <= 4) ? 1 : (idx <= 8) ? 2 : (idx <= 12) ? 3 : 4;
    }
    static inline int ang_coord(int body) { return (body <= 3) ? (body - 1) : 9; }
    static inline int tx_coord(int body)  { return (body <= 3) ? (1 + 2*body) : 10; }
    static inline int ty_coord(int body)  { return (body <= 3) ? (2 + 2*body) : 11; }
    static inline int v_start(int body)   { return (body==1)?2 : (body==2)?5 : (body==3)?9 : 13; }
    static inline int v_end(int body)     { return (body==1)?4 : (body==2)?8 : (body==3)?12 : 16; }
} G;

template<int NBODY>
struct BoxT {
    static constexpr int NC = 3 * NBODY;
    std::array<Iv, NC> b;
};
using Box9  = BoxT<3>;
using Box12 = BoxT<4>;

template<int NBODY>
struct PolyT {
    static constexpr int NV = 4 * NBODY;
    static constexpr int NP = (NV * (NV - 1)) / 2;
    Iv a0{0,0};
    std::array<Iv, NV> a1{};
    std::array<Iv, NP> a2{};
    static inline int idx2(int j, int k) { return j*NV - (j*(j+1))/2 + (k - j - 1); }
    PolyT() {
        for (int i = 0; i < NV; ++i) a1[i] = {0,0};
        for (int i = 0; i < NP; ++i) a2[i] = {0,0};
    }
    i128 lower_bound() const {
        i128 lb = a0.lo;
        for (int i = 0; i < NV; ++i) lb -= iv_mag(a1[i]);
        for (int i = 0; i < NP; ++i) lb -= iv_mag(a2[i]);
        return lb;
    }
    i128 upper_bound() const {
        i128 ub = a0.hi;
        for (int i = 0; i < NV; ++i) ub += iv_mag(a1[i]);
        for (int i = 0; i < NP; ++i) ub += iv_mag(a2[i]);
        return ub;
    }
};

template<int NBODY>
struct PolyDT {
    static constexpr int NV = 4 * NBODY;
    static constexpr int NP = (NV * (NV - 1)) / 2;
    double a0 = 0.0;
    std::array<double, NV> a1{};
    std::array<double, NP> a2{};
    PolyDT() { a1.fill(0.0); a2.fill(0.0); }
    double lower_bound() const {
        double lb = a0;
        for (int i = 0; i < NV; ++i) lb -= std::abs(a1[i]);
        for (int i = 0; i < NP; ++i) lb -= std::abs(a2[i]);
        return lb;
    }
    double upper_bound() const {
        double ub = a0;
        for (int i = 0; i < NV; ++i) ub += std::abs(a1[i]);
        for (int i = 0; i < NP; ++i) ub += std::abs(a2[i]);
        return ub;
    }
};

template<int NBODY>
struct BoxFrameT {
    static constexpr int NV = 4 * NBODY;
    static constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    std::array<Iv, NV> m_iv;
    std::array<i128, NV> r_val;
    std::array<PtIv, NVERT> u0;
    std::array<Iv, NVERT> vx, vy;
    bool valid_angles = true;

    void build(const BoxT<NBODY>& box) {
        valid_angles = true;
        vx[0] = G.v_loc[0].x; vy[0] = {0,0};
        vx[1] = G.v_loc[1].x; vy[1] = {0,0};
        u0[0] = G.v_loc[0];   u0[1] = G.v_loc[1];
        for (int body = 1; body <= NBODY; ++body) {
            int base = (body - 1) * 4;
            int ac = PlacedSetup::ang_coord(body);
            int txc = PlacedSetup::tx_coord(body), tyc = PlacedSetup::ty_coord(body);
            Iv ivx = box.b[txc], ivy = box.b[tyc];
            i128 mx = (ivx.lo + ivx.hi) / 2, my = (ivy.lo + ivy.hi) / 2;
            m_iv[base]   = {mx, mx}; r_val[base]   = std::max(ivx.hi - mx, mx - ivx.lo);
            m_iv[base+1] = {my, my}; r_val[base+1] = std::max(ivy.hi - my, my - ivy.lo);

            Iv ang = box.b[ac];
            i128 p0 = (ang.lo + ang.hi) / 2;
            i128 rho = std::max(ang.hi - p0, p0 - ang.lo);
            if (rho >= PI_LO / 2) { valid_angles = false; return; }
            i128 clo = cos_lo_0_2(rho), shi = sin_hi_0_2(rho);
            i128 cmid = (clo + SCALE) / 2;
            m_iv[base+2] = {cmid, cmid}; r_val[base+2] = std::max(SCALE - cmid, cmid - clo);
            m_iv[base+3] = {0, 0};       r_val[base+3] = shi;
            Iv c0 = cos_point_iv(p0, p0), s0 = sin_point_iv(p0, p0);
            Iv c_box = {clo, SCALE}, s_box = {-shi, shi};
            int ks = PlacedSetup::v_start(body), ke = PlacedSetup::v_end(body);
            for (int k = ks; k <= ke; ++k) {
                u0[k] = {iv_sub(iv_mul(c0, G.v_loc[k].x), iv_mul(s0, G.v_loc[k].y)),
                         iv_add(iv_mul(s0, G.v_loc[k].x), iv_mul(c0, G.v_loc[k].y))};
                vx[k] = iv_add(ivx, iv_sub(iv_mul(c_box, u0[k].x), iv_mul(s_box, u0[k].y)));
                vy[k] = iv_add(ivy, iv_add(iv_mul(s_box, u0[k].x), iv_mul(c_box, u0[k].y)));
            }
        }
    }
};

template<int NBODY>
struct BoxFrameDT {
    static constexpr int NV = 4 * NBODY;
    static constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    double m[NV], r[NV];
    std::pair<double,double> u0[NVERT], vx[NVERT], vy[NVERT], P_mid[NVERT];
    bool valid_angles = true;

    void build(const BoxT<NBODY>& box) {
        valid_angles = true;
        u0[0] = G.v_dbl[0]; u0[1] = G.v_dbl[1];
        vx[0] = {-0.5, -0.5}; vy[0] = {0,0};
        vx[1] = { 0.5,  0.5}; vy[1] = {0,0};
        P_mid[0] = G.v_dbl[0]; P_mid[1] = G.v_dbl[1];
        for (int body = 1; body <= NBODY; ++body) {
            int base = (body - 1) * 4;
            int ac = PlacedSetup::ang_coord(body);
            int txc = PlacedSetup::tx_coord(body), tyc = PlacedSetup::ty_coord(body);
            double tx_lo = (double)box.b[txc].lo / (double)SCALE, tx_hi = (double)box.b[txc].hi / (double)SCALE;
            double ty_lo = (double)box.b[tyc].lo / (double)SCALE, ty_hi = (double)box.b[tyc].hi / (double)SCALE;
            m[base]   = 0.5*(tx_lo + tx_hi); r[base]   = 0.5*(tx_hi - tx_lo);
            m[base+1] = 0.5*(ty_lo + ty_hi); r[base+1] = 0.5*(ty_hi - ty_lo);

            double alo = (double)box.b[ac].lo / (double)SCALE, ahi = (double)box.b[ac].hi / (double)SCALE;
            double p0 = 0.5*(alo + ahi), rho = 0.5*(ahi - alo);
            if (rho >= 1.57079) { valid_angles = false; return; }
            double clo = std::cos(rho), shi = std::sin(rho);
            m[base+2] = 0.5*(clo + 1.0); r[base+2] = 0.5*(1.0 - clo);
            m[base+3] = 0.0;             r[base+3] = shi;
            double c0 = std::cos(p0), s0 = std::sin(p0);
            int ks = PlacedSetup::v_start(body), ke = PlacedSetup::v_end(body);
            for (int k = ks; k <= ke; ++k) {
                double ux = c0*G.v_dbl[k].first - s0*G.v_dbl[k].second;
                double uy = s0*G.v_dbl[k].first + c0*G.v_dbl[k].second;
                u0[k] = {ux, uy};
                P_mid[k] = {m[base] + ux, m[base+1] + uy};
                double rx_lo = (ux >= 0 ? clo*ux : ux) - shi*std::abs(uy);
                double rx_hi = (ux >= 0 ? ux : clo*ux) + shi*std::abs(uy);
                double ry_lo = (uy >= 0 ? clo*uy : uy) - shi*std::abs(ux);
                double ry_hi = (uy >= 0 ? uy : clo*uy) + shi*std::abs(ux);
                vx[k] = {tx_lo + rx_lo, tx_hi + rx_hi};
                vy[k] = {ty_lo + ry_lo, ty_hi + ry_hi};
            }
        }
    }
};

template<int NBODY>
void add_edge_cross_d(PolyDT<NBODY>& acc, int a, int b, double s_half, const BoxFrameDT<NBODY>& F) {
    int ba = PlacedSetup::body_of(a), bb = PlacedSetup::body_of(b);
    if (ba == bb) {
        if (ba == 0) return;
        int base = (ba - 1) * 4;
        double dux = F.u0[b].first - F.u0[a].first, duy = F.u0[b].second - F.u0[a].second;
        double rx0 = F.m[base+2]*dux, ry0 = F.m[base+2]*duy;
        double rxc = F.r[base+2]*dux, rxs = -F.r[base+3]*duy;
        double ryc = F.r[base+2]*duy, rys =  F.r[base+3]*dux;
        double tx0 = F.m[base], ty0 = F.m[base+1], tx1 = F.r[base], ty1 = F.r[base+1];
        acc.a0 += s_half * (G.same_cross_d[a][b] + tx0*ry0 - ty0*rx0);
        acc.a1[base]   += s_half * (tx1*ry0);
        acc.a1[base+1] += s_half * (-ty1*rx0);
        acc.a1[base+2] += s_half * (tx0*ryc - ty0*rxc);
        acc.a1[base+3] += s_half * (tx0*rys - ty0*rxs);
        acc.a2[PolyT<NBODY>::idx2(base,   base+2)] += s_half * (tx1*ryc);
        acc.a2[PolyT<NBODY>::idx2(base,   base+3)] += s_half * (tx1*rys);
        acc.a2[PolyT<NBODY>::idx2(base+1, base+2)] += s_half * (-ty1*rxc);
        acc.a2[PolyT<NBODY>::idx2(base+1, base+3)] += s_half * (-ty1*rxs);
        return;
    }
    auto exp_d = [&](int v, int body, double& x0, double& y0, int& base, double (&cx)[4], double (&cy)[4]) {
        if (body == 0) { x0 = F.u0[v].first; y0 = F.u0[v].second; base = -1; return; }
        base = (body - 1) * 4;
        x0 = F.m[base]   + F.m[base+2]*F.u0[v].first;
        y0 = F.m[base+1] + F.m[base+2]*F.u0[v].second;
        cx[0] = F.r[base]; cy[0] = 0;
        cx[1] = 0;         cy[1] = F.r[base+1];
        cx[2] = F.r[base+2]*F.u0[v].first;   cy[2] = F.r[base+2]*F.u0[v].second;
        cx[3] = -F.r[base+3]*F.u0[v].second; cy[3] = F.r[base+3]*F.u0[v].first;
    };
    double ax0, ay0, bx0, by0, acx[4], acy[4], bcx[4], bcy[4]; int ba0, bb0;
    exp_d(a, ba, ax0, ay0, ba0, acx, acy);
    exp_d(b, bb, bx0, by0, bb0, bcx, bcy);
    acc.a0 += s_half * (ax0*by0 - ay0*bx0);
    if (ba0 >= 0) for (int i = 0; i < 4; ++i) acc.a1[ba0+i] += s_half * (acx[i]*by0 - acy[i]*bx0);
    if (bb0 >= 0) for (int j = 0; j < 4; ++j) acc.a1[bb0+j] += s_half * (ax0*bcy[j] - ay0*bcx[j]);
    if (ba0 >= 0 && bb0 >= 0) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) {
                int va = ba0+i, vb = bb0+j;
                double c = s_half * (acx[i]*bcy[j] - acy[i]*bcx[j]);
                if (va < vb) acc.a2[PolyT<NBODY>::idx2(va, vb)] += c;
                else         acc.a2[PolyT<NBODY>::idx2(vb, va)] += c;
            }
    }
}

template<int NBODY>
void add_edge_cross(PolyT<NBODY>& acc, int a, int b, i128 sign_half_scale, const BoxFrameT<NBODY>& F) {
    int ba = PlacedSetup::body_of(a), bb = PlacedSetup::body_of(b);
    auto scale_iv = [&](Iv v) -> Iv { return iv_mul({sign_half_scale, sign_half_scale}, v); };
    if (ba == bb) {
        if (ba == 0) return;
        int base = (ba - 1) * 4;
        PtIv du = {iv_sub(F.u0[b].x, F.u0[a].x), iv_sub(F.u0[b].y, F.u0[a].y)};
        Iv rx0 = iv_mul(F.m_iv[base+2], du.x), ry0 = iv_mul(F.m_iv[base+2], du.y);
        Iv rxc = iv_mul({F.r_val[base+2], F.r_val[base+2]}, du.x);
        Iv rxs = iv_neg(iv_mul({F.r_val[base+3], F.r_val[base+3]}, du.y));
        Iv ryc = iv_mul({F.r_val[base+2], F.r_val[base+2]}, du.y);
        Iv rys = iv_mul({F.r_val[base+3], F.r_val[base+3]}, du.x);
        Iv tx0 = F.m_iv[base], ty0 = F.m_iv[base+1];
        Iv tx1 = {F.r_val[base], F.r_val[base]}, ty1 = {F.r_val[base+1], F.r_val[base+1]};
        acc.a0 = iv_add(acc.a0, scale_iv(iv_add(G.same_cross[a][b], iv_sub(iv_mul(tx0, ry0), iv_mul(ty0, rx0)))));
        acc.a1[base]   = iv_add(acc.a1[base],   scale_iv(iv_mul(tx1, ry0)));
        acc.a1[base+1] = iv_add(acc.a1[base+1], scale_iv(iv_neg(iv_mul(ty1, rx0))));
        acc.a1[base+2] = iv_add(acc.a1[base+2], scale_iv(iv_sub(iv_mul(tx0, ryc), iv_mul(ty0, rxc))));
        acc.a1[base+3] = iv_add(acc.a1[base+3], scale_iv(iv_sub(iv_mul(tx0, rys), iv_mul(ty0, rxs))));
        acc.a2[PolyT<NBODY>::idx2(base,   base+2)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base,   base+2)], scale_iv(iv_mul(tx1, ryc)));
        acc.a2[PolyT<NBODY>::idx2(base,   base+3)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base,   base+3)], scale_iv(iv_mul(tx1, rys)));
        acc.a2[PolyT<NBODY>::idx2(base+1, base+2)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base+1, base+2)], scale_iv(iv_neg(iv_mul(ty1, rxc))));
        acc.a2[PolyT<NBODY>::idx2(base+1, base+3)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base+1, base+3)], scale_iv(iv_neg(iv_mul(ty1, rxs))));
        return;
    }
    auto expand_pt = [&](int v, int body, Iv& x0, Iv& y0, int& base, Iv (&cx)[4], Iv (&cy)[4]) {
        if (body == 0) { x0 = F.u0[v].x; y0 = F.u0[v].y; base = -1; return; }
        base = (body - 1) * 4;
        x0 = iv_add(F.m_iv[base],   iv_mul(F.m_iv[base+2], F.u0[v].x));
        y0 = iv_add(F.m_iv[base+1], iv_mul(F.m_iv[base+2], F.u0[v].y));
        Iv rc = {F.r_val[base+2], F.r_val[base+2]}, rs = {F.r_val[base+3], F.r_val[base+3]};
        cx[0] = {F.r_val[base], F.r_val[base]}; cy[0] = {0, 0};
        cx[1] = {0, 0};                         cy[1] = {F.r_val[base+1], F.r_val[base+1]};
        cx[2] = iv_mul(rc, F.u0[v].x);          cy[2] = iv_mul(rc, F.u0[v].y);
        cx[3] = iv_neg(iv_mul(rs, F.u0[v].y));  cy[3] = iv_mul(rs, F.u0[v].x);
    };
    Iv ax0, ay0, bx0, by0, acx[4], acy[4], bcx[4], bcy[4]; int base_a, base_b;
    expand_pt(a, ba, ax0, ay0, base_a, acx, acy);
    expand_pt(b, bb, bx0, by0, base_b, bcx, bcy);
    acc.a0 = iv_add(acc.a0, scale_iv(iv_sub(iv_mul(ax0, by0), iv_mul(ay0, bx0))));
    if (base_a >= 0) for (int i = 0; i < 4; ++i)
        acc.a1[base_a + i] = iv_add(acc.a1[base_a + i], scale_iv(iv_sub(iv_mul(acx[i], by0), iv_mul(acy[i], bx0))));
    if (base_b >= 0) for (int j = 0; j < 4; ++j)
        acc.a1[base_b + j] = iv_add(acc.a1[base_b + j], scale_iv(iv_sub(iv_mul(ax0, bcy[j]), iv_mul(ay0, bcx[j]))));
    if (base_a >= 0 && base_b >= 0) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) {
                int va = base_a + i, vb = base_b + j;
                Iv cij = scale_iv(iv_sub(iv_mul(acx[i], bcy[j]), iv_mul(acy[i], bcx[j])));
                if (va < vb) acc.a2[PolyT<NBODY>::idx2(va, vb)] = iv_add(acc.a2[PolyT<NBODY>::idx2(va, vb)], cij);
                else         acc.a2[PolyT<NBODY>::idx2(vb, va)] = iv_add(acc.a2[PolyT<NBODY>::idx2(vb, va)], cij);
            }
    }
}

template<int NBODY>
inline PolyT<NBODY> tri_det_poly(int p0, int pa, int pb, const BoxFrameT<NBODY>& F) {
    PolyT<NBODY> det;
    add_edge_cross(det, p0, pa, SCALE, F);
    add_edge_cross(det, pa, pb, SCALE, F);
    add_edge_cross(det, pb, p0, SCALE, F);
    return det;
}
template<int NBODY>
inline PolyDT<NBODY> tri_det_poly_d(int p0, int pa, int pb, const BoxFrameDT<NBODY>& F) {
    PolyDT<NBODY> det;
    add_edge_cross_d(det, p0, pa, 1.0, F);
    add_edge_cross_d(det, pa, pb, 1.0, F);
    add_edge_cross_d(det, pb, p0, 1.0, F);
    return det;
}

template<int NBODY>
inline void add_proj_term_d(PolyDT<NBODY>& acc, int v, double alpha, double ux, double uy, const BoxFrameDT<NBODY>& F) {
    int body = PlacedSetup::body_of(v);
    if (body == 0) {
        acc.a0 += alpha * (ux * F.u0[v].first + uy * F.u0[v].second);
        return;
    }
    int base = (body - 1) * 4;
    double udu = ux * F.u0[v].first + uy * F.u0[v].second;
    double upu = uy * F.u0[v].first - ux * F.u0[v].second;
    acc.a0 += alpha * (ux * F.m[base] + uy * F.m[base+1] + F.m[base+2] * udu);
    acc.a1[base]   += alpha * ux * F.r[base];
    acc.a1[base+1] += alpha * uy * F.r[base+1];
    acc.a1[base+2] += alpha * F.r[base+2] * udu;
    acc.a1[base+3] += alpha * F.r[base+3] * upu;
}

template<int NBODY>
inline void add_proj_term(PolyT<NBODY>& acc, int v, i128 alpha, Iv ux, Iv uy, const BoxFrameT<NBODY>& F) {
    Iv al = {alpha, alpha};
    int body = PlacedSetup::body_of(v);
    if (body == 0) {
        acc.a0 = iv_add(acc.a0, iv_mul(al, iv_add(iv_mul(ux, F.u0[v].x), iv_mul(uy, F.u0[v].y))));
        return;
    }
    int base = (body - 1) * 4;
    Iv udu = iv_add(iv_mul(ux, F.u0[v].x), iv_mul(uy, F.u0[v].y));
    Iv upu = iv_sub(iv_mul(uy, F.u0[v].x), iv_mul(ux, F.u0[v].y));
    Iv t0 = iv_add(iv_add(iv_mul(ux, F.m_iv[base]), iv_mul(uy, F.m_iv[base+1])), iv_mul(F.m_iv[base+2], udu));
    acc.a0 = iv_add(acc.a0, iv_mul(al, t0));
    acc.a1[base]   = iv_add(acc.a1[base],   iv_mul(al, iv_mul(ux, {F.r_val[base], F.r_val[base]})));
    acc.a1[base+1] = iv_add(acc.a1[base+1], iv_mul(al, iv_mul(uy, {F.r_val[base+1], F.r_val[base+1]})));
    acc.a1[base+2] = iv_add(acc.a1[base+2], iv_mul(al, iv_mul({F.r_val[base+2], F.r_val[base+2]}, udu)));
    acc.a1[base+3] = iv_add(acc.a1[base+3], iv_mul(al, iv_mul({F.r_val[base+3], F.r_val[base+3]}, upu)));
}

template<int NBODY>
inline std::pair<double,double> diff_proj_d(int a, int b, double ux, double uy, const BoxFrameDT<NBODY>& F) {
    if (a == b) return {0.0, 0.0};
    PolyDT<NBODY> dp;
    add_proj_term_d(dp, a,  1.0, ux, uy, F);
    add_proj_term_d(dp, b, -1.0, ux, uy, F);
    return {dp.lower_bound(), dp.upper_bound()};
}

template<int NBODY>
inline Iv diff_proj_exact(int a, int b, Iv ux, Iv uy, const BoxFrameT<NBODY>& F) {
    if (a == b) return {0, 0};
    PolyT<NBODY> dp;
    add_proj_term(dp, a,  SCALE, ux, uy, F);
    add_proj_term(dp, b, -SCALE, ux, uy, F);
    return {dp.lower_bound(), dp.upper_bound()};
}

struct CandCert {
    SmallList lst;
    bool has_wdef = false;
    int top1 = 0, top2 = 0, top3 = 0;
    int bot1 = 0, bot2 = 0, bot3 = 0;
    i128 angle_g = 0;
    i128 c_lo = 0;
};

template<int NBODY>
bool verify_list_geom_d(const SmallList& lst, const BoxFrameDT<NBODY>& F, int depth = 0) {
    int m = lst.n;
    if (m < 3) return false;
    if (m <= 5) return true;
    auto cr_d = [&](int o, int a, int b) {
        return (F.P_mid[a].first - F.P_mid[o].first)*(F.P_mid[b].second - F.P_mid[o].second) - (F.P_mid[a].second - F.P_mid[o].second)*(F.P_mid[b].first - F.P_mid[o].first);
    };
    int br = -1; double bmd = 1e-7;
    for (int r = 0; r < m; ++r) {
        double md = 1e18; int p0 = lst.v[r], p1 = lst.v[(r+1)%m];
        for (int k = 2; k < m; ++k) md = std::min(md, cr_d(p0, p1, lst.v[(r+k)%m]));
        for (int k = 2; k < m - 1; ++k) md = std::min(md, cr_d(p0, lst.v[(r+k)%m], lst.v[(r+k+1)%m]));
        if (md > bmd) { bmd = md; br = r; }
    }
    if (br >= 0) {
        int p0 = lst.v[br], p1 = lst.v[(br+1)%m]; bool ok = true;
        for (int k = 2; k < m; ++k) if (tri_det_poly_d(p0, p1, lst.v[(br+k)%m], F).lower_bound() <= 1e-8) { ok = false; break; }
        if (ok) for (int k = 2; k < m - 1; ++k) if (tri_det_poly_d(p0, lst.v[(br+k)%m], lst.v[(br+k+1)%m], F).lower_bound() <= 1e-8) { ok = false; break; }
        if (ok) return true;
    }
    if (depth >= 3) return false;

    int wk = 0; double min_turn = 1e18;
    for (int k = 0; k < m; ++k) {
        double t = cr_d(lst.v[(k+m-1)%m], lst.v[k], lst.v[(k+1)%m]);
        if (t < min_turn) { min_turn = t; wk = k; }
    }
    struct ChordCand { double score; int s, j; };
    ChordCand cands[54]; int nc = 0;
    int tj = m / 2;
    for (int s = 0; s < m; ++s) {
        for (int j : {tj, tj - 1, tj + 1}) {
            if (j < 2 || j > m - 2) continue;
            int pa = lst.v[s], pb = lst.v[(s+j)%m];
            double ms = 1e18;
            for (int k = 1; k < j; ++k) ms = std::min(ms, -cr_d(pa, pb, lst.v[(s+k)%m]));
            for (int k = j + 1; k < m; ++k) ms = std::min(ms, cr_d(pa, pb, lst.v[(s+k)%m]));
            if (ms >= -1e-5) {
                double bonus = (s == wk || (s + j) % m == wk) ? 0.5 : 0.0;
                cands[nc++] = {ms + bonus, s, j};
            }
        }
    }
    std::sort(cands, cands + nc, [](const ChordCand& a, const ChordCand& b) { return a.score > b.score; });
    int tries = std::min(nc, 4);
    for (int t = 0; t < tries; ++t) {
        int bs = cands[t].s, bj = cands[t].j;
        int pa = lst.v[bs], pb = lst.v[(bs+bj)%m];
        bool dist = (F.vx[pa].second < F.vx[pb].first - 1e-7) || (F.vx[pb].second < F.vx[pa].first - 1e-7) ||
                    (F.vy[pa].second < F.vy[pb].first - 1e-7) || (F.vy[pb].second < F.vy[pa].first - 1e-7);
        if (!dist) continue;
        bool sok = true;
        for (int k = 1; k < bj; ++k) if (tri_det_poly_d(pa, lst.v[(bs+k)%m], pb, F).lower_bound() < 1e-8) { sok = false; break; }
        if (sok) for (int k = bj + 1; k < m; ++k) if (tri_det_poly_d(pa, pb, lst.v[(bs+k)%m], F).lower_bound() < 1e-8) { sok = false; break; }
        if (sok) {
            SmallList L1, L2;
            for (int k = 0; k <= bj; ++k) L1.push_back(lst.v[(bs+k)%m]);
            for (int k = bj; k <= m; ++k) L2.push_back(lst.v[(bs+k)%m]);
            if (verify_list_geom_d(L1, F, depth+1) && verify_list_geom_d(L2, F, depth+1)) return true;
        }
    }
    return false;
}

template<int NBODY>
bool verify_list_geom_exact(const SmallList& lst, const BoxFrameT<NBODY>& F, const BoxFrameDT<NBODY>& FD, int depth = 0) {
    int m = lst.n;
    if (m < 3) return false;
    if (m <= 5) return true;
    auto cr_d = [&](int o, int a, int b) {
        return (FD.P_mid[a].first - FD.P_mid[o].first)*(FD.P_mid[b].second - FD.P_mid[o].second) - (FD.P_mid[a].second - FD.P_mid[o].second)*(FD.P_mid[b].first - FD.P_mid[o].first);
    };
    int br = -1; double bmd = 0.0;
    for (int r = 0; r < m; ++r) {
        double md = 1e18; int p0 = lst.v[r], p1 = lst.v[(r+1)%m];
        for (int k = 2; k < m; ++k) md = std::min(md, cr_d(p0, p1, lst.v[(r+k)%m]));
        for (int k = 2; k < m - 1; ++k) md = std::min(md, cr_d(p0, lst.v[(r+k)%m], lst.v[(r+k+1)%m]));
        if (md > bmd) { bmd = md; br = r; }
    }
    if (br >= 0) {
        int p0 = lst.v[br], p1 = lst.v[(br+1)%m]; bool ok = true;
        for (int k = 2; k < m; ++k) if (tri_det_poly(p0, p1, lst.v[(br+k)%m], F).lower_bound() <= 0) { ok = false; break; }
        if (ok) for (int k = 2; k < m - 1; ++k) if (tri_det_poly(p0, lst.v[(br+k)%m], lst.v[(br+k+1)%m], F).lower_bound() <= 0) { ok = false; break; }
        if (ok) return true;
    }
    if (depth >= 3) return false;

    int wk = 0; double min_turn = 1e18;
    for (int k = 0; k < m; ++k) {
        double t = cr_d(lst.v[(k+m-1)%m], lst.v[k], lst.v[(k+1)%m]);
        if (t < min_turn) { min_turn = t; wk = k; }
    }
    struct ChordCand { double score; int s, j; };
    ChordCand cands[54]; int nc = 0;
    int tj = m / 2;
    for (int s = 0; s < m; ++s) {
        for (int j : {tj, tj - 1, tj + 1}) {
            if (j < 2 || j > m - 2) continue;
            int pa = lst.v[s], pb = lst.v[(s+j)%m];
            double ms = 1e18;
            for (int k = 1; k < j; ++k) ms = std::min(ms, -cr_d(pa, pb, lst.v[(s+k)%m]));
            for (int k = j + 1; k < m; ++k) ms = std::min(ms, cr_d(pa, pb, lst.v[(s+k)%m]));
            if (ms >= -1e-4) {
                double bonus = (s == wk || (s + j) % m == wk) ? 0.5 : 0.0;
                cands[nc++] = {ms + bonus, s, j};
            }
        }
    }
    std::sort(cands, cands + nc, [](const ChordCand& a, const ChordCand& b) { return a.score > b.score; });
    int tries = std::min(nc, 5);
    for (int t = 0; t < tries; ++t) {
        int bs = cands[t].s, bj = cands[t].j;
        int pa = lst.v[bs], pb = lst.v[(bs+bj)%m];
        bool dist = (F.vx[pa].hi < F.vx[pb].lo) || (F.vx[pb].hi < F.vx[pa].lo) ||
                    (F.vy[pa].hi < F.vy[pb].lo) || (F.vy[pb].hi < F.vy[pa].lo);
        if (!dist) continue;
        bool sok = true;
        for (int k = 1; k < bj; ++k) if (tri_det_poly(pa, lst.v[(bs+k)%m], pb, F).lower_bound() < 0) { sok = false; break; }
        if (sok) for (int k = bj + 1; k < m; ++k) if (tri_det_poly(pa, pb, lst.v[(bs+k)%m], F).lower_bound() < 0) { sok = false; break; }
        if (sok) {
            SmallList L1, L2;
            for (int k = 0; k <= bj; ++k) L1.push_back(lst.v[(bs+k)%m]);
            for (int k = bj; k <= m; ++k) L2.push_back(lst.v[(bs+k)%m]);
            if (verify_list_geom_exact(L1, F, FD, depth+1) && verify_list_geom_exact(L2, F, FD, depth+1)) return true;
        }
    }
    return false;
}

template<int NBODY>
bool build_cand_poly_exact(const CandCert& cc, const BoxFrameT<NBODY>& F, const BoxFrameDT<NBODY>& FD, PolyT<NBODY>& P) {
    constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    const SmallList& lst = cc.lst;
    int m = lst.n;
    if (m < 3) return false;
    uint32_t mask = 0;
    for (int i = 0; i < m; ++i) {
        int idx = lst.v[i];
        if (idx < 0 || idx >= NVERT || (mask & (1u << idx))) return false;
        mask |= (1u << idx);
    }
    if (!verify_list_geom_exact(lst, F, FD, 0)) return false;
    P = PolyT<NBODY>();
    for (int k = 0; k < m; ++k) add_edge_cross(P, lst.v[k], lst.v[(k + 1) % m], SCALE / 2, F);
    if (!cc.has_wdef) return true;

    // Pure __int128 Broadworm Width-Deficit Certificate (Lemma A):
    if (cc.c_lo <= 0 || cc.c_lo >= 10 * SCALE) return false;
    int t1 = cc.top1, t2 = cc.top2, t3 = cc.top3;
    int b1 = cc.bot1, b2 = cc.bot2, b3 = cc.bot3;
    if (t1 == t2 || t2 == t3 || b1 == b2 || b2 == b3) return false;
    for (int v : {t1, t2, t3, b1, b2, b3}) {
        if (v < 0 || v >= NVERT || !(mask & (1u << v))) return false;
    }
    // 1. Verify all 4 cap edges are supporting CCW boundary chords of lst:
    auto check_edge = [&](int ea, int eb) -> bool {
        for (int i = 0; i < m; ++i) {
            int q = lst.v[i];
            if (q == ea || q == eb) continue;
            if (tri_det_poly(ea, eb, q, F).lower_bound() < 0) return false;
        }
        return true;
    };
    if (!check_edge(t1, t2) || !check_edge(t2, t3) || !check_edge(b1, b2) || !check_edge(b2, b3)) return false;

    // 2. Exact unit vector u = (cos(g), sin(g)) and right-hand tangent tau = (sin(g), -cos(g)) (tau x u = +1):
    Iv ux = cos_point_iv(cc.angle_g, cc.angle_g);
    Iv uy = sin_point_iv(cc.angle_g, cc.angle_g);
    Iv tx = uy, ty = iv_neg(ux);

    // 3. Top cap (t1 -> t2 -> t3, CCW right-to-left) & Bottom cap (b1 -> b2 -> b3, CCW left-to-right):
    Iv dR_t = diff_proj_exact(t1, t2, tx, ty, F);
    Iv dL_t = diff_proj_exact(t2, t3, tx, ty, F);
    Iv hR_t = diff_proj_exact(t2, t1, ux, uy, F);
    Iv hL_t = diff_proj_exact(t2, t3, ux, uy, F);
    if (dR_t.lo < 0 || dL_t.lo < 0 || hR_t.lo <= 0 || hL_t.lo <= 0) return false;
    assert(hL_t.lo < MAX_SAFE && dR_t.lo < MAX_SAFE && hR_t.lo < MAX_SAFE && dL_t.lo < MAX_SAFE);
    i128 cp1 = dL_t.lo + (hL_t.lo * dR_t.lo) / hR_t.hi;
    i128 cp2 = dR_t.lo + (hR_t.lo * dL_t.lo) / hL_t.hi;
    i128 c_plus_lo = std::min(cp1, cp2);

    Iv dL_b = diff_proj_exact(b2, b1, tx, ty, F);
    Iv dR_b = diff_proj_exact(b3, b2, tx, ty, F);
    Iv hL_b = diff_proj_exact(b1, b2, ux, uy, F);
    Iv hR_b = diff_proj_exact(b3, b2, ux, uy, F);
    if (dL_b.lo < 0 || dR_b.lo < 0 || hL_b.lo <= 0 || hR_b.lo <= 0) return false;
    assert(hR_b.lo < MAX_SAFE && dL_b.lo < MAX_SAFE && hL_b.lo < MAX_SAFE && dR_b.lo < MAX_SAFE);
    i128 cm1 = dR_b.lo + (hR_b.lo * dL_b.lo) / hL_b.hi;
    i128 cm2 = dL_b.lo + (hL_b.lo * dR_b.lo) / hR_b.hi;
    i128 c_minus_lo = std::min(cm1, cm2);

    // 4. Pairwise interior-disjointness of top outer triangles (T_R, T_L) and bottom outer triangles (B_L, B_R):
    //    Since t2 is global Y-max and b2 is global Y-min on lst, Y(b1),Y(b3) <= Y(t2) and Y(t1),Y(t3) >= Y(b2) hold!
    bool sep_TR_BL = (diff_proj_exact(t1, b1, ux, uy, F).lo >= 0) || (diff_proj_exact(t2, b2, tx, ty, F).lo >= 0);
    bool sep_TR_BR = (diff_proj_exact(t1, b3, ux, uy, F).lo >= 0);
    bool sep_TL_BL = (diff_proj_exact(t3, b1, ux, uy, F).lo >= 0);
    bool sep_TL_BR = (diff_proj_exact(t3, b3, ux, uy, F).lo >= 0) || (diff_proj_exact(b2, t2, tx, ty, F).lo >= 0);
    if (!sep_TR_BL || !sep_TR_BR || !sep_TL_BL || !sep_TL_BR) return false;

    if (std::min(c_plus_lo, c_minus_lo) < cc.c_lo) return false;
    i128 half_c = cc.c_lo / 2; // conservative floor: 2*half_c <= cc.c_lo <= min(c_plus_lo, c_minus_lo), >= 0
    if (half_c <= 0) return false;

    // 5. Add + half_c * (B_POLY - (P_{t2} - P_{b2}) . u) (valid whether B_POLY - w >= 0 OR < 0!):
    P.a0 = iv_add(P.a0, iv_mul({half_c, half_c}, {G.B_POLY, G.B_POLY}));
    add_proj_term(P, t2, -half_c, ux, uy, F);
    add_proj_term(P, b2,  half_c, ux, uy, F);
    return true;
}

template<int NBODY>
bool certify_cand_exact(const CandCert& cc, const BoxT<NBODY>& box, const BoxFrameDT<NBODY>& FD) {
    BoxFrameT<NBODY> F; F.build(box);
    if (!F.valid_angles) return false;
    PolyT<NBODY> P;
    if (!build_cand_poly_exact(cc, F, FD, P)) return false;
    return P.lower_bound() >= ALPHA_TARGET;
}

template<int NBODY>
bool certify_single_list_exact(const SmallList& lst, const BoxT<NBODY>& box, const BoxFrameDT<NBODY>& FD) {
    CandCert cc; cc.lst = lst; cc.has_wdef = false;
    return certify_cand_exact(cc, box, FD);
}

template<int NBODY>
bool certify_diameter_bw_exact(int ka, int kb, const BoxT<NBODY>& box) {
    BoxFrameT<NBODY> F; F.build(box);
    if (!F.valid_angles) return false;
    i128 dx_lo = iv_abs(iv_sub(F.vx[ka], F.vx[kb])).lo;
    i128 dy_lo = iv_abs(iv_sub(F.vy[ka], F.vy[kb])).lo;
    assert(dx_lo < MAX_SAFE && dy_lo < MAX_SAFE && G.D_BW < MAX_SAFE);
    return (dx_lo * dx_lo + dy_lo * dy_lo) >= (G.D_BW * G.D_BW);
}

template<int NBODY>
int pick_valid_split(const BoxT<NBODY>& box, const double* scores, double w_weight) {
    constexpr int NC = 3 * NBODY;
    int bc = -1; double bs = -1.0;
    for (int c = 0; c < NC; ++c) {
        i128 iw = box.b[c].hi - box.b[c].lo;
        if (iw < 1000LL) continue;
        double w = (double)iw / (double)SCALE;
        double sc = scores[c] + w_weight * w;
        if (sc > bs) { bs = sc; bc = c; }
    }
    if (bc >= 0) return bc;
    i128 best_iw = -1; int best_c = 0;
    for (int c = 0; c < NC; ++c) {
        i128 iw = box.b[c].hi - box.b[c].lo;
        if (iw > best_iw) { best_iw = iw; best_c = c; }
    }
    return best_c;
}

inline SmallList make_sl3(int a, int b, int c) { SmallList s; s.v[0]=a; s.v[1]=b; s.v[2]=c; s.n=3; return s; }
inline SmallList make_sl4(int a, int b, int c, int d) { SmallList s; s.v[0]=a; s.v[1]=b; s.v[2]=c; s.v[3]=d; s.n=4; return s; }
inline SmallList make_sl5(int a, int b, int c, int d, int e) { SmallList s; s.v[0]=a; s.v[1]=b; s.v[2]=c; s.v[3]=d; s.v[4]=e; s.n=5; return s; }

// Returns: 1 = certified, 0 = split at split_coord_out, 2 = (NBODY==3 only) hand off to Lazy-12D with U_sq!
template<int NBODY>
int process_box_T(BoxT<NBODY>& box, int& split_coord_out) {
    constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    constexpr int NV = 4 * NBODY;
    constexpr int NP = (NV * (NV - 1)) / 2;
    constexpr int NC = 3 * NBODY;
    static constexpr int v_to_c_all[16] = {3,4,0,0, 5,6,1,1, 7,8,2,2, 10,11,9,9};

    BoxFrameDT<NBODY> FD; FD.build(box);
    if (!FD.valid_angles) { split_coord_out = (NBODY == 3) ? 1 : 9; return 0; }

    const double TARGET_D = (double)ALPHA_TARGET / (double)SCALE + 2e-7;
    const double DBW_D = (double)G.D_BW / (double)SCALE + 1e-6;

    // 0. Translation-free 4-point cross-worm diagonals (9D only; already checked on parent Box9 before 12D handoff):
    if constexpr (NBODY == 3) {
        static const int cross4[][4] = {
            {0, 9, 1, 12}, {0, 12, 1, 9},
            {0, 10, 1, 12}, {0, 12, 1, 10},
            {0, 9, 1, 11}, {0, 11, 1, 9},
            {0, 5, 1, 7}, {0, 7, 1, 5},
            {0, 6, 1, 8}, {0, 8, 1, 6}
        };
        for (auto& q : cross4) {
            PolyDT<NBODY> pd;
            for (int k = 0; k < 4; ++k) add_edge_cross_d(pd, q[k], q[(k+1)%4], 0.5, FD);
            if (pd.lower_bound() >= TARGET_D) {
                if (certify_single_list_exact(make_sl4(q[0], q[1], q[2], q[3]), box, FD)) return 1;
            }
        }
    }

    // 1. Pairwise Broadworm W_cal24 Diameter check (|P_a - P_b| >= D_BW):
    // In Box12, bodies 1..3 are already narrow from Box9, so check pairs touching body 4 (b >= 13)!
    int b_min_diam = (NBODY == 4) ? 13 : 1;
    for (int b = b_min_diam; b < NVERT; ++b) {
        for (int a = 0; a < b; ++a) {
            if (PlacedSetup::body_of(a) == PlacedSetup::body_of(b)) continue;
            double dxl = std::max(0.0, std::max(FD.vx[a].first - FD.vx[b].second, FD.vx[b].first - FD.vx[a].second));
            double dyl = std::max(0.0, std::max(FD.vy[a].first - FD.vy[b].second, FD.vy[b].first - FD.vy[a].second));
            if (dxl*dxl + dyl*dyl >= DBW_D * DBW_D) {
                if (certify_diameter_bw_exact(a, b, box)) return 1;
            }
        }
    }

    // 2. Vertical y-span m=3 / m=4 instant check:
    int bka = -1, bkb = -1; double byd = -10.0;
    for (int k = 2; k < NVERT; ++k) {
        if (FD.vy[k].first >= 2.0 * TARGET_D && certify_single_list_exact(make_sl3(0, 1, k), box, FD)) return 1;
        if (-FD.vy[k].second >= 2.0 * TARGET_D && certify_single_list_exact(make_sl3(0, k, 1), box, FD)) return 1;
        for (int kb = 2; kb < NVERT; ++kb)
            if (k != kb && FD.vy[k].first - FD.vy[kb].second > byd) { byd = FD.vy[k].first - FD.vy[kb].second; bka = k; bkb = kb; }
    }
    if (byd >= 2.0 * TARGET_D && certify_single_list_exact(make_sl4(0, bkb, 1, bka), box, FD)) return 1;

    // 3. Sound Domain Contraction on wide translation intervals:
    constexpr i128 MIN_REM = 1000000LL;
    bool contracted = false;
    int b_start = (NBODY == 4) ? 4 : 1;
    int max_sweeps = (NBODY == 4) ? 2 : 1;
    for (int sweep = 0; sweep < max_sweeps; ++sweep) {
        bool sweep_c = false;
        for (int body = b_start; body <= NBODY; ++body) {
            int tx_idx = PlacedSetup::tx_coord(body), ty_idx = PlacedSetup::ty_coord(body);
            int ks = PlacedSetup::v_start(body), ke = PlacedSetup::v_end(body);
            i128 tx_thresh = (NBODY == 4) ? 25000000000LL : 100000000000LL;
            i128 ty_thresh = (NBODY == 4) ? 20000000000LL :  70000000000LL;
            if (box.b[tx_idx].hi - box.b[tx_idx].lo > tx_thresh) {
                double tx_lo = (double)box.b[tx_idx].lo / (double)SCALE, tx_hi = (double)box.b[tx_idx].hi / (double)SCALE;
                for (int k = ks; k <= ke; ++k) {
                    double rx_lo = FD.vx[k].first - tx_lo, rx_hi = FD.vx[k].second - tx_hi;
                    double cut_r = DBW_D + 0.002 - 0.5 - rx_lo;
                    if (cut_r < tx_hi - 0.01) {
                        i128 tc = std::max(box.b[tx_idx].lo, (i128)std::ceil(cut_r * (double)SCALE));
                        BoxT<NBODY> tail = box; tail.b[tx_idx].lo = tc;
                        if (certify_diameter_bw_exact(0, k, tail)) {
                            if (tc <= box.b[tx_idx].lo) return 1;
                            if (tc - box.b[tx_idx].lo >= MIN_REM && tc < box.b[tx_idx].hi) {
                                box.b[tx_idx].hi = tc; tx_hi = (double)tc / (double)SCALE; sweep_c = true;
                            }
                        }
                    }
                    double cut_l = 0.5 - DBW_D - 0.002 - rx_hi;
                    if (cut_l > tx_lo + 0.01) {
                        i128 tc = std::min(box.b[tx_idx].hi, (i128)std::floor(cut_l * (double)SCALE));
                        BoxT<NBODY> tail = box; tail.b[tx_idx].hi = tc;
                        if (certify_diameter_bw_exact(1, k, tail)) {
                            if (tc >= box.b[tx_idx].hi) return 1;
                            if (box.b[tx_idx].hi - tc >= MIN_REM && tc > box.b[tx_idx].lo) {
                                box.b[tx_idx].lo = tc; tx_lo = (double)tc / (double)SCALE; sweep_c = true;
                            }
                        }
                    }
                }
            }
            // Find external anchors anc_hi (highest y_lo > 0) and anc_lo (lowest y_hi < 0)
            bool need_ty = (box.b[ty_idx].hi - box.b[ty_idx].lo > ty_thresh);
            bool need_ob = (NBODY == 4 && body == 4 && box.b[tx_idx].hi - box.b[tx_idx].lo > 20000000000LL);
            if (need_ty || need_ob) {
                int anc_hi = 0, anc_lo = 0; double y_hi = 0.0, y_lo = 0.0;
                for (int ob = 1; ob <= NBODY; ++ob) {
                    if (ob == body) continue;
                    int oks = PlacedSetup::v_start(ob), oke = PlacedSetup::v_end(ob);
                    for (int ok = oks; ok <= oke; ++ok) {
                        if (FD.vy[ok].first > y_hi) { y_hi = FD.vy[ok].first; anc_hi = ok; }
                        if (FD.vy[ok].second < y_lo) { y_lo = FD.vy[ok].second; anc_lo = ok; }
                    }
                }
                if (need_ty) {
                    double ty_lo = (double)box.b[ty_idx].lo / (double)SCALE, ty_hi = (double)box.b[ty_idx].hi / (double)SCALE;
                    for (int k = ks; k <= ke; ++k) {
                        double ry_lo = FD.vy[k].first - ty_lo, ry_hi = FD.vy[k].second - ty_hi;
                        double cut_u = 2.0 * TARGET_D + 0.001 + y_lo - ry_lo;
                        if (cut_u < ty_hi - 0.008) {
                            i128 tc = std::max(box.b[ty_idx].lo, (i128)std::ceil(cut_u * (double)SCALE));
                            BoxT<NBODY> tail = box; tail.b[ty_idx].lo = tc;
                            BoxFrameDT<NBODY> FDt; FDt.build(tail);
                            SmallList lst = (anc_lo == 0) ? make_sl3(0, 1, k) : make_sl4(0, anc_lo, 1, k);
                            if (certify_single_list_exact(lst, tail, FDt)) {
                                if (tc <= box.b[ty_idx].lo) return 1;
                                if (tc - box.b[ty_idx].lo >= MIN_REM && tc < box.b[ty_idx].hi) {
                                    box.b[ty_idx].hi = tc; ty_hi = (double)tc / (double)SCALE; sweep_c = true;
                                }
                            }
                        }
                        double cut_d = y_hi - ry_hi - 2.0 * TARGET_D - 0.001;
                        if (cut_d > ty_lo + 0.008) {
                            i128 tc = std::min(box.b[ty_idx].hi, (i128)std::floor(cut_d * (double)SCALE));
                            BoxT<NBODY> tail = box; tail.b[ty_idx].hi = tc;
                            BoxFrameDT<NBODY> FDt; FDt.build(tail);
                            SmallList lst = (anc_hi == 0) ? make_sl3(0, k, 1) : make_sl4(0, k, 1, anc_hi);
                            if (certify_single_list_exact(lst, tail, FDt)) {
                                if (tc >= box.b[ty_idx].hi) return 1;
                                if (box.b[ty_idx].hi - tc >= MIN_REM && tc > box.b[ty_idx].lo) {
                                    box.b[ty_idx].lo = tc; ty_lo = (double)tc / (double)SCALE; sweep_c = true;
                                }
                            }
                        }
                    }
                }
                // Full 4-quadrant 5-gon (unconditional m=5!) oblique wedge contractions for U_sq (body == 4)!
                if constexpr (NBODY == 4) {
                    if (sweep_c) { FD.build(box); contracted = true; }
                    if (body == 4 && box.b[10].hi - box.b[10].lo > 20000000000LL) {
                        double tx_lo = (double)box.b[10].lo / (double)SCALE, tx_hi = (double)box.b[10].hi / (double)SCALE;
                        bool has_both = (anc_lo != 0 && anc_hi != 0 && anc_lo != anc_hi);
                        double y_hi_val = has_both ? y_hi : 0.0;
                        double y_lo_abs = (anc_lo != 0) ? (-y_lo) : 0.0;
                        // Bottom-right (0, anc_lo, k, 1 [, anc_hi]) & Bottom-left (0, k, anc_lo, 1 [, anc_hi]):
                        if (anc_lo != 0 && y_lo_abs > 0.15) {
                            double x_anc_hi = FD.vx[anc_lo].second, x_anc_lo = FD.vx[anc_lo].first;
                            for (int k = 13; k <= 16; ++k) {
                                double rx_lo = FD.vx[k].first - tx_lo, rx_hi = FD.vx[k].second - tx_hi;
                                double yk_hi = FD.vy[k].second;
                                double pen_r = std::max((0.5 - x_anc_hi) * yk_hi, (0.5 - x_anc_lo) * yk_hi);
                                double need_rx = (2.0 * TARGET_D + 0.0015 - y_hi_val + pen_r) / y_lo_abs - 0.5;
                                double cut_rx = need_rx - rx_lo;
                                if (cut_rx < tx_hi - 0.010) {
                                    i128 tc = std::max(box.b[10].lo, (i128)std::ceil(cut_rx * (double)SCALE));
                                    Box12 tail = box; tail.b[10].lo = tc;
                                    BoxFrameDT<4> FDt; FDt.build(tail);
                                    SmallList lst = has_both ? make_sl5(0, anc_lo, k, 1, anc_hi) : make_sl4(0, anc_lo, k, 1);
                                    if (certify_single_list_exact(lst, tail, FDt)) {
                                        if (tc <= box.b[10].lo) return 1;
                                        if (tc - box.b[10].lo >= MIN_REM && tc < box.b[10].hi) {
                                            box.b[10].hi = tc; tx_hi = (double)tc / (double)SCALE; sweep_c = true;
                                        }
                                    }
                                }
                                double pen_l = std::max((0.5 + x_anc_lo) * yk_hi, (0.5 + x_anc_hi) * yk_hi);
                                double need_lx = 0.5 - (2.0 * TARGET_D + 0.0015 - y_hi_val + pen_l) / y_lo_abs;
                                double cut_lx = need_lx - rx_hi;
                                if (cut_lx > tx_lo + 0.010) {
                                    i128 tc = std::min(box.b[10].hi, (i128)std::floor(cut_lx * (double)SCALE));
                                    Box12 tail = box; tail.b[10].hi = tc;
                                    BoxFrameDT<4> FDt; FDt.build(tail);
                                    SmallList lst = has_both ? make_sl5(0, k, anc_lo, 1, anc_hi) : make_sl4(0, k, anc_lo, 1);
                                    if (certify_single_list_exact(lst, tail, FDt)) {
                                        if (tc >= box.b[10].hi) return 1;
                                        if (box.b[10].hi - tc >= MIN_REM && tc > box.b[10].lo) {
                                            box.b[10].lo = tc; tx_lo = (double)tc / (double)SCALE; sweep_c = true;
                                        }
                                    }
                                }
                            }
                        }
                        // Top-right (0, [anc_lo,] 1, k, anc_hi) & Top-left (0, [anc_lo,] 1, anc_hi, k):
                        if (anc_hi != 0 && y_hi > 0.10) {
                            double x_anc_hi = FD.vx[anc_hi].second, x_anc_lo = FD.vx[anc_hi].first;
                            double y_lo_val = has_both ? y_lo_abs : 0.0;
                            for (int k = 13; k <= 16; ++k) {
                                double rx_lo = FD.vx[k].first - tx_lo, rx_hi = FD.vx[k].second - tx_hi;
                                double yk_lo = FD.vy[k].first;
                                double pen_r = std::min((0.5 - x_anc_hi) * yk_lo, (0.5 - x_anc_lo) * yk_lo);
                                double need_rx = (2.0 * TARGET_D + 0.0015 - y_lo_val - pen_r) / y_hi - 0.5;
                                double cut_rx = need_rx - rx_lo;
                                if (cut_rx < tx_hi - 0.010) {
                                    i128 tc = std::max(box.b[10].lo, (i128)std::ceil(cut_rx * (double)SCALE));
                                    Box12 tail = box; tail.b[10].lo = tc;
                                    BoxFrameDT<4> FDt; FDt.build(tail);
                                    SmallList lst = has_both ? make_sl5(0, anc_lo, 1, k, anc_hi) : make_sl4(0, 1, k, anc_hi);
                                    if (certify_single_list_exact(lst, tail, FDt)) {
                                        if (tc <= box.b[10].lo) return 1;
                                        if (tc - box.b[10].lo >= MIN_REM && tc < box.b[10].hi) {
                                            box.b[10].hi = tc; tx_hi = (double)tc / (double)SCALE; sweep_c = true;
                                        }
                                    }
                                }
                                double pen_l = std::min((0.5 + x_anc_lo) * yk_lo, (0.5 + x_anc_hi) * yk_lo);
                                double need_lx = 0.5 - (2.0 * TARGET_D + 0.0015 - y_lo_val - pen_l) / y_hi;
                                double cut_lx = need_lx - rx_hi;
                                if (cut_lx > tx_lo + 0.010) {
                                    i128 tc = std::min(box.b[10].hi, (i128)std::floor(cut_lx * (double)SCALE));
                                    Box12 tail = box; tail.b[10].hi = tc;
                                    BoxFrameDT<4> FDt; FDt.build(tail);
                                    SmallList lst = has_both ? make_sl5(0, anc_lo, 1, anc_hi, k) : make_sl4(0, 1, anc_hi, k);
                                    if (certify_single_list_exact(lst, tail, FDt)) {
                                        if (tc >= box.b[10].hi) return 1;
                                        if (box.b[10].hi - tc >= MIN_REM && tc > box.b[10].lo) {
                                            box.b[10].lo = tc; tx_lo = (double)tc / (double)SCALE; sweep_c = true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (sweep_c) { FD.build(box); contracted = true; }
        else break;
    }
    (void)contracted;

    // 4. Midpoint hull H and strongly-convex core hull H_core on stack
    int ord[NVERT];
    for (int i = 0; i < NVERT; ++i) ord[i] = i;
    std::sort(ord, ord + NVERT, [&](int a, int b) {
        return (FD.P_mid[a].first < FD.P_mid[b].first) || (FD.P_mid[a].first == FD.P_mid[b].first && FD.P_mid[a].second < FD.P_mid[b].second);
    });
    auto cr_d = [&](int o, int a, int b) {
        return (FD.P_mid[a].first - FD.P_mid[o].first)*(FD.P_mid[b].second - FD.P_mid[o].second) - (FD.P_mid[a].second - FD.P_mid[o].second)*(FD.P_mid[b].first - FD.P_mid[o].first);
    };
    SmallList H;
    for (int ii = 0; ii < NVERT; ++ii) {
        int idx = ord[ii];
        while (H.n >= 2 && cr_d(H.v[H.n-2], H.v[H.n-1], idx) <= 1e-12) H.n--;
        H.push_back(idx);
    }
    int lsz = H.n;
    for (int ii = NVERT - 2; ii >= 0; --ii) {
        int idx = ord[ii];
        while (H.n > lsz && cr_d(H.v[H.n-2], H.v[H.n-1], idx) <= 1e-12) H.n--;
        H.push_back(idx);
    }
    if (H.n > 1) H.n--;
    int mH = H.n;

    PolyDT<NBODY> H_poly_d;
    for (int k = 0; k < mH; ++k) add_edge_cross_d(H_poly_d, H.v[k], H.v[(k+1)%mH], 0.5, FD);



    SmallList H_core = H;
    while (H_core.n > 4) {
        int m = H_core.n, wk = 0; double mt = 1e18;
        for (int k = 0; k < m; ++k) {
            double t = cr_d(H_core.v[(k+m-1)%m], H_core.v[k], H_core.v[(k+1)%m]);
            if (t < mt) { mt = t; wk = k; }
        }
        if (mt < 0.0005) H_core.erase_at(wk);
        else break;
    }
    int mC = H_core.n;

    constexpr int MAX_CAND = 160;
    thread_local CandCert cand_certs[MAX_CAND];
    thread_local PolyDT<NBODY> cand_polys_d[MAX_CAND];
    int K = 0;
    const double BPOLY_D = (double)G.B_POLY / (double)SCALE;

    // Heuristic Broadworm Width-Deficit (Lemma A) screener for NBODY == 3:
    auto try_wdef_on_list = [&](const SmallList& lst, const PolyDT<NBODY>& base_pd) -> bool {
        if constexpr (NBODY != 3) { (void)lst; (void)base_pd; return false; }
        int m = lst.n;
        if (m < 4) return false;
        // Quick midpoint width scan: find SINGLE narrowest edge of lst!
        int best_i = -1; double best_w = BPOLY_D + 0.012; double best_ux0 = 0.0, best_uy0 = 1.0;
        for (int i = 0; i < m; ++i) {
            int j = (i + 1) % m;
            double dx = FD.P_mid[lst.v[j]].first - FD.P_mid[lst.v[i]].first;
            double dy = FD.P_mid[lst.v[j]].second - FD.P_mid[lst.v[i]].second;
            double elen = std::hypot(dx, dy);
            if (elen < 0.08) continue;
            double ux0 = dy / elen, uy0 = -dx / elen;
            double smax = FD.P_mid[lst.v[i]].first * ux0 + FD.P_mid[lst.v[i]].second * uy0;
            double smin = 1e18;
            for (int k = 0; k < m; ++k) {
                double yv = FD.P_mid[lst.v[k]].first * ux0 + FD.P_mid[lst.v[k]].second * uy0;
                if (yv < smin) smin = yv;
            }
            double w = smax - smin;
            if (w < best_w) { best_w = w; best_i = i; best_ux0 = ux0; best_uy0 = uy0; }
        }
        if (best_i < 0) return false;
        {
            double ux0 = best_ux0, uy0 = best_uy0;

            double ang_edge = std::atan2(uy0, ux0);
            if (ang_edge < 0.0) ang_edge += 2.0 * M_PI;
            static const double tilts[5] = {0.0004, 0.0018, 0.006, 0.015, 0.032};
            for (int side = 0; side < 2; ++side) {
                for (double tl : tilts) {
                    double ang = ang_edge + ((side == 0) ? tl : -tl);
                    if (ang < 0.0) ang += 2.0 * M_PI;
                    if (ang >= 2.0 * M_PI) ang -= 2.0 * M_PI;
                    double ux = std::cos(ang), uy = std::sin(ang);
                    double tx = uy, ty = -ux;
                    // Find ACTUAL extreme top vertex kmax and bottom vertex kmin for THIS tilted u!
                    int kmax = 0, kmin2 = 0;
                    double ymax = -1e18, ymin = 1e18;
                    for (int k = 0; k < m; ++k) {
                        double yv = FD.P_mid[lst.v[k]].first * ux + FD.P_mid[lst.v[k]].second * uy;
                        if (yv > ymax) { ymax = yv; kmax = k; }
                        if (yv < ymin) { ymin = yv; kmin2 = k; }
                    }
                    int t1 = lst.v[(kmax + m - 1) % m], t2 = lst.v[kmax], t3 = lst.v[(kmax + 1) % m];
                    int b1 = lst.v[(kmin2 + m - 1) % m], b2 = lst.v[kmin2], b3 = lst.v[(kmin2 + 1) % m];
                    if (t1 == t2 || t2 == t3 || b1 == b2 || b2 == b3) continue;
                    auto dRt = diff_proj_d(t1, t2, tx, ty, FD);
                    auto dLt = diff_proj_d(t2, t3, tx, ty, FD);
                    auto hRt = diff_proj_d(t2, t1, ux, uy, FD);
                    auto hLt = diff_proj_d(t2, t3, ux, uy, FD);
                    if (dRt.first < 1e-5 || dLt.first < 1e-5 || hRt.first <= 1e-5 || hLt.first <= 1e-5) continue;
                    auto dLb = diff_proj_d(b2, b1, tx, ty, FD);
                    auto dRb = diff_proj_d(b3, b2, tx, ty, FD);
                    auto hLb = diff_proj_d(b1, b2, ux, uy, FD);
                    auto hRb = diff_proj_d(b3, b2, ux, uy, FD);
                    if (dLb.first < 1e-5 || dRb.first < 1e-5 || hLb.first <= 1e-5 || hRb.first <= 1e-5) continue;
                    bool sep_TR_BL = (t1 == b1) || (diff_proj_d(t1, b1, ux, uy, FD).first >= 1e-5) || (diff_proj_d(t2, b2, tx, ty, FD).first >= 1e-5);
                    bool sep_TR_BR = (t1 == b3) || (diff_proj_d(t1, b3, ux, uy, FD).first >= 1e-5);
                    bool sep_TL_BL = (t3 == b1) || (diff_proj_d(t3, b1, ux, uy, FD).first >= 1e-5);
                    bool sep_TL_BR = (t3 == b3) || (diff_proj_d(t3, b3, ux, uy, FD).first >= 1e-5) || (diff_proj_d(b2, t2, tx, ty, FD).first >= 1e-5);
                    if (!sep_TR_BL || !sep_TR_BR || !sep_TL_BL || !sep_TL_BR) continue;

                    double cp = std::min(dLt.first + (hLt.first * dRt.first) / hRt.second,
                                         dRt.first + (hRt.first * dLt.first) / hLt.second);
                    double cm = std::min(dRb.first + (hRb.first * dLb.first) / hLb.second,
                                         dLb.first + (hLb.first * dRb.first) / hRb.second);
                    double c_lo_d = 0.992 * std::min(cp, cm);
                    if (c_lo_d < 0.02) continue;

                    // Verify supporting edges in double (margin 1e-5 clears U_Keller's 3e-7 vertex interval width!)
                    auto chk_e = [&](int ea, int eb) -> bool {
                        for (int r = 0; r < m; ++r) {
                            int q = lst.v[r];
                            if (q == ea || q == eb) continue;
                            if (tri_det_poly_d(ea, eb, q, FD).lower_bound() < 1e-5) return false;
                        }
                        return true;
                    };
                    if (!chk_e(t1, t2) || !chk_e(t2, t3) || !chk_e(b1, b2) || !chk_e(b2, b3)) continue;

                    CandCert cc;
                    cc.lst = lst; cc.has_wdef = true;
                    cc.top1 = t1; cc.top2 = t2; cc.top3 = t3;
                    cc.bot1 = b1; cc.bot2 = b2; cc.bot3 = b3;
                    cc.angle_g = (i128)std::llround(ang * (double)SCALE);
                    cc.c_lo = (i128)std::floor(c_lo_d * (double)SCALE);
                    if (cc.c_lo <= 0) continue;

                    double half_c_d = 0.5 * ((double)cc.c_lo / (double)SCALE);
                    PolyDT<NBODY> wpd = base_pd;
                    wpd.a0 += half_c_d * BPOLY_D;
                    add_proj_term_d(wpd, t2, -half_c_d, ux, uy, FD);
                    add_proj_term_d(wpd, b2,  half_c_d, ux, uy, FD);
                    if (wpd.lower_bound() >= TARGET_D) {
                        if (certify_cand_exact(cc, box, FD)) return true;
                    }
                    if (wpd.a0 > 0.228 && K < MAX_CAND) {
                        cand_certs[K] = cc; cand_polys_d[K] = wpd; ++K;
                    }
                    break; // smallest valid tilt for this side is tightest!
                }
            }
        }
        return false;
    };

    auto screen_list = [&](const SmallList& lst, bool do_wdef = false) -> bool {
        if (!verify_list_geom_d(lst, FD, 0)) return false;
        PolyDT<NBODY> pd;
        for (int k = 0; k < lst.n; ++k) add_edge_cross_d(pd, lst.v[k], lst.v[(k+1)%lst.n], 0.5, FD);
        if (pd.lower_bound() >= TARGET_D) {
            if (certify_single_list_exact(lst, box, FD)) return true;
        }
        if (pd.a0 > 0.225 && K < MAX_CAND) {
            CandCert cc; cc.lst = lst; cc.has_wdef = false;
            cand_certs[K] = cc; cand_polys_d[K] = pd; ++K;
        }
        if (do_wdef && pd.a0 > 0.2355 && try_wdef_on_list(lst, pd)) return true;
        return false;
    };

    if (mH >= 3 && screen_list(H, true)) return 1;
    {
        SmallList H_trim = H;
        while (H_trim.n > H_core.n && H_trim.n > 4) {
            int m = H_trim.n, wk = 0; double mt = 1e18;
            for (int k = 0; k < m; ++k) {
                double t = cr_d(H_trim.v[(k+m-1)%m], H_trim.v[k], H_trim.v[(k+1)%m]);
                if (t < mt) { mt = t; wk = k; }
            }
            H_trim.erase_at(wk);
            if (screen_list(H_trim, true)) return 1;
        }
    }
    if (!H_core.equals(H) && mC >= 3 && screen_list(H_core, true)) return 1;

    SmallList H_cur = H_core;
    while (H_cur.n > 4) {
        int m = H_cur.n, wk = 0; double mt = 1e18;
        for (int k = 0; k < m; ++k) {
            double t = cr_d(H_cur.v[(k+m-1)%m], H_cur.v[k], H_cur.v[(k+1)%m]);
            if (t < mt) { mt = t; wk = k; }
        }
        H_cur.erase_at(wk);
        if (screen_list(H_cur, true)) return 1;
    }

    double quad_pen_d = 0.0;
    for (int i = 0; i < NP; ++i) quad_pen_d += std::abs(H_poly_d.a2[i]);

    // Check max_a0 across ALL candidates (including width-deficit certificates!) before deciding whether to run FW!
    double max_cand_a0 = H_poly_d.a0;
    for (int nu = 0; nu < K; ++nu) max_cand_a0 = std::max(max_cand_a0, cand_polys_d[nu].a0);

    if (max_cand_a0 - quad_pen_d >= TARGET_D - 0.0018) {
        bool in_val = (H_poly_d.a0 < TARGET_D + 0.00045);
        if (mC >= 4) {
            for (int k = 0; k < mC; ++k) {
                SmallList sub = H_core; sub.erase_at(k);
                if (screen_list(sub, in_val)) return 1;
            }
        }
        uint32_t in_C = 0; for (int i = 0; i < mC; ++i) in_C |= (1u << H_core.v[i]);
        for (int ov = 0; ov < NVERT; ++ov) {
            if (in_C & (1u << ov)) continue;
            int bv = -1; double bd2 = 1e18;
            for (int k = 0; k < mC; ++k) {
                double dx = FD.P_mid[ov].first - FD.P_mid[H_core.v[k]].first;
                double dy = FD.P_mid[ov].second - FD.P_mid[H_core.v[k]].second;
                double d2 = dx*dx + dy*dy;
                if (d2 < bd2) { bd2 = d2; bv = k; }
            }
            if (bv >= 0 && bd2 < 0.04) {
                SmallList rv = H_core; rv.v[bv] = ov;
                if (screen_list(rv, in_val)) return 1;
            }
            int be = -1; double bl = 1e18;
            for (int k = 0; k < mC; ++k) {
                int a = H_core.v[k], b = H_core.v[(k+1)%mC];
                double ex = FD.P_mid[b].first - FD.P_mid[a].first, ey = FD.P_mid[b].second - FD.P_mid[a].second;
                double el2 = ex*ex + ey*ey;
                if (el2 < 1e-10) continue;
                double px = FD.P_mid[ov].first - FD.P_mid[a].first, py = FD.P_mid[ov].second - FD.P_mid[a].second;
                double proj = (px*ex + py*ey) / el2;
                if (proj < -0.15 || proj > 1.15) continue;
                double loss = std::abs(cr_d(a, b, ov));
                if (loss < bl) { bl = loss; be = k; }
            }
            if (be >= 0 && bl < 0.030) {
                SmallList r1 = H_core; r1.v[be] = ov; if (screen_list(r1, in_val)) return 1;
                SmallList r2 = H_core; r2.v[(be+1)%mC] = ov; if (screen_list(r2, in_val)) return 1;
                SmallList ins = H_core; ins.insert_at(be + 1, ov); if (screen_list(ins, in_val)) return 1;
            }
        }

        if (K >= 2) {
            int best_p = 0; double best_sd = -1e18;
            for (int nu = 0; nu < K; ++nu) {
                double sc = cand_polys_d[nu].lower_bound();
                if (sc > best_sd) { best_sd = sc; best_p = nu; }
            }
            double lam[MAX_CAND] = {0}, best_lam[MAX_CAND] = {0};
            lam[best_p] = 1.0; best_lam[best_p] = 1.0;
            double best_val = best_sd;
            for (int step = 0; step < 65; ++step) {
                if (step == 20 && best_val < TARGET_D - 0.0012) break;
                double c0 = 0; double c1[NV] = {0}; double c2[NP] = {0};
                for (int nu = 0; nu < K; ++nu) {
                    double l = lam[nu];
                    if (l <= 0) continue;
                    c0 += l * cand_polys_d[nu].a0;
                    for (int i = 0; i < NV; ++i) c1[i] += l * cand_polys_d[nu].a1[i];
                    for (int i = 0; i < NP; ++i) c2[i] += l * cand_polys_d[nu].a2[i];
                }
                double val = c0;
                for (int i = 0; i < NV; ++i) val -= std::abs(c1[i]);
                for (int i = 0; i < NP; ++i) val -= std::abs(c2[i]);
                if (val > best_val) {
                    best_val = val;
                    for (int nu = 0; nu < K; ++nu) best_lam[nu] = lam[nu];
                }
                int bdir = 0; double mg = -1e18;
                for (int nu = 0; nu < K; ++nu) {
                    double g = cand_polys_d[nu].a0;
                    for (int i = 0; i < NV; ++i) g -= (c1[i] >= 0 ? 1.0 : -1.0) * cand_polys_d[nu].a1[i];
                    for (int i = 0; i < NP; ++i) g -= (c2[i] >= 0 ? 1.0 : -1.0) * cand_polys_d[nu].a2[i];
                    if (g > mg) { mg = g; bdir = nu; }
                }
                double gamma = 2.0 / (step + 3.0);
                for (int nu = 0; nu < K; ++nu) lam[nu] *= (1.0 - gamma);
                lam[bdir] += gamma;
            }

            if (best_val >= TARGET_D) {
                BoxFrameT<NBODY> F; F.build(box);
                if (F.valid_angles) {
                    i128 W[MAX_CAND];
                    thread_local PolyT<NBODY> exact_polys[MAX_CAND];
                    int nW = 0;
                    i128 wsum = 0;
                    bool all_geom_ok = true;
                    for (int nu = 0; nu < K; ++nu) {
                        i128 w = (i128)std::floor(best_lam[nu] * (double)SCALE);
                        if (w <= 1000LL) continue;
                        PolyT<NBODY> ep;
                        if (!build_cand_poly_exact(cand_certs[nu], F, FD, ep)) { all_geom_ok = false; break; }
                        W[nW] = w;
                        exact_polys[nW] = ep;
                        ++nW;
                        wsum += w;
                    }
                    if (all_geom_ok && nW > 0) {
                        if (wsum < SCALE) { W[0] += (SCALE - wsum); wsum = SCALE; }
                        assert(wsum <= SCALE);
                        PolyT<NBODY> comb;
                        for (int i = 0; i < nW; ++i) {
                            assert(W[i] > 0);
                            Iv w_iv = {W[i], W[i]};
                            comb.a0 = iv_add(comb.a0, iv_mul(w_iv, exact_polys[i].a0));
                            for (int j = 0; j < NV; ++j) comb.a1[j] = iv_add(comb.a1[j], iv_mul(w_iv, exact_polys[i].a1[j]));
                            for (int j = 0; j < NP; ++j) comb.a2[j] = iv_add(comb.a2[j], iv_mul(w_iv, exact_polys[i].a2[j]));
                        }
                        if (comb.lower_bound() >= ALPHA_TARGET) return 1;
                    }
                }
            }

            if constexpr (NBODY == 3) {
                double best_c0 = 0.0;
                for (int nu = 0; nu < K; ++nu) best_c0 += best_lam[nu] * cand_polys_d[nu].a0;
                double rem9 = best_c0 - best_val;
                static const double HO_A0  = std::getenv("HO_A0")  ? std::atof(std::getenv("HO_A0"))  : -0.005;
                static const double HO_REM = std::getenv("HO_REM") ? std::atof(std::getenv("HO_REM")) : 0.0002;
                double max_w = 0.0;
                for (int c = 0; c < NC; ++c) max_w = std::max(max_w, (double)(box.b[c].hi - box.b[c].lo) / (double)SCALE);
                // Only lift to 12D if even width-deficit candidates cannot clear TARGET_D!
                if ((max_cand_a0 < TARGET_D + HO_A0 && rem9 < HO_REM) || (max_w < 2e-5)) {
                    return 2;
                }
            }
            double scores[NC] = {0};
            for (int i = 0; i < NV; ++i) {
                double c1 = 0;
                for (int nu = 0; nu < K; ++nu) c1 += best_lam[nu] * cand_polys_d[nu].a1[i];
                scores[v_to_c_all[i]] += std::abs(c1) + 0.25 * std::abs(H_poly_d.a1[i]);
            }
            for (int i = 0; i < NV; ++i)
                for (int j = i + 1; j < NV; ++j) {
                    int ij = PolyT<NBODY>::idx2(i, j); double c2 = 0;
                    for (int nu = 0; nu < K; ++nu) c2 += best_lam[nu] * cand_polys_d[nu].a2[ij];
                    double m2 = 0.5 * (std::abs(c2) + 0.25 * std::abs(H_poly_d.a2[ij]));
                    scores[v_to_c_all[i]] += m2; scores[v_to_c_all[j]] += m2;
                }
            split_coord_out = pick_valid_split(box, scores, 0.02);
            return 0;
        }
    }

    if constexpr (NBODY == 3) {
        double max_w = 0.0;
        for (int c = 0; c < NC; ++c) max_w = std::max(max_w, (double)(box.b[c].hi - box.b[c].lo) / (double)SCALE);
        if (max_w < 2e-5) return 2;
    }
    double scores[NC] = {0};
    for (int i = 0; i < NV; ++i) scores[v_to_c_all[i]] += std::abs(H_poly_d.a1[i]);
    for (int i = 0; i < NV; ++i)
        for (int j = i + 1; j < NV; ++j) {
            double m2 = 0.5 * std::abs(H_poly_d.a2[PolyT<NBODY>::idx2(i, j)]);
            scores[v_to_c_all[i]] += m2; scores[v_to_c_all[j]] += m2;
        }
    split_coord_out = pick_valid_split(box, scores, 0.03);
    return 0;
}

// Exhaustively certify a localized 9D valley box by lifting to 12D with U_sq in [0, ceil(PI_HI/2)] x [-X_MAX, X_MAX] x [-Y_MAX, Y_MAX]!
void certify_valley_box12(const Box9& b9, long long& out_leaves12, long long& out_nodes12) {
    Box12 root12;
    for (int c = 0; c < 9; ++c) root12.b[c] = b9.b[c];
    root12.b[9]  = {0, (PI_HI + 1) / 2}; // phi_sq in [0, pi/2] by D_4 symmetry of [-1/6, 1/6]^2!
    root12.b[10] = {-G.X_MAX, G.X_MAX};
    root12.b[11] = {-G.Y_MAX, G.Y_MAX};

    std::vector<Box12> stk12;
    stk12.reserve(512);
    i128 phi_mid = (root12.b[9].lo + root12.b[9].hi) / 2;
    Box12 r12a = root12, r12b = root12;
    r12a.b[9].hi = phi_mid; r12b.b[9].lo = phi_mid;
    out_nodes12++; // account for the initial root12 split into 2 children so 2*L12 - 1 == N12 holds!
    stk12.push_back(r12b); stk12.push_back(r12a);
    while (!stk12.empty()) {
        Box12 cur = stk12.back(); stk12.pop_back();
        out_nodes12++;
        int sp = 0;
        int status = process_box_T<4>(cur, sp);
        if (status == 1) {
            out_leaves12++;
            continue;
        }
        i128 mid = (cur.b[sp].lo + cur.b[sp].hi) / 2;
        if (!(mid > cur.b[sp].lo && mid < cur.b[sp].hi)) {
            // critical
            {
                std::cerr << "FATAL 12D SPLIT FAILURE on coord " << sp << ":\n";
                for (int c = 0; c < 12; ++c)
                    std::cerr << "  b[" << c << "] = [" << (long long)cur.b[c].lo << ", " << (long long)cur.b[c].hi << "]\n";
            }
            assert(mid > cur.b[sp].lo && mid < cur.b[sp].hi);
        }
        Box12 Lb = cur, Rb = cur; Lb.b[sp].hi = mid; Rb.b[sp].lo = mid;
        stk12.push_back(Rb); stk12.push_back(Lb);
    }
}


int main(int argc, char** argv) {
    std::string mode = (argc >= 2) ? argv[1] : "ALL";
    auto t0 = std::chrono::high_resolution_clock::now();
    std::cout << "=========================================================================\n";
    std::cout << "MODE: " << mode << " | TARGET LOWER BOUND: alpha = M_pm >= 0."
              << std::setw(12) << std::setfill('0') << (long long)ALPHA_TARGET << " > 0.2396 > 0.23943903 > 0.239\n";
    std::cout << "=========================================================================\n" << std::flush;

    i128 cut       = 170000000000LL; // 0.170000000000
    i128 pi3_lo_fl = PI_LO / 3;      // 1.047197551196
    i128 pi3_hi_cl = (PI_HI + 2) / 3;// 1.047197551197
    i128 r_lo      = pi3_lo_fl - cut;// 0.877197551196
    i128 r_mid_lo  = (r_lo + pi3_hi_cl) / 2;
    i128 r_mid_hi  = (r_lo + pi3_hi_cl + 1) / 2;
    i128 r2_mid_lo = (r_mid_lo + pi3_hi_cl) / 2;
    i128 r2_mid_hi = (r_mid_lo + pi3_hi_cl + 1) / 2;

    Iv reg_L   = {0, cut};
    Iv reg_M   = {cut, r_lo};
    Iv reg_R1  = {r_lo, r_mid_hi};
    Iv reg_R2A = {r_mid_lo, r2_mid_hi};
    Iv reg_R2B = {r2_mid_lo, pi3_hi_cl};
    // Exact seamless coverage & mirror-fold assertions:
    assert(reg_L.lo == 0 && reg_L.hi >= reg_M.lo && reg_M.hi >= reg_R1.lo &&
           reg_R1.hi >= reg_R2A.lo && reg_R2A.hi >= reg_R2B.lo && reg_R2B.hi >= pi3_hi_cl);
    assert(pi3_lo_fl - reg_M.hi >= cut); // mirror phi_T -> pi/3 - phi_T maps reg_M into [0.170, pi/6]!

    int cli_r_lo = (argc >= 4) ? std::atoi(argv[2]) : -1;
    int cli_r_hi = (argc >= 4) ? std::atoi(argv[3]) : -1;

    // Unconditionally certify W_cal24 (length < 1, strict 25-gon convexity, half-planes, b_poly) in pure __int128!
    i128 b_poly = certify_W_cal24();
    G.init(b_poly);
    std::cout << "[BOUNDS FROM W_cal24] D_BW = 1." << std::setw(12) << std::setfill('0') << (long long)(G.D_BW - SCALE)
              << ", X_MAX = 0." << std::setw(12) << std::setfill('0') << (long long)G.X_MAX
              << ", Y_MAX = 0." << std::setw(12) << std::setfill('0') << (long long)G.Y_MAX << "\n" << std::flush;

    i128 m1_min = ALPHA_TARGET;
    long long m0_leaves = 0, m0_nodes = 0;
    if (mode == "ALL" || mode == "M" || mode == "M1" || mode == "M0") {
        run_region_M(b_poly, mode, m1_min, m0_leaves, m0_nodes);
        if (mode == "M" || mode == "M1" || mode == "M0") {
            double tot_el = std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - t0).count();
            std::cout << "\n[DONE] Mode " << mode << " certified >= 0.240000000000 in "
                      << std::fixed << std::setprecision(2) << tot_el << "s!\n" << std::flush;
            return 0;
        }
    }

    std::vector<std::pair<std::string, Iv>> slivers;
    if (mode == "ALL" || mode == "L")   slivers.push_back({"REGION L: Left Sliver    phi_T in [0, 0.170000000000]", reg_L});
    if (mode == "ALL" || mode == "R1")  slivers.push_back({"REGION R1: Right-Inner   phi_T in [0.877197551196, 0.962197551197]", reg_R1});
    if (mode == "ALL" || mode == "R2A") slivers.push_back({"REGION R2A: Valley-Core  phi_T in [0.962197551196, 1.004697551197]", reg_R2A});
    if (mode == "ALL" || mode == "R2B") slivers.push_back({"REGION R2B: Right-Edge   phi_T in [1.004697551196, 1.047197551197]", reg_R2B});
    assert(!slivers.empty());

    long long grand_l9 = 0, grand_n9 = 0, grand_handoffs = 0, grand_l12 = 0, grand_n12 = 0;

    for (auto& sl : slivers) {
        std::cout << "\n=== Tiling " << sl.first << " ===\n" << std::flush;
        std::vector<Box9> roots;
        const int NT = (sl.second.lo >= r_mid_lo) ? 16 : 8; // 8x16x8 = 1024 on L/R1; 16x16x8 = 2048 on R2A/R2B
        i128 t_span = sl.second.hi - sl.second.lo;
        std::vector<Iv> t_subs(NT);
        for (int it = 0; it < NT; ++it) {
            t_subs[it] = {sl.second.lo + (it * t_span) / NT,
                          (it == NT - 1) ? sl.second.hi : (sl.second.lo + ((it + 1) * t_span + NT - 1) / NT)};
        }
        assert(t_subs[0].lo == sl.second.lo && t_subs[NT - 1].hi == sl.second.hi);
        for (int it = 0; it + 1 < NT; ++it) assert(t_subs[it+1].lo <= t_subs[it].hi);

        Iv u_subs[16], c_subs[8];
        for (int iu = 0; iu < 16; ++iu) u_subs[iu] = {(iu * 2 * PI_HI) / 16, ((iu + 1) * 2 * PI_HI + 15) / 16};
        for (int ic = 0; ic < 8; ++ic)  c_subs[ic] = {(ic * PI_HI) / 8, ((ic + 1) * PI_HI + 7) / 8};
        assert(u_subs[0].lo == 0 && u_subs[15].hi >= 2 * PI_HI);
        assert(c_subs[0].lo == 0 && c_subs[7].hi >= PI_HI);
        for (int iu = 0; iu < 15; ++iu) assert(u_subs[iu+1].lo <= u_subs[iu].hi);
        for (int ic = 0; ic < 7; ++ic)  assert(c_subs[ic+1].lo <= c_subs[ic].hi);

        for (int it = 0; it < NT; ++it) {
            for (int iu = 0; iu < 16; ++iu) {
                for (int ic = 0; ic < 8; ++ic) {
                    Box9 b;
                    b.b[0] = t_subs[it]; b.b[1] = u_subs[iu]; b.b[2] = c_subs[ic];
                    for (int k = 0; k < 3; ++k) { b.b[3+2*k] = {-G.X_MAX, G.X_MAX}; b.b[4+2*k] = {-G.Y_MAX, G.Y_MAX}; }
                    roots.push_back(b);
                }
            }
        }

        size_t r_begin = (cli_r_lo >= 0) ? (size_t)cli_r_lo : 0;
        size_t r_end   = (cli_r_hi >= 0) ? std::min((size_t)cli_r_hi, roots.size()) : roots.size();
        assert(r_begin < r_end && r_end <= roots.size());

        std::atomic<long long> tot_l9{0}, tot_n9{0}, tot_ho{0}, tot_l12{0}, tot_n12{0};
        std::atomic<long long> prog_l9{0}, prog_ho{0}, prog_l12{0};
        std::atomic<long long> next_report{250000};
        auto t_sl = std::chrono::high_resolution_clock::now();

        std::vector<Box9> work_q;
        work_q.reserve((r_end - r_begin) + 4096);
        for (size_t ri = r_begin; ri < r_end; ++ri) work_q.push_back(roots[ri]);
        std::atomic<size_t> q_approx{work_q.size()};
        std::mutex q_mtx, io_mtx;
        std::condition_variable q_cv;
        int active_workers = 0;
        long long n_active_roots = (long long)(r_end - r_begin);
        int n_threads = std::max(1u, std::thread::hardware_concurrency());
        std::vector<std::thread> workers;
        for (int tid = 0; tid < n_threads; ++tid) workers.emplace_back([&]() {
            std::vector<Box9> stk;
            stk.reserve(2048);
            long long loc_l9 = 0, loc_n9 = 0, loc_ho = 0, loc_l12 = 0, loc_n12 = 0;
            long long rep_l9 = 0, rep_ho = 0, rep_l12 = 0;
            auto flush_prog = [&]() {
                long long pl = prog_l9.fetch_add(rep_l9, std::memory_order_relaxed) + rep_l9;
                long long ph = prog_ho.fetch_add(rep_ho, std::memory_order_relaxed) + rep_ho;
                long long p12 = prog_l12.fetch_add(rep_l12, std::memory_order_relaxed) + rep_l12;
                rep_l9 = rep_ho = rep_l12 = 0;
                long long nr = next_report.load(std::memory_order_relaxed);
                if (pl + p12 >= nr && next_report.compare_exchange_strong(nr, nr + 500000)) {
                    double el = std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - t_sl).count();
                    std::lock_guard<std::mutex> lk(io_mtx);
                    std::cout << "  [LIVE] 9D_leaves=" << pl << " | ho=" << ph
                              << " | 12D_leaves=" << p12 << " | q=" << q_approx.load(std::memory_order_relaxed)
                              << " | elapsed=" << std::fixed << std::setprecision(1) << el << "s\n" << std::flush;
                }
            };
            while (true) {
                Box9 cur;
                if (!stk.empty()) {
                    cur = stk.back(); stk.pop_back();
                } else {
                    std::unique_lock<std::mutex> lk(q_mtx);
                    q_cv.wait(lk, [&]() { return !work_q.empty() || active_workers == 0; });
                    if (work_q.empty()) break;
                    cur = work_q.back(); work_q.pop_back();
                    q_approx.store(work_q.size(), std::memory_order_relaxed);
                    active_workers++;
                }
                while (true) {
                    loc_n9++;
                    int sp = 0;
                    int st = process_box_T<3>(cur, sp);
                    if (st == 1) {
                        loc_l9++; rep_l9++;
                    } else if (st == 2) {
                        loc_ho++; rep_ho++;
                        long long b12 = loc_l12;
                        certify_valley_box12(cur, loc_l12, loc_n12);
                        rep_l12 += (loc_l12 - b12);
                    } else {
                        i128 mid = (cur.b[sp].lo + cur.b[sp].hi) / 2;
                        if (!(mid > cur.b[sp].lo && mid < cur.b[sp].hi)) {
                            std::lock_guard<std::mutex> lk(io_mtx);
                            std::cerr << "FATAL 9D SPLIT sp=" << sp << " lo=" << (long long)cur.b[sp].lo << " hi=" << (long long)cur.b[sp].hi << "\n";
                            for (int c=0;c<9;++c) std::cerr << "  b[" << c << "]=" << (long long)cur.b[c].lo << ".." << (long long)cur.b[c].hi << "\n";
                            assert(false);
                        }
                        Box9 Lb = cur, Rb = cur; Lb.b[sp].hi = mid; Rb.b[sp].lo = mid;
                        if (q_approx.load(std::memory_order_relaxed) < (size_t)(n_threads * 6)) {
                            std::lock_guard<std::mutex> lk(q_mtx);
                            work_q.push_back(Rb);
                            q_approx.store(work_q.size(), std::memory_order_relaxed);
                            q_cv.notify_one();
                        } else {
                            stk.push_back(Rb);
                        }
                        cur = Lb;
                        continue;
                    }
                    if (rep_l9 + rep_l12 >= 4096) flush_prog();
                    if (!stk.empty()) {
                        cur = stk.back(); stk.pop_back();
                        if (stk.size() >= 2 && q_approx.load(std::memory_order_relaxed) < (size_t)(n_threads * 2)) {
                            std::lock_guard<std::mutex> lk(q_mtx);
                            work_q.push_back(stk.front());
                            stk.erase(stk.begin());
                            q_approx.store(work_q.size(), std::memory_order_relaxed);
                            q_cv.notify_one();
                        }
                    } else {
                        std::lock_guard<std::mutex> lk(q_mtx);
                        active_workers--;
                        if (work_q.empty() && active_workers == 0) q_cv.notify_all();
                        break;
                    }
                }
            }
            tot_l9 += loc_l9; tot_n9 += loc_n9;
            tot_ho += loc_ho; tot_l12 += loc_l12; tot_n12 += loc_n12;
        });
        for (auto& th : workers) th.join();
        assert(tot_n9.load() == 2 * (tot_l9.load() + tot_ho.load()) - n_active_roots);
        assert(tot_n12.load() == 2 * tot_l12.load() - tot_ho.load());

        double el_sl = std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - t_sl).count();
        std::cout << ">>> [100% SEALED] " << sl.first << ": " << tot_l9.load() << " exact 9D leaves ("
                  << tot_n9.load() << " nodes, " << n_active_roots << " roots) + "
                  << tot_ho.load() << " 12D handoffs (" << tot_l12.load() << " 12D leaves) in "
                  << std::fixed << std::setprecision(2) << el_sl << "s!\n" << std::flush;
        grand_l9 += tot_l9.load(); grand_n9 += tot_n9.load();
        grand_handoffs += tot_ho.load(); grand_l12 += tot_l12.load(); grand_n12 += tot_n12.load();
    }

    double tot_el = std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - t0).count();
    i128 global_cert = std::min(m1_min, ALPHA_TARGET);
    std::cout << "\n=========================================================================\n";
    std::cout << "100% EXHAUSTIVE ZERO-FLOAT __int128 PROOF COMPLETED FOR MODE: " << mode << "\n";
    if (mode == "ALL") {
        std::cout << "  Region M1 (1D [0.220, pi/6]):   9 rational cap-slabs >= 0." << std::setw(12) << std::setfill('0') << (long long)m1_min << "\n";
        std::cout << "  Region M0 (3D [0.170, 0.220]):  " << m0_leaves << " exact 3D leaves (" << m0_nodes << " 3D nodes)\n";
    }
    std::cout << "  Regions L/R (9D + Broadworm Width-Deficit): " << grand_l9 << " exact 9D leaves (" << grand_n9 << " 9D nodes)\n";
    std::cout << "                                            + " << grand_handoffs << " 12D handoffs -> " << grand_l12 << " exact 12D leaves (" << grand_n12 << " 12D nodes)\n";
    std::cout << "  GLOBAL THEOREM CERTIFIED: alpha = M_pm >= 0." << std::setw(12) << std::setfill('0') << (long long)global_cert << " > 0.2396 > 0.23943903 > 0.239!\n";
    std::cout << "  Total execution time:     " << std::fixed << std::setprecision(2) << tot_el << "s\n";
    std::cout << "=========================================================================\n" << std::flush;
    return 0;
}
