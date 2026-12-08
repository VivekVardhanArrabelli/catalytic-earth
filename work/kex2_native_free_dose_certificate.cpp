/* Finite-conversion exclusion for two historical Kex2 reporter panels.
 *
 * Compile with g++ -O3 -std=c++17 (without fast-math). Invoke with 'center'
 * or 'rounded'. The optional second argument multiplies each upper reported
 * ratio and divides each lower reported ratio independently. For a decimal
 * lower bound on that factor, input parsing rounds the supplied factor outward.
 * The optional third position sets the number of base retention bins.
 * --omit-mizuno-lrr withholds the Mizuno LRR row; all patent rows remain.
 * --independent-q allows the QRR retained fraction to differ by preparation.
 * All nonreference rows still use a shared retention bin across preparations.
 * --shared-product-blank instead tests one product-equivalent concentration B_i
 * per reporter in both panels. --fixed-80 sets both panel doses to 80 µM.
 * In additive mode only, the seventh coordinate is the ratio of the smaller
 * net reference amount to the larger. The two possible amount orders form
 * separate root boxes. The unmeasured Mizuno EKK offset cap may be dropped
 * for exclusion, so every reported exclusion also holds with that cap present.
 *
 * The six box coordinates are the net reference conversion in the patent
 * and Mizuno panels (x,y), S_p/H_p, 1/H_p, 1/H_m, and v_K/u_K. Here H
 * denotes exposure per unit net reference conversion. The reporter's raw
 * conversion is r*x/f with retained fraction f. For G(z) = -log(1-z)/z,
 * the two time equations in a common-retention bin read
 *
 *    u = r_p [p + K v q G(r_p x/f)] / (k f)
 *    u = r_m h [80 + K v G(r_m y/f)] / (k f).
 *
 * Each equation gives a lower and upper affine bound on u at fixed v.
 * Enclose their feasible polygon in an integer half-plane intersection,
 * then bound each weighted sum of turnover and KM displacements exactly.
 * A failed search leaf proves either an empty reporter polygon or excess
 * pooled displacement for at least one nonnegative weight pair.
 */
#include <cstdio>
#include <cmath>
#include <vector>
#include <array>
#include <algorithm>
#include <cstdlib>
#include <cstdint>
#include <limits>
#include <string>
#include <cassert>
using namespace std;
using Real = double;
using Integer = long long;
using WideInteger = __int128_t;
constexpr double inf = numeric_limits<double>::infinity();
struct Interval {
    Real l, h;
};
Real lower(Real z) {
    return nextafter(z, -inf);
}

Real upper(Real z) {
    return nextafter(z, inf);
}

Real positive_product(Real a, Real b) {
    return (a == 0 || b == 0) ? 0 : a * b;
}

Real lower_product(Real a, Real b) {
    return max(0., lower(positive_product(a, b)));
}

Real upper_product(Real a, Real b) {
    return upper(positive_product(a, b));
}

Real lower_quotient(Real a, Real b) {
    return max(0., lower(a / b));
}

Real upper_quotient(Real a, Real b) {
    return upper(a / b);
}

Interval add(Interval a, Interval b) {
    return {max(0., lower(a.l + b.l)), upper(a.h + b.h)};
}

Interval mul(Interval a, Interval b) {
    return {lower_product(a.l, b.l), upper_product(a.h, b.h)};
}

Interval divide_positive(Interval a, Interval b) {
    return {lower_quotient(a.l, b.h), upper_quotient(a.h, b.l)};
}

Interval integer_interval(Integer n) {
    return {double(n), double(n)};
}

Interval fraction_interval(Integer n, Integer d) {
    return divide_positive(integer_interval(n), integer_interval(d));
}

// -log(m) for 1/2 <= m <= 1, evaluated by positive atanh series.
Interval negative_log_mantissa(Real m) {
    if (m == 1) return {0, 0};
    Interval z = divide_positive({lower(1 - m), upper(1 - m)}, {lower(1 + m), upper(1 + m)}), z2 = mul(z, z), s{0, 0}, t = z;
    for (int n = 0; n < 22; n++) {
        s = add(s, divide_positive(t, integer_interval(2 * n + 1)));
        t = mul(t, z2);
    }
    Real rem = upper_quotient(t.h, lower_product(45., lower(1 - z2.h)));
    s.h = upper(s.h + rem);
    return mul(integer_interval(2), s);
}

