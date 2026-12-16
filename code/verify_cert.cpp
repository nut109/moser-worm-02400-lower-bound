// =================================================================================================
// STANDALONE ZERO-FLOAT __int128 STATIC CERTIFICATE VERIFIER (Trusted Computing Base)
// =================================================================================================
// Independently verifies static binary certificates proving M_+ >= alpha = M_pm >= 0.240000000000
// for Moser's convex worm problem under E(2) = R^2 \rtimes O(2).
//
// Properties:
//   - ZERO floating-point types, constants, or headers (no double, float, or <cmath> anywhere).
//   - ZERO heuristic search, convex-hull construction, Frank-Wolfe optimization, or external libs.
//   - Compiles cleanly with: g++ -std=c++17 -O3 -pthread -UNDEBUG -Wall -Wextra -Werror
//   - Supports streaming directly from stdin (e.g. `zstd -dc cert_R1.bin.zst | ./verify_cert R1 -`).
//
// Usage:
//   ./verify_cert M1                   # Certifies W_cal24 + all 9 Region M1 1D slabs from scratch
//   ./verify_cert M0  <file|->         # Verifies W_cal24 + Region M0 3D octree certificate
//   ./verify_cert L   <file|->         # Verifies W_cal24 + Region L  9D->12D certificate
//   ./verify_cert R1  <file|->         # Verifies W_cal24 + Region R1 9D->12D certificate
//   ./verify_cert R2A <file|->         # Verifies W_cal24 + Region R2A 9D->12D certificate
//   ./verify_cert R2B <file|->         # Verifies W_cal24 + Region R2B 9D->12D certificate
// =================================================================================================

#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using i128 = __int128_t;
constexpr i128 SCALE        = 1000000000000LL;        // 10^12
constexpr i128 MAX_SAFE     = 1000000000000000000LL;  // 10^18: square = 10^36 < (2^127-1)/170
constexpr i128 PI_LO        = 3141592653589LL;
constexpr i128 PI_HI        = 3141592653590LL;
constexpr i128 ALPHA_TARGET = 240000000000LL;         // 0.240000000000

// -------------------------------------------------------------------------------------------------
// 1. Exact Signed 128-bit Fixed-Point Interval Arithmetic & Alternating Taylor Trigonometry
// -------------------------------------------------------------------------------------------------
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
    return {std::min({d1, d2, d3, d4}), std::max({u1, u2, u3, u4})};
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
    return SCALE - (x2_up + 1) / 2 + x4_dn / 24 - (x6_up + 719) / 720
         + x8_dn / 40320 - (x10_up + 3628799LL) / 3628800LL;
}
i128 cos_hi_0_2(i128 x) {
    assert(x >= 0 && x <= 2 * SCALE);
    i128 x2_dn = mul_dn(x, x), x2_up = mul_up(x, x);
    i128 x4_up = mul_up(x2_up, x2_up);
    i128 x6_dn = mul_dn(x2_dn, mul_dn(x2_dn, x2_dn));
    i128 x8_up = mul_up(x4_up, x4_up);
    i128 x10_dn = mul_dn(x6_dn, mul_dn(x2_dn, x2_dn));
    i128 x12_up = mul_up(x8_up, x4_up);
    return SCALE - x2_dn / 2 + (x4_up + 23) / 24 - x6_dn / 720
         + (x8_up + 40319) / 40320 - x10_dn / 3628800LL + (x12_up + 479001599LL) / 479001600LL;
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
    return x - x3_dn / 6 + (x5_up + 119) / 120 - x7_dn / 5040
         + (x9_up + 362879) / 362880 - x11_dn / 39916800LL + (x13_up + 6227020799LL) / 6227020800LL;
}
Iv cos_point_iv(i128 x_lo, i128 x_hi) {
    i128 two_pi_lo = 2 * PI_LO, two_pi_hi = 2 * PI_HI;
    while (x_hi > PI_HI)  { x_lo -= two_pi_hi; x_hi -= two_pi_lo; }
    while (x_lo < -PI_HI) { x_lo += two_pi_lo; x_hi += two_pi_hi; }
    Iv ax = iv_abs({x_lo, x_hi});
    i128 m = (ax.lo + ax.hi) / 2;
    i128 r = std::max(ax.hi - m, m - ax.lo);
    if (m <= 1600000000000LL) return {cos_lo_0_2(m) - r, cos_hi_0_2(m) + r};
    Iv ay = iv_abs({PI_LO - ax.hi, PI_HI - ax.lo});
    i128 my = (ay.lo + ay.hi) / 2;
    i128 ry = std::max(ay.hi - my, my - ay.lo);
    return {-cos_hi_0_2(my) - ry, -cos_lo_0_2(my) + ry};
}
Iv sin_point_iv(i128 x_lo, i128 x_hi) {
    i128 hp_lo = PI_LO / 2, hp_hi = (PI_HI + 1) / 2;
    return cos_point_iv(hp_lo - x_hi, hp_hi - x_lo);
}

// -------------------------------------------------------------------------------------------------
// 2. Witness Data: Broadworm W_cal24, 20 Rational Arch Cap-Worms, and 5 Core Worms
// -------------------------------------------------------------------------------------------------
i128 certify_W_cal24() {
    const i128 D = 1000000;
    const std::pair<i128, i128> rp[13] = {
        {0, 0}, {117469, 164573}, {139916, 198848}, {153360, 221296},
        {162156, 237413}, {173049, 259833}, {182423, 282862}, {190836, 306466},
        {199579, 331502}, {207457, 356039}, {214579, 381078}, {223360, 416971},
        {227775, 438704}
    };
    std::vector<std::pair<i128, i128>> H;
    for (int i = 12; i >= 1; --i) H.push_back({-rp[i].first, rp[i].second});
    for (int i = 0; i <= 12; ++i) H.push_back(rp[i]);
    i128 len_sum = 0;
    for (size_t i = 0; i + 1 < H.size(); ++i) {
        i128 dx = H[i+1].first - H[i].first, dy = H[i+1].second - H[i].second;
        len_sum += isqrt_ceil(dx * dx + dy * dy);
    }
    assert(len_sum < D);
    for (size_t k = 0; k < H.size(); ++k) {
        auto A = H[k], B = H[(k + 1) % H.size()], C = H[(k + 2) % H.size()];
        assert((B.first - A.first) * (C.second - B.second) - (B.second - A.second) * (C.first - B.first) > 0);
        i128 nx = B.second - A.second, ny = -(B.first - A.first), rhs = A.first * nx + A.second * ny;
        for (const auto& p : H) assert(p.first * nx + p.second * ny <= rhs);
    }
    i128 b_poly = -1;
    for (size_t k = 0; k < H.size(); ++k) {
        auto p0 = H[k], p1 = H[(k + 1) % H.size()];
        i128 ex = p1.first - p0.first, ey = p1.second - p0.second, nsq = ex * ex + ey * ey, mn = 0, mx = 0;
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
    std::cout << "[VERIFIED __int128] W_cal24: len <= " << (long long)len_sum << "/1000000, b_poly >= 0."
              << std::setw(12) << std::setfill('0') << (long long)b_poly << "\n";
    return b_poly;
}

struct CapWorm {
    i128 m;
    std::vector<i128> betas, weights, cb_lo;
    void init() {
        i128 s = m, pi3_hi = (PI_HI + 2) / 3, pi2_lo = PI_LO / 2;
        cb_lo.resize(betas.size());
        for (size_t j = 0; j < betas.size(); ++j) {
            assert(betas[j] > pi3_hi && betas[j] < pi2_lo);
            if (j > 0) assert(betas[j] > betas[j - 1]);
            assert(weights[j] > 0);
            s += weights[j];
            cb_lo[j] = cos_lo_0_2(betas[j]);
            assert(cb_lo[j] > 0);
        }
        assert(s == SCALE);
    }
};

void build_cap_worms(std::vector<CapWorm>& m1_worms, std::vector<CapWorm>& m0_pool) {
    auto s6 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000000LL); };
    auto s3 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000LL); };
    m1_worms = {
        {s6(299943), {s3(1235),s3(1240),s3(1300),s3(1315),s3(1395)}, {s6(46082),s6(212754),s6(13365),s6(249537),s6(178319)}, {}},
        {s6(298693), {s3(1240),s3(1245),s3(1280),s3(1300),s3(1315),s3(1390)}, {s6(264923),s6(13166),s6(9383),s6(17882),s6(233786),s6(162167)}, {}},
        {s6(301067), {s3(1260),s3(1300),s3(1315),s3(1370)}, {s6(358605),s6(29579),s6(235620),s6(75129)}, {}},
        {s6(291485), {s3(1255),s3(1260),s3(1300),s3(1305)}, {s6(337999),s6(87094),s6(278297),s6(5125)}, {}},
        {s6(279951), {s3(1240),s3(1245),s3(1280)}, {s6(265544),s6(152801),s6(301704)}, {}},
        {s6(274230), {s3(1230),s3(1235),s3(1270)}, {s6(41215),s6(365290),s6(319265)}, {}},
        {s6(270913), {s3(1230),s3(1265),s3(1270)}, {s6(409785),s6(118017),s6(201285)}, {}},
        {s6(270509), {s3(1230),s3(1265),s3(1270)}, {s6(409860),s6(291030),s6(28601)}, {}},
        {s6(269691), {s3(1225),s3(1230),s3(1265)}, {s6(124000),s6(286572),s6(319737)}, {}},
    };
    for (auto& w : m1_worms) w.init();
    m0_pool = {
        {s6(317944), {s3(1350),s3(1380),s3(1420)}, {s6(184817),s6(35721),s6(461518)}, {}},
        {s6(288939), {s3(1310),s3(1340),s3(1370),s3(1380)}, {s6(598034),s6(22161),s6(66834),s6(24032)}, {}},
        {s6(297358), {s3(1060),s3(1340),s3(1520)}, {s6(121857),s6(162949),s6(417836)}, {}},
        {s6(329261), {s3(1380),s3(1400)}, {s6(438177),s6(232562)}, {}},
        {s6(307204), {s3(1320),s3(1330),s3(1340)}, {s6(530634),s6(3642),s6(158520)}, {}},
        {s6(290161), {s3(1310),s3(1330),s3(1360),s3(1380),s3(1400),s3(1420)}, {s6(581333),s6(32431),s6(14511),s6(17442),s6(8189),s6(55933)}, {}},
        {s6(304235), {s3(1325),s3(1340),s3(1355),s3(1370),s3(1430)}, {s6(494246),s6(28781),s6(27350),s6(10747),s6(134641)}, {}},
        {s6(322216), {s3(1345),s3(1350),s3(1355),s3(1360)}, {s6(251868),s6(16014),s6(4653),s6(405249)}, {}},
        {s6(326031), {s3(1335),s3(1340),s3(1345),s3(1560)}, {s6(231874),s6(4218),s6(309060),s6(128817)}, {}},
        {s6(287057), {s3(1295),s3(1370),s3(1385),s3(1400),s3(1415)}, {s6(542594),s6(10702),s6(22739),s6(28179),s6(108729)}, {}},
        {s6(290467), {s3(1310),s3(1385),s3(1400),s3(1415)}, {s6(595635),s6(52255),s6(27161),s6(34482)}, {}},
    };
    for (auto& w : m0_pool) w.init();
    m0_pool.push_back(m1_worms[0]);
}

