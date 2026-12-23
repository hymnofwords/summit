---
id: ADH-03.05
title: "Permutation patterns"
level: L2
hard: false
prereqs: [ADH-03.04]
cues: ["permutation patterns", "construct a permutation", "rotate a permutation", "cyclic shift", "no fixed points", "cycles of a rotation", "number of ascents", "ascent descent", "climb then drop", "lexicographically smallest permutation", "at most k adjacent swaps", "reverse a block", "swap neighbours in pairs", "permutation with a given property", "inversions and swaps"]
---

### Arranging 1 to n on purpose

A **permutation** of size `n` is an arrangement of the numbers `1…n`, each used exactly once. Constructive problems love permutations, because there are so many of them (`n!`) and so many properties you can ask for: no number in its own position, a given number of places where the list goes up, a given number of out-of-order pairs, or "the smallest list you can reach with a few swaps".

You do not need to memorise a catalogue. You need a handful of **building blocks**, each with a few facts you can state and check, and the habit from the last four sections: build a small case, spot the rule, prove it in a few lines, test it against a brute force that lists every permutation for `n ≤ 8`.

First, the words.

- A **position** is a place in the list, from 1 to `n`. The number at position `i` is `p_i`.
- A **fixed point** is a position with `p_i = i`: a number sitting in its own place.
- An **ascent** is a position `i` with `p_i < p_{i+1}`: the list goes up from `i` to `i + 1`. A **descent** is the opposite.
- An **inversion** is a pair of positions `i < j` with `p_i > p_j`: two numbers in the wrong order.
- **Lexicographic order** compares two lists from the left: the list with the smaller number at the first position where they differ is the smaller one. When a statement says "print the smallest permutation such that …", this is what it means.
- A **cycle** is what you get by following `i → p_i → p_{p_i} → …` until you return to `i`.

This section works with four building blocks: the **rotation** (cut the deck), the **climb then drop** (control the number of ascents), the **swap greedy** (a few adjacent swaps for the smallest list), and the link between **inversions and swaps**.

> [!picture]
> **Everyday picture: a deck of numbered cards.** Lay out the cards `1, 2, …, n` in a row. You may **cut** the deck, moving the first few cards to the back. You may **turn over** a block of cards, reversing its order. Or you may swap two cards that lie side by side. Each action is a simple rule on the row, and the arrangement you reach is a permutation. A cut never leaves a card in its old place, because every card has moved by the same amount.
>
> | At the card table | In the problem |
> |---|---|
> | a row of numbered cards | a permutation `p_1 … p_n` |
> | cutting the deck by `r` | a rotation: `p_i = ((i + r) mod n) + 1` |
> | no card is where it started | no fixed point |
> | turning a block of cards over | reversing a segment, which turns its climbs into drops |
> | swapping two neighbouring cards | an adjacent swap, which changes the inversion count by exactly one |
> | "the smallest arrangement in dictionary order" | the lexicographically smallest permutation |

![A deck of six numbered cards 1 to 6. Cutting two cards from the top to the bottom gives 3 4 5 6 1 2, with lines crossing from each card to its new place; no card is in its old place. Climbing up to 3 and then dropping from 6 down to 4 gives 1 2 3 6 5 4, which has exactly three places where a card is followed by a larger one.](img/deck.svg)

### The idea in plain words

**Rotation.** Cut the deck by `r` places, where `r` is not a multiple of `n`. The permutation is `r + 1, r + 2, …, n, 1, …, r`, so `p_i = ((i − 1 + r) mod n) + 1`. Every number has moved by `r` places (counted round the ends), so no number is in its own place. If you need a permutation with **no fixed points** (a derangement, though any such permutation will do), a rotation by 1 is the easiest answer: `2 3 4 … n 1`. For `n = 1` no such permutation exists, since the only list is `1`.

**The cycles of a rotation.** Follow `i → p_i`. For `n = 6` and `r = 2` the permutation is `3 4 5 6 1 2`: `1 → 3 → 5 → 1` and `2 → 4 → 6 → 2`. That is two cycles of length 3. In general a rotation by `r` has `gcd(n, r)` cycles, each of length `n / gcd(n, r)`. For `r = 1` the gcd is 1: a single cycle through all the numbers. This is useful when a problem asks for a permutation with a given cycle structure.

**Ascents and the climb-then-drop.** The identity `1 2 3 … n` has `n − 1` ascents, the reverse `n … 2 1` has none. For anything in between, you can **climb** and then **drop**: write `1, 2, …, k`, then `n, n − 1, …, k + 1`. Count the ascents. The climb `1, …, k` has `k − 1`. The step from `k` to `n` is one more ascent (as `n > k`), and the descending run after it has none. The total is `k`, and the list works for every `k` from 0 to `n − 1`, including the endpoints (`k = 0` is the reverse and `k = n − 1` the identity).

