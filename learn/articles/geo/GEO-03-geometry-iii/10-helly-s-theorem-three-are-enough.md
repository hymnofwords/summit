---
id: GEO-03.10
title: "Helly's theorem: when any three agree, all agree"
level: L7
hard: false
prereqs: [GEO-03.01, GEO-03.05]
cues: ["Helly's theorem", "any three have a common point", "a line that crosses all segments", "it is enough to check triples", "smallest radius for all points", "witness of three constraints"]
---

> [!story] The club that wants to meet
> Each member of a club is free during one period of the evening. The chairperson checks pairs: Ada and Ben share some time, Ben and Cem share some time, Ada and Cem too, and so on for each pair. Must there be a moment at which **everyone** is free?
>
> For periods of time the answer is yes, always. Now the members mark areas on a city map where they could meet. Each two areas overlap. Is there a place that suits everyone? This time the answer can be no. But if each **three** areas share a point, and the areas have no dents, it is yes again.

### The picture

> [!picture] Overlapping rugs
> Put round and rectangular rugs on the floor. A place where all rugs overlap is a common point.
>
> | On the floor | In the theorem |
> |---|---|
> | a rug without dents or holes | a convex set |
> | a place covered by all rugs | a common point |
> | three rugs that overlap in pairs around a gap | pairs are not enough in the plane |
> | rugs in a narrow corridor | intervals on a line, where pairs are enough |

![Three discs overlap in pairs but leave a gap in the middle](img/helly.svg)

### The idea in plain words

**Helly's theorem.** Given finitely many convex sets, at least three of them, in the plane. If each three have a common point, then all have a common point.

On a line, two takes the place of three. In space it is four. In `d` dimensions it is `d + 1`.

Why is this of any use? It turns a question about **all** sets into questions about **small** groups. And it works backwards too: if there is no common point, there are three sets that prove it. So a proof of impossibility is always short.

### A tiny example by hand

Three discs with radius 1.1 around the corners of a triangle with sides of length 2. Each two overlap, because `1.1 + 1.1 > 2`. A common point would have to be within 1.1 of all three corners. The best place is the centre of the triangle, at the distance `2/√3 = 1.155` from each corner. That is too far. So each two agree, but the three do not.

With radius 1.2 the centre works. Now add a fourth disc of radius 1.2. If each three of the four have a common point, you do not have to test all four together. Helly promises it.

> [!pause] Four intervals on a line overlap in pairs. Where is a point that lies in all of them?
>
> <details class="answer">
> <summary>Answer</summary>
>
> At the largest left end. Let it be the left end of the interval `A`. Each other interval starts no later than that. And as it overlaps with `A`, it ends no earlier. So it contains the point.
>
> </details>

### The precise version

| Sets | Enough to check | Remark |
|---|:---:|---|
| intervals on a line | 2 | |
| rectangles with sides parallel to the axes | 2 | each axis on its own |
| convex sets in the plane | 3 | |
| convex sets in space | 4 | |
| subtrees of a tree | 2 | see below |
| arcs of a circle | none | a circle is not a line |

Two conditions must not be forgotten: the sets are **convex**, and there are finitely many of them (or they are closed and bounded).

### Why it works

I show the step from three to four sets; the rest is repetition. Let `A, B, C, D` be convex, and let each three share a point. So choose

- `a` in `B, C, D`,
- `b` in `A, C, D`,
- `c` in `A, B, D`,
- `d` in `A, B, C`.

Four points in the plane. There are two cases.

**One point lies in the triangle of the others,** say `d` in the triangle `a b c`. All three corners belong to `D`. As `D` is convex, the triangle lies in `D`, and `d` as well. But `d` also belongs to `A, B, C`. So `d` lies in all four.

**The four points form a convex quadrilateral.** Then the diagonals cross, say `ab` and `cd`, at the point `p`. Both `a` and `b` lie in `C` and in `D`, so `p` does too. Both `c` and `d` lie in `A` and in `B`, so `p` does too. Again `p` lies in all four.

For more than four sets, replace two of them by their intersection. It is convex, and the four-set case shows that each three still share a point.

**In one breath.** Four points in the plane always split into two groups whose hulls meet, and the meeting point lies in everything.

That splitting of four points has a name of its own: **Radon's theorem**.

### What it costs