constexpr int small_grid = 2048, mantissa_grid = 512;
Interval small_table[small_grid / 2 + 1], mantissa_table[56][mantissa_grid + 1];
// Precompute monotone G enclosures using dyadic arguments and rigorous positive-series remainders.
void initialize_log_tables() {
    Interval l2 = negative_log_mantissa(.5);
    for (int i = 0; i <= small_grid / 2; i++) {
        Interval x = {Real(i) / small_grid, Real(i) / small_grid}, a = integer_interval(1), s = {0, 0};
        for (int n = 0; n < 65; n++) {
            s = add(s, divide_positive(a, integer_interval(n + 1)));
            a = mul(a, x);
        }
        s.h = upper(s.h + upper_quotient(a.h, lower_product(66., lower(1 - x.h))));
        small_table[i] = s;
    }
    for (int e = 0; e <= 55; e++) for (int j = mantissa_grid / 2; j <= mantissa_grid; j++) {
        Real m = Real(j) / mantissa_grid, y = ldexp(m, -e);
        if (y == 1) {
            mantissa_table[e][j] = integer_interval(1);
            continue;
        }
        mantissa_table[e][j] = divide_positive(add(negative_log_mantissa(m), mul(l2, integer_interval(e))), {lower(1 - y), upper(1 - y)});
    }
}

Real g_bound(Real x, bool upper) {
    if (x <= 0) return 1.;
    if (x >= 1) return inf;
    if (x <= .5) {
        int j = int(x * small_grid);
        if (upper && Real(j) / small_grid < x) j++;
        return upper ? small_table[j].h : small_table[j].l;
    }
    int exponent;
    Real m = frexp(1 - x, & exponent);
    int n = int(m * mantissa_grid);
    assert(-exponent >= 0 && -exponent <= 55 && n >= mantissa_grid / 2 && n < mantissa_grid);
    return upper ? mantissa_table[-exponent][n].h : mantissa_table[-exponent][n + 1].l;
}

constexpr Integer cost_units = 10000000, line_units = 100000000;
constexpr int weight_count = 13;
constexpr Integer weights[weight_count] = {0, 120, 250, 400, 500, 600, 700, 800, 850, 900, 940, 975, 1000};
struct HalfPlane {
    Integer a, b, c;
};
struct RationalVertex {
    Integer u, v, d;
    HalfPlane prev;
};
struct Polygon {
    RationalVertex vs[28];
    int n;
    bool center;
};
Integer absolute_integer(Integer a) {
    return a < 0 ? -a : a;
}

WideInteger half_plane_residual(const RationalVertex& v, HalfPlane l) {
    return WideInteger(l.a) * v.u + WideInteger(l.b) * v.v - WideInteger(l.c) * v.d;
}

RationalVertex intersection(HalfPlane m, HalfPlane l) {
    WideInteger d = WideInteger(m.a) * l.b - WideInteger(l.a) * m.b, u = WideInteger(m.c) * l.b - WideInteger(l.c) * m.b, v = WideInteger(m.a) * l.c - WideInteger(l.a) * m.c;
    assert(d != 0);
    if (d < 0) d = -d, u = -u, v = -v;
    assert(d <= INT64_MAX && u < INT64_MAX && u > INT64_MIN && v < INT64_MAX && v > INT64_MIN);
    return {Integer(u), Integer(v), Integer(d), m};
}

void clip_exactly(Polygon& p, HalfPlane l) {
    if (!p.n) return;
    Polygon r;
    r.n = 0;
    r.center = p.center && (l.a + l.b <= l.c);
    RationalVertex a = p.vs[p.n - 1];
    WideInteger da = half_plane_residual(a, l);
    for (int j = 0; j < p.n; j++) {
        RationalVertex b = p.vs[j];
        WideInteger db = half_plane_residual(b, l);
        if ((da > 0) != (db > 0)) {
            RationalVertex v = intersection(b.prev, l);
            if (da > 0) v.prev = l;
            r.vs[r.n++] = v;
        }
        if (db <= 0) r.vs[r.n++] = b;
        a = b;
        da = db;
    }
    assert(r.n < 27);
    p = r;
}

