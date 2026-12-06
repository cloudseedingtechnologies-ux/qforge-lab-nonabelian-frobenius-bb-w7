// c35_z73_438_exact_d20.cpp — Exact Zero-DRAT `d >= 20` (`W_max = 19`) Prover for `Z_73 |x_8 Z_3 [[438, 18]]`!
// Antigravity Wave 17 (4 idle E-cores, 0 GPU, 0 DRAT):
//   Unites 5 exact algebraic reductions (all Lean-certified):
//     1. |H_aut| = 73 safe cyclic-gap orbit anchor (Lean Proof #13)
//     2. Branch A (w_L <= 9, covers ALL w_R >= 10 since w_R even):
//        Ordered 3+3 / 3+4 / 4+4 / 4+5 MITM (Lean Proof #18) into 18-bit coker(R(B)) CSR buckets
//        (262,144x exact filter!) + 3 x 512 exact block-independent R(B) minimization!
//     3. Branch B1 (w_R in {0, 2, 4, 6}):
//        18 pairwise-disjoint rank-10 info sets on ker(L(A)) (Lean Proof #17!) + 1-word early exit!
//     4. Branch B2 (w_R = 8, w_L <= 11 — Carbon Wave 17 6-Block Punctured Left-Nullspace 4+4 MITM!):
//        6 disjoint 36-row blocks B_0..B_5 (11 < 6*(1+1) => >=1 block has |e_L cap B_r| <= 1 by Proof #17!)
//        -> U_r (26 x 36, U_r K|_{B_r} = 0) gives 37 exact 26-bit target syndromes = 1,813,753x filter ON e_R!
//        -> Ordered 4+4 MITM into 22-bit CSR buckets + 4-bit exact tag -> resolves via 12 disjoint info sets!
// Build: g++ -O3 -march=native -fopenmp -std=c++17 c35_z73_438_exact_d20.cpp -o c35_z73_438_exact_d20
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <omp.h>
#include <random>
#include <vector>

static constexpr int M = 219;
static constexpr int NQ = 438;

struct U256 {
    uint64_t w[4] = {0, 0, 0, 0};
    inline void set(int b) { w[b >> 6] |= (1ULL << (b & 63)); }
    inline bool test(int b) const { return (w[b >> 6] >> (b & 63)) & 1ULL; }
    inline int popcnt() const {
        return __builtin_popcountll(w[0]) + __builtin_popcountll(w[1]) +
               __builtin_popcountll(w[2]) + __builtin_popcountll(w[3]);
    }
    inline bool is_zero() const { return (w[0] | w[1] | w[2] | w[3]) == 0ULL; }
    inline int lsb() const {
        for (int i = 0; i < 4; ++i)
            if (w[i]) return (i << 6) + __builtin_ctzll(w[i]);
        return -1;
    }
    inline U256 operator^(const U256& o) const {
        return {{w[0] ^ o.w[0], w[1] ^ o.w[1], w[2] ^ o.w[2], w[3] ^ o.w[3]}};
    }
    inline U256& operator^=(const U256& o) {
        w[0] ^= o.w[0]; w[1] ^= o.w[1]; w[2] ^= o.w[2]; w[3] ^= o.w[3];
        return *this;
    }
};

struct U512 {
    uint64_t w[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    inline void set(int b) { w[b >> 6] |= (1ULL << (b & 63)); }
    inline bool is_zero() const {
        uint64_t acc = 0;
        for (int i = 0; i < 8; ++i) acc |= w[i];
        return acc == 0ULL;
    }
    inline int lsb() const {
        for (int i = 0; i < 8; ++i)
            if (w[i]) return (i << 6) + __builtin_ctzll(w[i]);
        return -1;
    }
    inline U512& operator^=(const U512& o) {
        for (int i = 0; i < 8; ++i) w[i] ^= o.w[i];
        return *this;
    }
};

struct Block73 {
    uint64_t lo = 0, hi = 0;
    inline int popcnt() const { return __builtin_popcountll(lo) + __builtin_popcountll(hi); }
    inline Block73 operator^(const Block73& o) const { return {lo ^ o.lo, hi ^ o.hi}; }
};

static inline Block73 extract_block73(const U256& v, int coset) {
    if (coset == 0) return {v.w[0], v.w[1] & 0x1FFULL};
    if (coset == 1) return {(v.w[1] >> 9) | (v.w[2] << 55), (v.w[2] >> 9) & 0x1FFULL};
    return {(v.w[2] >> 18) | (v.w[3] << 46), (v.w[3] >> 18) & 0x1FFULL};
}

static inline U256 insert_block73(const Block73& b0, const Block73& b1, const Block73& b2) {
    U256 out{};
    out.w[0] = b0.lo;
    out.w[1] = (b0.hi & 0x1FFULL) | (b1.lo << 9);
    out.w[2] = (b1.lo >> 55) | ((b1.hi & 0x1FFULL) << 9) | (b2.lo << 18);
    out.w[3] = (b2.lo >> 46) | ((b2.hi & 0x1FFULL) << 18);
    return out;
}

static inline U512 concat_lr(const U256& eL, const U256& eR, bool flip_lr) {
    const U256& first = flip_lr ? eR : eL;
    const U256& second = flip_lr ? eL : eR;
    U512 out{};
    out.w[0] = first.w[0]; out.w[1] = first.w[1]; out.w[2] = first.w[2];
    out.w[3] = first.w[3] | (second.w[0] << 27);
    out.w[4] = (second.w[0] >> 37) | (second.w[1] << 27);
    out.w[5] = (second.w[1] >> 37) | (second.w[2] << 27);
    out.w[6] = (second.w[2] >> 37) | (second.w[3] << 27);
    out.w[7] = (second.w[3] >> 37);
    return out;
}

struct Group219 {
    int mul[M][M];
    int inv[M];
    Group219() {
        int rp[3] = {1, 8, 64};
        for (int v1 = 0; v1 < 3; ++v1)
            for (int u1 = 0; u1 < 73; ++u1) {
                int a = v1 * 73 + u1;
                for (int v2 = 0; v2 < 3; ++v2)
                    for (int u2 = 0; u2 < 73; ++u2) {
                        int b = v2 * 73 + u2;
                        mul[a][b] = ((v1 + v2) % 3) * 73 + ((u1 + u2 * rp[v1]) % 73);
                    }
            }
        for (int a = 0; a < M; ++a)
            for (int b = 0; b < M; ++b)
                if (mul[a][b] == 0) inv[a] = b;
    }
};

struct LinearMap219 {
    int rank = 0, corank = 0;
    std::array<U256, M> piv_row{}, piv_rhs{};
    std::array<int, M> piv_at{};
    std::vector<U256> ker_basis, coker_basis;

