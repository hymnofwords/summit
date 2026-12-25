---
id: CMB-04.02
title: "Burnside's lemma (intro)"
level: L5
hard: false
prereqs: [CMB-04.01]
cues: ["count up to rotation", "necklaces", "Burnside lemma", "orbit counting", "distinct under symmetry", "average number of fixed points", "Polya counting"]
---

> [!story] The bead shop
> A shop sells bracelets of four beads in two colours. A bracelet can be turned on the wrist, so `red red blue blue` and `red blue blue red` are the same bracelet. How many different bracelets should the catalogue list?
>
> There are sixteen strings. But sixteen is not the answer, and sixteen divided by four is not either, because some strings look the same when turned.

When different descriptions name the same object, simple division fails as soon as some objects are more symmetrical than others. **Burnside's lemma** fixes this: average, over all symmetries, the number of descriptions that the symmetry leaves unchanged.

### The picture: counting by votes

> [!picture] Every symmetry votes
> Line up all strings. Each rotation puts a tick next to every string it does not change. Add up all ticks and divide by the number of rotations. The result is the number of distinct bracelets.
>
> | In the shop | In the lemma |
> |---|---|
> | the strings | the set `X` |
> | the turns | the group `G` |
> | a turn leaving a string alone | a fixed point |
> | strings that turn into each other | one orbit |
> | average ticks per turn | number of orbits |

![The six distinct four-bead necklaces.](img/necklace.svg)

### The idea in plain words

**Count fixed strings for each symmetry.** For "do nothing", every string is fixed. For a half turn, the string must repeat itself after two places. For a quarter turn, all four beads must match.

**Average the counts.** That average is the number of bracelets.

### A tiny example by hand

> [!pause] Before the table: predict
> How many of the 16 strings stay the same under a half turn?

{{trace: CMB-04/necklace.trace.md}}

The identity fixes 16, the quarter turns fix 2 each, the half turn 4: `(16 + 2 + 4 + 2) / 4 = 6`. The six are `0000, 0001, 0011, 0101, 0111, 1111`.

Why does a quarter turn fix only 2 strings? After the turn, every bead stands where its neighbour was. If nothing looks different, all four beads have one colour: `0000` or `1111`. The half turn only ties opposite beads together. Two colours can then be chosen freely: `0000`, `0101`, `1010`, `1111`.

A plain division `16 / 4 = 4` would be wrong. The necklace `0001` appears as four different strings, but `0101` appears as only two. The average over all turns takes care of both.

### The precise version

**Lemma.** Let a finite group `G` act on a finite set `X`. The number of orbits is

`(1 / |G|) x sum over g in G of |Fix(g)|`,

where `Fix(g)` is the set of elements unchanged by `g`.

**For rotations of length** `n` **over** `k` **letters.** Rotation by `r` splits the positions into `gcd(r, n)` loops, so it fixes `k^gcd(r, n)` strings. Grouping rotations by the value `g = gcd` gives `phi(n / g)` rotations each:

`necklaces = (1 / n) x sum over g dividing n of phi(n / g) x k^g`.

{{code: CMB-04/necklace.teach.cpp region=solve}}

Rules to remember:

1. **The group includes the identity.**
2. **Fixed points come from position loops:** each loop takes one colour.
3. **Divide by** `|G|` at the end, by a modular inverse when working mod a prime.
4. **Loop over divisors,** not over all `n` rotations, when `n` is large.

### Why it works

**In one breath.** Count pairs `(g, x)` with `g x = x` in two ways: by `g` this is the sum of fixed points, by `x` it is the sum of stabiliser sizes, and each orbit contributes exactly `|G|`.

**Proof.** The set of pairs `(g, x)` with `g x = x` has size `sum_g |Fix(g)| = sum_x |Stab(x)|`. For an orbit `O` and `x` in it, the orbit-stabiliser theorem says `|O| x |Stab(x)| = |G|`. So the sum of stabiliser sizes over one orbit is `|O| x |G| / |O| = |G|`. Summing over orbits gives `|G| x (number of orbits)`. Divide.