struct PtIv { Iv x, y; };

struct PlacedSetup {
    std::array<PtIv, 17> v_loc;
    Iv same_cross[17][17];
    i128 B_POLY = 0, D_BW = 0, X_MAX = 0, Y_MAX = 0;

    void init(i128 b_poly) {
        B_POLY = b_poly;
        D_BW   = (2 * ALPHA_TARGET * SCALE + b_poly - 1) / b_poly;
        X_MAX  = D_BW - SCALE / 2;
        Y_MAX  = 2 * ALPHA_TARGET;
        i128 s3_lo = isqrt_floor(3 * SCALE * SCALE), s3_hi = isqrt_ceil(3 * SCALE * SCALE);
        i128 s8745_lo = isqrt_floor(8745 * SCALE * SCALE), s8745_hi = isqrt_ceil(8745 * SCALE * SCALE);
        auto rat_iv = [](i128 num, i128 den) -> Iv {
            if (num >= 0) return {(num * SCALE) / den, (num * SCALE + den - 1) / den};
            return {-(((-num) * SCALE + den - 1) / den), -(((-num) * SCALE) / den)};
        };
        v_loc[0] = {{-SCALE / 2, -SCALE / 2}, {0, 0}};
        v_loc[1] = {{ SCALE / 2,  SCALE / 2}, {0, 0}};
        v_loc[2] = {{-SCALE / 4, -SCALE / 4}, {-(s3_hi + 11) / 12, -s3_lo / 12}};
        v_loc[3] = {{ SCALE / 4,  SCALE / 4}, {-(s3_hi + 11) / 12, -s3_lo / 12}};
        v_loc[4] = {{0, 0},                   { s3_lo / 6,          (s3_hi + 5) / 6}};
        Iv bU = {(11 * PI_LO) / 24, (11 * PI_HI + 23) / 24};
        std::array<PtIv, 4> U_raw;
        U_raw[0] = {{0, 0}, {0, 0}};
        for (int j = 1; j < 4; ++j) {
            Iv ang = {(j - 1) * bU.lo, (j - 1) * bU.hi};
            Iv cx = cos_point_iv(ang.lo, ang.hi), sy = sin_point_iv(ang.lo, ang.hi);
            U_raw[j] = {iv_add(U_raw[j - 1].x, {cx.lo / 3 - (cx.lo < 0 ? 1 : 0), (cx.hi + 2) / 3}),
                        iv_add(U_raw[j - 1].y, {sy.lo / 3 - (sy.lo < 0 ? 1 : 0), (sy.hi + 2) / 3})};
        }
        Iv mxU = {(U_raw[0].x.lo + U_raw[1].x.lo + U_raw[2].x.lo + U_raw[3].x.lo - 3) / 4,
                  (U_raw[0].x.hi + U_raw[1].x.hi + U_raw[2].x.hi + U_raw[3].x.hi + 3) / 4};
        Iv myU = {(U_raw[0].y.lo + U_raw[1].y.lo + U_raw[2].y.lo + U_raw[3].y.lo - 3) / 4,
                  (U_raw[0].y.hi + U_raw[1].y.hi + U_raw[2].y.hi + U_raw[3].y.hi + 3) / 4};
        for (int j = 0; j < 4; ++j) v_loc[5 + j] = {iv_sub(U_raw[j].x, mxU), iv_sub(U_raw[j].y, myU)};
        Iv tk = {s8745_lo / 1024, (s8745_hi + 1023) / 1024};
        v_loc[9]  = {rat_iv(-7, 16),   {0, 0}};
        v_loc[10] = {rat_iv(-49, 128), tk};
        v_loc[11] = {rat_iv( 49, 128), iv_neg(tk)};
        v_loc[12] = {rat_iv(  7, 16),  {0, 0}};
        v_loc[13] = {rat_iv(-1, 6), rat_iv(-1, 6)};
        v_loc[14] = {rat_iv( 1, 6), rat_iv(-1, 6)};
        v_loc[15] = {rat_iv( 1, 6), rat_iv( 1, 6)};
        v_loc[16] = {rat_iv(-1, 6), rat_iv( 1, 6)};
        for (int i = 0; i < 17; ++i)
            for (int j = 0; j < 17; ++j)
                same_cross[i][j] = iv_sub(iv_mul(v_loc[i].x, v_loc[j].y), iv_mul(v_loc[i].y, v_loc[j].x));
    }
    static inline int body_of(int idx) {
        return (idx <= 1) ? 0 : (idx <= 4) ? 1 : (idx <= 8) ? 2 : (idx <= 12) ? 3 : 4;
    }
    static inline int ang_coord(int body) { return (body <= 3) ? (body - 1) : 9; }
    static inline int tx_coord(int body)  { return (body <= 3) ? (1 + 2 * body) : 10; }
    static inline int ty_coord(int body)  { return (body <= 3) ? (2 + 2 * body) : 11; }
    static inline int v_start(int body)   { return (body == 1) ? 2 : (body == 2) ? 5 : (body == 3) ? 9 : 13; }
    static inline int v_end(int body)     { return (body == 1) ? 4 : (body == 2) ? 8 : (body == 3) ? 12 : 16; }
} G;

// -------------------------------------------------------------------------------------------------
// 3. Binary Stream Reader & Certificate Opcodes (MW24 v1)
// -------------------------------------------------------------------------------------------------
struct SliceReader {
    const uint8_t* data;
    size_t size, pos = 0;
    inline uint8_t u8() {
        assert(pos + 1 <= size);
        return data[pos++];
    }
    inline uint32_t u32() {
        assert(pos + 4 <= size);
        uint32_t v; std::memcpy(&v, data + pos, 4); pos += 4; return v;
    }
    inline int64_t i64() {
        assert(pos + 8 <= size);
        int64_t v; std::memcpy(&v, data + pos, 8); pos += 8; return v;
    }
};

constexpr uint32_t MODE_M0 = 0, MODE_L = 1, MODE_R1 = 2, MODE_R2A = 3, MODE_R2B = 4;
constexpr uint32_t CHUNK_EOF_SENTINEL = 0xFFFFFFFFu;

// M0 opcodes
constexpr uint8_t M0_SPLIT = 0x00, M0_DIAM = 0x01, M0_YSPAN_SINGLE = 0x02,
                  M0_YSPAN_PAIR = 0x03, M0_SHOELACE = 0x04, M0_CAPWORM = 0x05;

