---
id: DP-03.07
title: "RNA folding"
level: L4
hard: false
prereqs: [DP-03.04]
cues: ["rna secondary structure", "nested pairs", "no crossing pairs", "maximum number of matching pairs", "pairs a-u and c-g", "minimum distance between paired positions", "nussinov", "letter l is free or paired with k", "inside and after", "bracket matching structure", "non-crossing matching"]
---

> [!story] The folded ribbon
> A ribbon carries a row of coloured beads. It is folded so that some beads touch, and two beads may touch only if their colours are partners: A with U, or C with G. The ribbon cannot make a sharp turn, so two beads that touch must have at least a few beads between them. Each bead touches at most one other, and touching pairs cannot cross: if bead 2 touches bead 7, then no bead strictly between them may touch a bead outside that range. How many pairs can touch at most?
>
> This is a simplified model of how an RNA strand folds back on itself, which is the standard example of interval DP in biology texts.

This section uses the table of `ties[l][r]` with a new kind of choice: a bead is either **free** or **tied to a later bead**, and tying it splits the stretch into the part *inside* the pair and the part *after* it.

### The picture: a row of brackets

> [!picture] Matching brackets
> Draw each tie as an arch over the beads between its two ends. Arches may sit side by side or one inside another, but never cross. That is exactly how matching brackets in an expression look.
>
> | On the ribbon | In the program |
> |---|---|
> | a tie between bead `l` and bead `k` | the arch `(l, k)` |
> | beads under the arch | the stretch `l + 1..k - 1` ("inside") |
> | beads after the arch, up to `r` | the stretch `k + 1..r` ("after") |
> | a free bead | `ties[l + 1][r]` (just skip it) |
> | the most ties in a stretch | `ties[l][r]` |
> | the minimum distance | the *gap*: `k - l > gap` |

![The ribbon G G A A A U U C C with three nested arches: bead 0 to bead 8, bead 1 to bead 7 and bead 3 to bead 6. Beads 2, 4 and 5 are free. The arches sit inside one another and none cross.](img/arches.svg)

### The idea in plain words

**Look at the first bead.** In the stretch `l..r`, bead `l` is either **free** or **tied** to some bead `k` with `k - l > gap` and a partner colour.

**If it is free.** It plays no part, and the answer is `ties[l + 1][r]`.

**If it is tied to** `k`**.** Because ties may not cross, nothing under the arch can tie to anything outside it, so the beads `l + 1..k - 1` form a separate problem. The beads `k + 1..r` after the arch also form a separate problem. The answer is `1 + ties[l + 1][k - 1] + ties[k + 1][r]`.

**Take the best.** `ties[l][r]` is the largest over the free choice and every legal `k`.

**Why this is a new kind of split.** The split point `k` is the partner of the first bead, and the two parts are *inside* the pair and *after* it. The pair itself is one more unit of score, not part of either side.

### A tiny example by hand

The word `GGAAAUUCC`, with a gap of 2: two tied beads must have at least two beads between them, so `k - l > 2`.

> [!pause] Before the table: predict
> The first bead is `G` and the last is `C`. If they are tied, what remains is the stretch `GAAAUUC` inside. Which pairs could it hold?

{{trace: DP-03/fold.trace.md}}

The table reads the way it was filled. The bottom-right cell for the whole word is 3. The walk back from it ties `G` (position 0) with `C` (position 8), then `G` (1) with `C` (7), then leaves bead 2 free, ties the `A` at position 3 with the `U` at position 6, and leaves beads 4 and 5 free. Three arches, each inside the one before, matching the table.

### The precise version

**Most non-crossing ties.**
1. Empty and one-bead stretches have 0 ties.
2. For `len = 2, ..., n`, for every `l` with `r = l + len - 1`:
   - start with `best = ties[l + 1][r]` (bead `l` free);
   - for every `k` from `l + gap + 1` to `r` such that beads `l` and `k` are partners: `best = max(best, 1 + ties[l + 1][k - 1] + ties[k + 1][r])`, reading an empty stretch as 0;
   - `ties[l][r] = best`.
3. The answer is `ties[0][n - 1]`.

{{code: DP-03/fold.teach.cpp region=solve}}

Rules to remember:

