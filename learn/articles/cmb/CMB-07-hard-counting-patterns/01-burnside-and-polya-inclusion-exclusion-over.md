---
id: CMB-07.01
title: "Burnside, Pólya and inclusion–exclusion"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["Burnside lemma", "Polya enumeration", "necklaces", "counting up to symmetry", "inclusion-exclusion over subsets"]
---

> [!story] The bead shop
> A shop sells rings of four beads in two colours. A customer calls two rings the same if one can be turned into the other. How many different rings must the shop keep in stock?
>
> There are 16 ways to colour four places. Dividing by the four rotations gives 4. But the true number is 6. The division fails because some rings look the same after a turn: the all-white ring is one string and not four.

Burnside's lemma repairs the division. And its companion in this lesson, inclusion–exclusion, repairs another kind of double counting: objects that break several rules at once.

### The picture: turn the ring and look

> [!picture] Which strings does a turn leave alone?
> Take one rotation at a time. Count the strings that look the same after it. Then take the average over all rotations.
>
> | In the shop | In the mathematics |
> |---|---|
> | a string of beads in fixed places | a colouring |
> | one way of turning the ring | an element of the group `G` |
> | "looks the same after this turn" | a fixed point of this element |
> | places that move onto each other | a cycle of the element |
> | a type of ring | an orbit |

![A rotation by r splits n beads into gcd(r, n) cycles](img/burnside.svg)

### The idea in plain words

A string that a rotation leaves unchanged must have the same colour on all places of a cycle. So you count the cycles, and each cycle has a free choice of colour. Do that for every rotation. The average of these numbers is the number of rings.

### A tiny example by hand

{{trace: CMB-07/burnside.trace.md}}

A turn by one place moves every bead onto its neighbour, so all four must agree: 2 strings. A half turn pairs opposite beads: `2·2 = 4`. The average is `24/4 = 6`.

> [!pause] Predict first
> For three beads and two colours, what are the numbers for the three rotations, and how many rings are there?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 8, 2 and 2. The average is `12/3 = 4`: no black bead, one, two or three.
>
> </details>

### The precise version

Let a finite group `G` act on a set of colourings. Two colourings count as the same if some element of `G` takes one to the other. Then

`number of classes = (1/|G|) · Σ over g in G of (number of colourings fixed by g)`.

If `g` has `c(g)` cycles on the places and each place can have `k` colours, then `g` fixes `k^c(g)` colourings.

For the rotations of a ring with `n` places, the rotation by `r` has `gcd(r, n)` cycles.

{{code: CMB-07/burnside.teach.cpp region=solve}}

For `r = 0`, `gcd(0, n) = n`: the rotation that does nothing fixes all `k^n` strings.

**Large n.** Many rotations have the same `gcd`. For a divisor `d` of `n`, exactly `φ(n/d)` rotations have `gcd = d`. So the sum becomes `(1/n) · Σ over d | n of φ(n/d) · k^d`. A number up to 10^9 has at most 1,344 divisors, so this is fast.

### Why it works

**In one breath.** Count the pairs "rotation, string it leaves alone" in two ways. Each ring contributes the same number of pairs.

**In more detail.** Take a class with `m` strings. By turning a fixed string `x` through all of `G`, each of the `m` strings appears equally often, namely `|G|/m` times. In particular `x` itself is reached by `|G|/m` elements: these are the ones that fix `x`. The class has `m` strings, each with `|G|/m` such elements. So the class contributes `m · |G|/m = |G|` pairs, however large it is. The total number of pairs is `|G|` times the number of classes. Counted by elements, it is `Σ fixed(g)`. Divide by `|G|`.

**Why "equally often"?** If `g` takes `x` to `y`, then all elements that take `x` to `y` are `g` after an element that fixes `x`. So there are as many of them as elements that fix `x`.

**Check on the tiny example.** The all-white ring has one string and four rotations that fix it: 4 pairs. The ring with one black bead has four strings, each fixed only by the zero rotation: 4 pairs. ✓

### What it costs