// 9D / 12D opcodes
constexpr uint8_t OP_SPLIT = 0x01, OP_DEFER = 0x02, OP_HANDOFF_12D = 0x03,
                  OP_CONTRACT = 0x04, OP_LEAF_DIAM = 0x05, OP_LEAF_POLY = 0x06;
constexpr uint8_t GEOM_FAN = 0x01, GEOM_CHORD = 0x02;

bool read_exact(FILE* fp, void* dst, size_t n) {
    return std::fread(dst, 1, n, fp) == n;
}

// -------------------------------------------------------------------------------------------------
// 4. Region M1 (1D Slabs) Direct Zero-Float Certification
// -------------------------------------------------------------------------------------------------
i128 verify_region_M1(i128 b_poly, const std::vector<CapWorm>& m1_worms) {
    auto s3 = [](long long v) -> i128 { return (i128)v * (SCALE / 1000LL); };
    i128 pi6_hi = (PI_HI + 5) / 6;
    struct SlabSpec { i128 lo, hi; int nth, nph; };
    const SlabSpec specs[9] = {
        {s3(220), s3(235), 240, 48000}, {s3(235), s3(260), 200, 32000},
        {s3(260), s3(300), 200, 24000}, {s3(300), s3(360), 220, 28000},
        {s3(360), s3(405), 220, 32000}, {s3(405), s3(422), 200, 36000},
        {s3(422), s3(440), 240, 48000}, {s3(440), s3(465), 220, 36000},
        {s3(465), pi6_hi,  240, 36000}
    };
    int n_threads = std::max(1u, std::thread::hardware_concurrency());
    i128 p1_min = SCALE;
    i128 pi3_lo = PI_LO / 3, pi3_hi = (PI_HI + 2) / 3, pi6_lo = PI_LO / 6;
    i128 pi2_lo = PI_LO / 2, pi2_hi = (PI_HI + 1) / 2;

    for (size_t s = 0; s < 9; ++s) {
        if (s > 0) assert(specs[s].lo == specs[s - 1].hi);
        const auto& W = m1_worms[s];
        int N_th = specs[s].nth, N_ph = specs[s].nph;
        i128 span_th = specs[s].hi - specs[s].lo, span_ph = 2 * PI_HI;
        i128 r_th = (span_th + 2 * N_th - 1) / (2 * N_th) + 1;
        i128 r_ph = (span_ph + 2 * N_ph - 1) / (2 * N_ph) + 1;
        size_t nb = W.betas.size();
        std::vector<i128> ph_mid(N_ph), seg_lo(N_ph);
        std::vector<std::vector<i128>> qb_bw_lo(nb, std::vector<i128>(N_ph));
        for (int ip = 0; ip < N_ph; ++ip) {
            i128 pm = ((i128)(2 * ip + 1) * span_ph) / (2 * N_ph);
            ph_mid[ip] = pm;
            i128 slo = iv_abs(sin_point_iv(pm, pm)).lo;
            seg_lo[ip] = slo;
            for (size_t j = 0; j < nb; ++j) {
                i128 bt = W.betas[j];
                qb_bw_lo[j][ip] = std::max({mul_dn(2 * W.cb_lo[j], slo),
                    iv_abs(sin_point_iv(pm + bt, pm + bt)).lo,
                    iv_abs(sin_point_iv(pm - bt, pm - bt)).lo,
                    mul_dn(2 * b_poly, W.cb_lo[j])});
            }
        }
        std::vector<i128> tmins(n_threads, SCALE);
        std::vector<std::thread> ths;
        for (int tid = 0; tid < n_threads; ++tid) {
            ths.emplace_back([&, tid]() {
                i128 lmin = SCALE;
                for (int it = tid; it < N_th; it += n_threads) {
                    i128 tm = specs[s].lo + ((i128)(2 * it + 1) * span_th) / (2 * N_th);
                    for (int ip = 0; ip < N_ph; ++ip) {
                        i128 pm = ph_mid[ip];
                        i128 tri = std::max({iv_abs(sin_point_iv(tm - pm, tm - pm)).lo,
                            iv_abs(sin_point_iv(tm - pm + pi3_lo, tm - pm + pi3_hi)).lo,
                            iv_abs(cos_point_iv(tm - pm + pi6_lo, tm - pm + pi6_hi)).lo}) / 2;
                        i128 Alo = std::max({seg_lo[ip], tri, b_poly});
                        i128 Flo = mul_dn(W.m, Alo) / 2;
                        auto M_fn = [&](i128 glo, i128 ghi) -> i128 {
                            return std::max({(i128)0, cos_point_iv(tm - ghi, tm - glo).lo,
                                             cos_point_iv(tm + pi3_lo - ghi, tm + pi3_hi - glo).lo});
                        };
                        i128 M1 = M_fn(pm - pi2_hi, pm - pi2_lo);
                        for (size_t j = 0; j < nb; ++j) {
                            i128 bt = W.betas[j];
                            i128 Plo = mul_dn(W.cb_lo[j], M1)
                                     + (M_fn(pm + pi2_lo - bt, pm + pi2_hi - bt)
                                     +  M_fn(pm + pi2_lo + bt, pm + pi2_hi + bt)) / 2;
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
        i128 ded = (mul_up(2 * SCALE - W.m, r_th) + 3) / 4 + (r_ph + 1) / 2;
        i128 scert = gmin - ded;
        assert(scert >= ALPHA_TARGET);
        std::cout << "  [M1 Slab " << (s + 1) << "] certified >= 0."
                  << std::setw(12) << std::setfill('0') << (long long)scert << "\n";
        p1_min = std::min(p1_min, scert);
    }
    return p1_min;
}

// -------------------------------------------------------------------------------------------------
// 5. Region M0 (3D Joint Mixed-Area Octree) Static Certificate Verification
// -------------------------------------------------------------------------------------------------
struct Box3 { Iv th, tx, ty; };

void verify_region_M0_cert(FILE* fp, const std::vector<CapWorm>& pool) {
    constexpr int NPHI0 = 128;
    i128 pi2_lo = PI_LO / 2, pi2_hi = (PI_HI + 1) / 2;
    Iv phi0[NPHI0], c_top0[NPHI0], s_top0[NPHI0], c_bot0[NPHI0], s_bot0[NPHI0];
    for (int i = 0; i < NPHI0; ++i) {
        phi0[i] = {(i * 2 * PI_HI) / NPHI0, ((i + 1) * 2 * PI_HI + NPHI0 - 1) / NPHI0};
        if (i > 0) assert(phi0[i].lo <= phi0[i - 1].hi);
        c_top0[i] = cos_point_iv(phi0[i].lo + pi2_lo, phi0[i].hi + pi2_hi);
        s_top0[i] = sin_point_iv(phi0[i].lo + pi2_lo, phi0[i].hi + pi2_hi);
        c_bot0[i] = cos_point_iv(phi0[i].lo - pi2_hi, phi0[i].hi - pi2_lo);
        s_bot0[i] = sin_point_iv(phi0[i].lo - pi2_hi, phi0[i].hi - pi2_lo);
    }
    assert(phi0[0].lo == 0 && phi0[NPHI0 - 1].hi >= 2 * PI_HI);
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

    i128 th_lo = 170000000000LL, th_hi = 220000000000LL;
    std::vector<Box3> roots;
    const int NT = 16, NX = 8, NY = 8;
    for (int it = 0; it < NT; ++it) {
        Iv t_iv = {th_lo + (it * (th_hi - th_lo)) / NT,
                   (it == NT - 1) ? th_hi : th_lo + ((it + 1) * (th_hi - th_lo) + NT - 1) / NT};
        for (int ix = 0; ix < NX; ++ix) {
            Iv x_iv = {-G.X_MAX + (ix * 2 * G.X_MAX) / NX,
                       (ix == NX - 1) ? G.X_MAX : -G.X_MAX + ((ix + 1) * 2 * G.X_MAX + NX - 1) / NX};
            for (int iy = 0; iy < NY; ++iy) {
                Iv y_iv = {-G.Y_MAX + (iy * 2 * G.Y_MAX) / NY,
                           (iy == NY - 1) ? G.Y_MAX : -G.Y_MAX + ((iy + 1) * 2 * G.Y_MAX + NY - 1) / NY};
                roots.push_back({t_iv, x_iv, y_iv});
            }
        }
    }

    std::vector<std::vector<uint8_t>> payloads(roots.size());
    std::vector<bool> seen(roots.size(), false);
    while (true) {
        uint32_t cid = 0; uint64_t blen = 0;
        assert(read_exact(fp, &cid, 4) && read_exact(fp, &blen, 8));
        if (cid == CHUNK_EOF_SENTINEL) { assert(blen == 0); break; }
        assert(cid < roots.size() && !seen[cid]);
        seen[cid] = true;
        payloads[cid].resize((size_t)blen);
        if (blen > 0) assert(read_exact(fp, payloads[cid].data(), (size_t)blen));
    }
    for (size_t i = 0; i < roots.size(); ++i) assert(seen[i]);

    auto verify_m0_leaf = [&](const Box3& B, uint8_t op, SliceReader& rd) {
        Iv vx[5], vy[5], ux[3], uy[3];
        vx[0] = G.v_loc[0].x; vy[0] = {0, 0};
        vx[1] = G.v_loc[1].x; vy[1] = {0, 0};
        i128 p0 = (B.th.lo + B.th.hi) / 2;
        i128 rho = std::max(B.th.hi - p0, p0 - B.th.lo);
        assert(rho < PI_LO / 2);
        Iv c0 = cos_point_iv(p0, p0), s0 = sin_point_iv(p0, p0);
        i128 clo = cos_lo_0_2(rho), shi = sin_hi_0_2(rho);
        Iv cb = {clo, SCALE}, sb = {-shi, shi};
        for (int k = 0; k < 3; ++k) {
            ux[k] = iv_sub(iv_mul(c0, G.v_loc[2 + k].x), iv_mul(s0, G.v_loc[2 + k].y));
            uy[k] = iv_add(iv_mul(s0, G.v_loc[2 + k].x), iv_mul(c0, G.v_loc[2 + k].y));
            vx[2 + k] = iv_add(B.tx, iv_sub(iv_mul(cb, ux[k]), iv_mul(sb, uy[k])));
            vy[2 + k] = iv_add(B.ty, iv_add(iv_mul(sb, ux[k]), iv_mul(cb, uy[k])));
        }
        if (op == M0_DIAM) {
            int a = rd.u8(), b = rd.u8();
            assert(a >= 0 && a < 2 && b >= 2 && b < 5);
            i128 dxl = iv_abs(iv_sub(vx[a], vx[b])).lo, dyl = iv_abs(iv_sub(vy[a], vy[b])).lo;
            assert(dxl * dxl + dyl * dyl >= G.D_BW * G.D_BW);
        } else if (op == M0_YSPAN_SINGLE) {
            int k = rd.u8();
            assert(k >= 2 && k < 5);
            assert(vy[k].lo >= 2 * ALPHA_TARGET || -vy[k].hi >= 2 * ALPHA_TARGET);
        } else if (op == M0_YSPAN_PAIR) {
            int khi = rd.u8(), klo = rd.u8();
            assert(khi >= 2 && khi < 5 && klo >= 2 && klo < 5 && khi != klo);
            assert(vy[khi].lo - vy[klo].hi >= 2 * ALPHA_TARGET);
        } else if (op == M0_SHOELACE) {
            int m = rd.u8();
            assert(m >= 3 && m <= 5);
            int hv[5]; uint32_t mask = 0;
            for (int i = 0; i < m; ++i) {
                hv[i] = rd.u8();
                assert(hv[i] >= 0 && hv[i] < 5 && !(mask & (1u << hv[i])));
                mask |= (1u << hv[i]);
            }
            i128 mx = (B.tx.lo + B.tx.hi) / 2, rx = std::max(B.tx.hi - mx, mx - B.tx.lo);
            i128 my = (B.ty.lo + B.ty.hi) / 2, ry = std::max(B.ty.hi - my, my - B.ty.lo);
            i128 cm = (clo + SCALE) / 2, rc = std::max(SCALE - cm, cm - clo);
            Iv m0 = {mx, mx}, m1 = {my, my}, m2 = {cm, cm};
            Iv r0 = {rx, rx}, r1 = {ry, ry}, r2 = {rc, rc}, r3 = {shi, shi};
            Iv a0 = {0, 0}, a1[4] = {{0,0},{0,0},{0,0},{0,0}}, a2[4][4] = {};
            for (int r = 0; r < m; ++r) {
                int a = hv[r], b = hv[(r + 1) % m];
                if (a < 2 && b < 2) continue;
                if (a < 2 && b >= 2) {
                    Iv xa = (a == 0) ? Iv{-SCALE / 2, -SCALE / 2} : Iv{SCALE / 2, SCALE / 2};
                    int kb = b - 2;
                    a0    = iv_add(a0,    iv_mul(xa, iv_add(m1, iv_mul(m2, uy[kb]))));
                    a1[1] = iv_add(a1[1], iv_mul(xa, r1));
                    a1[2] = iv_add(a1[2], iv_mul(xa, iv_mul(r2, uy[kb])));
                    a1[3] = iv_add(a1[3], iv_mul(xa, iv_mul(r3, ux[kb])));
                } else if (a >= 2 && b < 2) {
                    Iv mxb = (b == 0) ? Iv{SCALE / 2, SCALE / 2} : Iv{-SCALE / 2, -SCALE / 2};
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
                    a0       = iv_add(a0, G.same_cross[a][b]);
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
            for (int p = 0; p < 4; ++p) lb2 -= iv_mag(a1[p]);
            for (int p = 0; p < 4; ++p)
                for (int q = p + 1; q < 4; ++q) lb2 -= iv_mag(a2[p][q]);
            assert(lb2 >= 2 * ALPHA_TARGET);
        } else if (op == M0_CAPWORM) {
            uint8_t wi = rd.u8();
            assert(wi < pool.size());
            const auto& W = pool[wi];
            auto h_lo_cs = [&](Iv cg, Iv sg) -> i128 {
                i128 best = 0;
                for (int k = 0; k < 5; ++k) {
                    i128 v = iv_add(iv_mul(vx[k], cg), iv_mul(vy[k], sg)).lo;
                    if (v > best) best = v;
                }
                return best;
            };
            auto eval_phi = [&](Iv ph, int depth, int idx0) -> i128 {
                i128 h_top, h_bot;
                if (depth == 0) {
                    h_top = h_lo_cs(c_top0[idx0], s_top0[idx0]);
                    h_bot = h_lo_cs(c_bot0[idx0], s_bot0[idx0]);
                } else {
                    h_top = h_lo_cs(cos_point_iv(ph.lo + pi2_lo, ph.hi + pi2_hi),
                                    sin_point_iv(ph.lo + pi2_lo, ph.hi + pi2_hi));
                    h_bot = h_lo_cs(cos_point_iv(ph.lo - pi2_hi, ph.hi - pi2_lo),
                                    sin_point_iv(ph.lo - pi2_hi, ph.hi - pi2_lo));
                }
                i128 Flo = mul_dn(W.m, std::max(h_top + h_bot, G.B_POLY)) / 2;
                for (size_t j = 0; j < W.betas.size(); ++j) {
                    i128 hm, hp;
                    if (depth == 0) {
                        hm = h_lo_cs(w_trig[wi][idx0].cm[j], w_trig[wi][idx0].sm[j]);
                        hp = h_lo_cs(w_trig[wi][idx0].cp[j], w_trig[wi][idx0].sp[j]);
                    } else {
                        i128 bt = W.betas[j];
                        hm = h_lo_cs(cos_point_iv(ph.lo + pi2_lo - bt, ph.hi + pi2_hi - bt),
                                     sin_point_iv(ph.lo + pi2_lo - bt, ph.hi + pi2_hi - bt));
                        hp = h_lo_cs(cos_point_iv(ph.lo + pi2_lo + bt, ph.hi + pi2_hi + bt),
                                     sin_point_iv(ph.lo + pi2_lo + bt, ph.hi + pi2_hi + bt));
                    }
                    i128 Plo = mul_dn(2 * W.cb_lo[j], h_bot) + hm + hp;
                    Flo += mul_dn(W.weights[j], std::max(Plo, mul_dn(2 * G.B_POLY, W.cb_lo[j]))) / 4;
                }
                return Flo;
            };
            struct PhiItem { Iv ph; int depth, idx0; };
            std::vector<PhiItem> pstk;
            pstk.reserve(512);
            for (int i = 0; i < NPHI0; ++i) pstk.push_back({phi0[i], 0, i});
            while (!pstk.empty()) {
                auto cur = pstk.back(); pstk.pop_back();
                if (eval_phi(cur.ph, cur.depth, cur.idx0) >= ALPHA_TARGET) continue;
                assert(cur.depth < 12 && cur.ph.hi - cur.ph.lo >= 2);
                i128 mid = (cur.ph.lo + cur.ph.hi) / 2;
                pstk.push_back({{mid, cur.ph.hi}, cur.depth + 1, -1});
                pstk.push_back({{cur.ph.lo, mid}, cur.depth + 1, -1});
            }
        } else {
            assert(false && "Unknown M0 opcode");
        }
    };

    std::atomic<size_t> next_r{0};
    std::atomic<long long> tot_leaves{0}, tot_nodes{0};
    int n_threads = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> ths;
    for (int tid = 0; tid < n_threads; ++tid) {
        ths.emplace_back([&]() {
            while (true) {
                size_t ri = next_r.fetch_add(1);
                if (ri >= roots.size()) break;
                SliceReader rd{payloads[ri].data(), payloads[ri].size(), 0};
                long long ll = 0, ln = 0;
                auto dfs = [&](auto& self, const Box3& cur) -> void {
                    ln++;
                    uint8_t op = rd.u8();
                    if (op == M0_SPLIT) {
                        uint8_t ax = rd.u8();
                        assert(ax <= 2);
                        Box3 L = cur, R = cur;
                        if (ax == 0) {
                            i128 m = (cur.th.lo + cur.th.hi) / 2;
                            assert(m > cur.th.lo && m < cur.th.hi);
                            L.th.hi = m; R.th.lo = m;
                        } else if (ax == 1) {
                            i128 m = (cur.tx.lo + cur.tx.hi) / 2;
                            assert(m > cur.tx.lo && m < cur.tx.hi);
                            L.tx.hi = m; R.tx.lo = m;
                        } else {
                            i128 m = (cur.ty.lo + cur.ty.hi) / 2;
                            assert(m > cur.ty.lo && m < cur.ty.hi);
                            L.ty.hi = m; R.ty.lo = m;
                        }
                        self(self, L);
                        self(self, R);
                    } else {
                        verify_m0_leaf(cur, op, rd);
                        ll++;
                    }
                };
                dfs(dfs, roots[ri]);
                assert(rd.pos == rd.size && ln == 2 * ll - 1);
                tot_leaves += ll; tot_nodes += ln;
            }
        });
    }
    for (auto& th : ths) th.join();
    assert(tot_nodes.load() == 2 * tot_leaves.load() - (long long)roots.size());
    std::cout << "[VERIFIED STATIC CERT] REGION M0: " << tot_leaves.load() << " leaves ("
              << tot_nodes.load() << " nodes, " << roots.size() << " roots) >= 0.240000000000\n";
}

// -------------------------------------------------------------------------------------------------
// 6. Multiaffine Degree-2 Polynomials, Shoelace & Width-Deficit Exact Kernel (9D & 12D)
// -------------------------------------------------------------------------------------------------
template<int NBODY> struct BoxT { static constexpr int NC = 3 * NBODY; std::array<Iv, NC> b; };
using Box9 = BoxT<3>; using Box12 = BoxT<4>;

struct SmallList { int v[18]; int n = 0; };

template<int NBODY>
struct PolyT {
    static constexpr int NV = 4 * NBODY, NP = (NV * (NV - 1)) / 2;
    Iv a0{0, 0}; std::array<Iv, NV> a1{}; std::array<Iv, NP> a2{};
    static inline int idx2(int j, int k) { return j * NV - (j * (j + 1)) / 2 + (k - j - 1); }
    PolyT() { for (auto& x : a1) x = {0, 0}; for (auto& x : a2) x = {0, 0}; }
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
struct BoxFrameT {
    static constexpr int NV = 4 * NBODY, NVERT = (NBODY == 3) ? 13 : 17;
    std::array<Iv, NV> m_iv;
    std::array<i128, NV> r_val;
    std::array<PtIv, NVERT> u0;
    std::array<Iv, NVERT> vx, vy;
    bool valid_angles = true;

    void build(const BoxT<NBODY>& box) {
        valid_angles = true;
        vx[0] = G.v_loc[0].x; vy[0] = {0, 0}; u0[0] = G.v_loc[0];
        vx[1] = G.v_loc[1].x; vy[1] = {0, 0}; u0[1] = G.v_loc[1];
        for (int body = 1; body <= NBODY; ++body) {
            int base = (body - 1) * 4;
            Iv ivx = box.b[PlacedSetup::tx_coord(body)], ivy = box.b[PlacedSetup::ty_coord(body)];
            i128 mx = (ivx.lo + ivx.hi) / 2, my = (ivy.lo + ivy.hi) / 2;
            m_iv[base]     = {mx, mx}; r_val[base]     = std::max(ivx.hi - mx, mx - ivx.lo);
            m_iv[base + 1] = {my, my}; r_val[base + 1] = std::max(ivy.hi - my, my - ivy.lo);
            Iv ang = box.b[PlacedSetup::ang_coord(body)];
            i128 p0 = (ang.lo + ang.hi) / 2, rho = std::max(ang.hi - p0, p0 - ang.lo);
            if (rho >= PI_LO / 2) { valid_angles = false; return; }
            i128 clo = cos_lo_0_2(rho), shi = sin_hi_0_2(rho), cmid = (clo + SCALE) / 2;
            m_iv[base + 2] = {cmid, cmid}; r_val[base + 2] = std::max(SCALE - cmid, cmid - clo);
            m_iv[base + 3] = {0, 0};       r_val[base + 3] = shi;
            Iv c0 = cos_point_iv(p0, p0), s0 = sin_point_iv(p0, p0);
            Iv c_box = {clo, SCALE}, s_box = {-shi, shi};
            for (int k = PlacedSetup::v_start(body); k <= PlacedSetup::v_end(body); ++k) {
                u0[k] = {iv_sub(iv_mul(c0, G.v_loc[k].x), iv_mul(s0, G.v_loc[k].y)),
                         iv_add(iv_mul(s0, G.v_loc[k].x), iv_mul(c0, G.v_loc[k].y))};
                vx[k] = iv_add(ivx, iv_sub(iv_mul(c_box, u0[k].x), iv_mul(s_box, u0[k].y)));
                vy[k] = iv_add(ivy, iv_add(iv_mul(s_box, u0[k].x), iv_mul(c_box, u0[k].y)));
            }
        }
    }
};

template<int NBODY>
void add_edge_cross(PolyT<NBODY>& acc, int a, int b, i128 sc, const BoxFrameT<NBODY>& F) {
    int ba = PlacedSetup::body_of(a), bb = PlacedSetup::body_of(b);
    auto scl = [&](Iv v) -> Iv { return iv_mul({sc, sc}, v); };
    if (ba == bb) {
        if (ba == 0) return;
        int base = (ba - 1) * 4;
        PtIv du = {iv_sub(F.u0[b].x, F.u0[a].x), iv_sub(F.u0[b].y, F.u0[a].y)};
        Iv rx0 = iv_mul(F.m_iv[base + 2], du.x), ry0 = iv_mul(F.m_iv[base + 2], du.y);
        Iv rxc = iv_mul({F.r_val[base + 2], F.r_val[base + 2]}, du.x);
        Iv rxs = iv_neg(iv_mul({F.r_val[base + 3], F.r_val[base + 3]}, du.y));
        Iv ryc = iv_mul({F.r_val[base + 2], F.r_val[base + 2]}, du.y);
        Iv rys = iv_mul({F.r_val[base + 3], F.r_val[base + 3]}, du.x);
        Iv tx0 = F.m_iv[base], ty0 = F.m_iv[base + 1];
        Iv tx1 = {F.r_val[base], F.r_val[base]}, ty1 = {F.r_val[base + 1], F.r_val[base + 1]};
        acc.a0 = iv_add(acc.a0, scl(iv_add(G.same_cross[a][b], iv_sub(iv_mul(tx0, ry0), iv_mul(ty0, rx0)))));
        acc.a1[base]     = iv_add(acc.a1[base],     scl(iv_mul(tx1, ry0)));
        acc.a1[base + 1] = iv_add(acc.a1[base + 1], scl(iv_neg(iv_mul(ty1, rx0))));
        acc.a1[base + 2] = iv_add(acc.a1[base + 2], scl(iv_sub(iv_mul(tx0, ryc), iv_mul(ty0, rxc))));
        acc.a1[base + 3] = iv_add(acc.a1[base + 3], scl(iv_sub(iv_mul(tx0, rys), iv_mul(ty0, rxs))));
        acc.a2[PolyT<NBODY>::idx2(base,     base + 2)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base,     base + 2)], scl(iv_mul(tx1, ryc)));
        acc.a2[PolyT<NBODY>::idx2(base,     base + 3)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base,     base + 3)], scl(iv_mul(tx1, rys)));
        acc.a2[PolyT<NBODY>::idx2(base + 1, base + 2)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base + 1, base + 2)], scl(iv_neg(iv_mul(ty1, rxc))));
        acc.a2[PolyT<NBODY>::idx2(base + 1, base + 3)] = iv_add(acc.a2[PolyT<NBODY>::idx2(base + 1, base + 3)], scl(iv_neg(iv_mul(ty1, rxs))));
        return;
    }
    auto expand = [&](int v, int body, Iv& x0, Iv& y0, int& base, Iv (&cx)[4], Iv (&cy)[4]) {
        if (body == 0) { x0 = F.u0[v].x; y0 = F.u0[v].y; base = -1; return; }
        base = (body - 1) * 4;
        x0 = iv_add(F.m_iv[base],     iv_mul(F.m_iv[base + 2], F.u0[v].x));
        y0 = iv_add(F.m_iv[base + 1], iv_mul(F.m_iv[base + 2], F.u0[v].y));
        Iv rc = {F.r_val[base + 2], F.r_val[base + 2]}, rs = {F.r_val[base + 3], F.r_val[base + 3]};
        cx[0] = {F.r_val[base], F.r_val[base]}; cy[0] = {0, 0};
        cx[1] = {0, 0};                         cy[1] = {F.r_val[base + 1], F.r_val[base + 1]};
        cx[2] = iv_mul(rc, F.u0[v].x);          cy[2] = iv_mul(rc, F.u0[v].y);
        cx[3] = iv_neg(iv_mul(rs, F.u0[v].y));  cy[3] = iv_mul(rs, F.u0[v].x);
    };
    Iv ax0, ay0, bx0, by0, acx[4], acy[4], bcx[4], bcy[4]; int base_a, base_b;
    expand(a, ba, ax0, ay0, base_a, acx, acy);
    expand(b, bb, bx0, by0, base_b, bcx, bcy);
    acc.a0 = iv_add(acc.a0, scl(iv_sub(iv_mul(ax0, by0), iv_mul(ay0, bx0))));
    if (base_a >= 0) for (int i = 0; i < 4; ++i)
        acc.a1[base_a + i] = iv_add(acc.a1[base_a + i], scl(iv_sub(iv_mul(acx[i], by0), iv_mul(acy[i], bx0))));
    if (base_b >= 0) for (int j = 0; j < 4; ++j)
        acc.a1[base_b + j] = iv_add(acc.a1[base_b + j], scl(iv_sub(iv_mul(ax0, bcy[j]), iv_mul(ay0, bcx[j]))));
    if (base_a >= 0 && base_b >= 0) {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j) {
                int va = base_a + i, vb = base_b + j;
                Iv cij = scl(iv_sub(iv_mul(acx[i], bcy[j]), iv_mul(acy[i], bcx[j])));
                int idx = (va < vb) ? PolyT<NBODY>::idx2(va, vb) : PolyT<NBODY>::idx2(vb, va);
                acc.a2[idx] = iv_add(acc.a2[idx], cij);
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
    Iv t0  = iv_add(iv_add(iv_mul(ux, F.m_iv[base]), iv_mul(uy, F.m_iv[base + 1])), iv_mul(F.m_iv[base + 2], udu));
    acc.a0 = iv_add(acc.a0, iv_mul(al, t0));
    acc.a1[base]     = iv_add(acc.a1[base],     iv_mul(al, iv_mul(ux, {F.r_val[base], F.r_val[base]})));
    acc.a1[base + 1] = iv_add(acc.a1[base + 1], iv_mul(al, iv_mul(uy, {F.r_val[base + 1], F.r_val[base + 1]})));
    acc.a1[base + 2] = iv_add(acc.a1[base + 2], iv_mul(al, iv_mul({F.r_val[base + 2], F.r_val[base + 2]}, udu)));
    acc.a1[base + 3] = iv_add(acc.a1[base + 3], iv_mul(al, iv_mul({F.r_val[base + 3], F.r_val[base + 3]}, upu)));
}

template<int NBODY>
inline Iv diff_proj_exact(int a, int b, Iv ux, Iv uy, const BoxFrameT<NBODY>& F) {
    if (a == b) return {0, 0};
    PolyT<NBODY> dp;
    add_proj_term(dp, a,  SCALE, ux, uy, F);
    add_proj_term(dp, b, -SCALE, ux, uy, F);
    return {dp.lower_bound(), dp.upper_bound()};
}

// Lemma 5.1: Verify shoelace geometry proof from certificate stream
template<int NBODY>
void verify_geom_stream(const SmallList& lst, const BoxFrameT<NBODY>& F, SliceReader& rd) {
    int m = lst.n;
    assert(m >= 3);
    if (m <= 5) return; // Lemma 5.1(i): unconditional for 3 <= m <= 5
    uint8_t kind = rd.u8();
    if (kind == GEOM_FAN) {
        int r = rd.u8();
        assert(r >= 0 && r < m);
        int p0 = lst.v[r], p1 = lst.v[(r + 1) % m];
        for (int k = 2; k < m; ++k)     assert(tri_det_poly(p0, p1, lst.v[(r + k) % m], F).lower_bound() > 0);
        for (int k = 2; k < m - 1; ++k) assert(tri_det_poly(p0, lst.v[(r + k) % m], lst.v[(r + k + 1) % m], F).lower_bound() > 0);
    } else if (kind == GEOM_CHORD) {
        int s = rd.u8(), j = rd.u8();
        assert(s >= 0 && s < m && j >= 2 && j <= m - 2);
        int pa = lst.v[s], pb = lst.v[(s + j) % m];
        bool dist = (F.vx[pa].hi < F.vx[pb].lo) || (F.vx[pb].hi < F.vx[pa].lo)
                 || (F.vy[pa].hi < F.vy[pb].lo) || (F.vy[pb].hi < F.vy[pa].lo);
        assert(dist);
        for (int k = 1; k < j; ++k)     assert(tri_det_poly(pa, lst.v[(s + k) % m], pb, F).lower_bound() >= 0);
        for (int k = j + 1; k < m; ++k) assert(tri_det_poly(pa, pb, lst.v[(s + k) % m], F).lower_bound() >= 0);
        SmallList L1, L2;
        for (int k = 0; k <= j; ++k) L1.v[L1.n++] = lst.v[(s + k) % m];
        for (int k = j; k <= m; ++k) L2.v[L2.n++] = lst.v[(s + k) % m];
        verify_geom_stream(L1, F, rd);
        verify_geom_stream(L2, F, rd);
    } else {
        assert(false && "Unknown geometry proof opcode");
    }
}

// Lemmas 5.1, 5.2, 5.3: Read & verify one candidate term into PolyT
template<int NBODY>
void verify_cand_term(const BoxFrameT<NBODY>& F, SliceReader& rd, PolyT<NBODY>& P) {
    constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    uint8_t mf = rd.u8();
    int m = mf & 0x1F;
    bool has_wdef = (mf & 0x80) != 0;
    assert(m >= 3 && m <= NVERT);
    SmallList lst; lst.n = m;
    uint32_t mask = 0;
    for (int i = 0; i < m; ++i) {
        int idx = rd.u8();
        assert(idx >= 0 && idx < NVERT && !(mask & (1u << idx)));
        mask |= (1u << idx);
        lst.v[i] = idx;
    }
    verify_geom_stream(lst, F, rd);
    P = PolyT<NBODY>();
    for (int k = 0; k < m; ++k) add_edge_cross(P, lst.v[k], lst.v[(k + 1) % m], SCALE / 2, F);
    if (!has_wdef) return;

    // Lemma 5.2: Broadworm Width-Deficit Certificate
    int t1 = rd.u8(), t2 = rd.u8(), t3 = rd.u8();
    int b1 = rd.u8(), b2 = rd.u8(), b3 = rd.u8();
    i128 angle_g = (i128)rd.i64();
    i128 c_lo    = (i128)rd.i64();
    assert(c_lo > 0 && c_lo < 10 * SCALE);
    assert(t1 != t2 && t2 != t3 && t1 != t3 && b1 != b2 && b2 != b3 && b1 != b3);
    for (int v : {t1, t2, t3, b1, b2, b3}) assert(v >= 0 && v < NVERT && (mask & (1u << v)));
    auto check_edge = [&](int ea, int eb) {
        for (int i = 0; i < m; ++i) {
            int q = lst.v[i];
            if (q != ea && q != eb) assert(tri_det_poly(ea, eb, q, F).lower_bound() >= 0);
        }
    };
    check_edge(t1, t2); check_edge(t2, t3); check_edge(b1, b2); check_edge(b2, b3);
    Iv ux = cos_point_iv(angle_g, angle_g), uy = sin_point_iv(angle_g, angle_g);
    Iv tx = uy, ty = iv_neg(ux);
    Iv dRt = diff_proj_exact(t1, t2, tx, ty, F), dLt = diff_proj_exact(t2, t3, tx, ty, F);
    Iv hRt = diff_proj_exact(t2, t1, ux, uy, F), hLt = diff_proj_exact(t2, t3, ux, uy, F);
    assert(dRt.lo >= 0 && dLt.lo >= 0 && hRt.lo > 0 && hLt.lo > 0);
    assert(hLt.lo < MAX_SAFE && dRt.lo < MAX_SAFE && hRt.lo < MAX_SAFE && dLt.lo < MAX_SAFE);
    i128 c_plus_lo = std::min(dLt.lo + (hLt.lo * dRt.lo) / hRt.hi,
                              dRt.lo + (hRt.lo * dLt.lo) / hLt.hi);
    Iv dLb = diff_proj_exact(b2, b1, tx, ty, F), dRb = diff_proj_exact(b3, b2, tx, ty, F);
    Iv hLb = diff_proj_exact(b1, b2, ux, uy, F), hRb = diff_proj_exact(b3, b2, ux, uy, F);
    assert(dLb.lo >= 0 && dRb.lo >= 0 && hLb.lo > 0 && hRb.lo > 0);
    assert(hRb.lo < MAX_SAFE && dLb.lo < MAX_SAFE && hLb.lo < MAX_SAFE && dRb.lo < MAX_SAFE);
    i128 c_minus_lo = std::min(dRb.lo + (hRb.lo * dLb.lo) / hLb.hi,
                               dLb.lo + (hLb.lo * dRb.lo) / hRb.hi);
    assert(diff_proj_exact(t1, b1, ux, uy, F).lo >= 0 || diff_proj_exact(t2, b2, tx, ty, F).lo >= 0);
    assert(diff_proj_exact(t1, b3, ux, uy, F).lo >= 0);
    assert(diff_proj_exact(t3, b1, ux, uy, F).lo >= 0);
    assert(diff_proj_exact(t3, b3, ux, uy, F).lo >= 0 || diff_proj_exact(b2, t2, tx, ty, F).lo >= 0);
    assert(std::min(c_plus_lo, c_minus_lo) >= c_lo);
    i128 half_c = c_lo / 2;
    assert(half_c > 0);
    P.a0 = iv_add(P.a0, iv_mul({half_c, half_c}, {G.B_POLY, G.B_POLY}));
    add_proj_term(P, t2, -half_c, ux, uy, F);
    add_proj_term(P, b2,  half_c, ux, uy, F);
}

template<int NBODY>
void verify_leaf_op(uint8_t op, const BoxT<NBODY>& box, SliceReader& rd) {
    constexpr int NVERT = (NBODY == 3) ? 13 : 17;
    constexpr int NV = 4 * NBODY, NP = (NV * (NV - 1)) / 2;
    BoxFrameT<NBODY> F; F.build(box);
    assert(F.valid_angles);
    if (op == OP_LEAF_DIAM) {
        int a = rd.u8(), b = rd.u8();
        assert(a >= 0 && a < NVERT && b >= 0 && b < NVERT && PlacedSetup::body_of(a) != PlacedSetup::body_of(b));
        i128 dx_lo = iv_abs(iv_sub(F.vx[a], F.vx[b])).lo;
        i128 dy_lo = iv_abs(iv_sub(F.vy[a], F.vy[b])).lo;
        assert(dx_lo < MAX_SAFE && dy_lo < MAX_SAFE && G.D_BW < MAX_SAFE);
        assert(dx_lo * dx_lo + dy_lo * dy_lo >= G.D_BW * G.D_BW);
    } else if (op == OP_LEAF_POLY) {
        int nW = rd.u8();
        assert(nW >= 1 && nW <= 160);
        if (nW == 1) {
            PolyT<NBODY> P;
            verify_cand_term(F, rd, P);
            assert(P.lower_bound() >= ALPHA_TARGET);
        } else {
            PolyT<NBODY> comb;
            i128 wsum = 0;
            for (int i = 0; i < nW; ++i) {
                i128 w = (i128)rd.i64();
                assert(w > 0 && w <= SCALE);
                wsum += w;
                PolyT<NBODY> ep;
                verify_cand_term(F, rd, ep);
                Iv w_iv = {w, w};
                comb.a0 = iv_add(comb.a0, iv_mul(w_iv, ep.a0));
                for (int j = 0; j < NV; ++j) comb.a1[j] = iv_add(comb.a1[j], iv_mul(w_iv, ep.a1[j]));
                for (int j = 0; j < NP; ++j) comb.a2[j] = iv_add(comb.a2[j], iv_mul(w_iv, ep.a2[j]));
            }
            assert(wsum == SCALE && comb.lower_bound() >= ALPHA_TARGET);
        }
    } else {
        assert(false && "Expected leaf opcode");
    }
}

struct ChunkStats {
    long long l9 = 0, n9 = 0, ho = 0, l12 = 0, n12 = 0;
    std::vector<std::pair<uint32_t, Box9>> deferred;
};

void verify_dfs_12d(Box12 box, SliceReader& rd, ChunkStats& st) {
    st.n12++;
    uint8_t op = rd.u8();
    while (op == OP_CONTRACT) {
        uint8_t cs = rd.u8();
        int coord = cs >> 1, side = cs & 1;
        assert(coord >= 0 && coord < 12);
        i128 tc = (i128)rd.i64();
        assert(tc > box.b[coord].lo && tc < box.b[coord].hi);
        Box12 tail = box;
        if (side == 0) { tail.b[coord].lo = tc; box.b[coord].hi = tc; }
        else           { tail.b[coord].hi = tc; box.b[coord].lo = tc; }
        verify_leaf_op<4>(rd.u8(), tail, rd);
        op = rd.u8();
    }
    if (op == OP_SPLIT) {
        int sp = rd.u8();
        assert(sp >= 0 && sp < 12);
        i128 mid = (box.b[sp].lo + box.b[sp].hi) / 2;
        assert(mid > box.b[sp].lo && mid < box.b[sp].hi);
        Box12 Lb = box, Rb = box; Lb.b[sp].hi = mid; Rb.b[sp].lo = mid;
        verify_dfs_12d(Lb, rd, st);
        verify_dfs_12d(Rb, rd, st);
    } else {
        verify_leaf_op<4>(op, box, rd);
        st.l12++;
    }
}

void verify_dfs_9d(Box9 box, SliceReader& rd, ChunkStats& st) {
    uint8_t op = rd.u8();
    if (op == OP_DEFER) {
        st.deferred.push_back({rd.u32(), box});
        return;
    }
    st.n9++;
    while (op == OP_CONTRACT) {
        uint8_t cs = rd.u8();
        int coord = cs >> 1, side = cs & 1;
        assert(coord >= 0 && coord < 9);
        i128 tc = (i128)rd.i64();
        assert(tc > box.b[coord].lo && tc < box.b[coord].hi);
        Box9 tail = box;
        if (side == 0) { tail.b[coord].lo = tc; box.b[coord].hi = tc; }
        else           { tail.b[coord].hi = tc; box.b[coord].lo = tc; }
        verify_leaf_op<3>(rd.u8(), tail, rd);
        op = rd.u8();
    }
    if (op == OP_SPLIT) {
        int sp = rd.u8();
        assert(sp >= 0 && sp < 9);
        i128 mid = (box.b[sp].lo + box.b[sp].hi) / 2;
        assert(mid > box.b[sp].lo && mid < box.b[sp].hi);
        Box9 Lb = box, Rb = box; Lb.b[sp].hi = mid; Rb.b[sp].lo = mid;
        verify_dfs_9d(Lb, rd, st);
        verify_dfs_9d(Rb, rd, st);
    } else if (op == OP_HANDOFF_12D) {
        st.ho++;
        Box12 root12;
        for (int c = 0; c < 9; ++c) root12.b[c] = box.b[c];
        root12.b[9]  = {0, (PI_HI + 1) / 2};
        root12.b[10] = {-G.X_MAX, G.X_MAX};
        root12.b[11] = {-G.Y_MAX, G.Y_MAX};
        i128 phi_mid = (root12.b[9].lo + root12.b[9].hi) / 2;
        assert(phi_mid > root12.b[9].lo && phi_mid < root12.b[9].hi);
        Box12 r12a = root12, r12b = root12;
        r12a.b[9].hi = phi_mid; r12b.b[9].lo = phi_mid;
        st.n12++;
        verify_dfs_12d(r12a, rd, st);
        verify_dfs_12d(r12b, rd, st);
    } else {
        verify_leaf_op<3>(op, box, rd);
        st.l9++;
    }
}

// -------------------------------------------------------------------------------------------------
// 7. Streaming Parallel Sliver Certificate Driver (Single-Pass Topological Verification)
// -------------------------------------------------------------------------------------------------
std::vector<Box9> build_sliver_roots(uint32_t mode_id) {
    i128 cut       = 170000000000LL;
    i128 pi3_lo_fl = PI_LO / 3;
    i128 pi3_hi_cl = (PI_HI + 2) / 3;
    i128 r_lo      = pi3_lo_fl - cut;
    i128 r_mid_lo  = (r_lo + pi3_hi_cl) / 2;
    i128 r_mid_hi  = (r_lo + pi3_hi_cl + 1) / 2;
    i128 r2_mid_lo = (r_mid_lo + pi3_hi_cl) / 2;
    i128 r2_mid_hi = (r_mid_lo + pi3_hi_cl + 1) / 2;
    Iv reg = (mode_id == MODE_L)   ? Iv{0, cut}
           : (mode_id == MODE_R1)  ? Iv{r_lo, r_mid_hi}
           : (mode_id == MODE_R2A) ? Iv{r_mid_lo, r2_mid_hi}
                                   : Iv{r2_mid_lo, pi3_hi_cl};
    int NT = (mode_id == MODE_R2A || mode_id == MODE_R2B) ? 16 : 8;
    i128 t_span = reg.hi - reg.lo;
    std::vector<Iv> t_subs(NT);
    for (int it = 0; it < NT; ++it)
        t_subs[it] = {reg.lo + (it * t_span) / NT,
                      (it == NT - 1) ? reg.hi : reg.lo + ((it + 1) * t_span + NT - 1) / NT};
    assert(t_subs[0].lo == reg.lo && t_subs[NT - 1].hi == reg.hi);
    for (int it = 0; it + 1 < NT; ++it) assert(t_subs[it + 1].lo <= t_subs[it].hi);
    Iv u_subs[16], c_subs[8];
    for (int iu = 0; iu < 16; ++iu) u_subs[iu] = {(iu * 2 * PI_HI) / 16, ((iu + 1) * 2 * PI_HI + 15) / 16};
    for (int ic = 0; ic < 8; ++ic)  c_subs[ic] = {(ic * PI_HI) / 8, ((ic + 1) * PI_HI + 7) / 8};
    assert(u_subs[0].lo == 0 && u_subs[15].hi >= 2 * PI_HI);
    assert(c_subs[0].lo == 0 && c_subs[7].hi >= PI_HI);
    std::vector<Box9> roots;
    for (int it = 0; it < NT; ++it)
        for (int iu = 0; iu < 16; ++iu)
            for (int ic = 0; ic < 8; ++ic) {
                Box9 b;
                b.b[0] = t_subs[it]; b.b[1] = u_subs[iu]; b.b[2] = c_subs[ic];
                for (int k = 0; k < 3; ++k) { b.b[3 + 2 * k] = {-G.X_MAX, G.X_MAX}; b.b[4 + 2 * k] = {-G.Y_MAX, G.Y_MAX}; }
                roots.push_back(b);
            }
    return roots;
}

void verify_sliver_cert(FILE* fp, uint32_t mode_id, const std::string& label, uint32_t hdr_roots) {
    std::vector<Box9> roots = build_sliver_roots(mode_id);
    assert(hdr_roots == roots.size());

    struct ReadyJob { Box9 box; std::vector<uint8_t> bytes; };
    std::mutex mtx;
    std::condition_variable cv_work, cv_space;
    std::unordered_map<uint32_t, Box9> pending;
    std::unordered_map<uint32_t, std::vector<uint8_t>> waiting;
    std::unordered_set<uint32_t> allocated;
    std::queue<ReadyJob> ready;
    for (uint32_t i = 0; i < (uint32_t)roots.size(); ++i) {
        pending[i] = roots[i];
        allocated.insert(i);
    }
    bool eof_reached = false;
    int active_workers = 0;
    size_t buffered_bytes = 0;
    constexpr size_t MAX_BUF_BYTES = 256ULL * 1024ULL * 1024ULL;

    std::atomic<long long> tot_l9{0}, tot_n9{0}, tot_ho{0}, tot_l12{0}, tot_n12{0}, tot_chunks{0};
    int n_threads = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> workers;
    for (int tid = 0; tid < n_threads; ++tid) {
        workers.emplace_back([&]() {
            while (true) {
                ReadyJob job;
                {
                    std::unique_lock<std::mutex> lk(mtx);
                    cv_work.wait(lk, [&]() { return !ready.empty() || (eof_reached && active_workers == 0); });
                    if (ready.empty()) break;
                    job = std::move(ready.front());
                    ready.pop();
                    active_workers++;
                }
                size_t sz = job.bytes.size();
                SliceReader rd{job.bytes.data(), sz, 0};
                ChunkStats st;
                verify_dfs_9d(job.box, rd, st);
                assert(rd.pos == rd.size);
                tot_l9 += st.l9; tot_n9 += st.n9; tot_ho += st.ho;
                tot_l12 += st.l12; tot_n12 += st.n12; tot_chunks++;
                bool woke_any = false, all_done = false;
                {
                    std::lock_guard<std::mutex> lk(mtx);
                    buffered_bytes -= sz;
                    for (const auto& d : st.deferred) {
                        assert(d.first < CHUNK_EOF_SENTINEL && allocated.insert(d.first).second);
                        auto wit = waiting.find(d.first);
                        if (wit != waiting.end()) {
                            ready.push({d.second, std::move(wit->second)});
                            waiting.erase(wit);
                            woke_any = true;
                        } else {
                            pending[d.first] = d.second;
                        }
                    }
                    active_workers--;
                    if (eof_reached && ready.empty() && active_workers == 0) all_done = true;
                }
                if (all_done) cv_work.notify_all();
                else if (woke_any) cv_work.notify_all();
                cv_space.notify_one();
            }
        });
    }

    std::unordered_set<uint32_t> received;
    while (true) {
        uint32_t cid = 0; uint64_t blen = 0;
        assert(read_exact(fp, &cid, 4) && read_exact(fp, &blen, 8));
        if (cid == CHUNK_EOF_SENTINEL) { assert(blen == 0); break; }
        assert(received.insert(cid).second);
        std::vector<uint8_t> buf((size_t)blen);
        if (blen > 0) assert(read_exact(fp, buf.data(), (size_t)blen));
        {
            std::unique_lock<std::mutex> lk(mtx);
            cv_space.wait(lk, [&]() { return buffered_bytes < MAX_BUF_BYTES || ready.size() < (size_t)n_threads; });
            buffered_bytes += buf.size();
            auto pit = pending.find(cid);
            if (pit != pending.end()) {
                ready.push({pit->second, std::move(buf)});
                pending.erase(pit);
                cv_work.notify_one();
            } else {
                assert(waiting.find(cid) == waiting.end());
                waiting[cid] = std::move(buf);
            }
        }
    }
    {
        std::lock_guard<std::mutex> lk(mtx);
        eof_reached = true;
    }
    cv_work.notify_all();
    for (auto& w : workers) w.join();

    // Critical completeness assertions: zero unverified boxes, zero orphan chunks, exact tree conservation!
    assert(pending.empty() && waiting.empty());
    assert(tot_n9.load() == 2 * (tot_l9.load() + tot_ho.load()) - (long long)roots.size());
    assert(tot_n12.load() == 2 * tot_l12.load() - tot_ho.load());
    std::cout << "[VERIFIED STATIC CERT] REGION " << label << ": "
              << tot_l9.load() << " 9D leaves (" << tot_n9.load() << " nodes, " << roots.size() << " roots) + "
              << tot_ho.load() << " 12D HO -> " << tot_l12.load() << " 12D leaves (" << tot_n12.load()
              << " nodes), " << tot_chunks.load() << " chunks, 100% SEALED >= 0.240000000000\n";
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <M1|M0|L|R1|R2A|R2B> [cert_file|-]\n";
        return 1;
    }
    auto t0 = std::chrono::steady_clock::now();
    std::string mode = argv[1];
    i128 b_poly = certify_W_cal24();
    G.init(b_poly);
    std::vector<CapWorm> m1_worms, m0_pool;
    build_cap_worms(m1_worms, m0_pool);

    if (mode == "M1") {
        i128 m1_min = verify_region_M1(b_poly, m1_worms);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
        std::cout << "[PASS] M1 verified >= 0." << std::setw(12) << std::setfill('0') << (long long)m1_min
                  << " in " << (ms / 1000) << "." << std::setw(3) << std::setfill('0') << (ms % 1000) << "s\n";
        return 0;
    }

    assert(argc >= 3 && "Certificate path (or '-' for stdin) required");
    uint32_t expected_mode = (mode == "M0") ? MODE_M0 : (mode == "L") ? MODE_L
                           : (mode == "R1") ? MODE_R1 : (mode == "R2A") ? MODE_R2A
                           : (mode == "R2B") ? MODE_R2B : 99u;
    assert(expected_mode <= MODE_R2B);
    FILE* fp = (std::string(argv[2]) == "-") ? stdin : std::fopen(argv[2], "rb");
    assert(fp != nullptr);

    char magic[8]; uint32_t ver = 0, file_mode = 0, num_roots = 0; int64_t file_alpha = 0;
    assert(read_exact(fp, magic, 8) && std::memcmp(magic, "MW24CERT", 8) == 0);
    assert(read_exact(fp, &ver, 4) && ver == 1);
    assert(read_exact(fp, &file_mode, 4) && file_mode == expected_mode);
    assert(read_exact(fp, &file_alpha, 8) && file_alpha == (int64_t)ALPHA_TARGET);
    assert(read_exact(fp, &num_roots, 4));

    if (expected_mode == MODE_M0) {
        assert(num_roots == 1024);
        verify_region_M0_cert(fp, m0_pool);
    } else {
        verify_sliver_cert(fp, expected_mode, mode, num_roots);
    }
    int extra = std::fgetc(fp);
    assert(extra == EOF);
    if (fp != stdin) std::fclose(fp);

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    std::cout << "[PASS] Independent zero-float verification of " << mode << " succeeded in "
              << (ms / 1000) << "." << std::setw(3) << std::setfill('0') << (ms % 1000) << "s\n";
    return 0;
}
