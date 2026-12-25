---
id: STR-06.06
title: "Runs"
level: L8
hard: true
prereqs: [STR-06.05]
cues: ["runs", "maximal repetitions", "tandem repeats", "squares in a string", "Lyndon root", "main theorem on runs"]
---

> [!story] The repeating wallpaper
> A restorer examines a long strip of wallpaper for places where a motif repeats at least twice in a row. Reporting every pair of copies would produce a flood of overlapping notes. Instead the restorer marks each stretch once: where it starts, where it ends, and the length of the motif.
>
> The surprise is how few stretches there are. However the strip is designed, there are fewer of them than there are tiles.

A **run** is a maximal stretch whose smallest period fits at least twice. Runs summarise all repetitions of a string compactly, and there are fewer than `n` of them.

### The picture: one block, stretched

> [!picture] Stretch the pattern both ways
> Start from a single copy of the motif and extend while the period holds.
>
> | On the wall | In the program |
> |---|---|
> | the motif | one period |
> | a stretch of copies | a run |
> | extending while it matches | compare letters `p` apart |
> | at least two copies | `length ≥ 2p` |
> | a marked smallest motif | a Lyndon root |

![Each stretch is noted once.](img/runs.svg)

### The idea in plain words

Every run contains a whole copy of a Lyndon word of length equal to its period, in one of the two alphabet orders. For each position, find the longest Lyndon word starting there, under both orders. Use its length as a candidate period and stretch in both directions.

### A tiny example by hand

The runs of `aabaabaa`:

> [!pause] Before the table: predict
> How many runs does it have?

> [!pause] Predict first
> Which runs has `aaaa`?

<details class="answer">
<summary>Then check</summary>

Only one: positions 0 to 3 with period 1. Period 2 is not the smallest, so it is not another run.

</details>

{{trace: STR-06/runs.trace.md}}

Four: three short `aa` stretches and the whole word with period 3.

### The precise version

A run `(l, r, p)` has smallest period `p`, `r - l + 1 ≥ 2p`, and cannot be extended left or right. The longest Lyndon word starting at `i` is `s[i..j)` where `j` is the first later position whose suffix is smaller than the suffix at `i`. Extend with `s[l-1] = s[l-1+p]` and `s[r] = s[r-p]`, keep if long enough, and deduplicate.

{{code: STR-06/runs.teach.cpp region=solve}}

Rules to remember:

1. **Both alphabet orders** are needed.
2. **Smallest period only:** the Lyndon root guarantees it.
3. **Deduplicate:** several positions find the same run.
4. **Maximality:** extend both ways before testing the length.

### Why it works

**In one breath.** Each run has a Lyndon root, and every longest Lyndon word is a cheap candidate.

**In more detail.** Take a run with period `p`. Among the `p` rotations of its motif, the smallest is a Lyndon word, and a copy of it starts inside the first period, at a position other than the first. The letter that breaks the run at its right end is either smaller or larger than the letter the period predicts. In the alphabet order where it is smaller, the suffix at the next root copy compares smaller than the suffix at this one only at that break, and the longest Lyndon word from the root position is exactly of length `p`. So one of the two orders finds it. The extension step then recovers the whole run.

**Check on the tiny example.** For `aabaabaa`, the root `aab` of period 3 starts at position 0 in normal order, and stretching reaches position 7. ✓

### What it costs

Here the suffix comparisons are direct, so the worst case is `O(n²)`, comfortable up to a few thousand letters. Ranking suffixes by a suffix array and answering extensions with range minima gives `O(n log n)`.

| `n` | method |
|:---|:---|
| 5000 | direct, as coded |
| 10^6 | suffix array and LCP both ways |

### Example problem E1: all repetitions

> **Problem.** Print the number of runs, then each run as first index, last index and smallest period, in order.
>
> Limits: `n ≤ 30` in the tests.
>
> Example: `aaaa` has one run: `0 3 1`.

**Plan.** Lyndon roots in both orders, extend, deduplicate.

**Testing.** Compared with testing every substring for its smallest period and maximality, on many short strings with up to three letters.

**Contest version.**

{{code: STR-06/runs.contest.cpp region=snippet}}

### Why the count matters

The **runs theorem** states that a string of length `n` has fewer than `n` runs, and the sum of their exponents, length divided by period, is at most `3n`. The first statement was long conjectured; its proof assigns to every run a set of Lyndon root positions and shows the sets never overlap.

So any quantity that decomposes over runs can be computed in about linear time once the runs are known.

### Squares from runs