// A,B are already lower bounds, C an upper. u,v are nonnegative. Componentwise
// outward quantization makes the integer half-plane a superset.
void clip_outward(Polygon& p, Real A, Real B, Real C) {
    if (!p.n) return;
    Real s = max({1., fabs(A), fabs(B), fabs(C)});
    Integer ai = Integer(floor(lower(lower(A / s) * line_units))), bi = Integer(floor(lower(lower(B / s) * line_units))), ci = Integer(ceil(upper(upper(C / s) * line_units)));
    clip_exactly(p, {ai, bi, ci});
}

Polygon base_polygon;
// Both source-window endpoints suffice because u(1+z)/(v+z) is monotone in z.
void initialize_polygon() {
    base_polygon.n = 4;
    base_polygon.center = true;
    base_polygon.vs[0] = {0, 0, 1, {-1, 0, 0}};
    base_polygon.vs[1] = {2, 0, 1, {0, -1, 0}};
    base_polygon.vs[2] = {2, 3, 1, {1, 0, 2}};
    base_polygon.vs[3] = {0, 3, 1, {0, 1, 3}};
    clip_exactly(base_polygon, {-5, 0, -1});
    clip_exactly(base_polygon, {5, 0, 9});
    for (auto [num, den] : array < pair < int, int > , 2 > {{{1, 8}, {8, 1}}}) {
        clip_exactly(base_polygon, {20 * (den + num), -87 * den, 87 * num});
        clip_exactly(base_polygon, {-87 * (den + num), 20 * den, -20 * num});
    }
}

struct Costs {
    Integer c[weight_count];
    bool ok;
};
void include_vertex_costs(Costs& t, const RationalVertex& v) {
    Integer a = absolute_integer(v.u - v.d), b = absolute_integer(v.v - v.d);
    for (int j = 0; j < weight_count; j++) {
        WideInteger w = (WideInteger(a) * weights[j] + WideInteger(b) * (1000 - weights[j])) * cost_units / (WideInteger(1000) * v.d);
        if (w < t.c[j]) t.c[j] = Integer(w);
    }
}

// A piecewise-linear absolute-value objective can attain its minimum at a polygon vertex,
// a crossing with u=1 or v=1, or the point (1,1). All intersections use integer determinants.
void include_polygon_costs(Polygon& p, Costs& t) {
    if (!p.n) return;
    t.ok = true;
    if (p.center) {
        fill(t.c, t.c + weight_count, 0);
        return;
    }
    RationalVertex a = p.vs[p.n - 1];
    for (int j = 0; j < p.n; j++) {
        auto b = p.vs[j];
        include_vertex_costs(t, b);
        Integer au = a.u - a.d, bu = b.u - b.d, av = a.v - a.d, bv = b.v - b.d;
        if ((au > 0 && bu < 0) || (au < 0 && bu > 0)) include_vertex_costs(t, intersection(b.prev, {1, 0, 1}));
        if ((av > 0 && bv < 0) || (av < 0 && bv > 0)) include_vertex_costs(t, intersection(b.prev, {0, 1, 1}));
        a = b;
    }
}