**Is it the smallest?** The claim: among all permutations with exactly `k` ascents, this one is the smallest in lexicographic order. Argue in two steps.

- *The first `k` entries cannot be smaller.* The smallest possible start is `1, 2, …, k`, each entry the smallest unused number. Any list that begins with a smaller entry somewhere would have to place a larger one earlier, which makes it larger as a list.
- *After that, the rest is forced.* With `1, …, k` placed, the prefix has `k − 1` ascents. Position `k + 1` must hold a number larger than `k` (all smaller ones are used), so the step from `k` is an ascent too, making `k`. The remaining entries must then add no more ascents, so they must form a descending run, which means `n, n − 1, …, k + 1`. And could the climb be longer than `k`? A prefix `1, …, k + 1` already has `k` ascents, and the step to the next entry (if any) adds another. So the climb stops at `k`, unless `k = n − 1`.

The demo confirms the claim against every permutation up to `n = 8`.

**Reversing a block.** The same list is also "the identity with the tail reversed". Reversing a block of consecutive positions turns every ascent inside it into a descent and the other way round, which is another way to hit a target number of ascents.

**Adjacent swaps and inversions.** Swapping two neighbouring entries changes the number of inversions by exactly one: it fixes or creates the one pair that was swapped, and does not affect any other pair. So sorting a list with adjacent swaps needs at least as many swaps as the list has inversions, and bubble sort ([[SRT-01.01]]) achieves exactly that. This is why "reachable with at most `k` adjacent swaps" is a meaningful limit.

**The smallest list within** `k` **swaps.** Given a permutation and a budget of `k` adjacent swaps, what is the smallest list you can reach? Go position by position. At position `i`, the entries you can bring to it are those within distance `k` ahead, and bringing the one at distance `d` costs `d` swaps (each swap moves it one step left, and the entries it passes shift right by one). Pick the **smallest** entry in range, bring it forward, pay its distance, and move on to the next position with the budget reduced. This is a greedy choice, correct because making the first position as small as possible always beats anything done at later positions (lexicographic order cares about the first difference only), and moving an entry left leaves the order of all the other entries unchanged.

### The precise version

A rotation, and the number of cycles it has:

{{code: ADH-03/perm.cpp region=rotate}}

The smallest permutation with exactly `k` ascents, and a function that counts them:

{{code: ADH-03/perm.cpp region=k-ascents}}

The smallest list reachable with at most `k` adjacent swaps:

{{code: ADH-03/perm.cpp region=few-swaps}}

{{trace: ADH-03/perm.trace.md}}

The first table lists five rotations: none has a fixed point, and each has `gcd(n, r)` cycles. The second shows the smallest permutation of 6 numbers for each number of ascents from 0 to 5. The next line applies at most 3 adjacent swaps to `5 3 4 1 2`: the result is `1 5 3 4 2`. The last line says that the ascent construction matched a scan of every permutation up to `n = 8`, the swap greedy matched a full search, and every rotation is a valid permutation.

### Example 1 · Cutting the deck

Make a permutation of `1…7` with no fixed points. The rotation by 3: `p = 4 5 6 7 1 2 3`. Check position by position: `p_1 = 4 ≠ 1`, `p_2 = 5 ≠ 2`, `p_3 = 6 ≠ 3`, `p_4 = 7 ≠ 4`, `p_5 = 1 ≠ 5`, `p_6 = 2 ≠ 6`, `p_7 = 3 ≠ 7`. ✓. Since `gcd(7, 3) = 1`, there is one cycle: `1 → 4 → 7 → 3 → 6 → 2 → 5 → 1`.

Now `n = 8` and `r = 4`: `p = 5 6 7 8 1 2 3 4`, which is `gcd(8, 4) = 4` cycles of length 2: `(1 5)`, `(2 6)`, `(3 7)`, `(4 8)`. Each number swaps places with a partner. Such a permutation is its own inverse.

A related building block: swapping neighbours in pairs, `2 1 4 3 6 5 …`. For even `n` there are no fixed points, and it is also its own inverse. For odd `n` the last number would stay in place, so some other fix is needed: the pair trick is not universal, but the rotation is, for every `n ≥ 2`.

### Example 2 · Exactly `k` ascents, as small as possible

Ask for the smallest permutation of 6 numbers with exactly 3 ascents.

- Climb: `1 2 3`. That is two ascents (`1 < 2`, `2 < 3`).
- Drop: `6 5 4`. The step `3 < 6` is the third ascent, and `6 > 5 > 4` adds none.
- Result: `1 2 3 6 5 4`. Count the ascents: positions 1→2 up, 2→3 up, 3→4 up (`3 < 6`), 4→5 down, 5→6 down. Three ✓.