A **square** is a substring of the form `ww`. Every occurrence of a square whose smallest period is `p` lies inside exactly one run of period `p`, and its length is `2kp` for some `k ≥ 1`. A run of length `L` contains, for each `k` with `2kp ≤ L`, exactly `L - 2kp + 1` of them. Adding over all runs counts all square occurrences.

**Longest repeated-twice block.** For each run the longest square has half length `p·floor(L / 2p)`.

**Is there any square?** Exactly when there is a run.

### Primitive squares

Counting squares whose half is not itself a repetition is `L - 2p + 1` per run, since only `k = 1` multiples of the smallest period are primitive. Their total is `O(n log n)`, which bounds many enumeration algorithms.

### The older way

The Main–Lorentz algorithm splits the string in half and uses Z functions to find the repetitions crossing the middle, in `O(n log n)`. It returns repetitions in compressed groups and needs no suffix structure. It is worth knowing as the divide-and-conquer pattern: handle pieces on each side, then only what crosses.

### Sampling by period length

Many problems about substrings of the form `ww` are solved by another route. Fix a half length `L`, mark every `L`-th position, and for each pair of neighbouring marks extend agreement left and right. A square of half `L` must cover two neighbouring marks. The total over all `L` is a harmonic sum, `O(n log n)` extension queries, each constant time with range minima.

### Testing

Use strings over two letters, where runs are dense, and special families: one repeated letter, the Fibonacci words, and the Thue–Morse word, which has squares but no cubes. Compare against the cubic definition. A missed run almost always means one of the two orders was forgotten or the extension went only one way.

### Worked example: a word full of repetitions

Fibonacci words are built by joining the two previous ones: `a`, `ab`, `aba`, `abaab`, `abaababa`, and so on. Take the one with 13 letters, `abaababaabaab`. Its runs:

| from | to | period | the run | squares in it |
|:---:|:---:|:---:|:---|:---:|
| 0 | 5 | 3 | `abaaba` | 1 |
| 0 | 10 | 5 | `abaababaaba` | 2 |
| 2 | 3 | 1 | `aa` | 1 |
| 3 | 7 | 2 | `ababa` | 2 |
| 5 | 12 | 3 | `abaabaab` | 3 |
| 7 | 8 | 1 | `aa` | 1 |
| 10 | 11 | 1 | `aa` | 1 |

Seven runs for 13 letters, and 11 squares. The last column is `L - 2p + 1`. For the run from 5 to 12 that is `8 - 6 + 1 = 3`: a square of six letters can begin at 5, 6 or 7.

Look at the periods: 1, 2, 3, 5. They are Fibonacci numbers, as one would expect from the way the word is built.

Two things can be learned from the table. The first two runs both start at 0, and they overlap in six letters. That is allowed, because their periods differ. With **equal** periods they would have to merge into one. And this family is an excellent test: it has many runs with different periods, so a program that forgets one of the two letter orders fails here at once.

By comparison `mississippi` has four: `ississi` with period 3, and `ss`, `ss`, `pp`.

### From runs back to an answer

A statement hardly ever asks for runs. It asks, for example, "what is the longest square inside `s[l..r]`?" or "at which places does a square begin?". The runs are the short description from which such answers follow.

For the second question take each run with borders `l`, `r` and period `p`. Squares of length `2p` begin at all places from `l` to `r - 2p + 1`. So each run marks one interval. With fewer than `n` runs that is fewer than `n` intervals, and a difference array marks them all in linear time. In the word above the run from 5 to 12 marks the places 5, 6 and 7.

### Where the picture breaks

> [!picture] Where the wallpaper differs
> A stretch is defined by its smallest motif.
>
> | The picture says | What to remember |
> |---|---|
> | a doubled motif is a new pattern | only the smallest period counts |
> | pieces can be cut anywhere | a run cannot be extended |
> | one look finds all | two letter orders are needed |
> | many copies give many notes | one run, whatever its length |

### Mistakes and misconceptions

> [!watch] Using only one order of the alphabet
> The word `aab` has one run, `aa`. With the normal order, the longest Lyndon words from the starts are `aab`, `ab` and `b`, and none has the length 1 at the first `a`. The run is missed. With the order turned round, `a` is found. Always do both.

> [!watch] Stretching only to the right
> The root of a run may be found in its middle. In `aabaabaa` the word `aab` starts at 0, but `ab…` roots start later. If you stretch only to the right, you report 1 to 7 instead of 0 to 7. Go left as long as `s[l - 1] == s[l - 1 + p]`.

> [!watch] Keeping duplicates
> In `ababab` the root `ab` is found at 0, 2 and 4. Each time the stretching ends with the same run from 0 to 5. Without cleaning up, you count three runs instead of one. Sort the triples (start, end, period) and remove equal ones.