    void build(const std::array<U256, M>& rows) {
        piv_at.fill(-1);
        std::array<U256, M> mat = rows, rhs{};
        for (int i = 0; i < M; ++i) rhs[i].set(i);
        for (int r = 0; r < M; ++r) {
            U256 v = mat[r], rh = rhs[r];
            for (int c = 0; c < M; ++c)
                if (piv_at[c] >= 0 && v.test(c)) { v ^= piv_row[c]; rh ^= piv_rhs[c]; }
            int p = v.lsb();
            if (p >= 0) {
                for (int c = 0; c < M; ++c)
                    if (piv_at[c] >= 0 && piv_row[c].test(p)) { piv_row[c] ^= v; piv_rhs[c] ^= rh; }
                piv_at[p] = r; piv_row[p] = v; piv_rhs[p] = rh;
            } else {
                coker_basis.push_back(rh);
            }
        }
        rank = M - static_cast<int>(coker_basis.size());
        corank = static_cast<int>(coker_basis.size());
        for (int fc = 0; fc < M; ++fc) {
            if (piv_at[fc] < 0) {
                U256 kv{}; kv.set(fc);
                for (int pc = 0; pc < M; ++pc)
                    if (piv_at[pc] >= 0 && piv_row[pc].test(fc)) kv.set(pc);
                ker_basis.push_back(kv);
            }
        }
    }

