// Given a verified 37-point set, decide whether a 38-point set can share
// at least 30 of its points. Input: 37 lines, each containing three integers.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

using Point = std::array<int, 4>;
using Mask = std::uint64_t;
constexpr int N = 37;
constexpr Mask full = (Mask{1} << N) - 1;

Point lift(int x, int y, int z) {
    return {x, y, z, x*x + y*y + z*z};
}

struct Equation {
    int x, y, z, w, constant;
    Mask mask;

    bool contains(const Point& p) const {
        return x*p[0] + y*p[1] + z*p[2] + w*p[3] + constant == 0;
    }
};

Equation through(Point a, Point b, Point c, Point d, Mask mask = 0) {
    for (int i = 0; i < 4; ++i) {
        b[i] -= a[i];
        c[i] -= a[i];
        d[i] -= a[i];
    }
    auto minor = [&](int i, int j, int k) {
        return b[i]*(c[j]*d[k] - d[j]*c[k])
             + b[j]*(c[k]*d[i] - d[k]*c[i])
             + b[k]*(c[i]*d[j] - d[i]*c[j]);
    };
    int x = minor(1,2,3), y = -minor(0,2,3), z = minor(0,1,3), w = -minor(0,1,2);
    return {x, y, z, w, -a[0]*x - a[1]*y - a[2]*z - a[3]*w, mask};
}

std::vector<Point> base, outside, selected;
std::vector<std::vector<Mask>> conflicts;
std::unordered_map<Mask, std::vector<int>> candidates;

// For each outside point, list every size-k deletion set that permits it.
// Branch on the first unhit quadruple. Forbid previous choices in later
// branches so that each deletion set occurs only once.
void cover(int point, Mask deleted, Mask free, int left, std::size_t i) {
    const auto& bad = conflicts[point];
    while (i < bad.size() && (bad[i] & deleted)) ++i;
    if (!left) {
        if (i == bad.size()) candidates[deleted].push_back(point);
        return;
    }
    Mask choices = (i == bad.size()) ? free : (free & bad[i]);
    while (choices) {
        Mask bit = choices & -choices;
        choices ^= bit;
        free ^= bit;
        cover(point, deleted | bit, free, left-1, i);
    }
}

// Quadruples drawn only from the retained points have already been checked.
bool fits(Point p, int retained) {
    for (int d = retained; d < int(selected.size()); ++d)
        for (int c = 2; c < d; ++c)
            for (int b = 1; b < c; ++b)
                for (int a = 0; a < b; ++a)
                    if (through(selected[a], selected[b], selected[c], selected[d]).contains(p))
                        return false;
    return true;
}

bool extend(int retained, const std::vector<int>& pool, std::size_t start) {
    if (selected.size() == 38) return true;
    for (std::size_t i = start; i + (38 - selected.size()) <= pool.size(); ++i) {
        Point p = outside[pool[i]];
        if (!fits(p, retained)) continue;
        selected.push_back(p);
        if (extend(retained, pool, i+1)) return true;
        selected.pop_back();
    }
    return false;
}

int main() {
    for (int i = 0; i < N; ++i) {
        int x, y, z;
        if (!(std::cin >> x >> y >> z) || std::min({x,y,z}) < 0 || std::max({x,y,z}) > 12)
            return 1;
        Point p = lift(x,y,z);
        if (std::find(base.begin(), base.end(), p) != base.end()) return 1;
        base.push_back(p);
    }
    if (!(std::cin >> std::ws).eof()) return 1;
    std::vector<Equation> equations;
    for (int d = 3; d < N; ++d)
        for (int c = 2; c < d; ++c)
            for (int b = 1; b < c; ++b)
                for (int a = 0; a < b; ++a) {
                    Mask mask = (1ULL<<a) | (1ULL<<b) | (1ULL<<c) | (1ULL<<d);
                    auto e = through(base[a], base[b], base[c], base[d], mask);
                    for (int j = d+1; j < N; ++j) if (e.contains(base[j])) return 1;
                    equations.push_back(e);
                }
    for (int x = 0; x < 13; ++x)
        for (int y = 0; y < 13; ++y)
            for (int z = 0; z < 13; ++z) {
                Point p = lift(x,y,z);
                if (std::find(base.begin(), base.end(), p) != base.end()) continue;
                outside.push_back(p);
                conflicts.emplace_back();
                for (const auto& e : equations)
                    if (e.contains(p)) conflicts.back().push_back(e.mask);
            }
    for (int k = 0; k <= 7; ++k) {
        candidates.clear();
        for (int i = 0; i < int(outside.size()); ++i) cover(i, 0, full, k, 0);
        int tested = 0;
        for (const auto& [deleted, pool] : candidates) {
            if (int(pool.size()) < k+1) continue;
            ++tested;
            selected.clear();
            for (int j = 0; j < N; ++j)
                if (!(deleted & (1ULL<<j))) selected.push_back(base[j]);
            if (extend(N-k, pool, 0)) {
                for (auto p : selected) std::cout << p[0] << ' ' << p[1] << ' ' << p[2] << '\n';
                return 2;
            }
        }
        std::cout << "Removed " << k << ", pools with >= " << k+1 << " candidates: "
                  << tested << ", no extension to 38\n";
    }
    std::cout << "No valid set of size 38 shares at least 30 points with the input.\n";
}