The table of the program gives all six cases for `n = 6`: `6 5 4 3 2 1` (0 ascents), `1 6 5 4 3 2` (1), `1 2 6 5 4 3` (2), `1 2 3 6 5 4` (3), `1 2 3 4 6 5` (4), `1 2 3 4 5 6` (5).

Is there a smaller list with 3 ascents? Try `1 2 3 5 4 6`: ascents at 1→2, 2→3, 3→5, 4→6: four. `1 2 3 5 6 4`: ascents 1→2, 2→3, 3→5, 5→6: four. Any list that starts `1 2 3` and then puts something smaller than 6 next creates a fourth ascent unless it keeps dropping, and the only way to keep dropping from a number smaller than 6 would leave 6 to be placed later, creating another climb. The argument in the plain-words part covers all such lists at once.

### Example 3 · The smallest list within three swaps

The list is `5 3 4 1 2` and you may swap neighbours at most 3 times.

- Position 1: entries within distance 3 are positions 1 to 4, holding `5 3 4 1`. The smallest is 1, at distance 3. Bring it forward with three swaps: `1 5 3 4 2`. The budget is now 0.
- Nothing more can be done.

The answer is `1 5 3 4 2`. Compare with a naive idea "bubble the 2 forward too": there is no budget left. And with another naive idea, "use the swaps to fix the last positions": the first position matters most for the order, so the greedy choice is right.

A second run, with budget 1 on `3 2 1`: position 1, window of two entries `3 2`, smallest is 2 at distance 1: `2 3 1`. The budget is gone. The program checks the greedy against a breadth-first search over all lists reachable in at most `k` swaps, for random lists of up to 6 numbers and budgets up to 7. They agree.

If the budget is larger than needed, the greedy keeps going. With budget 100 on `3 2 1`, position 1 brings 1 forward (2 swaps), position 2 holds `3 2`, bring 2 forward (1 swap): `1 2 3`. That is the sorted list, as expected: the number of swaps used equals the inversion count, which is 3.

> [!why]
> **Why permutation facts are quick to find.** A permutation has a very rigid structure: each number appears once, so any change you make is a rearrangement of the same values, and many properties (fixed points, ascents, cycles) can be read off from the pattern directly. Because you can enumerate every permutation up to `n = 8` in a fraction of a second, **every claim in this section can be tested exhaustively** before you trust it. That is rare among combinatorial objects, and it makes permutations the best playground for learning to guess, prove and test.

### What it costs

| Task | Time | Memory |
|---|---|---|
| rotation by `r` | `O(n)` | `O(n)` |
| cycles of a permutation | `O(n)` | `O(n)` |
| climb then drop | `O(n)` | `O(n)` |
| counting ascents | `O(n)` | `O(1)` |
| smallest list with at most `k` swaps | `O(n·min(n, k))` direct, `O(n log n)` with a heap or a tree | `O(n)` |
| a scan of all permutations (tests only) | `O(n! · n)` | `O(n)` |

The window search in the swap greedy is the slow part. For `n` up to a few thousand the direct loop is fine. For `n = 2·10^5`, find the smallest value in a window with a segment tree or a set, which brings it to `O(n log n)`.

### Where the picture breaks

- **Cutting a deck keeps the order.** A rotation preserves the cyclic order of the cards. A property that depends on the exact order of neighbours (for example "no two consecutive numbers side by side") can fail after a cut.
- **A card has one place.** In the picture a card moves only once. In a problem with several operations the order matters: a rotation followed by a reversal is not the same as the reverse followed by the rotation.
- **The row is on the table, not in a cycle.** Ascents are counted along the row, with no step from the last card back to the first. If a problem counts the wrap-around too, the formulas change.
- **A swap is a physical move.** The greedy treats a swap as cost one regardless of what the cards are. In some problems different swaps cost different amounts, and the greedy argument no longer applies.
- **The deck is small.** Exhaustive checks stop at `n = 8` or `9`. Beyond that you rely on the proof.

### Common mistakes

> [!watch]
> **Using** `i + r` **without the modulo.** Symptom: a number above `n`, or an out-of-range index. Cause: the wrap was forgotten. Fix: `((i + r) % n) + 1` with zero-based `i`, and `long long` if `r` is large.

> [!watch]
> **Off-by-one in the climb.** Symptom: one ascent too many or too few. Cause: the climb is written to `k + 1` or the drop starts at `n − 1`. Fix: climb `1…k`, drop `n…k + 1`, and test `k = 0` and `k = n − 1`.

> [!watch]
> **Counting ascents with a wrap-around.** Symptom: the answer differs by one from the checker. Cause: the loop compares the last element with the first. Fix: loop `i` from 1 to `n − 1`, comparing `p_i` with `p_{i+1}` only.