struct Box {
    Interval a[7];
    int depth;
    int patent_smaller;
};
bool fixed80 = false, additive = false;
Interval k[6], K[6], patent_ratio[4], mizuno_ratio[4], patent_ratio_over_turnover[4], mizuno_ratio_over_turnover[4];
Interval minimum_retention, censor, censor_over_turnover, historical_bound;
int base_bins = 5;
bool rounded = false, omit_mizuno_lrr = false, independent_q = false;
double extra = 1;
void initialize_model() {
    k[0] = integer_interval(21);
    k[1] = integer_interval(45);
    k[2] = integer_interval(23);
    k[3] = integer_interval(31);
    k[4] = fraction_interval(19, 100);
    k[5] = integer_interval(18);
    K[0] = integer_interval(13);
    K[1] = integer_interval(17);
    K[2] = fraction_interval(39, 10);
    K[3] = integer_interval(150);
    K[4] = integer_interval(55);
    K[5] = integer_interval(800);
    int pa[4] = {1000, 1000, 820, 360}, ma[4] = {10000, 11620, 9280, 3810};
    for (int i = 0; i < 4; i++) {
        int ep = rounded && i ? 5 : 0, em = rounded && i ? 5 : 0;
        patent_ratio[i] = {fraction_interval(pa[i] - ep, 1000).l, fraction_interval(pa[i] + ep, 1000).h};
        mizuno_ratio[i] = {fraction_interval(ma[i] - em, 10000).l, fraction_interval(ma[i] + em, 10000).h};
        if (i && extra != 1) {
            patent_ratio[i] = {lower_quotient(patent_ratio[i].l, extra), upper_product(patent_ratio[i].h, extra)};
            mizuno_ratio[i] = {lower_quotient(mizuno_ratio[i].l, extra), upper_product(mizuno_ratio[i].h, extra)};
        }
        patent_ratio_over_turnover[i] = divide_positive(patent_ratio[i], k[i]);
        mizuno_ratio_over_turnover[i] = divide_positive(mizuno_ratio[i], k[i]);
    }
    minimum_retention = fraction_interval(31, 50);
    censor = divide_positive(fraction_interval(1, 500), minimum_retention);
    censor_over_turnover = divide_positive(censor, k[4]);
    historical_bound = fraction_interval(351, 18400);
}

