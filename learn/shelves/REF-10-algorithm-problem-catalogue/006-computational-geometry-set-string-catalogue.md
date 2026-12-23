---
id: REF-10.006
title: "Shapes, sets and strings: 25 problems at a glance"
level: L6
book: ADM
pages: [629, 725]
---

Two chapters of the catalogue in one card: geometry, then sets and strings.

> [!picture] A tailor's workshop
> Cutting, laying out, joining: everything needs care at the edges.
>
> | Tailor | Problem |
> |---|---|
> | Measure twice | Robust basic tests |
> | Lay the pattern on as little cloth as possible | Packing |
> | Find the same pattern again | String matching |
> | Shrink the cutting list | Compression |

### Geometry

**Robust basic tests.** Orientation with integers, no `==` for `double`. *See* [[GEO-01.02]], [[GEO-02.06]].

**Convex hull.** *See* [[GEO-02.01]]. **Voronoi and Delaunay.** Which point is nearest, for each spot in the plane? *See* [[GEO-04.05]].

**Triangulation.** Cut a polygon into triangles: `n` corners always give `n − 2`. Cutting off "ears" costs `O(n²)`: an ear is a corner whose triangle contains no other corner.

**Nearest neighbour, range search.** Few dimensions: k-d tree, or sorting with a sweep. *See* [[GEO-04.06]], [[DS-10.06]].

**Point location.** In which region does the point lie? *See* [[GEO-03.02]], [[GEO-04.03]].

**Intersections.** Sweep over the segments. *See* [[GEO-02.03]].

**Bin packing.** Put things into as few boxes as possible. Hard. Sort by size, largest first, and use the first box with room. Boxes of 10 and sizes 3, 3, 3, 7, 7, 7: in the given order you need 4 boxes (9, 7, 7, 7), sorted only 3 (10, 10, 10).

**Medial axis.** The "skeleton" of a shape: all points with two or more nearest points on the border. For a long rectangle it is a line along the middle that forks to the corners. Used for thinning letters in images. On a pixel image: peel off layers with a multi-source BFS and keep the ridges.

**Polygon partitioning.** Cut into few convex pieces. Start from a triangulation and remove cuts that are not needed: this gives at most four times the fewest pieces.

**Simplifying polygons.** Keep the shape with fewer corners. Method of Douglas and Peucker: join start and end, find the point furthest from this line. Is it closer than the tolerance? Then drop all between. Otherwise keep it and treat both halves the same way.

**Shape similarity.** How alike are two shapes? One measure is the Hausdorff distance: for each point of one shape take the distance to the nearest point of the other, and of these the largest, in both directions. For `{0, 1}` and `{0, 5}` on a line it is 4, because 5 is 4 away from 1.

**Motion planning.** Move a robot past obstacles. Trick: shrink the robot to a point and grow the obstacles by its shape (Minkowski sum). Then join visible corners and run Dijkstra. *See* [[GEO-03.03]].

**Line arrangements.** `n` lines cut the plane into at most `1 + n + n(n − 1)/2` parts: 3 lines give 7. **Minkowski sum.** *See* [[GEO-03.03]].

### Sets and strings

**Set cover.** Fewest sets that together contain everything. Greedy, always the set with the most new elements, is at most about `ln n` times worse than the best. *See* [[DP-04.08]].

**Set packing.** As many sets as possible without a common element. With sets of two elements it is matching, and easy. With three it is hard.

**String matching.** *See* [[STR-02.07]]. **Approximate matching.** Edit distance; for a search inside a text let the first row be all zeros. *See* [[DP-02.03]].

**Text compression.** Huffman: short codes for frequent letters. Lempel–Ziv (LZ77): replace a repetition by "go back 3, copy 9". The text `abcabcabcabcx` becomes `a b c (3, 9) x`. The copy may overlap itself. *See* [[GRD-02.04]].

**Cryptography.** Do not invent your own. For contests: modular powers and factoring. *See* [[NT-07.02]], [[REF-15.001]].

**Shrinking an automaton.** Two states are equal if no continuation tells them apart. Start with two groups, accepting and not accepting. Split a group whenever a letter leads its members into different groups. Stop when nothing splits. *See* [[STR-05.05]].

**Longest common subsequence.** *See* [[DP-02.03]]; for a common **substring** use a suffix array ([[STR-06.01]]).

**Shortest common superstring.** A shortest text that contains all given words. Hard, but `O(2ⁿ·n²)` for `n ≤ 15` or so, with the overlaps as distances. Greedy joins the pair with the largest overlap. For `catg`, `ctaagt`, `gcta`, `ttca`, `atgcatc` (25 letters) it finds `gctaagttcatgcatc` with 16, which is the best here.

### Example: shrinking an automaton

Words over `a`, `b` that end in `a`. Someone built three states: start `S`, "last was a" `A` (accepting), "last was b" `B`. Transitions: from each state, `a` leads to `A` and `b` leads to `B`.

Groups at the start: `{A}` and `{S, B}`. In the second group `a` leads both to `A`, and `b` leads both to `B`. Nothing splits. So `S` and `B` are one state, and two states are enough.

> [!watch] Trusting greedy for sets
> Greedy set cover is a good estimate, not the answer. For at most 20 elements calculate exactly over bitmasks.