`O(n log n)` for the direct sum over all rotations with fast powers. With divisors, the factorisation of `n` dominates: `O(√n)`.

### Example problem E1: the rings

> **Problem.** Count the rings with `n` beads in `k` colours. Rotations count as the same. Print the number modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 8`, `k ≤ 4`.
>
> Example: `4 2` gives 6; `1 5` gives 5.

**From first reading to a plan.** "Count as the same if" is the signal. Write the list of all symmetries **before** any formula. Read whether the ring may also be turned over.

**Testing.** All strings are generated, and each marks all its rotations. The number of unmarked beginnings is the answer.

{{code: CMB-07/burnside.contest.cpp region=snippet}}

### Turning the ring over

A bracelet can also be flipped. Then the group has `2n` elements: `n` rotations and `n` reflections.

- `n` odd: each axis goes through one bead. There are `(n + 1)/2` cycles for each of the `n` reflections.
- `n` even: half of the axes go through two beads, with `n/2 + 1` cycles. The other half goes between beads, with `n/2` cycles.

For `n = 6` and two colours: the rotations give the sum 84, so 14 rings. The reflections add `3·16 + 3·8 = 72`. `(84 + 72)/12 = 13` bracelets.

### Pólya: counting with a given number of each colour

How many rings have exactly two white and two black beads? Replace "2 choices per cycle" by a record of what the choice uses. A cycle of length `L` uses `L` beads of one colour, so it contributes `w^L + b^L`.

- zero rotation: `(w + b)^4`
- the two quarter turns: `w^4 + b^4` each
- half turn: `(w² + b²)²`

We need the coefficient of `w²b²`: 6, 0, 0 and 2. The average is `8/4 = 2`: `WWBB` and `WBWB`. This refined version is **Pólya's theorem**.

> [!pause] Quick check
> How many rings have three white beads and one black one? Use the same four expressions.
>
> <details class="answer">
> <summary>Answer</summary>
>
> The coefficient of `w³b` is 4, 0, 0 and 0. `4/4 = 1`.
>
> </details>

**Other groups.** The rotations of a cube act on its six faces. There are 24: one identity with 6 cycles, 6 quarter turns with 3, 3 half turns about faces with 4, 8 turns about corners with 2, and 6 about edges with 3. So the number of colourings is `(k^6 + 3k^4 + 12k^3 + 8k^2)/24`. For `k = 2` this is 10.

### Inclusion–exclusion: when several rules can break

Now a different question: how many strings of length `n` over `k` letters use **every** letter? Let `S` be a set of letters that are missing for certain. There are `(k − |S|)^n` such strings. A string that misses exactly `m` letters is counted for each subset `S` of these `m`. With the sign `(−1)^|S|` the total is `Σ (−1)^j·C(m, j)`, which is 1 for `m = 0` and 0 otherwise. So only the good strings remain:

`Σ over j of (−1)^j · C(k, j) · (k − j)^n`.

For `n = 4`, `k = 2`: `16 − 2·1 = 14`. ✓ (All strings except `aaaa` and `bbbb`.)

**Two shapes of the sum.** If the count depends only on the **size** of `S`, there are `k + 1` terms. If it depends on `S` itself, there are `2^k`, which is fine up to about `k = 20`. Example: how many numbers up to 100 are divisible by none of 2, 3, 5? `100 − 50 − 33 − 20 + 16 + 10 + 6 − 3 = 26`.

**Exactly m.** Let `T_j` be the sum over all sets `S` of size `j` of the objects that break at least the rules in `S`. Then exactly `m` rules are broken by `Σ over j ≥ m of (−1)^(j−m) · C(j, m) · T_j` objects.

### Where the picture breaks

> [!picture] Where the shop differs
> The lemma needs a complete group and colourings that the group really moves.
>
> | The picture suggests | What is true |
> |---|---|
> | the customer may allow just a quarter turn | then a half turn is allowed too; the list must be closed under doing one after another |
> | only the colours of single beads count | conditions such as "neighbours differ" change the number of fixed colourings |
> | the average is always whole | only with a complete group; a fraction shows that an element is missing |
> | symmetry and forbidden things are the same problem | one averages, the other alternates signs |

### Mistakes and misconceptions

> [!watch] Dividing the number of strings by the size of the group
> `16/4 = 4`, not 6. It would be right only if every string had `|G|` different images.

> [!watch] Forgetting the zero rotation
> Without it, the sum in the example is 8 and the result 2. The element that does nothing belongs to every group and gives the largest term.

> [!watch] Dividing modulo p with `/`
> The sum has been reduced, so it is no longer divisible by `n` as a number. Multiply by the inverse of `n`. If `n` is a multiple of the modulus, no inverse exists. Then compute the sum modulo `n·p` and divide.

> [!watch] Counting flips that the statement does not allow
> For `n = 6` and two colours the answers are 14 with rotations only and 13 with flips. For `n ≤ 5` and two colours both numbers agree, so small samples do not show the difference.

> [!watch] Using `k^(n/g)` in place of `k^g`
> For `n = 4`, `r = 2`: the cycles have length 2 and there are 2 of them, so both give 4. For `n = 6`, `r = 2`, the right value is `2^2 = 4` and the wrong one is `2^3 = 8`.

> [!watch] Losing a sign in inclusion–exclusion
> Sets of odd size are subtracted. For `n = k = 1`, the formula must give `1 − 0 = 1`. Test this case.

> [!watch] Treating `0^0` as 0
> In the surjection formula for `n = 0`, `k = 0`, there is exactly one empty string. The power function returns 1 for the exponent 0, which is what the formula needs.

### Check yourself

**1. Compute by hand.** Rings with 3 beads and 3 colours.

<details class="answer">
<summary>Answer</summary>

`(27 + 3 + 3)/3 = 11`.

</details>

**2. Compute by hand.** Strings of length 5 that use all of three letters.

<details class="answer">
<summary>Answer</summary>

`243 − 3·32 + 3·1 = 150`.

</details>

**3. Predict.** For a prime number `n`, how does the formula simplify?

<details class="answer">
<summary>Answer</summary>

`(k^n + (n − 1)·k)/n`. All rotations except zero have one cycle. Since the result is whole, `k^n − k` is divisible by `n`: Fermat's little theorem.

</details>

**4. True or false.** The fixed strings must be counted for each class.

<details class="answer">
<summary>Answer</summary>

False. They are counted for each element of the group. The classes are the unknown.

</details>

**5. Find the bug.** A learner counts bracelets with `n = 4` and adds four reflections with 2 cycles each.

<details class="answer">
<summary>Answer</summary>

Two axes go through two beads and have 3 cycles. The sum is `24 + 8 + 8 + 4 + 4 = 48`, and `48/8 = 6`.

</details>

**6. What changes if.** neighbouring beads must have different colours?

<details class="answer">
<summary>Answer</summary>

A rotation with `d` cycles then fixes as many strings as a ring of `d` places has proper colourings: `(k − 1)^d + (−1)^d·(k − 1)`. The average is taken as before.

</details>

**7. Explain it back.** Why does a class with few strings not count less?

<details class="answer">
<summary>Answer</summary>

Each of its strings is fixed by more elements. Few strings times many elements gives `|G|` again.

</details>

### Change one thing

You want to count graphs with `n` vertices, where the names of the vertices do not matter. Predict the group and the places.

The group is all `n!` orders of the vertices. The places are the **pairs** of vertices, and the two colours are "edge" and "no edge". For `n = 3`: the identity fixes 8 graphs, each of the three swaps `2^2 = 4`, and each of the two rotations 2. `(8 + 12 + 4)/6 = 4`. Orders with the same cycle lengths give the same number, so one goes through the partitions of `n` instead of `n!` orders.

### Quick recap

- "The same if" means: average the fixed colourings over the whole group.
- Fixed colourings: one free choice per cycle.
- Rotations have `gcd(r, n)` cycles; group them by divisors for large `n`.
- Pólya replaces the number of colours by a record of what is used.
- "None of these" means: alternate signs over the sets of broken rules.