// Reporter order is QRR, LRR, LKR, VPR, EKK, LTR. The last row only contributes the
// historical inequality v_T <= (5/262.108...) (v_K/u_K) u_T. The EKK row uses
// E/Q <= .002, a conservative relaxation of the strict reported censor.
Costs row(int i, const Box& b, Integer ud, Integer vd, int bins) {
    Costs t;
    t.ok = false;
    fill(t.c, t.c + weight_count, INT64_MAX / 100);
    auto [x, y, p, q, h, a, scale] = b.a;
    Polygon base = base_polygon;
    clip_exactly(base, {-cost_units, 0, ud - cost_units});
    clip_exactly(base, {cost_units, 0, cost_units + ud});
    clip_exactly(base, {0, -cost_units, vd - cost_units});
    clip_exactly(base, {0, cost_units, cost_units + vd});
    if (i == 2) {
        clip_outward(base, a.l, -1, 0);
        clip_outward(base, -a.h, 1, 0);
    }
    if (i == 5) {
        clip_outward(base, -upper_product(historical_bound.h, a.h), 1, 0);
        include_polygon_costs(base, t);
        return t;
    }
    if (i == 4) {
        Real g = g_bound(upper_product(censor.h, x.h), true);
        Real slope = upper_product(upper_product(upper_product(censor_over_turnover.h, K[i].h), q.h), g);
        clip_outward(base, 1, -slope, upper_product(censor_over_turnover.h, p.h));
        include_polygon_costs(base, t);
        return t;
    }
    if (additive) {
        // B_i is divided by the smaller net Q product concentration. One coefficient
        // converting this shared amount to a panel-relative correction is one; the
        // other coefficient is the common smaller/larger net Q amount ratio.
        Interval pa = b.patent_smaller ? integer_interval(1) : scale, ma = b.patent_smaller ? scale : integer_interval(1);
        Real cap = fraction_interval(19, 31).h, maxz = upper_product(cap, b.patent_smaller ? patent_ratio[i].h : mizuno_ratio[i].h);
        Real zl = 0;
        for (int j = 0; j < bins; j++) {
            Real zh = (j + 1 == bins) ? maxz : maxz * Real(j + 1) / bins;
            Real pl = max(0., lower(patent_ratio[i].l + lower_product(pa.l, zl))), ph = min(upper(patent_ratio[i].h + upper_product(pa.h, zh)), upper_quotient(patent_ratio[i].h, minimum_retention.l));
            Real ml = max(0., lower(mizuno_ratio[i].l + lower_product(ma.l, zl))), mh = min(upper(mizuno_ratio[i].h + upper_product(ma.h, zh)), upper_quotient(mizuno_ratio[i].h, minimum_retention.l));
            zl = zh;
            if (pl > ph || ml > mh) continue;
            Real g0 = g_bound(lower_product(pl, x.l), false), g1 = g_bound(upper_product(ph, x.h), true), m0 = g_bound(lower_product(ml, y.l), false), m1 = g_bound(upper_product(mh, y.h), true);
            if (isinf(g0) || isinf(m0)) continue;
            Real pc = lower_quotient(pl, k[i].h), mc = lower_product(lower_quotient(ml, k[i].h), h.l);
            Polygon r = base;
            clip_outward(r, -1, lower_product(lower_product(lower_product(pc, K[i].l), q.l), g0), -lower_product(pc, p.l));
            if (isfinite(g1)) {
                pc = upper_quotient(ph, k[i].l);
                clip_outward(r, 1, -upper_product(upper_product(upper_product(pc, K[i].h), q.h), g1), upper_product(pc, p.h));
            }
            clip_outward(r, -1, lower_product(lower_product(mc, K[i].l), m0), -lower_product(mc, 80));
            if (isfinite(m1)) {
                mc = upper_product(upper_quotient(mh, k[i].l), h.h);
                clip_outward(r, 1, -upper_product(upper_product(mc, K[i].h), m1), upper_product(mc, 80));
            }
            include_polygon_costs(r, t);
            if (*max_element(t.c, t.c + weight_count) == 0) break;
        }
        return t;
    }
    Real xpmin = lower_product(patent_ratio[i].l, x.l);
    Real xpmax = upper_product(patent_ratio[i].h, x.h);
    Real xmmin = lower_product(mizuno_ratio[i].l, y.l);
    Real xmmax = upper_product(mizuno_ratio[i].h, y.h);
    bool measure_mizuno = !(i == 1 && omit_mizuno_lrr);
    // An unsplit reference bin allows the two panels to choose their fractions independently.
    bool shared = !(i == 0 && independent_q);
    Real fbase = shared ? max({minimum_retention.l, xpmin, measure_mizuno ? xmmin : 0.}) : minimum_retention.l;
    if (!shared) bins = 1;
    if (fbase > 1) return t;
    Real fl = fbase;
    for (int j = 0; j < bins; j++) {
        Real fh = j + 1 == bins ? 1. : fbase + (1. - fbase) * Real(j + 1) / bins;
        assert(fh >= fl);
        Real g0 = g_bound(lower_quotient(xpmin, fh), false);
        Real g1 = g_bound(upper_quotient(xpmax, fl), true);
        Real m0 = g_bound(lower_quotient(xmmin, fh), false);
        Real m1 = g_bound(upper_quotient(xmmax, fl), true);
        if (isinf(g0) || (measure_mizuno && isinf(m0))) {
            fl = fh;
            continue;
        }
        Real pc = lower_quotient(patent_ratio_over_turnover[i].l, fh), mc = lower_product(lower_quotient(mizuno_ratio_over_turnover[i].l, fh), h.l);
        Polygon r = base;
        clip_outward(r, -1, lower_product(lower_product(lower_product(pc, K[i].l), q.l), g0), -lower_product(pc, p.l));
        if (isfinite(g1)) {
            pc = upper_quotient(patent_ratio_over_turnover[i].h, fl);
            clip_outward(r, 1, -upper_product(upper_product(upper_product(pc, K[i].h), q.h), g1), upper_product(pc, p.h));
        }
        if (measure_mizuno) clip_outward(r, -1, lower_product(lower_product(mc, K[i].l), m0), -lower_product(mc, 80));
        if (measure_mizuno && isfinite(m1)) {
            mc = upper_product(upper_quotient(mizuno_ratio_over_turnover[i].h, fl), h.h);
            clip_outward(r, 1, -upper_product(upper_product(mc, K[i].h), m1), upper_product(mc, 80));
        }
        include_polygon_costs(r, t);
        fl = fh;
        if (*max_element(t.c, t.c + weight_count) == 0) break;
    }
    return t;
}