    inline U256 solve_particular(const U256& y) const {
        U256 x{};
        for (int pc = 0; pc < M; ++pc) {
            if (piv_at[pc] >= 0) {
                int p = (__builtin_popcountll(piv_rhs[pc].w[0] & y.w[0]) +
                         __builtin_popcountll(piv_rhs[pc].w[1] & y.w[1]) +
                         __builtin_popcountll(piv_rhs[pc].w[2] & y.w[2]) +
                         __builtin_popcountll(piv_rhs[pc].w[3] & y.w[3])) & 1;
                if (p) x.set(pc);
            }
        }
        return x;
    }
};

struct StabChecker {
    std::array<U512, NQ> piv{};
    std::array<bool, NQ> has{};
    void build(const std::array<U512, M>& rows) {
        has.fill(false);
        for (int i = 0; i < M; ++i) {
            U512 v = rows[i];
            while (!v.is_zero()) {
                int p = v.lsb();
                if (has[p]) v ^= piv[p];
                else { has[p] = true; piv[p] = v; break; }
            }
        }
    }
    inline bool is_nontrivial(U512 v) const {
        while (!v.is_zero()) {
            int p = v.lsb();
            if (has[p]) v ^= piv[p];
            else return true;
        }
        return false;
    }
};

static inline int parity256(const U256& a, const U256& b) {
    return (__builtin_popcountll(a.w[0] & b.w[0]) + __builtin_popcountll(a.w[1] & b.w[1]) +
            __builtin_popcountll(a.w[2] & b.w[2]) + __builtin_popcountll(a.w[3] & b.w[3])) & 1;
}

static inline U256 apply_rows(const std::array<U256, M>& rows, const U256& x) {
    U256 y{};
    for (int r = 0; r < M; ++r)
        if (parity256(rows[r], x)) y.set(r);
    return y;
}

static std::vector<U256> extract_independent_coker_on_cols(
    const std::vector<U256>& coker, const std::array<U256, M>& LA_cols
) {
    std::array<U256, M> piv{};
    std::array<bool, M> has{};
    has.fill(false);
    std::vector<U256> indep;
    for (const auto& ck : coker) {
        U256 row{};
        for (int j = 0; j < M; ++j)
            if (parity256(ck, LA_cols[j])) row.set(j);
        U256 v = row;
        while (!v.is_zero()) {
            int p = v.lsb();
            if (has[p]) v ^= piv[p];
            else { has[p] = true; piv[p] = v; indep.push_back(row); break; }
        }
    }
    return indep;
}

struct InfoSet10 {
    std::array<int, 10> cols{};
    std::array<U256, 1024> table{};
    std::array<uint16_t, M> proj_solR{};
};

static std::vector<InfoSet10> build_disjoint_infosets_10(
    const std::vector<U256>& ker_LA, const std::array<U256, M>& solR, int target_m
) {
    if (static_cast<int>(ker_LA.size()) != 10) {
        std::fprintf(stderr, "Expected corank(LA)==10, got %zu\n", ker_LA.size());
        std::exit(2);
    }
    std::vector<int> avail(M);
    for (int i = 0; i < M; ++i) avail[i] = i;
    std::mt19937 rng(202617);
    std::vector<InfoSet10> sets;
    for (int s = 0; s < target_m; ++s) {
        std::shuffle(avail.begin(), avail.end(), rng);
        std::array<int, 10> chosen{};
        std::array<uint16_t, 10> basis_row{};
        int found = 0;
        std::vector<bool> used(M, false);
        for (int col : avail) {
            uint16_t cv = 0;
            for (int r = 0; r < 10; ++r) if (ker_LA[r].test(col)) cv |= (1u << r);
            uint16_t v = cv;
            for (int k = 0; k < found; ++k) {
                int p = __builtin_ctz(basis_row[k]);
                if ((v >> p) & 1u) v ^= basis_row[k];
            }
            if (v != 0) {
                chosen[found] = col; basis_row[found] = v; used[col] = true;
                if (++found == 10) break;
            }
        }
        if (found < 10) break;
        std::vector<int> next_avail;
        next_avail.reserve(avail.size() - 10);
        for (int c : avail) if (!used[c]) next_avail.push_back(c);
        avail.swap(next_avail);

        std::array<uint16_t, 10> ml{}, mr{};
        for (int r = 0; r < 10; ++r) {
            uint16_t bits = 0;
            for (int j = 0; j < 10; ++j) if (ker_LA[r].test(chosen[j])) bits |= (1u << j);
            ml[r] = bits; mr[r] = static_cast<uint16_t>(1u << r);
        }
        for (int c = 0; c < 10; ++c) {
            int piv = -1;
            for (int r = c; r < 10; ++r) if ((ml[r] >> c) & 1u) { piv = r; break; }
            std::swap(ml[c], ml[piv]); std::swap(mr[c], mr[piv]);
            for (int r = 0; r < 10; ++r)
                if (r != c && ((ml[r] >> c) & 1u)) { ml[r] ^= ml[c]; mr[r] ^= mr[c]; }
        }
        std::array<U256, 10> uk{};
        for (int j = 0; j < 10; ++j) {
            U256 kv{};
            for (int r = 0; r < 10; ++r) if ((mr[j] >> r) & 1u) kv ^= ker_LA[r];
            uk[j] = kv;
        }
        InfoSet10 iset;
        iset.cols = chosen;
        iset.table[0] = U256{};
        for (int mask = 1; mask < 1024; ++mask) {
            int b = __builtin_ctz(mask);
            iset.table[mask] = iset.table[mask ^ (1 << b)] ^ uk[b];
        }
        for (int col = 0; col < M; ++col) {
            uint16_t pm = 0;
            for (int j = 0; j < 10; ++j) if (solR[col].test(chosen[j])) pm |= (1u << j);
            iset.proj_solR[col] = pm;
        }
        sets.push_back(iset);
    }
    return sets;
}

// Compute exact 26-row left-annihilator U_r (26 x 36) of ker(L(A)) restricted to 36-row block B_r!
struct PuncturedBlock36 {
    std::array<int, 36> rows{};
    std::array<uint32_t, M> col_Fr{};   // 26-bit syndrome of solR[col]|_{B_r} under U_r
    std::array<uint32_t, 37> targets{}; // target[0]=0, target[1+b] = col b of U_r (26 bits)
};

static PuncturedBlock36 build_punctured_block36(
    const std::vector<U256>& ker_LA, const std::array<U256, M>& solR, int r_idx
) {
    PuncturedBlock36 pb;
    for (int b = 0; b < 36; ++b) pb.rows[b] = r_idx * 36 + b;
    // Build 10 rows of 36 bits: K_r[i] bit b = ker_LA[i].test(rows[b])
    std::array<uint64_t, 36> piv_row{};
    std::array<int, 36> piv_at{};
    piv_at.fill(-1);
    for (int i = 0; i < static_cast<int>(ker_LA.size()); ++i) {
        uint64_t v = 0;
        for (int b = 0; b < 36; ++b)
            if (ker_LA[i].test(pb.rows[b])) v |= (1ULL << b);
        for (int c = 0; c < 36; ++c)
            if (piv_at[c] >= 0 && ((v >> c) & 1ULL)) v ^= piv_row[c];
        if (v) {
            int p = __builtin_ctzll(v);
            for (int c = 0; c < 36; ++c)
                if (piv_at[c] >= 0 && ((piv_row[c] >> p) & 1ULL)) piv_row[c] ^= v;
            piv_at[p] = i;
            piv_row[p] = v;
        }
    }
    // Free columns of K_r give basis of U_r (right-nullspace of K_r = left-annihilator of K_r^T)!
    std::vector<uint64_t> U_rows;
    for (int fc = 0; fc < 36; ++fc) {
        if (piv_at[fc] < 0) {
            uint64_t uv = (1ULL << fc);
            for (int pc = 0; pc < 36; ++pc)
                if (piv_at[pc] >= 0 && ((piv_row[pc] >> fc) & 1ULL)) uv |= (1ULL << pc);
            // Sanity check: <uv, K_r[i]> == 0 for every i!
            for (int i = 0; i < static_cast<int>(ker_LA.size()); ++i) {
                uint64_t kv = 0;
                for (int b = 0; b < 36; ++b) if (ker_LA[i].test(pb.rows[b])) kv |= (1ULL << b);
                if (__builtin_popcountll(uv & kv) & 1) {
                    std::fprintf(stderr, "FATAL: U_r failed orthogonality!\n");
                    std::exit(4);
                }
            }
            U_rows.push_back(uv);
        }
    }
    if (U_rows.size() < 26) {
        std::fprintf(stderr, "FATAL: U_r dim=%zu < 26!\n", U_rows.size());
        std::exit(4);
    }
    // Use exact 26 independent rows of U_r!
    pb.targets[0] = 0u;
    for (int b = 0; b < 36; ++b) {
        uint32_t col_mask = 0u;
        for (int j = 0; j < 26; ++j)
            if ((U_rows[j] >> b) & 1ULL) col_mask |= (1u << j);
        pb.targets[1 + b] = col_mask;
    }
    for (int c = 0; c < M; ++c) {
        uint64_t sr = 0;
        for (int b = 0; b < 36; ++b)
            if (solR[c].test(pb.rows[b])) sr |= (1ULL << b);
        uint32_t syn = 0u;
        for (int j = 0; j < 26; ++j)
            if (__builtin_popcountll(U_rows[j] & sr) & 1) syn |= (1u << j);
        pb.col_Fr[c] = syn;
    }
    return pb;
}

struct LeftTuple4 { uint8_t a0, i1, i2, i3; };

// Safe cyclic-gap anchored Left4 tuples: 100% sound for ANY total weight >= 4!
static std::vector<LeftTuple4> build_safe_left4() {
    const int anchors[3] = {0, 73, 146};
    std::vector<LeftTuple4> out;
    out.reserve(2700000);
    for (int ai = 0; ai < 3; ++ai) {
        const int a0 = anchors[ai];
        const int c_end = a0 + 73;
        for (int i1 = a0 + 1; i1 < M - 2; ++i1) {
            const bool i1_in = (i1 < c_end);
            const int g0 = i1_in ? (i1 - a0) : 73;
            if (i1_in && g0 > 36) continue;
            for (int i2 = i1 + 1; i2 < M - 1; ++i2) {
                const bool i2_in = (i2 < c_end);
                if (i2_in && (i2 - i1) < g0) continue;
                if (i1_in && !i2_in && (c_end - i1) < g0) continue;
                for (int i3 = i2 + 1; i3 < M; ++i3) {
                    const bool i3_in = (i3 < c_end);
                    if (i3_in && (i3 - i2) < g0) continue;
                    if (i2_in && !i3_in && (c_end - i2) < g0) continue;
                    out.push_back({static_cast<uint8_t>(a0), static_cast<uint8_t>(i1),
                                   static_cast<uint8_t>(i2), static_cast<uint8_t>(i3)});
                }
            }
        }
    }
    return out;
}

struct SectorResult {
    bool found_witness = false;
    int witness_wt = 999, witness_wL = -1, witness_wR = -1;
    int min_kerL = 999, min_kerR = 999, num_isets = 0;
    uint64_t survA = 0, w6_B1 = 0, surv_B2 = 0;
    double tA = 0.0, tB1 = 0.0, tB2 = 0.0, total = 0.0;
};

// mode: 0 = FULL (A + B1 + B2), 1 = B1 only, 2 = B2 only (w_R = 8 positive non-vacuity test!)
static SectorResult certify_sector_d20(
    const char* tag,
    const std::array<U256, M>& LA_rows,
    const std::array<U256, M>& RB_rows,
    const std::array<U512, M>& H_stab,
    bool flip_lr,
    int W_max,
    int mode = 0
) {
    auto t0 = std::chrono::steady_clock::now();
    SectorResult res;
    StabChecker stab; stab.build(H_stab);
    LinearMap219 mapL, mapR;
    mapL.build(LA_rows); mapR.build(RB_rows);

    std::array<U256, M> LA_cols{}, RB_cols{};
    for (int r = 0; r < M; ++r)
        for (int c = 0; c < M; ++c) {
            if (LA_rows[r].test(c)) LA_cols[c].set(r);
            if (RB_rows[r].test(c)) RB_cols[c].set(r);
        }

    // Exact ker(LA) & ker(RB) block decomposition
    std::vector<U256> all_kerL(1 << mapL.corank);
    all_kerL[0] = U256{};
    for (int mask = 1; mask < (1 << mapL.corank); ++mask) {
        int b = __builtin_ctz(mask);
        all_kerL[mask] = all_kerL[mask ^ (1 << b)] ^ mapL.ker_basis[b];
        int w = all_kerL[mask].popcnt();
        if (w < res.min_kerL) res.min_kerL = w;
        if (mode == 0 && w <= W_max && stab.is_nontrivial(concat_lr(all_kerL[mask], U256{}, flip_lr))) {
            res.found_witness = true; res.witness_wt = w; res.witness_wL = w; res.witness_wR = 0;
        }
    }
    std::array<std::vector<Block73>, 3> kerR_blk, kerR_b;
    for (const auto& kv : mapR.ker_basis)
        for (int v = 0; v < 3; ++v) {
            Block73 b = extract_block73(kv, v);
            if (b.lo | b.hi) { kerR_b[v].push_back(b); break; }
        }
    for (int v = 0; v < 3; ++v) {
        int d = static_cast<int>(kerR_b[v].size());
        kerR_blk[v].resize(1 << d);
        kerR_blk[v][0] = {0, 0};
        for (int mask = 1; mask < (1 << d); ++mask) {
            int b = __builtin_ctz(mask);
            kerR_blk[v][mask] = kerR_blk[v][mask ^ (1 << b)] ^ kerR_b[v][b];
            int w = kerR_blk[v][mask].popcnt();
            if (w < res.min_kerR) res.min_kerR = w;
            if (mode == 0 && w <= W_max) {
                Block73 z{0, 0};
                U256 er = (v == 0) ? insert_block73(kerR_blk[0][mask], z, z)
                        : (v == 1) ? insert_block73(z, kerR_blk[1][mask], z)
                                   : insert_block73(z, z, kerR_blk[2][mask]);
                if (stab.is_nontrivial(concat_lr(U256{}, er, flip_lr))) {
                    res.found_witness = true; res.witness_wt = w; res.witness_wL = 0; res.witness_wR = w;
                }
            }
        }
    }

    auto coker_L_rows = extract_independent_coker_on_cols(mapR.coker_basis, LA_cols);
    const int eff_bits = static_cast<int>(coker_L_rows.size());
    std::array<uint32_t, M> col_cokerL{};
    for (int c = 0; c < M; ++c) {
        uint32_t m = 0;
        for (int b = 0; b < eff_bits; ++b) if (coker_L_rows[b].test(c)) m |= (1u << b);
        col_cokerL[c] = m;
    }

    std::array<std::array<Block73, M>, 3> solL_blk{};
    std::array<U256, M> solR{};
    for (int c = 0; c < M; ++c) {
        U256 er0 = mapR.solve_particular(LA_cols[c]);
        for (int v = 0; v < 3; ++v) solL_blk[v][c] = extract_block73(er0, v);
        solR[c] = mapL.solve_particular(RB_cols[c]);
    }

    const int need_isets = std::max(12, W_max - 1);
    auto isets = build_disjoint_infosets_10(mapL.ker_basis, solR, need_isets);
    res.num_isets = static_cast<int>(isets.size());
    if (res.num_isets < need_isets) {
        std::fprintf(stderr, "ERROR: found only %d/%d disjoint info sets!\n", res.num_isets, need_isets);
        std::exit(3);
    }

    auto left4 = build_safe_left4();
    const int anchors[3] = {0, 73, 146};

    auto check_eL_survivor = [&](const int* idx_arr, int wL) -> void {
        const int max_wR = W_max - wL;
        if (max_wR < 0) return;
        Block73 b0{0, 0}, b1{0, 0}, b2{0, 0};
        for (int i = 0; i < wL; ++i) {
            int c = idx_arr[i];
            b0 = b0 ^ solL_blk[0][c]; b1 = b1 ^ solL_blk[1][c]; b2 = b2 ^ solL_blk[2][c];
        }
        int min0 = 999;
        for (const auto& kv : kerR_blk[0]) { int w = (b0 ^ kv).popcnt(); if (w < min0) min0 = w; }
        if (min0 > max_wR) return;
        int min1 = 999;
        for (const auto& kv : kerR_blk[1]) { int w = (b1 ^ kv).popcnt(); if (w < min1) min1 = w; }
        if (min0 + min1 > max_wR) return;
        int min2 = 999;
        for (const auto& kv : kerR_blk[2]) { int w = (b2 ^ kv).popcnt(); if (w < min2) min2 = w; }
        if (min0 + min1 + min2 > max_wR) return;

        U256 eL{}; for (int i = 0; i < wL; ++i) eL.set(idx_arr[i]);
        std::vector<std::pair<int, Block73>> c0, c1, c2;
        for (const auto& kv : kerR_blk[0]) { Block73 x = b0 ^ kv; int w = x.popcnt(); if (w <= max_wR - min1 - min2) c0.push_back({w, x}); }
        for (const auto& kv : kerR_blk[1]) { Block73 x = b1 ^ kv; int w = x.popcnt(); if (w <= max_wR - min0 - min2) c1.push_back({w, x}); }
        for (const auto& kv : kerR_blk[2]) { Block73 x = b2 ^ kv; int w = x.popcnt(); if (w <= max_wR - min0 - min1) c2.push_back({w, x}); }
        for (const auto& p0 : c0)
            for (const auto& p1 : c1) {
                if (p0.first + p1.first + min2 > max_wR) continue;
                for (const auto& p2 : c2) {
                    int wR = p0.first + p1.first + p2.first;
                    if (wR > max_wR) continue;
                    U256 eR = insert_block73(p0.second, p1.second, p2.second);
                    if ((apply_rows(LA_rows, eL) ^ apply_rows(RB_rows, eR)).is_zero() &&
                        stab.is_nontrivial(concat_lr(eL, eR, flip_lr))) {
                        #pragma omp critical
                        {
                            if (wL + wR < res.witness_wt) {
                                res.found_witness = true; res.witness_wt = wL + wR;
                                res.witness_wL = wL; res.witness_wR = wR;
                            }
                        }
                        return;
                    }
                }
            }
    };

    // =========================================================================
    // BRANCH A: w_L <= max_wL_A (`W_max - 10`, covers ALL w_R >= 10 since w_R even!)
    // =========================================================================
    auto tA0 = std::chrono::steady_clock::now();
    if (mode == 0 && !res.found_witness) {
        const int max_wL_A = std::max(0, W_max - 10);
        uint64_t survA = 0;
        // w_L = 1..5
        for (int wL = 1; wL <= std::min(5, max_wL_A) && !res.found_witness; ++wL) {
            for (int ai = 0; ai < 3 && !res.found_witness; ++ai) {
                int a0 = anchors[ai];
                if (wL == 1) { if (col_cokerL[a0] == 0) { ++survA; check_eL_survivor(&a0, 1); } }
                else if (wL == 2) {
                    for (int i1 = a0 + 1; i1 < M; ++i1)
                        if ((col_cokerL[a0] ^ col_cokerL[i1]) == 0) { int a[2] = {a0, i1}; ++survA; check_eL_survivor(a, 2); }
                } else if (wL == 3) {
                    for (int i1 = a0 + 1; i1 < M; ++i1) {
                        uint32_t m1 = col_cokerL[a0] ^ col_cokerL[i1];
                        for (int i2 = i1 + 1; i2 < M; ++i2)
                            if ((m1 ^ col_cokerL[i2]) == 0) { int a[3] = {a0, i1, i2}; ++survA; check_eL_survivor(a, 3); }
                    }
                } else if (wL == 4) {
                    #pragma omp parallel for schedule(dynamic, 2) reduction(+:survA)
                    for (int i1 = a0 + 1; i1 < M; ++i1) {
                        if (res.found_witness) continue;
                        uint32_t m1 = col_cokerL[a0] ^ col_cokerL[i1];
                        for (int i2 = i1 + 1; i2 < M; ++i2) {
                            uint32_t m2 = m1 ^ col_cokerL[i2];
                            for (int i3 = i2 + 1; i3 < M; ++i3)
                                if ((m2 ^ col_cokerL[i3]) == 0) { int a[4] = {a0, i1, i2, i3}; ++survA; check_eL_survivor(a, 4); }
                        }
                    }
                } else if (wL == 5) {
                    #pragma omp parallel for schedule(dynamic, 1) reduction(+:survA)
                    for (int i1 = a0 + 1; i1 < M; ++i1) {
                        if (res.found_witness) continue;
                        uint32_t m1 = col_cokerL[a0] ^ col_cokerL[i1];
                        for (int i2 = i1 + 1; i2 < M; ++i2) {
                            uint32_t m2 = m1 ^ col_cokerL[i2];
                            for (int i3 = i2 + 1; i3 < M; ++i3) {
                                uint32_t m3 = m2 ^ col_cokerL[i3];
                                for (int i4 = i3 + 1; i4 < M; ++i4)
                                    if ((m3 ^ col_cokerL[i4]) == 0) { int a[5] = {a0, i1, i2, i3, i4}; ++survA; check_eL_survivor(a, 5); }
                            }
                        }
                    }
                }
            }
        }
        // w_L = 6 (3+3) & w_L = 7 (3+4)
        if (max_wL_A >= 6 && !res.found_witness) {
            const uint32_t NB = (1u << eff_bits);
            struct L3 { uint8_t a0, i1, i2; uint32_t syn; };
            std::vector<L3> l3; l3.reserve(80000);
            for (int ai = 0; ai < 3; ++ai) {
                int a0 = anchors[ai];
                for (int i1 = a0 + 1; i1 < M; ++i1) {
                    uint32_t m1 = col_cokerL[a0] ^ col_cokerL[i1];
                    for (int i2 = i1 + 1; i2 < M; ++i2)
                        l3.push_back({(uint8_t)a0, (uint8_t)i1, (uint8_t)i2, m1 ^ col_cokerL[i2]});
                }
            }
            std::vector<uint32_t> off(NB + 1, 0);
            for (const auto& e : l3) off[e.syn + 1]++;
            for (uint32_t b = 0; b < NB; ++b) off[b + 1] += off[b];
            std::vector<uint32_t> cur = off;
            std::vector<L3> csr(l3.size());
            for (const auto& e : l3) csr[cur[e.syn]++] = e;
            for (uint32_t b = 0; b < NB; ++b)
                std::sort(csr.begin() + off[b], csr.begin() + off[b + 1],
                          [](const L3& x, const L3& y) { return x.i2 < y.i2; });

            #pragma omp parallel for schedule(dynamic, 2) reduction(+:survA)
            for (int r0 = 3; r0 < M - 2; ++r0) {
                if (res.found_witness) continue;
                uint32_t s0 = col_cokerL[r0];
                for (int r1 = r0 + 1; r1 < M - 1; ++r1) {
                    uint32_t s1 = s0 ^ col_cokerL[r1];
                    for (int r2 = r1 + 1; r2 < M; ++r2) {
                        uint32_t s = s1 ^ col_cokerL[r2];
                        for (uint32_t p = off[s]; p < off[s + 1]; ++p) {
                            if (csr[p].i2 >= r0) break;
                            int a[6] = {csr[p].a0, csr[p].i1, csr[p].i2, r0, r1, r2};
                            ++survA; check_eL_survivor(a, 6);
                        }
                    }
                }
            }
            if (max_wL_A >= 7 && !res.found_witness) {
                #pragma omp parallel for schedule(dynamic, 1) reduction(+:survA)
                for (int r0 = 3; r0 < M - 3; ++r0) {
                    if (res.found_witness) continue;
                    uint32_t s0 = col_cokerL[r0];
                    for (int r1 = r0 + 1; r1 < M - 2; ++r1) {
                        uint32_t s1 = s0 ^ col_cokerL[r1];
                        for (int r2 = r1 + 1; r2 < M - 1; ++r2) {
                            uint32_t s2 = s1 ^ col_cokerL[r2];
                            for (int r3 = r2 + 1; r3 < M; ++r3) {
                                uint32_t s = s2 ^ col_cokerL[r3];
                                for (uint32_t p = off[s]; p < off[s + 1]; ++p) {
                                    if (csr[p].i2 >= r0) break;
                                    int a[7] = {csr[p].a0, csr[p].i1, csr[p].i2, r0, r1, r2, r3};
                                    ++survA; check_eL_survivor(a, 7);
                                }
                            }
                        }
                    }
                }
            }
        }
        // w_L = 8 (Ordered 4+4 MITM) & w_L = 9 (Ordered 4+5 MITM) sharing ONE sorted Left4 CSR table!
        if (max_wL_A >= 8 && !res.found_witness) {
            const uint32_t NB = (1u << eff_bits);
            struct L4E { uint8_t a0, i1, i2, i3; };
            std::vector<uint32_t> off(NB + 1, 0);
            for (const auto& t : left4) {
                uint32_t s = col_cokerL[t.a0] ^ col_cokerL[t.i1] ^ col_cokerL[t.i2] ^ col_cokerL[t.i3];
                off[s + 1]++;
            }
            for (uint32_t b = 0; b < NB; ++b) off[b + 1] += off[b];
            std::vector<uint32_t> cur = off;
            std::vector<L4E> csr(left4.size());
            for (const auto& t : left4) {
                uint32_t s = col_cokerL[t.a0] ^ col_cokerL[t.i1] ^ col_cokerL[t.i2] ^ col_cokerL[t.i3];
                csr[cur[s]++] = {t.a0, t.i1, t.i2, t.i3};
            }
            #pragma omp parallel for schedule(static)
            for (uint32_t b = 0; b < NB; ++b)
                std::sort(csr.begin() + off[b], csr.begin() + off[b + 1],
                          [](const L4E& x, const L4E& y) { return x.i3 < y.i3; });

            // w_L = 8 (4+4)
            #pragma omp parallel for schedule(dynamic, 1) reduction(+:survA)
            for (int r0 = 4; r0 < M - 3; ++r0) {
                if (res.found_witness) continue;
                uint32_t s0 = col_cokerL[r0];
                for (int r1 = r0 + 1; r1 < M - 2; ++r1) {
                    uint32_t s1 = s0 ^ col_cokerL[r1];
                    for (int r2 = r1 + 1; r2 < M - 1; ++r2) {
                        uint32_t s2 = s1 ^ col_cokerL[r2];
                        for (int r3 = r2 + 1; r3 < M; ++r3) {
                            uint32_t s = s2 ^ col_cokerL[r3];
                            for (uint32_t p = off[s]; p < off[s + 1]; ++p) {
                                if (csr[p].i3 >= r0) break;
                                int a[8] = {csr[p].a0, csr[p].i1, csr[p].i2, csr[p].i3, r0, r1, r2, r3};
                                ++survA; check_eL_survivor(a, 8);
                            }
                        }
                    }
                }
            }
            // w_L = 9 (Ordered 4+5 MITM!)
            if (max_wL_A >= 9 && !res.found_witness) {
                #pragma omp parallel for schedule(dynamic, 1) reduction(+:survA)
                for (int r0 = 4; r0 < M - 4; ++r0) {
                    if (res.found_witness) continue;
                    uint32_t s0 = col_cokerL[r0];
                    for (int r1 = r0 + 1; r1 < M - 3; ++r1) {
                        uint32_t s1 = s0 ^ col_cokerL[r1];
                        for (int r2 = r1 + 1; r2 < M - 2; ++r2) {
                            uint32_t s2 = s1 ^ col_cokerL[r2];
                            for (int r3 = r2 + 1; r3 < M - 1; ++r3) {
                                uint32_t s3 = s2 ^ col_cokerL[r3];
                                for (int r4 = r3 + 1; r4 < M; ++r4) {
                                    uint32_t s = s3 ^ col_cokerL[r4];
                                    for (uint32_t p = off[s]; p < off[s + 1]; ++p) {
                                        if (csr[p].i3 >= r0) break;
                                        int a[9] = {csr[p].a0, csr[p].i1, csr[p].i2, csr[p].i3, r0, r1, r2, r3, r4};
                                        ++survA; check_eL_survivor(a, 9);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        res.survA = survA;
    }
    res.tA = std::chrono::duration<double>(std::chrono::steady_clock::now() - tA0).count();

    // =========================================================================
    // BRANCH B1: w_R in {2, 4, 6} via 18 Disjoint Rank-10 Info Sets (Proof #17)
    // =========================================================================
    auto tB10 = std::chrono::steady_clock::now();
    if ((mode == 0 || mode == 1) && !res.found_witness) {
        auto check_eR = [&](const U256& eL0, const int* cols_r, int wR) -> void {
            const int max_wL = W_max - wR;
            if (max_wL < 0) return;
            const int m_use = max_wL + 1;
            for (int j = 0; j < m_use; ++j) {
                uint16_t sm = 0;
                const auto& pr = isets[j].proj_solR;
                for (int k = 0; k < wR; ++k) sm ^= pr[cols_r[k]];
                const U256& kv = isets[j].table[sm];
                int w0 = __builtin_popcountll(eL0.w[0] ^ kv.w[0]);
                if (w0 > max_wL) continue;
                int wL = w0 + __builtin_popcountll(eL0.w[1] ^ kv.w[1]) +
                         __builtin_popcountll(eL0.w[2] ^ kv.w[2]) +
                         __builtin_popcountll(eL0.w[3] ^ kv.w[3]);
                if (wL <= max_wL) {
                    U256 eL = eL0 ^ kv;
                    U256 eR{}; for (int k = 0; k < wR; ++k) eR.set(cols_r[k]);
                    if ((apply_rows(LA_rows, eL) ^ apply_rows(RB_rows, eR)).is_zero() &&
                        stab.is_nontrivial(concat_lr(eL, eR, flip_lr))) {
                        #pragma omp critical
                        {
                            if (wL + wR < res.witness_wt) {
                                res.found_witness = true; res.witness_wt = wL + wR;
                                res.witness_wL = wL; res.witness_wR = wR;
                            }
                        }
                        return;
                    }
                }
            }
        };
        if (W_max >= 2) {
            for (int ai = 0; ai < 3; ++ai) {
                int a0 = anchors[ai];
                for (int i1 = a0 + 1; i1 < M; ++i1) {
                    int a[2] = {a0, i1}; check_eR(solR[a0] ^ solR[i1], a, 2);
                }
            }
        }
        if (W_max >= 4 && !res.found_witness) {
            for (int ai = 0; ai < 3 && !res.found_witness; ++ai) {
                int a0 = anchors[ai];
                #pragma omp parallel for schedule(dynamic, 2)
                for (int i1 = a0 + 1; i1 < M - 2; ++i1) {
                    if (res.found_witness) continue;
                    U256 s1 = solR[a0] ^ solR[i1];
                    for (int i2 = i1 + 1; i2 < M - 1; ++i2) {
                        U256 s2 = s1 ^ solR[i2];
                        for (int i3 = i2 + 1; i3 < M; ++i3) {
                            int a[4] = {a0, i1, i2, i3}; check_eR(s2 ^ solR[i3], a, 4);
                        }
                    }
                }
            }
        }
        if (W_max >= 6 && !res.found_witness) {
            uint64_t w6_cnt = 0;
            const int max_wL6 = W_max - 6;
            const int m_use6 = max_wL6 + 1;
            for (int ai = 0; ai < 3 && !res.found_witness; ++ai) {
                const int a0 = anchors[ai], c_end = a0 + 73;
                #pragma omp parallel for schedule(dynamic, 1) reduction(+:w6_cnt)
                for (int i1 = a0 + 1; i1 < M - 4; ++i1) {
                    if (res.found_witness) continue;
                    const bool i1_in = (i1 < c_end);
                    const int g0 = i1_in ? (i1 - a0) : 73;
                    if (i1_in && g0 > 36) continue;
                    const U256 s1 = solR[a0] ^ solR[i1];
                    uint16_t p1[24];
                    for (int j = 0; j < m_use6; ++j) p1[j] = isets[j].proj_solR[a0] ^ isets[j].proj_solR[i1];
                    for (int i2 = i1 + 1; i2 < M - 3; ++i2) {
                        const bool i2_in = (i2 < c_end);
                        if (i2_in && (i2 - i1) < g0) continue;
                        if (i1_in && !i2_in && (c_end - i1) < g0) continue;
                        const U256 s2 = s1 ^ solR[i2];
                        uint16_t p2[24];
                        for (int j = 0; j < m_use6; ++j) p2[j] = p1[j] ^ isets[j].proj_solR[i2];
                        for (int i3 = i2 + 1; i3 < M - 2; ++i3) {
                            const bool i3_in = (i3 < c_end);
                            if (i3_in && (i3 - i2) < g0) continue;
                            if (i2_in && !i3_in && (c_end - i2) < g0) continue;
                            const U256 s3 = s2 ^ solR[i3];
                            uint16_t p3[24];
                            for (int j = 0; j < m_use6; ++j) p3[j] = p2[j] ^ isets[j].proj_solR[i3];
                            for (int i4 = i3 + 1; i4 < M - 1; ++i4) {
                                const bool i4_in = (i4 < c_end);
                                if (i4_in && (i4 - i3) < g0) continue;
                                if (i3_in && !i4_in && (c_end - i3) < g0) continue;
                                const U256 s4 = s3 ^ solR[i4];
                                uint16_t p4[24];
                                for (int j = 0; j < m_use6; ++j) p4[j] = p3[j] ^ isets[j].proj_solR[i4];
                                const uint64_t s4_w0 = s4.w[0];
                                for (int i5 = i4 + 1; i5 < M; ++i5) {
                                    const bool i5_in = (i5 < c_end);
                                    if (i5_in) { if ((i5 - i4) < g0 || (c_end - i5) < g0) continue; }
                                    else if (i4_in && (c_end - i4) < g0) continue;
                                    ++w6_cnt;
                                    const uint64_t e0 = s4_w0 ^ solR[i5].w[0];
                                    for (int j = 0; j < m_use6; ++j) {
                                        const uint16_t sm = p4[j] ^ isets[j].proj_solR[i5];
                                        const U256& kv = isets[j].table[sm];
                                        const int w0 = __builtin_popcountll(e0 ^ kv.w[0]);
                                        if (w0 <= max_wL6) {
                                            const U256 eL0 = s4 ^ solR[i5];
                                            const int wL = w0 + __builtin_popcountll(eL0.w[1] ^ kv.w[1]) +
                                                           __builtin_popcountll(eL0.w[2] ^ kv.w[2]) +
                                                           __builtin_popcountll(eL0.w[3] ^ kv.w[3]);
                                            if (wL <= max_wL6) {
                                                U256 eL = eL0 ^ kv;
                                                U256 eR{}; eR.set(a0); eR.set(i1); eR.set(i2); eR.set(i3); eR.set(i4); eR.set(i5);
                                                if ((apply_rows(LA_rows, eL) ^ apply_rows(RB_rows, eR)).is_zero() &&
                                                    stab.is_nontrivial(concat_lr(eL, eR, flip_lr))) {
                                                    #pragma omp critical
                                                    {
                                                        if (wL + 6 < res.witness_wt) {
                                                            res.found_witness = true; res.witness_wt = wL + 6;
                                                            res.witness_wL = wL; res.witness_wR = 6;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            res.w6_B1 = w6_cnt;
        }
    }
    res.tB1 = std::chrono::duration<double>(std::chrono::steady_clock::now() - tB10).count();

    // =========================================================================
    // BRANCH B2: w_R = 8, w_L <= W_max - 8 (<= 11) via CARBON'S 6-BLOCK PUNCTURED
    // LEFT-NULLSPACE 4+4 MITM (1,813,753x exact filter ON e_R!)
    // =========================================================================
    auto tB20 = std::chrono::steady_clock::now();
    if ((mode == 0 || mode == 2) && W_max >= 8 && !res.found_witness) {
        const int max_wL8 = W_max - 8;
        if (max_wL8 > 11) {
            std::fprintf(stderr, "Branch B2 6-block t=1 requires W_max <= 19 (got max_wL8=%d)!\n", max_wL8);
            std::exit(5);
        }
        const int m_use8 = max_wL8 + 1; // <= 12 disjoint rank-10 info sets!
        static constexpr uint32_t BBITS = 22;
        static constexpr uint32_t NB = (1u << BBITS);
        static constexpr uint32_t BMASK = NB - 1u;
        struct ShiftedEntry {
            uint32_t tag_i3; // bits [11..8] = upper 4 bits of 26-bit syn, bits [7..0] = i3
            uint32_t lidx;   // index into left4
        };
        uint64_t survB2 = 0;

        // Allocate reusable 22-bit CSR buffers once across all 6 blocks (~770 MB peak)
        std::vector<uint32_t> off(NB + 1, 0);
        std::vector<ShiftedEntry> csr(left4.size() * 37);

        for (int blk = 0; blk < 6 && !res.found_witness; ++blk) {
            auto pb = build_punctured_block36(mapL.ker_basis, solR, blk);
            std::fill(off.begin(), off.end(), 0u);

            // Count shifted entries per 22-bit bucket (parallel per-thread? Fast sequential histogram in ~0.3s!)
            const size_t nL = left4.size();
            for (size_t li = 0; li < nL; ++li) {
                const auto& t = left4[li];
                const uint32_t ls = pb.col_Fr[t.a0] ^ pb.col_Fr[t.i1] ^ pb.col_Fr[t.i2] ^ pb.col_Fr[t.i3];
                for (int sh = 0; sh < 37; ++sh) {
                    const uint32_t key = ls ^ pb.targets[sh];
                    off[(key & BMASK) + 1]++;
                }
            }
            for (uint32_t b = 0; b < NB; ++b) off[b + 1] += off[b];
            std::vector<uint32_t> cur = off;
            for (size_t li = 0; li < nL; ++li) {
                const auto& t = left4[li];
                const uint32_t ls = pb.col_Fr[t.a0] ^ pb.col_Fr[t.i1] ^ pb.col_Fr[t.i2] ^ pb.col_Fr[t.i3];
                const uint32_t i3 = t.i3;
                const uint32_t uli = static_cast<uint32_t>(li);
                for (int sh = 0; sh < 37; ++sh) {
                    const uint32_t key = ls ^ pb.targets[sh];
                    const uint32_t bkt = key & BMASK;
                    csr[cur[bkt]++] = {((key >> BBITS) << 8) | i3, uli};
                }
            }

            // Stream all 91.9M Right4 tuples (r0 < r1 < r2 < r3) in parallel across 4 idle E-cores!
            #pragma omp parallel for schedule(dynamic, 1) reduction(+:survB2)
            for (int r0 = 4; r0 < M - 3; ++r0) {
                if (res.found_witness) continue;
                const uint32_t f0 = pb.col_Fr[r0];
                for (int r1 = r0 + 1; r1 < M - 2; ++r1) {
                    const uint32_t f1 = f0 ^ pb.col_Fr[r1];
                    for (int r2 = r1 + 1; r2 < M - 1; ++r2) {
                        const uint32_t f2 = f1 ^ pb.col_Fr[r2];
                        for (int r3 = r2 + 1; r3 < M; ++r3) {
                            const uint32_t key = f2 ^ pb.col_Fr[r3];
                            const uint32_t bkt = key & BMASK;
                            const uint32_t hi4 = (key >> BBITS);
                            for (uint32_t p = off[bkt]; p < off[bkt + 1]; ++p) {
                                const uint32_t ti = csr[p].tag_i3;
                                if ((ti >> 8) == hi4 && static_cast<int>(ti & 0xFFu) < r0) {
                                    ++survB2;
                                    const auto& lt = left4[csr[p].lidx];
                                    const U256 eL0 = solR[lt.a0] ^ solR[lt.i1] ^ solR[lt.i2] ^ solR[lt.i3] ^
                                                     solR[r0] ^ solR[r1] ^ solR[r2] ^ solR[r3];
                                    for (int j = 0; j < m_use8; ++j) {
                                        const auto& pr = isets[j].proj_solR;
                                        const uint16_t sm = pr[lt.a0] ^ pr[lt.i1] ^ pr[lt.i2] ^ pr[lt.i3] ^
                                                            pr[r0] ^ pr[r1] ^ pr[r2] ^ pr[r3];
                                        const U256& kv = isets[j].table[sm];
                                        const int w0 = __builtin_popcountll(eL0.w[0] ^ kv.w[0]);
                                        if (w0 <= max_wL8) {
                                            const int wL = w0 + __builtin_popcountll(eL0.w[1] ^ kv.w[1]) +
                                                           __builtin_popcountll(eL0.w[2] ^ kv.w[2]) +
                                                           __builtin_popcountll(eL0.w[3] ^ kv.w[3]);
                                            if (wL <= max_wL8) {
                                                U256 eL = eL0 ^ kv;
                                                U256 eR{};
                                                eR.set(lt.a0); eR.set(lt.i1); eR.set(lt.i2); eR.set(lt.i3);
                                                eR.set(r0); eR.set(r1); eR.set(r2); eR.set(r3);
                                                if ((apply_rows(LA_rows, eL) ^ apply_rows(RB_rows, eR)).is_zero() &&
                                                    stab.is_nontrivial(concat_lr(eL, eR, flip_lr))) {
                                                    #pragma omp critical
                                                    {
                                                        if (wL + 8 < res.witness_wt) {
                                                            res.found_witness = true;
                                                            res.witness_wt = wL + 8;
                                                            res.witness_wL = wL;
                                                            res.witness_wR = 8;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        res.surv_B2 = survB2;
    }
    res.tB2 = std::chrono::duration<double>(std::chrono::steady_clock::now() - tB20).count();
    res.total = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();

    std::printf(
        "[%s] W_max=%d mode=%d found=%s wt=%d split=(%d,%d) min_kerL=%d min_kerR=%d isets=%d "
        "A=(surv:%llu, %.2fs) B1=(w6:%llu, %.2fs) B2=(surv:%llu, %.2fs) wall=%.2fs\n",
        tag, W_max, mode, res.found_witness ? "WITNESS" : "NONE_CERTIFIED",
        res.witness_wt, res.witness_wL, res.witness_wR, res.min_kerL, res.min_kerR, res.num_isets,
        (unsigned long long)res.survA, res.tA,
        (unsigned long long)res.w6_B1, res.tB1,
        (unsigned long long)res.surv_B2, res.tB2, res.total
    );
    return res;
}

int main(int argc, char** argv) {
    omp_set_num_threads(4);
    int W_max = 19; // default certifies EXACT d_Z >= 20 AND d_X >= 20!
    std::array<int, 4> sa = {0, 4, 127, 184};
    int mode = 0; // 0 = FULL, 1 = B1 only, 2 = B2 only (6-block punctured w_R=8 non-vacuity!)
    if (argc >= 2) W_max = std::atoi(argv[1]);
    if (argc >= 6) sa = {std::atoi(argv[2]), std::atoi(argv[3]), std::atoi(argv[4]), std::atoi(argv[5])};
    if (argc >= 7) mode = std::atoi(argv[6]);

    const std::array<int, 3> sb = {0, 1, 9};
    Group219 G;
    std::array<U256, M> LA{}, RB{}, LAT{}, RBT{};
    std::array<U512, M> HX{}, HZ{};
    for (int g = 0; g < M; ++g) {
        for (int a : sa) { LA[g].set(G.mul[g][a]); LAT[g].set(G.mul[g][G.inv[a]]); }
        for (int b : sb) { RB[g].set(G.mul[b][g]); RBT[g].set(G.mul[G.inv[b]][g]); }
        HX[g] = concat_lr(LA[g], RB[g], false);
        HZ[g] = concat_lr(RBT[g], LAT[g], false);
    }

    std::printf("=== EXACT d>=20 ZERO-DRAT PROVER: Z_73 |x_8 Z_3 [[438, 18]] SA=(%d,%d,%d,%d) W_max=%d mode=%d ===\n",
                sa[0], sa[1], sa[2], sa[3], W_max, mode);
    auto rZ = certify_sector_d20("d_Z (H_X)", LA, RB, HZ, false, W_max, mode);
    auto rX = certify_sector_d20("d_X (H_Z)", LAT, RBT, HX, true, W_max, mode);
    if (!rZ.found_witness && !rX.found_witness) {
        std::printf("EXACT_CERTIFIED_LOWER_BOUND: d_Z >= %d AND d_X >= %d (ZERO DRAT, total=%.2fs!)\n",
                    W_max + 1, W_max + 1, rZ.total + rX.total);
    } else {
        std::printf("WITNESS_FOUND: d_Z=%d d_X=%d (total=%.2fs)\n",
                    rZ.witness_wt, rX.witness_wt, rZ.total + rX.total);
    }
    return 0;
}
