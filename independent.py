"""Verify a JSON array of at least 37 points using only integer arithmetic."""

import argparse
from itertools import combinations
import json
from math import comb
from pathlib import Path


def determinant(rows):
    """Bareiss elimination with row swaps and exact division."""
    a = [list(row) for row in rows]
    n = len(a)
    sign = previous = 1
    for k in range(n - 1):
        if not a[k][k]:
            for i in range(k + 1, n):
                if a[i][k]:
                    a[k], a[i] = a[i], a[k]
                    sign = -sign
                    break
            else:
                return 0
        pivot = a[k][k]
        for i in range(k + 1, n):
            for j in range(k + 1, n):
                numerator = pivot * a[i][j] - a[i][k] * a[k][j]
                a[i][j], remainder = divmod(numerator, previous)
                if remainder:
                    raise ArithmeticError("inexact Bareiss division")
        previous = pivot
    return sign * a[-1][-1]


def verify(points):
    if not isinstance(points, list) or len(points) < 37:
        raise ValueError("expected a JSON array of at least 37 points")
    rows = []
    for i, point in enumerate(points, 1):
        if (not isinstance(point, list) or len(point) != 3
                or any(type(v) is not int or not 0 <= v <= 12 for v in point)):
            raise ValueError(f"point {i} must contain three integers in [0, 12]")
        rows.append((1, *point, sum(v * v for v in point)))
    if len(set(rows)) != len(rows):
        raise ValueError("duplicate points")

    # A dependence among the five columns gives a plane if the last
    # coefficient vanishes, or a sphere by completing the square otherwise.
    minimum = None
    count = 0
    for indices in combinations(range(len(rows)), 5):
        det = determinant(rows[i] for i in indices)
        if det == 0:
            raise ValueError(f"coplanar or cospherical: {[points[i] for i in indices]}")
        if minimum is None or abs(det) < minimum:
            minimum = abs(det)
            witness = tuple(i + 1 for i in indices)
        count += 1
    if count != comb(len(rows), 5):
        raise RuntimeError("incomplete enumeration")
    print(f"OK: {len(rows)} distinct points in [0,12]^3, {count} quintuples")
    print(f"min |det| = {minimum} at 1-based indices {witness}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("file", nargs="?", type=Path,
                        default=Path(__file__).with_name("points.json"))
    args = parser.parse_args()
    try:
        verify(json.loads(args.file.read_text(encoding="utf-8")))
    except (ValueError, OSError) as error:
        parser.error(str(error))
