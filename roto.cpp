// Reproduce the certificate by searching nine orbits plus the cube center.
// For target 38 use two axial points instead. Target 40 uses ten orbits.
// Relative coordinates are doubled to allow half-integer centers.
#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <charconv>
#include <string_view>
#include <cstdio>
#include <random>

namespace {
constexpr int N = 504;  // 6 positive heights times (13^2 - 1)/2 directions
using Point = std::array<int, 4>;
using Orbit = std::array<Point, 4>;
using Minors = std::array<int, 6>;
using Mask = std::bitset<N>;
Orbit orbits[N];
Mask compatible[N], triples[N][N];
double weight[N];
std::mt19937 rng(333);
int chosen[10];
Point points[40]{};
int fixed_count = 1, goal = 9, center_z = 12, prefix = 5, attempts = 20000;
double bias = 3;

Point lift(int x, int y, int z) {
    return {x, y, z, x*x + y*y + z*z};
}

Minors wedge(const Point& a, const Point& b) {
    auto minor = [&](int i, int j) { return a[i]*b[j] - a[j]*b[i]; };
    return {minor(0,1), minor(0,2), minor(0,3), minor(1,2), minor(1,3), minor(2,3)};
}

// By symmetry, any new forbidden quintuple can be moved to one containing
// the first point of orbit v. Subtract that point and test every remaining
// quadruple by Laplace expansion. Each determinant is bounded in absolute
// value by 24 * 24^3 * 432, well within signed 32-bit arithmetic.
bool fits(int v, int n) {
    const Orbit& o = orbits[v];
    std::copy(o.begin()+1, o.end(), points+n);
    n += 3;
    Point diff[39];
    Minors m[39][39];
    for (int j = 0; j < n; ++j) {
        for (int a = 0; a < 4; ++a) diff[j][a] = points[j][a] - o[0][a];
        for (int i = 0; i < j; ++i) m[i][j] = wedge(diff[i], diff[j]);
    }
    for (int k = 2; k < n-1; ++k)
        for (int i = 0; i < k-1; ++i)
            for (int j = i+1; j < k; ++j) {
                const auto& a = m[i][j];
                for (int l = k+1; l < n; ++l) {
                    const auto& b = m[k][l];
                    if (a[0]*b[5] - a[1]*b[4] + a[2]*b[3] + a[3]*b[2]
                        - a[4]*b[1] + a[5]*b[0] == 0) return false;
                }
            }
    return true;
}

void put(int v, int pos) {
    std::copy(orbits[v].begin(), orbits[v].end(), points+pos);
}

void prepare() {
    int n = 0;
    for (int x = 0; x <= 12; x += 2)
        for (int y = x ? -12 : 2; y <= 12; y += 2)
            for (int z = 2 - center_z%2; z <= 12; z += 2) {
                orbits[n] = {lift(x,y,z), lift(-x,-y,z), lift(-y,x,-z), lift(y,-x,-z)};
                weight[n] = std::exp(bias * orbits[n][0][3] / 400.0);
                ++n;
            }
    // Precompute pair and triple compatibility, including any fixed points.
    for (int i = 0; i < N; ++i) {
        put(i, fixed_count);
        for (int j = 0; j < i; ++j) {
            if (!fits(j, fixed_count+4)) continue;
            compatible[i].set(j);
            compatible[j].set(i);
            put(j, fixed_count+4);
            for (int a = 0; a < j; ++a) {
                if (!compatible[i][a] || !compatible[j][a] || !fits(a, fixed_count+8)) continue;
                triples[i][j].set(a);
                triples[j][i].set(a);
                triples[i][a].set(j);
                triples[a][i].set(j);
                triples[j][a].set(i);
                triples[a][j].set(i);
            }
        }
    }
}

int select_index(const Mask& mask, int rank) {
    for (int i = 0; i < N; ++i)
        if (mask[i] && rank-- == 0) return i;
    return -1; // unreachable for 0 <= rank < mask.count()
}

// Prefer orbits near the boundary in the randomized part of the search.
int sample(const Mask& mask) {
    int best = -1;
    double score = 0;
    for (int q = 0; q < 4; ++q) {
        int v = select_index(mask, rng() % mask.count());
        double f = weight[v] * (0.75 + 0.5 * rng() / 4294967296.0);
        if (f > score) {
            best = v;
            score = f;
        }
    }
    return best;
}

bool search(int depth, Mask available) {
    if (depth == goal) return true;
    while (available.count() >= std::size_t(goal-depth)) {
        int v = depth < prefix ? sample(available) : select_index(available, 0);
        available.reset(v);
        Mask next = available & compatible[v];
        for (int i = 0; i < depth; ++i) next &= triples[v][chosen[i]];
        if (next.count() < std::size_t(goal-depth-1)) continue;
        int pos = fixed_count + 4*depth;
        if (depth >= 3 && !fits(v, pos)) continue;
        chosen[depth] = v;
        put(v, pos);
        if (search(depth+1, next)) return true;
        if (depth < prefix) break;  // restart after exhausting this prefix
    }
    return false;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc != 1) {
        int args[5]{};
        bool ok = argc == 6;
        for (int i = 0; i < 5 && ok; ++i) {
            std::string_view arg(argv[i+1]);
            auto end = arg.data() + arg.size();
            auto r = std::from_chars(arg.data(), end, args[i]);
            ok = r.ec == std::errc{} && r.ptr == end;
        }
        auto [height, seed, limit, length, preference] = args;
        if (!ok || height < 0 || height > 12 || seed < 0 || limit < 1 ||
            length < 4 || length > 7 || preference < 0 || preference > 10) {
            std::fprintf(stderr, "Usage: %s [twice_height seed attempts prefix bias]\n", argv[0]);
            return 2;
        }
        rng.seed(seed);
        prefix = length;
        attempts = limit;
        bias = preference;
        if (height == 0) {
            fixed_count = 0;
            goal = 10;
        } else {
            fixed_count = 2;
            center_z = 12 - height%2;
            points[0] = lift(0, 0, height);
            points[1] = lift(0, 0, -height);
        }
    }
    prepare();
    Mask all;
    all.set();
    for (int attempt = 0; attempt < attempts; ++attempt) {
        if (!search(0, all)) continue;
        std::puts("[");
        int count = fixed_count + 4*goal;
        for (int i = 0; i < count; ++i) {
            const auto& p = points[i];
            std::printf("  [%d, %d, %d]%s\n", (p[0]+12)/2, (p[1]+12)/2,
                        (p[2]+center_z)/2, i+1==count ? "" : ",");
        }
        std::puts("]");
        return 0;
    }
    return 1;
}
