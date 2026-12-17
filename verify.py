#!/usr/bin/env python3
"""Verify a 37-point certificate on {0,...,12}^3 using exact integers.

Five lifted rows (x, y, z, x²+y²+z², 1) are dependent exactly when the
points satisfy a nontrivial equation A(x²+y²+z²) + Bx + Cy + Dz + E = 0.
For A = 0 this is a plane. Otherwise completing the square gives a sphere.
"""

import argparse
import json
from itertools import combinations
from pathlib import Path


def validate(points):
    if not isinstance(points, list) or len(points) != 37:
        raise ValueError("expected a JSON array of exactly 37 points")
    seen = set()
    for i, p in enumerate(points):
        if (not isinstance(p, list) or len(p) != 3
                or any(type(x) is not int or not 0 <= x <= 12 for x in p)):
            raise ValueError(f"point {i} must contain three integers in [0, 12]")
        if tuple(p) in seen:
            raise ValueError(f"duplicate point {p}")
        seen.add(tuple(p))


def det3(a, b, c, i, j, k):
    return (a[i] * (b[j] * c[k] - b[k] * c[j])
            - a[j] * (b[i] * c[k] - b[k] * c[i])
            + a[k] * (b[i] * c[j] - b[j] * c[i]))


def check_determinants(points):
    lifted = [(x, y, z, x*x + y*y + z*z) for x, y, z in points]
    count = 0
    minimum = None
    for i, j, k, l in combinations(range(len(points) - 1), 4):
        # Subtract row i from the others, then expand the remaining 4x4
        # determinant along its last row. Reuse cofactors for every m > l.
        x, y, z, s = lifted[i]
        a, b, c = [(u-x, v-y, w-z, t-s) for u, v, w, t in
                   (lifted[j], lifted[k], lifted[l])]
        dx = -det3(a, b, c, 1, 2, 3)
        dy = det3(a, b, c, 0, 2, 3)
        dz = -det3(a, b, c, 0, 1, 3)
        ds = det3(a, b, c, 0, 1, 2)
        for m in range(l + 1, len(points)):
            u, v, w, t = lifted[m]
            det = (u-x)*dx + (v-y)*dy + (w-z)*dz + (t-s)*ds
            if det == 0:
                bad = [points[r] for r in (i, j, k, l, m)]
                raise ValueError(f"zero determinant for {bad}")
            count += 1
            if minimum is None or abs(det) < minimum:
                minimum = abs(det)
    return count, minimum


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", type=Path, nargs="?",
                        default=Path(__file__).with_name("points.json"))
    args = parser.parse_args()
    try:
        points = json.loads(args.file.read_text(encoding="utf-8"))
        validate(points)
        count, minimum = check_determinants(points)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"INVALID: {exc}\n")
    print(f"VALID: {len(points)} points, {count} determinants, min |det| = {minimum}")


if __name__ == "__main__":
    main()