Testing all triples costs `O(n³)`, fine for `n` up to about 300. The true value of the theorem is not the triple loop, but the insight behind it:

- a proof that checking small groups is enough,
- a short witness: "these three conditions contradict each other",
- the reason why randomised methods work: the answer is decided by at most three of the `n` conditions ([[GEO-03.05]]).

### Example problem E1: a straight road through all gates

> **Problem.** `n` vertical gates stand in a plane. Gate `i` reaches from `(x_i, lo_i)` to `(x_i, hi_i)`, and all `x_i` are different. Is there a straight line that passes through all gates?
>
> Limits: `n ≤ 200`, coordinates up to `10^6`.
>
> Example: the gates `(0, 1–3), (1, 2–4), (3, 3–5), (4, 1–4)` allow it: the line `y = 3`.

**From first reading to a plan.** Where are the convex sets? The gates themselves are the wrong ones: they do not even touch. Look at the unknown thing, the line `y = s·x + t`. It has two numbers, `s` and `t`, so each line is a **point** in a plane with the axes `s` and `t`. Gate `i` demands `lo_i ≤ s·x_i + t ≤ hi_i`. That is a strip between two parallel lines: convex!

So "one line through all gates" means "one point in all strips". By Helly, it is enough that each three gates allow a line. Strips go on for ever, but the theorem holds for finitely many sets of any size.

**Three gates.** Sort them by `x`. All lines through the two outer gates reach, at the middle `x`, exactly the interval between the two lowest and the two highest ends. The middle gate must meet this interval. After multiplying with the distances, all numbers are integers.

{{code: GEO-03/helly.main.cpp region=road}}

With values up to `10^6` the products stay below `10^13`. For large `n`, half-plane intersection on the strips ([[GEO-03.01]]) or a hull of the lower and the upper ends is faster. But the triple loop is ten lines long, exact, and a perfect test partner for the fast version.

> [!pause] Why does it matter that the line is written as `y = s·x + t`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Because then each condition is linear in `s` and `t`, and a linear condition describes a convex set. With the angle as the unknown, the sets would be curved, and the theorem might not apply.
>
> </details>

### Example: the smallest radius is decided by three points

A radio mast must reach all villages. What is the smallest radius `R`?

For a fixed `R`, draw a disc with the radius `R` around each village. The mast must stand in all discs. Discs are convex. By Helly, a place for all exists if and only if there is one for each three villages. So

$$R = \max_{\text{triples}} \; (\text{smallest radius for these three}).$$

{{code: GEO-03/helly.main.cpp region=mast}}

For a triangle with an obtuse or right angle, half the longest side is enough. Otherwise it is the radius of the circle through the corners, `uvw / (4 · area)`.

For the corners of the 4 by 3 rectangle, each three form a right triangle with the longest side 5. So `R = 2.5`, for all four as well ✓.

For large `n` use Welzl's method. Its expected time is linear **because** only three points decide.

### Example: subtrees of a tree

The same thing happens in trees, and there it is far more useful. **If each two of several subtrees share a vertex, all of them share a vertex.** The sets here are connected parts of a tree, and paths are a special case.

Typical task: `k` paths in a tree are given. Is there a vertex on all of them? You may intersect them one after the other: the intersection of two paths is again a path or empty. Helly explains why "each two paths meet" already settles it.

**Why?** Root the tree. Look at the subtree whose highest vertex `v` lies deepest. Each other subtree meets it, so it has a vertex below or at `v`. Its own highest vertex is not deeper than `v`, and it is connected. So it passes through `v`.

This is the same argument as "the largest left end" on the line. A line is a tree too.

### How to recognise it

1. **"For all" plus "there is one point, line or moment".** Write down the set of good choices for each condition.
2. **Are these sets convex** in the space of the unknowns? How many unknowns are there? With `d` of them, groups of `d + 1` decide.
3. **Minimise the maximum of convex functions.** At most `d + 1` of the functions decide the optimum.

On modern sites the theorem is seldom the solution by itself. It explains why a simple check is right, and it helps with constructive tasks: "print three conditions that contradict each other".

### Where the picture breaks