uint64_t pruned_by_reason[3] = {};
// The first pass bounds each reporter individually. The second deducts other reporters’
// minimum turnover and KM displacements from each row’s available budget.
int prune(const Box& b) {
    Integer uw[6], vw[6];
    fill(uw, uw + 6, cost_units * 4 / 5);
    fill(vw, vw + 6, 2 * cost_units);
    int bin = base_bins * (1 + (b.depth > 13 ? 1 : 0) + (b.depth > 25 ? 2 : 0) + (b.depth > 37 ? 4 : 0) + (b.depth > 50 ? 8 : 0) + (b.depth > 60 ? 16 : 0));
    for (int it = 0; it < 2; it++) {
        Integer tot[weight_count] = {};
        Costs row_bounds[6];
        for (int i : {5, 4, 2, 0, 3, 1}) {
            row_bounds[i] = row(i, b, uw[i], vw[i], bin);
            if (!row_bounds[i].ok) return 1;
            for (int j = 0; j < weight_count; j++) {
                tot[j] += row_bounds[i].c[j];
                if (WideInteger(tot[j]) * 1000 > WideInteger(cost_units) * (2000 - weights[j] * 12 / 10)) return 2;
            }
        }
        for (int i = 0; i < 6; i++) {
            uw[i] = min(uw[i], cost_units * 4 / 5 - (tot[weight_count - 1] - row_bounds[i].c[weight_count - 1]));
            vw[i] = min(vw[i], 2 * cost_units - (tot[0] - row_bounds[i].c[0]));
        }
    }
    return 0;
}

bool narrow(Interval & a, Real low, Real high) {
    a.l = max(a.l, low);
    a.h = min(a.h, high);
    return a.h < a.l;
}

// Contract both sides of an equality of nonnegative products; every arithmetic
// bound is directed outward. Zero lower endpoints leave the corresponding upper open.
bool same_product(vector < Interval * > A, vector < Interval * > B) {
    Interval l = integer_interval(1), r = integer_interval(1);
    for (auto v : A) l = mul(l, * v);
    for (auto v : B) r = mul(r, * v);
    if (l.h < r.l || r.h < l.l) return false;
    for (int dir = 0; dir < 2; dir++) {
        auto & zs = dir ? B : A;
        Interval target = dir ? l : r;
        for (size_t i = 0; i < zs.size(); i++) {
            Interval rest = integer_interval(1);
            for (size_t j = 0; j < zs.size(); j++) if (i != j) rest = mul(rest, * zs[j]);
            Real lo = rest.h > 0 ? lower_quotient(target.l, rest.h) : 0, hi = rest.l > 0 ? upper_quotient(target.h, rest.l) : inf;
            if (narrow(* zs[i], lo, hi)) return false;
        }
    }
    return true;
}