> [!watch] Accepting less than two periods
> `aba` has the period 2 and the length 3. That is one and a half copies and no run. Without the test, nearly every candidate is counted. Demand `end - start + 1 >= 2 · p`.

> [!watch] Reporting a period that is not the smallest
> `aaaa` also has the periods 2 and 3. A loop over all periods reports the same stretch again with period 2. By definition a run belongs to its smallest period. Roots that are Lyndon words avoid this: `aa` is not one.

> [!watch] Turning round the end rule as well
> In the second pass only the letters change places. A word that ends is still smaller than its continuation: `a` before `ab`. If you turn this round too, for instance by swapping the arguments of the comparison, the roots are wrong. Map the letters instead.

> [!watch] Letter-by-letter comparison on long input
> For 200,000 equal letters each comparison runs to the end of the string, 2·10^10 steps in total. Random tests stop after a few letters and look fast. For large `n` compare with a suffix array or hashes.

### Check yourself

**1. Predict.** Runs of `abab`.

<details class="answer">
<summary>Period 2</summary>

One, from 0 to 3 with period 2: exactly two copies of `ab`.

</details>

**2. True or false.** A string can have more runs than letters.

<details class="answer">
<summary>Theorem</summary>

False. The runs theorem says that a string of length `n` has fewer than `n` runs.

</details>

**3. Find the bug.** Length test `r - l > 2p`.

<details class="answer">
<summary>Boundary</summary>

With `>` the word `abab`, exactly two periods long, is not reported. It must be `>=`.

</details>

**4. What changes if....** count square occurrences?

<details class="answer">
<summary>Per run</summary>

Add `L − 2kp + 1` for each run and all `k` with `2kp ≤ L`: that many places a window of length `2kp` has in the run. In `aaaa` this gives `3 + 1 = 4`.

</details>

**5. Compute by hand.** Squares in `aaaa`.

<details class="answer">
<summary>k = 1 and 2</summary>

3 of length 2 and 1 of length 4.

</details>

**6. Explain it back.** Why is the period minimal?

<details class="answer">
<summary>Primitive</summary>

A Lyndon word is not a repetition, so the lemma forbids a smaller period.

</details>

**7. Cost.** Direct method on a single letter string?

<details class="answer">
<summary>Long comparisons</summary>

Quadratic: every comparison runs to the end, `n` letters for each of `n` starts.

</details>

### Worked example: finding one run from a root

In `aabaabaa`, take the normal letter order and position 3, where the suffix is `aabaa`. The next position with a smaller suffix is 6, where the suffix is `aa`. So the longest Lyndon word starting at 3 is `aab`, of length 3. Extending to the left, the letters three apart agree all the way to position 0; extending to the right, they agree to the end. The result is the run from 0 to 7 with period 3.

Position 0 finds the same run from its own root, and the set removes the duplicate.

### Worked example: counting squares

The same word has runs `(0,1,1)`, `(3,4,1)`, `(6,7,1)` and `(0,7,3)`. Each short run holds one square `aa`. The long run has length 8 and period 3, so only `k = 1` fits, with `8 - 6 + 1 = 3` squares of length 6: `aabaab`, `abaaba` and `baabaa`. In all there are six square occurrences, which a direct check of every substring confirms.

### A question to test understanding

Why can two runs with the same period not overlap in `p` letters or more? If they did, the shared part would fix a whole copy of the motif, the period would hold across the union, and neither stretch would have been maximal. This fact is what keeps the total length of same-period runs bounded, and it is used in several proofs about repetitions.

### Change one thing

Count only repetitions with exponent at least three. Predict. Filter runs with `L ≥ 3p`, then count inside them.

### Variants and extensions

- **Main–Lorentz.** Cut the string in the middle and find all repetitions that cross the cut with two Z-functions. Total `n log n`.
- **Squares of length `2ℓ`.** Mark every `ℓ`-th place. Each square covers two marks, so compare neighbouring marks to the left and to the right. All `ℓ` together cost `n log n`.
- **Agreement both ways.** Build the LCP tool for the string and for its reverse. Then you know how far two places agree to the right and to the left.
- **Huge strings in short form.** For blocks such as `a^1000 b^5`, a run is found from block lengths, without writing out the string.

### What to practise next

- List the runs of `aabaab` by hand.
- Count squares from them.
- Then take the practice pack.

### Quick recap

- Maximal stretches with smallest period.
- Fewer than n of them.
- Lyndon roots find them.
- Squares count per run.