**Orbit-stabiliser** holds because the group elements sending `x` to a particular `y` form a coset of `Stab(x)`, all of the same size.

**Check on the tiny example.** The orbit of `0101` is `{0101, 1010}`; each is fixed by identity and half turn, so the stabilisers total `2 + 2 = 4 = |G|`. ✓

### What it costs

Trying every divisor is `O(sqrt n)` divisors, each with a fast power and a totient by trial division, so about `O(sqrt n x (sqrt n + log))` in the worst case, tiny for `n` up to `10^12`.

| quantity | method | cost |
|:---|:---|:---|
| brute force | all `k^n` strings | only tiny |
| sum over rotations | `n` terms | `n` up to `10^6` |
| sum over divisors | about `2 sqrt n` terms | `n` up to `10^12` |

### Example problem E1: the bead shop

> **Problem.** Count strings of length `n` over `k` letters up to rotation, modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 10^9`, `1 ≤ k ≤ 10^9`.
>
> Example: `n = 4, k = 2` gives `6`; `n = 6, k = 2` gives `14`.

**Plan.** Enumerate divisors `g`, compute `phi(n/g)`, add `phi(n/g) k^g`, divide by `n`.

**Testing.** The program was compared with a brute force that stores the smallest rotation of every string, up to length 9.

**Contest version.**

{{code: CMB-04/necklace.contest.cpp region=snippet}}

**The division.** `n` is below the prime `10^9 + 7` in the allowed range only if `n < MOD`, which holds here. If `n` could be a multiple of the modulus, the inverse would not exist.

### Worked example: why division alone fails

Three beads, two colours: 8 strings, 3 rotations. `8 / 3` is not even a whole number. Burnside: identity fixes 8, each of the two rotations fixes 2 (all equal), total 12, divide by 3: `4`. These are `000, 001, 011, 111`.

The strings `000` and `111` form orbits of size one, the others orbits of size three. Division would treat every orbit as full size.

### When n is prime

Then every non-identity rotation fixes only the constant strings, and the count is `(k^n - k) / n + k`. Since this must be a whole number, `n` divides `k^n - k`, which is Fermat's little theorem. A combinatorial proof falls out of the counting.

### Adding reflections

A bracelet that can also be flipped over has the **dihedral** group of `2n` symmetries. For `n` odd, each of the `n` reflections passes through one bead and fixes `k^((n+1)/2)` strings. For `n` even, half fix `k^(n/2 + 1)` and half `k^(n/2)`. Average over all `2n`. For `n = 4, k = 2`: rotations total `24`, reflections `2 * 8 + 2 * 4 = 24`, so `48 / 8 = 6`.

### Worked example: how many red beads?

Burnside counts all necklaces together. **Pólya's trick** also tells you how many have three red beads, without a new idea. In a fixed pattern each loop has one colour. So a loop with `L` beads contributes either `L` red beads or none: write `1 + r^L` for it. Multiply over the loops.

For six beads:

| rotations | loops | polynomial |
|:---|:---|:---|
| 1 (no turn) | six of length 1 | `(1 + r)^6` |
| 2 (by 1, 5) | one of length 6 | `1 + r^6` |
| 2 (by 2, 4) | two of length 3 | `(1 + r^3)^2` |
| 1 (by 3) | three of length 2 | `(1 + r^2)^3` |

The number of necklaces with exactly three red beads is the coefficient of `r^3`, averaged over the six rotations: `(20 + 2·0 + 2·2 + 0) / 6 = 4`. With two red ones: `(15 + 0 + 0 + 3) / 6 = 3`. In total, for 0 to 6 red beads: `1, 1, 3, 4, 3, 1, 1`, and that adds up to 14. ✓

Draw the four with three red beads: all adjacent, `RRBRBB`, its mirror image `RRBBRB`, and every second one. If you may turn the necklace over, the middle two become the same, and 3 remain.

### Why an orbit counts exactly once

Take the pattern `RBBRBB`. Turning it by three places changes nothing. So of the six rotations, two leave it alone, and it has only `6 / 2 = 3` different pictures. Every one of these three pictures is again left alone by two rotations. So the whole group of pictures contributes `3 · 2 = 6` to the count of pairs "rotation, fixed pattern".

The pattern `RBBBBB` has six different pictures, each fixed only by "no turn". Contribution `6 · 1 = 6`. For `RRRRRR` it is `1 · 6 = 6`.

**Always 6.** That is the whole secret: number of pictures times number of rotations that fix each is the size of the group. So adding up the fixed patterns of all rotations counts each necklace six times, and you divide by 6.

This also shows why dividing 64 by 6 does not work. It would be right only if every necklace had six pictures. The symmetric ones have fewer.

Division is then right for exactly one reason, and you know it.

### Where the picture breaks

> [!picture] Where voting stops being easy
> Burnside needs a group.
>
> | The picture says | What to remember |
> |---|---|
> | the turns form a group | composing two allowed moves must give an allowed move |
> | fixed strings are easy to count | with limits on colour counts, count loops by size and use a DP |
> | colours are free | constraints such as "no two neighbours equal" change `Fix(g)` |
> | the average is exact | under a modulus, divide with an inverse, not integer division |

### Mistakes and misconceptions

> [!watch] Dividing the number of strings by the number of turns
> `16 / 4 = 4`, but there are 6 necklaces of four beads. `0000` has only one form, not four, so it counts only as a quarter. Burnside repairs this: add the fixed strings of **each** turn, `16 + 2 + 4 + 2 = 24`, and divide then.

> [!watch] Using `k^r` for the turn by `r`
> A turn by 3 of 4 beads links all of them in one cycle, so it fixes 2 strings, not `2^3 = 8`. The sum would be 30, which 4 does not even divide. The number of cycles is `gcd(3, 4) = 1`. A sum that does not divide is a good alarm.

> [!watch] Forgetting reflections
> For three beads and three colours there are 11 necklaces but only 10 bracelets, since `abc` and `acb` are mirror images. If the ring can be turned over, the group has `2n` moves. Look in the statement for "flip" or "turn over".

> [!watch] Using `phi(g)` instead of `phi(n / g)`
> For `n = 4` the turns with gcd 1 are 1 and 3: two of them, `phi(4) = 2`. With `phi(1) = 1` you count one and lose a turn. Check: the numbers must add up to `n`, here `phi(4) + phi(2) + phi(1) = 2 + 1 + 1 = 4`.

> [!watch] Ordinary division after the remainder
> Modulo 7 the sum 24 is 3, and `3 / 4` gives 0 as an integer, not 6. After reducing, the number has lost its divisibility. Multiply by the inverse of 4, which is 2: `3 · 2 = 6`.

> [!watch] Counting the identity twice
> A loop from `r = 0` to `r = n` contains "no turn" two times. The sum is `24 + 16 = 40`, and `40 / 4 = 10`. The turns are `0, …, n - 1`, or `1, …, n`, but not both ends.

> [!watch] Keeping `k^cycles` when the colours are limited
> With exactly two black beads of four, the number of strings is 6. The half turn fixes 2 of them, a quarter turn none: `(6 + 0 + 2 + 0) / 4 = 2`. The power formula allows any number of black beads. Count for each turn how the cycles can make exactly two.

### Check yourself

**1. Predict.** Necklaces of 2 beads and 3 colours?

<details class="answer">
<summary>(9 + 3) / 2</summary>

`6`: `(9 + 3) / 2`. The full 9 strings are fixed by the identity, and 3 by the half turn.

</details>

**2. True or false.** The number of fixed points of the identity is `|X|`.

<details class="answer">
<summary>Nothing moves</summary>

True. Doing nothing changes no object, so all of them are fixed.

</details>

**3. Find the bug.** `total += power(k, r)` for `r = 0..n-1`.

<details class="answer">
<summary>Loops</summary>

For the turn by `r`, the number of independent places is `gcd(r, n)`, not `r`. For 6 beads and `r = 4` there are 2 cycles. For `r = 0` it is `n`.

</details>

**4. What changes if...** the beads cannot be turned?

<details class="answer">
<summary>Trivial group</summary>

Then the only move is the identity, nothing is merged, and the answer is `k^n`.

</details>

**5. Compute by hand.** `n = 6, k = 2`.

<details class="answer">
<summary>Divisors 1, 2, 3, 6</summary>

`(2*2 + 2*4 + 1*8 + 1*64) / 6 = 84 / 6 = 14`.

</details>

**6. Explain it back.** Why does each orbit contribute `|G|` to the pair count?

<details class="answer">
<summary>Orbit-stabiliser</summary>

A colouring in an orbit of size `s` is fixed by `|G| / s` turns. There are `s` such colourings, so together they give exactly `|G|`, whatever `s` is.

</details>

### Worked example: every rotation of six beads

For `n = 6` and two colours, list each rotation with its loops.

| rotation r | gcd(r, 6) | strings fixed |
|:---:|:---:|:---:|
| 0 | 6 | 64 |
| 1 | 1 | 2 |
| 2 | 2 | 4 |
| 3 | 3 | 8 |
| 4 | 2 | 4 |
| 5 | 1 | 2 |

The total is `84`, and `84 / 6 = 14`. Grouping by gcd gives the divisor form: gcd 6 occurs once, gcd 3 once, gcd 2 twice, gcd 1 twice, which are `phi(1), phi(2), phi(3), phi(6)`.

A rotation by 2 on six positions joins `0, 2, 4` into one loop and `1, 3, 5` into another. Two loops, two free colours, four strings: `000000, 101010, 010101, 111111`.

### Aperiodic necklaces

Some problems count strings whose rotations are all different. Let `A(n)` be the number of necklaces with no smaller period. Every string has a smallest period `d` dividing `n`, so `k^n = sum over d dividing n of d x A(d)`. Möbius inversion, [[NT-05.04]], gives `A(n) = (1/n) x sum over d dividing n of mu(d) k^(n/d)`. For `n = 4, k = 2`: `(16 - 4 + 0) / 4 = 3`, the necklaces `0001, 0011, 0111`. These are the **Lyndon words**.

The total number of necklaces is then `sum over d of A(d)`: `A(1) + A(2) + A(4) = 2 + 1 + 3 = 6`. It agrees with Burnside.

### A test you can always run

The Burnside sum must be divisible by `|G|` when computed with exact integers. If your total is not a multiple of the group size, a fixed-point count is wrong. Run this check on small cases before switching to modular arithmetic, where the division always "works" and hides the bug.

### Change one thing

Exactly two beads are red, the rest blue, `n = 6`. Predict the count. Only rotations whose loop sizes can sum to two red beads fix anything: identity fixes `C(6,2) = 15`, the half turn fixes `3`, the others `0`: `(15 + 3) / 6 = 3`.

### Variants and extensions

- **Pólya's theorem.** Replace each cycle of length `ℓ` by `xˡ + yˡ + …`. The result tells how many patterns use each number of each colour ([[CMB-05.01]]).
- **Cubes.** A cube has 24 rotations. Counting the face cycles of each gives `(k⁶ + 3k⁴ + 12k³ + 8k²)/24` colourings with `k` colours.
- **Graphs without names.** The group is all `n!` renamings, acting on pairs of vertices. For small `n`, group the renamings by cycle type.
- **Grids.** A square grid has four rotations. See [[CMB-04.04]].

### What to practise next

- Count 3-colour necklaces of length 3 by hand.
- Code the dihedral version.
- Continue with bracket prefixes.

### Quick recap

- Orbits = average number of fixed points.
- Rotations fix `k^gcd`.
- Sum over divisors with `phi`.
- Reflections add the dihedral half.
