# 37 points in a 13 × 13 × 13 grid

**No five of these points lie on the same sphere or plane.** This proves **C(13) ≥ 37** for [AlphaEvolve Problem 60](https://google-deepmind.github.io/alphaevolve_repository_of_problems/problems/60.html). No claim of optimality.

[All 37 points](points.json) · [Issue #42](https://github.com/google-deepmind/alphaevolve_repository_of_problems/issues/42) · [Original comment](https://github.com/google-deepmind/alphaevolve_repository_of_problems/issues/4#issuecomment-7796681848) · [По-русски](README.ru.md)

## Build the set

Start with the center $(6,6,6)$ and these nine points.

```text
(12, 0,11)    (7, 1,12)    (11, 2,12)
(10, 8,10)   (12, 1, 8)     (8, 5,10)
( 8, 9, 7)   (11, 9,11)    (12, 5, 9)
```

Apply this rule three times to each of the nine points. Keep each new point.

$$
T(x,y,z)=(12-y,x,12-z)
$$

Each step turns the point 90° around the vertical axis, then reflects it across the plane $z=6$. A fourth step returns to the starting point. Each group of four is called an orbit. The center stays fixed, giving **1 + 9 × 4 = 37** points.

Coordinates run from 0 to 12. Add 1 to each coordinate to use the problem’s 1 to 13 range.

## Check the result

Run either script with Python 3.8 or later. No packages are needed.

```sh
python3 verify.py
python3 independent.py
```

Both check that the points are distinct and on the grid. Both test **all 435,897 groups of five** using exact integers. The smallest absolute value of the determinant is **2**, so no group fails the test.

<details>
<summary>How one determinant checks both spheres and planes</summary>

For each of five points, write one row $(x,y,z,x^2+y^2+z^2,1)$. The determinant is zero exactly when all five satisfy

$$
A(x^2+y^2+z^2)+Bx+Cy+Dz+E=0
$$

with at least one nonzero coefficient. If $A=0$, this is a plane. Otherwise, completing the square gives a sphere.

[verify.py](verify.py) uses cofactor expansion and requires exactly 37 points. [independent.py](independent.py) uses Bareiss elimination and accepts 37 or more. Both take an optional JSON file path. Points 1, 14, 22, 27 and 30 in the file give the minimum, counting from 1.

</details>

## Two more results

**This set has four symmetries, the most possible.** They are the identity, $T$, $T^2$ and $T^3$.

<details>
<summary>Proof for any set of at least 32 points with the same restriction</summary>

Let $g$ count all distance-preserving maps of space that carry the set onto itself. This number is finite because the points span space, so their images determine the map.

Every symmetry fixes the center of mass. All images of a point lie at the same distance from that center. They share a sphere unless the point is the center itself. So each orbit has at most four points.

Suppose $g>4$. If a point has $r$ distinct images, each occurs equally often among the $g$ maps. So $s=g/r$ maps fix the point. Thus $s \ge g/4$ and $s \ge 2$. Excluding the identity leaves at least $s-1 \ge s/2 \ge g/8$ symmetries fixing each point.

Conversely, only the identity can fix four points that do not lie in a plane. Every other symmetry therefore fixes at most four points of the set. Count each time a symmetry other than the identity fixes a point. The two bounds contradict each other for $n \ge 32$ points.

$$
4g \le ng/8 \le 4(g-1).
$$

</details>

**Any valid set of 38 points in this grid can keep at most 29 of these 37.** Reaching 38 would require removing at least eight points and adding at least nine.

<details>
<summary>How to check every replacement of up to seven points</summary>

For each of the 2,160 unused grid points, [neighbors.cpp](neighbors.cpp) finds every group of four that would make a forbidden five with it. To add that point, at least one member of each such group must go.

For each choice of $k$ points to remove, the program checks whether $k+1$ new points can fit together. It also tests groups of five containing multiple new points.

| Removed | Choices with enough candidates | Ways to reach 38 |
| ---: | ---: | ---: |
| 0–4 | 0 | 0 |
| 5 | 13 | 0 |
| 6 | 610 | 0 |
| 7 | 63,166 | 0 |

This check needs more memory than the Python scripts.

```sh
c++ -O3 -std=c++17 neighbors.cpp -o neighbors
python3 -c 'import json; [print(*p) for p in json.load(open("points.json"))]' | ./neighbors
```

</details>

<details>
<summary>Run the original search or look for larger sets</summary>

[roto.cpp](roto.cpp) first checks which pairs and triples of orbits fit together. With random seed 333, it picks five orbits, favoring points near the edge of the cube, then tries the remaining choices. Only the search order uses floating point. All geometry uses integers.

```sh
c++ -O3 -std=c++17 roto.cpp -o roto
./roto > replay.json && python3 verify.py replay.json
```

To search for 38, replace the center with two points on the vertical axis. This example uses $(6,6,9)$ and $(6,6,3)$.

```sh
./roto 6 6283 100000 5 3 > candidate.json && python3 independent.py candidate.json
```

The arguments are distance between the two points (1–12), random seed, attempt limit, number of orbits picked at random (4–7), and preference for outer points (0–10). Odd distances shift the center to height 5.5. Distance 0 searches for 40 points in ten orbits. Exit code 1 means the search ran out of attempts.

</details>