> [!watch]
> **Searching beyond the remaining budget.** Symptom: more swaps used than allowed. Cause: the window ends at `i + k` with the original `k`, not the remaining budget. Fix: reduce `k` after each move and use the current value.

> [!watch]
> **Swapping the entry forward one step at a time with the wrong direction.** Symptom: the list is scrambled instead of one entry moving forward. Cause: a swap with the wrong neighbour. Fix: for `j` from `best` down to `i + 1`, swap `p_j` with `p_{j−1}`.

> [!watch]
> **Using a rotation for** `n = 1`. Symptom: a fixed point where none is allowed. Cause: the only permutation of one number has `p_1 = 1`. Fix: decide the answer for `n = 1` separately, usually "impossible".

> [!watch] **Mixing up a permutation and its inverse.** Symptom: the output has the right numbers in the wrong places. Cause: `p[i] = x` means "at place `i` stands `x`", but the task asks "where does `i` stand". For `2 3 1` the first list is `2 3 1`, the second one `3 1 2`. Fix: write one sentence beside the array that says what index and value mean.


### Check yourself

1. **Q1:** Write the rotation of `1…6` by 4.

<details class="answer">
<summary>Show answer</summary>

`5 6 1 2 3 4`. The first four numbers have moved to the end, or equivalently every number has moved four places to the left.

</details>

2. **Q2:** How many cycles does the rotation of `1…10` by 4 have?

<details class="answer">
<summary>Show answer</summary>

There are two cycles. Adding 4 and wrapping after 10 gives `1 → 5 → 9 → 3 → 7 → 1`. That visits all five odd positions. Starting at 2 visits all five even positions. Each cycle has length `10 / gcd(10, 4) = 5`.

</details>

3. **Q3:** What is the smallest permutation of 5 numbers with exactly 2 ascents?

<details class="answer">
<summary>Show answer</summary>

Climb `1 2`, drop `5 4 3`: `1 2 5 4 3`. Ascents: `1 < 2` and `2 < 5`, two.

</details>

4. **Q4:** What is the smallest list from `4 3 2 1` with at most 2 adjacent swaps?

<details class="answer">
<summary>Show answer</summary>

Position 1: within distance 2 are `4 3 2`, smallest is 2 at distance 2: `2 4 3 1`, budget 0. The answer is `2 4 3 1`.

</details>

5. **Q5:** How many adjacent swaps does it take to sort `3 1 2` at least?

<details class="answer">
<summary>Show answer</summary>

It has two inversions, `(3, 1)` and `(3, 2)`. Each adjacent swap changes the count by one, so at least 2 swaps. Two are enough: `3 1 2 → 1 3 2 → 1 2 3`.

</details>

6. **Q6:** The permutation `2 3 1 5 4` sends place `i` to the value there. Which cycles does it have, and after how many repetitions is everything back?

<details class="answer">
<summary>Answer</summary>

`1 → 2 → 3 → 1` and `4 → 5 → 4`: lengths 3 and 2. Everything is back after `lcm(3, 2) = 6` repetitions.

</details>

### Variants and extensions

- **Given number of fixed points.** Keep `f` numbers where they are and rotate the rest by 1; the rest must have at least 2 elements, or be empty.
- **Given inversion count.** Start from the identity and move the last element forward step by step, adding one inversion for each step, to hit any count from 0 to `n(n − 1)/2`.
- **Next permutation.** The standard library generates permutations in lexicographic order, which is how the demo checks the ascent claim ([[SRC-01.05]]).
- **Sorting by adjacent swaps.** The number of swaps is the inversion count, treated at length in [[SRT-01.01]].
- **Smallest or largest with a rule.** "Smallest" almost always means: make the first position as small as the rules allow, then recurse. This is the same greedy as in [[ADH-03.01]].
- **Harder permutation constructions.** Later constructive articles ask for permutations with conditions on neighbours or on sums ([[ADH-04]]).

### What to practise next

- **Drill 1:** by hand, write the rotations of `1…5` by 1, 2, 3 and 4, and count fixed points and cycles for each.
- **Drill 2:** write `smallestWithAscents` and test it against `next_permutation` for every `n` up to 8 and every `k` ([[CON-03.07]]).
- **Drill 3:** write the swap greedy, and test it against a search that tries every list within `k` swaps for random lists of 6 numbers.

### Quick recap

- A permutation uses each of `1…n` once. Fixed points, ascents, cycles and inversions are its basic properties.
- Rotation by `r` (not a multiple of `n`) has no fixed points and `gcd(n, r)` cycles.
- Climb `1…k`, then drop `n…k + 1`: exactly `k` ascents, and the smallest such list.
- An adjacent swap changes the inversion count by exactly one.
- With `k` adjacent swaps, bring the smallest entry in reach to each position in turn.
- Test every pattern against all permutations for `n ≤ 8` before trusting it.