> [!picture] Where the rugs mislead
>
> | The picture suggests | What is true |
> |---|---|
> | any rugs will do | one L-shaped rug is enough to destroy the theorem |
> | the common point can be seen | the theorem says that it exists, not where |
> | the sets are shapes on the floor | often they live in the plane of the unknowns, as with the gates |

### Mistakes and misconceptions

> [!watch] Checking pairs in the plane
> Three discs with radius 1.1 stand on the corners of a triangle with side 2. Each two overlap, because `2.2 > 2`. But the centre is 1.155 away from each corner, so no point lies in all three. On a line, pairs are enough. In the plane, test all **triples**.

> [!watch] Sets with dents
> Take the four sets `{1,2,3}`, `{1,2,4}`, `{1,3,4}` and `{2,3,4}`, where the numbers stand for four points. Each three sets share a point, but no point is in all four. These sets are not convex, and the proof breaks. Check that each set contains the whole segment between any two of its points.

> [!watch] Arcs on a circle
> Three arcs of 130 degrees can cover the circle and overlap in pairs without a common point. Cut the circle open only if some point is free.

> [!watch] Looking at the wrong space
> You look for a line through many gates. In the picture, the gates are segments, and no common point exists. But a line is described by two numbers, slope `s` and height `t`. In the plane of `(s, t)`, each gate is a convex strip. Ask what is unknown, and draw the picture there.

> [!watch] Infinitely many sets
> The half-lines `[1, ∞), [2, ∞), [3, ∞), …` overlap in every finite group: the largest left end lies in all of them. But any number you name is too small for some later half-line. Helly's theorem needs finitely many sets, or closed and bounded ones. In contests, the number is always finite.

> [!watch] Rounding in the triple test
> A line that just touches three gates is allowed. With `double`, `0.1 + 0.2 > 0.3` is true, and the line is refused by a tiny amount. One such refusal turns the whole answer into "no". The inputs are whole numbers, so multiply out the fractions and compare exactly, as the code does.

> [!watch] Using the triple loop for large input
> `n = 2000` gives more than `10^9` triples. Use the theorem for the proof, and a hull or half-planes for the program.

### Check yourself

**1. Compute by hand.** The intervals `[1, 6], [4, 9], [3, 5], [2, 8]`: which points are common?

<details class="answer">
<summary>Answer</summary>

Largest left end 4, smallest right end 5. So `[4, 5]`.

</details>

**2. Predict.** 100 axis-parallel rectangles overlap in pairs. Is there a common point?

<details class="answer">
<summary>Answer</summary>

Yes. The `x` ranges overlap in pairs, so they have a common `x`. The same holds for `y`.

</details>

**3. True or false.** If each two of five discs overlap, some point lies in all five.

<details class="answer">
<summary>Answer</summary>

False. Three discs around a triangle, as in the picture, are already a counterexample.

</details>

**4. Find the bug.** A program checks for the gates only neighbouring triples `i, i+1, i+2`.

<details class="answer">
<summary>Answer</summary>

All triples are needed. Gates that climb gently at first and fall later can fit in all neighbouring triples and fail for the outer ones.

</details>

**5. Explain it back.** Why does a contradiction always have a short proof?

<details class="answer">
<summary>Answer</summary>

If no point lies in all sets, then by the theorem some three have no common point. Naming these three is the proof.

</details>

**6. What changes if.** you look for a parabola `y = a·x² + s·x + t` through all gates?

<details class="answer">
<summary>Answer</summary>

There are three unknowns, and the conditions are still linear in them. So groups of four gates decide.

</details>

**7. Transfer.** `n` points are given, and a tolerance `e`. Is there a line with a vertical distance of at most `e` to each point?

<details class="answer">
<summary>Answer</summary>

Replace each point by the gate from `y - e` to `y + e`. That is E1.

</details>

### Change one thing

Two gates may now have the same `x`. Predict what the triple test needs.

If all three have the same `x`, they must overlap as intervals. If two of them share an `x`, these two must overlap, and any third gate can then be reached. So handle equal `x` first: replace such gates by their common part, or say "no" if it is empty.

### Quick recap

- Convex sets in the plane: if each three share a point, all do. On a line two are enough, in `d` dimensions `d + 1`.
- Impossible means: three conditions already contradict each other.
- Look for the convex sets in the space of the unknowns.
- The smallest enclosing circle is decided by at most three points.
- Subtrees of a tree: pairs are enough.