1. **Empty stretches are 0.** `ties[l + 1][k - 1]` is empty when `k = l + 1`, and `ties[k + 1][r]` is empty when `k = r`. With a gap of at least 1 the first can not happen, but guard it anyway.
2. **The gap is a condition on** `k`**, not on the stretch.** Start the loop at `l + gap + 1`.
3. **The pair is one more tie.** Add the 1; it is in neither side.
4. **Both sides are independent.** That is the whole reason non-crossing matters.

### Why it works

**In one breath.** Non-crossing ties form a nested structure, so the tie of the first bead cuts the rest into the beads under the arch and the beads after it, and the two groups cannot interact.

**Proof.** We show `ties[l][r]` is the most non-crossing, partner-coloured, gap-respecting ties inside beads `l..r`, by induction on the length.

- *Base case.* A stretch of fewer than two beads has no ties.
- *Step.* Take an optimal set of ties in `l..r`. Bead `l` is in at most one tie. If it is in none, the set is a set of ties in `l + 1..r`, so its size is at most `ties[l + 1][r]`, and `ties[l + 1][r]` is reachable. If bead `l` is tied to bead `k`, no other tie has one end strictly between `l` and `k` and the other outside `[l, k]`, since it would cross the arch `(l, k)`. So every other tie lies entirely in `l + 1..k - 1` or entirely in `k + 1..r`. Each part is a valid set of ties on its stretch, so the size of the set is at most `1 + ties[l + 1][k - 1] + ties[k + 1][r]`, and ties built from best sets of the two parts, together with the arch, are valid. ∎

**Why crossing matters.** If crossing were allowed the problem would be a matching problem in a general graph, with no interval structure. Forbidding crossing is what makes the arch cut the stretch in two.

**Check on the tiny example.** The walk back gives three ties: `(0, 8)`, `(1, 7)` and `(3, 6)`, all partner-coloured (`G-C`, `G-C`, `A-U`), all with distance above 2, none crossing. ✓

### What it costs

`O(n²)` cells, each with a loop over `k`: `O(n³)` time and `O(n²)` memory. With `n = 500` that is about `2 · 10^7` basic steps. Real folding programs use richer energy rules and the same cubic structure, so `n` of a few hundred is the usual limit.

### Example problem E1: the folded ribbon

> **Problem.** A ribbon is a word of letters `A`, `C`, `G`, `U`. Two positions `i < j` may be tied if their letters are `A` and `U` or `C` and `G` in either order and `j - i > g`. No position is in two ties, and no two ties cross. Print the largest number of ties.
>
> Limits: `1 ≤ n ≤ 500`, `0 ≤ g ≤ n`.
>
> Example: `g = 2`, `GGAAAUUCC` gives 3. `g = 0`, `AAUU` gives 2. `g = 1`, `AU` gives 0.

**Plan.** The table above.

The program was compared with a brute force that tries every set of ties and checks the rules directly. The random inputs have 1 to 11 letters and a gap from 0 to 3. The hand-made inputs include one letter (0), `AU` with gap 0 (1) and gap 1 (0), `AAUU` (2), `AUAU` (2), `GGGAAAUCC` with gap 3 (2), `GCGC` (2), six `A`'s with gap 2 (0) and `GGGGCCCC` (4).

**Cost.** `O(n³)` time, `O(n²)` memory.

**Contest version.** The contest program asks about the *last* bead instead of the first. It reaches the same table from the other end, and agrees with the teaching version in every test.

