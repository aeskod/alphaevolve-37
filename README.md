# 37 points in a 13 × 13 × 13 grid

[**The coordinates**](points.json) give a lower bound of **C(13) ≥ 37** for
[Problem 60 in the AlphaEvolve repository](https://google-deepmind.github.io/alphaevolve_repository_of_problems/problems/60.html).
No five points lie on a common sphere or plane. The construction uses the center of the cube and nine orbits of four points each. It has the largest possible symmetry group for a set of this size satisfying the condition.

[Original announcement](https://github.com/google-deepmind/alphaevolve_repository_of_problems/issues/4#issuecomment-7796681848) · [Описание на русском](README.ru.md)

## Verify the certificate

Run either check from this directory with Python 3.8 or later. Both use only the standard library.

```sh
python3 verify.py
python3 independent.py
```

Both check that the coordinates are distinct integer triples in the range 0 through 12. Add 1 to each coordinate for the problem's one-based convention. Both programs check **all 435,897 five-element subsets**. The minimum absolute determinant is **2**, attained for instance at one-based indices 1, 14, 22, 27 and 30 in the JSON file.

For each point, put $s=x^2+y^2+z^2$. Five rows $(x,y,z,s,1)$ have zero determinant exactly when the five points satisfy a common equation

$$
A(x^2+y^2+z^2)+Bx+Cy+Dz+E=0
$$

with coefficients not all zero. If $A=0$, the equation describes a plane. Otherwise, completing the square gives a sphere since there are five distinct real points on it.

[verify.py](verify.py) expands the determinant using cofactors. [independent.py](independent.py) uses Bareiss elimination. Both use exact integers and accept a JSON path as an optional argument. The first requires exactly 37 points and the second accepts any set of at least 37 points.

## Construction

Start at $(6,6,6)$. For each of these nine seeds, include the seed and its first three images under $T(x,y,z)=(12-y,x,12-z)$.

```text
(12, 0,11)    (7, 1,12)    (11, 2,12)
(10, 8,10)   (12, 1, 8)     (8, 5,10)
( 8, 9, 7)   (11, 9,11)    (12, 5, 9)
```

The map is a quarter-turn around the vertical axis followed by reflection in the horizontal midplane. It has order four. Each line after the center in [points.json](points.json) gives one orbit, so the total is $1+9\\cdot4=37$.

## Why four symmetries are maximal

**Proposition.** If a finite set of $n\\ge 32$ points in three-dimensional Euclidean space has no five on a common sphere or plane, its full Euclidean symmetry group has order at most four.

**Proof.** The points span space, so an isometry is determined by its action on them. The group is therefore finite. Write $g$ for its order. Every symmetry fixes the centroid, so each orbit lies on a sphere about the centroid or consists of the centroid alone. Each orbit has at most four points.

Suppose $g>4$. For any point, its stabilizer has size $s\\ge g/4$ by the orbit–stabilizer theorem. In particular $s\\ge 2$, so at least $s-1\\ge s/2\\ge g/8$ nonidentity symmetries fix that point.

Conversely, a nonidentity isometry cannot fix four affinely independent points. Its fixed points are therefore contained in a plane, so it fixes at most four points of the set. Counting pairs of a point and a nonidentity symmetry fixing it gives

$$
4g \\le ng/8 \\le 4(g-1),
$$

a contradiction. Thus the four powers of $T$ give the complete symmetry group of this certificate. This proves maximality of the **group order**. Whether 37 is the maximum **number of points** is a separate question.

## Reproduce the search

A C++17 compiler is sufficient. The search is optional for verifying the result.

```sh
c++ -O3 -std=c++17 roto.cpp -o roto
./roto > replay.json && python3 verify.py replay.json
```

[roto.cpp](roto.cpp) precomputes which pairs and triples of orbits can coexist. With random seed 333 it samples the first five orbits, favoring points near the boundary, then searches the remaining branches. Floating point is used to order candidates. All geometric tests use integers.

To explore 38 points, replace the center with a pair on the vertical axis. For example, the following run uses $(6,6,9)$ and $(6,6,3)$.

```sh
./roto 6 6283 100000 5 3 > candidate.json && python3 independent.py candidate.json
```

The arguments are the axial separation (1–12), random seed, attempt limit, number of sampled orbits (4–7), and boundary preference (0–10). Odd separations shift the center to height 5.5. Separation 0 selects ten orbits without axial points, targeting 40. Exit code 1 means that the attempt limit was reached without a solution.

## How much would a 38-point set have to change?

A valid 38-point set in this grid can share **at most 29 points** with this particular certificate. The following exhaustive check uses substantially more memory than either Python verifier.

```sh
c++ -O3 -std=c++17 neighbors.cpp -o neighbors
python3 -c 'import json; [print(*p) for p in json.load(open("points.json"))]' | ./neighbors
```

For each of the 2,160 outside points, [neighbors.cpp](neighbors.cpp) lists every quadruple of original points that would form a forbidden five with it. A deletion set permits the outside point precisely when it meets every such quadruple. For each deletion count $k$ from 0 through 7, the program groups the permitted outside points by deletion set. It then checks whether any $k+1$ of them work together, testing all new five-subsets involving multiple outside points.

| Deleted points | Deletion sets with at least k + 1 candidates | Successful extensions |
| ---: | ---: | ---: |
| 0 through 4 | 0 | 0 |
| 5 | 13 | 0 |
| 6 | 610 | 0 |
| 7 | 63,166 | 0 |

This rules out reaching 38 while retaining 30 or more of these 37 points. It gives no global upper bound of 37.