// In additive mode the net reference concentrations are n_P = S_P*x and
// n_M = 80*y.  Their order determines which scaled reporter offset is shared.
bool contract(Box & b) {
    if (!additive) {
        if (fixed80) b.a[3] = divide_positive(b.a[2], integer_interval(80));
        return true;
    }
    auto & a = b.a;
    Interval eighty = integer_interval(80);
    for (int z = 0; z < 2; z++) {
        if (fixed80) {
            a[3] = divide_positive(a[2], eighty);
            if (b.patent_smaller) {
                if (!same_product({ & a[0]}, { & a[6], & a[1]})) return false;
            } else {
                for (int i = 0; i < 4; i++) a[6].h = min(a[6].h, upper_quotient(patent_ratio[i].h, mizuno_ratio[i].l));
                if (!same_product({ & a[1]}, { & a[6], & a[0]})) return false;
            }
        } else if (b.patent_smaller) {
            if (!same_product({ & a[2], & a[0]}, { & a[6], & eighty, & a[3], & a[1]})) return false;
        } else {
            if (!same_product({ & eighty, & a[3], & a[1]}, { & a[6], & a[2], & a[0]})) return false;
        }
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc < 2 || (string(argv[1]) != "center" && string(argv[1]) != "rounded")) {
        fprintf(stderr, "Usage: %s center|rounded [factor [base_bins]] [--omit-mizuno-lrr] [--independent-q] [--shared-product-blank] [--fixed-80]\n", argv[0]);
        return 1;
    }
    rounded = string(argv[1]) == "rounded";
    int positional = 0;
    for (int j = 2; j < argc; j++) {
        string arg = argv[j];
        if (arg == "--omit-mizuno-lrr") omit_mizuno_lrr = true;
        else if (arg == "--independent-q") independent_q = true;
        else if (arg == "--shared-product-blank") additive = true;
        else if (arg == "--fixed-80") fixed80 = true;
        else if (positional == 0) {
            char* end;
            double parsed = strtod(argv[j], & end);
            if (* end || !isfinite(parsed) || parsed < 1) {
                fprintf(stderr, "The ratio expansion must be finite and at least one.\n");
                return 1;
            }
            extra = parsed == 1 ? 1 : upper(parsed);
            positional++;
        } else if (positional == 1) {
            char* end;
            long parsed = strtol(argv[j], & end, 10);
            if (* end || parsed < 1 || parsed > INT32_MAX / 32) {
                fprintf(stderr, "Invalid retention subdivision count.\n");
                return 1;
            }
            base_bins = int(parsed);
            positional++;
        } else {
            fprintf(stderr, "Unexpected argument: %s\n", argv[j]);
            return 1;
        }
    }
    if (additive && (independent_q || omit_mizuno_lrr)) {
        fprintf(stderr, "The shared-product-blank mode compares all four quantified rows with common offsets.\n");
        return 1;
    }
    initialize_log_tables();
    initialize_polygon();
    initialize_model();
    // v_T <= 25/262.108... v_K <= .287, hence v_Q or v_R >= .35 under the KM pool.
    // Its integrated patent time bounds 1/H_P. The simple bound is 16 at the
    // reported precision. Expand it when a user requests a much larger ratio interval.
    Real inverse_patent_bound = max(16., upper_quotient(81., lower_product(lower_product(fraction_interval(35, 100).l, patent_ratio[1].l), 17.)));
    if (!isfinite(inverse_patent_bound)) {
        fprintf(stderr, "Ratio expansion overflows the finite enclosure.\n");
        return 1;
    }
    Box root = {{{0, 1}, {0, 1}, {0, 38}, {0, inverse_patent_bound}, {0, .5}, {0, 5}, {0, additive ? 1. : 0.}}, 0, 0};
    vector<Box> stack{root};
    if (additive) {
        root.patent_smaller = 1;
        stack.push_back(root);
    }
    uint64_t nodes = 0, products = 0;
    int depth = 0;
    while (!stack.empty()) {
        Box b = stack.back();
        stack.pop_back();
        nodes++;
        depth = max(depth, b.depth);
        if (!contract(b)) {
            products++;
            continue;
        }
        int res = prune(b);
        pruned_by_reason[res]++;
        if (res) continue;
        const Real split_weights[] = {1, 1, 1. / 18., .5, 4., .45, 1.};
        int k = 0;
        Real largest_width = -1;
        for (int i = 0; i < 7; i++) {
            if (fixed80 && i == 3) continue;
            Real w = split_weights[i] * (b.a[i].h - b.a[i].l);
            if (i == 3) w = 2 * log((1 + b.a[i].h) / (1 + b.a[i].l));
            if (w > largest_width) {
                largest_width = w;
                k = i;
            }
        }
        if (largest_width < 1e-6) {
            printf("OPEN after %llu boxes", (unsigned long long) nodes);
            for (auto z : b.a) printf(" [%.9g,%.9g]", z.l, z.h);
            puts("");
            return 2;
        }
        Real mid = (b.a[k].h + b.a[k].l) * .5;
        assert(b.a[k].l < mid && mid < b.a[k].h);
        Box r = b;
        b.a[k].h = mid;
        r.a[k].l = mid;
        b.depth++;
        r.depth++;
        stack.push_back(r);
        stack.push_back(b);
        if (nodes % 100000 == 0) {
            printf("%llu depth %d stack %zu\n", (unsigned long long) nodes, depth, stack.size());
            fflush(stdout);
        }
    }
    printf("EXCLUDED %s ratio expansion = %.12g, nodes %llu, branches %llu, no row %llu, pool %llu, max depth %d, retained-fraction bins base %d\n", rounded ? "rounded" : "center", extra, (unsigned long long) nodes, (unsigned long long) pruned_by_reason[0], (unsigned long long) pruned_by_reason[1], (unsigned long long) pruned_by_reason[2], depth, base_bins);
    if (additive) printf("Shared additive offsets; %s dose; %llu product-inconsistent.\n", fixed80 ? "fixed 80" : "free", (unsigned long long) products);
    if (fixed80 && !additive) puts("Both doses fixed at 80 uM.");
    if (omit_mizuno_lrr) puts("Mizuno LRR omitted.");
    if (independent_q) puts("Independent QRR reference retention in the two preparations.");
    return 0;
}