{{code: DP-03/fold.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the arches stop helping
> Arches over a row work when ties never cross. Some structures do.
>
> | The picture says | What to remember |
> |---|---|
> | ties never cross | real RNA has crossing pairs called pseudoknots; handling them is much harder |
> | every tie has the same score | in real models a pair has an energy that depends on its neighbours, so the state grows |
> | a pair is allowed if the colours match | other rules: a pair may need a minimum of unpaired beads inside, or a different set of allowed pairs |
> | the best set of ties is one structure | there may be many best structures; counting them needs a different table |
> | beads are single letters | the same arches describe matching brackets, parentheses and tree-shaped data |

### Mistakes and misconceptions

> [!watch] Allowing crossing ties
> If any matching is allowed, the answer can be larger. On `AGUC` with gap 0, ties `A-U` and `G-C` cross; the non-crossing best is 1, while the unrestricted best is 2. On 3000 random words of 2 to 9 letters the two answers differ in 504 of them.

> [!watch] Tying each bead to its nearest partner
> The rule "tie the first free bead to the nearest free partner that does not cross" is not optimal. On `CCGG` (gap 0) it ties the first `C` with the first `G` (position 2), which blocks the second `C`, and finds 1 tie. The table finds 2: `C-G` around `C-G`. On 3000 random words the rule fails in 352.

> [!watch] Counting the gap wrongly
> With gap 1, the beads `A` and `U` side by side (distance 1) are not allowed, and `AU` gives 0. With gap 0 they are allowed and `AU` gives 1. Starting the loop at `l + gap` instead of `l + gap + 1` lets ties of distance exactly `gap` through.

> [!watch] Forgetting the empty stretches
> When `k = r` the stretch after the arch is empty, and when `k = l + 1` the inside is empty. Reading `ties[k + 1][r]` with `k + 1 > r` reads a cell that is never set; guard it as a zero.

> [!watch] Forgetting to add the pair itself
> `ties[l + 1][k - 1] + ties[k + 1][r]` counts the other ties but not the arch `(l, k)`. Without the `1` every answer is 0.

> [!watch] Trying a partner beyond the stretch
> The partner `k` runs up to `r`, not `n - 1`. A partner beyond `r` would reach outside the stretch.

> [!watch] Forcing the first bead to have a partner
> In `GAU` with gap 0 the `G` has no partner. If the cell only tries arches that begin at `l`, the result is 0, but `A` and `U` can be tied: 1. The first bead may also stay free. Add the case `ties[l + 1][r]`.

### Check yourself

**1. Predict.** The word `AU` with gap 0. How many ties?

<details class="answer">
<summary>Are the two beads partners?</summary>

1. `A` and `U` are partners and the distance 1 is above 0.

</details>

**2. True or false.** If two beads are partners, tying them never hurts.

<details class="answer">
<summary>Try CCGG</summary>

False. On `CCGG`, tying the first `C` to the nearest `G` (position 2) leaves the second `C` with no partner, so it gives 1 tie; the best is 2.

</details>

**3. Find the bug.** A program loops `k` from `l + 1` and the gap is 2. What goes wrong?

<details class="answer">
<summary>Which ties are too short?</summary>

It allows ties of distance 1 and 2, which break the gap rule, so the answer can be too large. The loop must start at `l + gap + 1`.

</details>

**4. What changes if...** the pairs `G` with `U` are also allowed?

<details class="answer">
<summary>Which part of the code is it?</summary>

Only the test for a partner changes: add `G-U` in either order. The table and the loops are the same.

</details>

**5. Compute by hand.** `AAUU` with gap 0. How many ties?

<details class="answer">
<summary>Look for nesting</summary>

2. Tie the first `A` to the last `U`, and the second `A` to the second `U`, one arch inside the other.

</details>

**6. Explain it back.** In three sentences, say why the beads inside an arch do not interact with the beads after it.

<details class="answer">
<summary>What would cross the arch?</summary>

A tie from a bead under the arch to a bead after it would cross the arch, which is not allowed. So ties under the arch stay under it, and ties after it stay after it, and the two parts can be solved separately.

</details>

### Change one thing

Allow crossing ties and compare. Predict first: for `AGUC` with gap 0, is the answer 1 or 2?

With crossing allowed it is 2; without it, 1. Output of `learn/work/DP-03/demos/v07.py`:

```text
GGAAAUUCC gap2: 3
AGUC gap0: nested 1 crossing allowed 2
crossing-allowed differs on 504 of 3000
```

### Variants and extensions

- **Scores per pair.** Replace the 1 by a score that depends on the two letters.
- **Counting the foldings.** Replace `max` by a sum of products; careful to count each structure once, since a free bead and a tied bead are different cases.
- **Printing the structure.** Walk back from `(0, n - 1)` as in the trace.
- **Energy models.** Add the loop type to the state, with a larger table.
- **Bracket sequences.** The same table finds the longest correct bracket subsequence of a string of brackets.

### What to practise next

- Fill the table for `AAUU` with gap 0 by hand and read off the two ties.
- Add `G-U` pairs to the program and see which answers change.
- Continue with the next section: parsing with a grammar.

### Quick recap

- Non-crossing ties split a stretch into the part under an arch and the part after it.
- The first bead is free (`ties[l + 1][r]`) or tied to a partner `k` (`1 + ties[l + 1][k - 1] + ties[k + 1][r]`).
- The gap is a condition on `k`: start at `l + gap + 1`.
- `O(n³)` time, `O(n²)` memory.
- Greedy rules and crossing ties give wrong answers.
