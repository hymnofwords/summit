---
id: ALG-01.06
title: "DP sped up with matrix powers"
level: L5
hard: false
prereqs: [ALG-01.05]
cues: ["DP with huge n and few states", "automaton transition matrix", "count strings without forbidden pairs", "column by column tiling", "length up to 10^18", "same transition at every step"]
---

> [!story] The password rule
> A system forbids certain letters from following one another in a password. An auditor asks how many valid passwords of length `10^15` exist, modulo a large prime.
>
> A DP over positions is trivial to write: for each position and each last letter, sum the ways. The only trouble is that there are `10^15` positions.

Whenever a DP moves position by position with the **same** transition at each step, and the number of states per position is small, the whole DP is a matrix power.

### The picture: a machine stepping through letters

> [!picture] States and arrows, repeated
> Draw one circle per state and an arrow for each allowed move. A password is a walk through this picture, and counting passwords is counting walks.
>
> | In the rule | In the DP |
> |---|---|
> | the last letter | the state |
> | a letter that may follow | an arrow |
> | forbidding a pair | removing that arrow |
> | password length `n` | `n - 1` steps |
> | all valid endings | sum of the final counts |

![After a the next letter may be a or b; after b only a.](img/strings.svg)

### The idea in plain words

**Write the slow DP first.** Ask what each row depends on. If row `i` is the same linear function of row `i - 1` for every `i`, that function is the matrix.

**Then raise the matrix to the number of steps.**

### A tiny example by hand

Letters `a` and `b`, with `bb` forbidden.

> [!pause] Before the table: predict
> How many valid strings of length 3 are there?

{{trace: ALG-01/strings.trace.md}}

The counts are `2, 3, 5, 8, 13, 21`: Fibonacci numbers, since "ending in `a`" can follow anything and "ending in `b`" must follow `a`.

Take the row for length 3. A string ending in `a` is any of the 3 strings of length 2 with an `a` added. A string ending in `b` can only grow from the 2 strings that end in `a`. That gives `3 + 2 = 5`: `aaa`, `aab`, `aba`, `baa`, `bab`.

Every row is made from the one before by the same two rules. A rule that never changes is exactly what a matrix can store. Its powers then take many rows in one step.

### The precise version

1. States: the last letter, `k` of them.
2. `T[x][y] = 1` if `y` may follow `x`, else 0.
3. For length `n >= 1`, the answer is the sum of all entries of `T^(n-1)`.
4. For `n = 0`, the answer is 1, the empty string.

{{code: ALG-01/strings.teach.cpp region=solve}}

Rules to remember:

1. **Exponent is** `n - 1`**:** the first letter costs no step.
2. **Sum all entries:** any start letter, any end letter.
3. **Handle** `n = 0` **separately.**
4. **Directed:** `xy` forbidden does not forbid `yx`.

### Why it works

**In one breath.** A valid string is a walk of `n - 1` arrows in the graph of allowed pairs.

**Proof.** A string `s_1 ... s_n` is valid iff every adjacent pair is allowed, that is, iff `(s_i, s_{i+1})` is an arrow for each `i`. So valid strings correspond one-to-one with walks of `n - 1` arrows, and the number of walks between each pair is `T^(n-1)[x][y]`, by [[ALG-01.03]]. Summing over all pairs counts every string once.

**Check on the tiny example.** `T = [[1,1],[1,0]]`, `T^2 = [[2,1],[1,1]]`, total `5` for length 3. ✓

### What it costs

`O(k^3 log n)`. For `k = 26` letters that is about `10^6` operations, instant. For a state of 100, `6 * 10^7`.

### Example problem E1: the passwords

> **Problem.** `k` letters, `m` forbidden pairs, length `n`. Count valid strings modulo `10^9 + 7`.
>
> Limits: `1 ≤ k ≤ 26`, `0 ≤ n ≤ 10^15`.
>
> Example: `k = 2`, forbid `bb`, `n = 6` gives `21`.

**Plan.** Matrix of allowed pairs, power, total.

**Testing.** The program was compared with generating every string up to length 8 over up to four letters.

**Contest version.**

{{code: ALG-01/strings.contest.cpp region=snippet}}

### Longer forbidden patterns

A forbidden word of length 3 or more needs more memory than one letter. The states become the longest suffix that could begin a forbidden word; this is the string automaton of [[STR-02]] or of a trie. The matrix then has one row per automaton state, and everything else is unchanged.

For the pattern `aaa` over letters `a, b`: states "no trailing a", "one trailing a", "two trailing a". A `b` returns to state 0; an `a` advances; a third `a` is not allowed. The count of strings of length 3 is `7`, all except `aaa`.

### Worked example: a grid of height two

Count tilings of a `2 x n` strip with dominoes. Column by column, the state is which cells of the next column are already filled. Only two states matter, giving `f(n) = f(n-1) + f(n-2)`. For a `3 x n` strip there are more states, and the answer for `n = 2` is `3`, for `n = 4` it is `11`. A `w x n` strip needs `2^w` states, so `w` up to about 7 works with a matrix power.

### Recognising the pattern

Three conditions:

1. **Position by position,** and `n` is too large to loop.
2. **A small state** summarises the past.
3. **The same transition** at every position, linear in the previous counts.

If the transition alternates with a period `p`, multiply the `p` matrices of one period into one and raise that. If it changes at arbitrary points, split the range and multiply the pieces.

### Vector instead of matrix

When only the final vector from one start is needed, you can square the matrix as usual but apply the set bits to a **vector**, which costs `k^2` per bit instead of `k^3`. The squarings still cost `k^3`, so the gain is modest for one query and large for many queries with precomputed powers.

### Shrinking the state

States that always behave the same can be merged. With 26 letters and a rule only about vowels and consonants, two states are enough: the matrix entries become the number of letters of each kind that may follow. For "no two vowels in a row" the matrix is `[[21, 5], [21, 0]]`, where state 0 means the last letter was a consonant, and the start vector is `(21, 5)` rather than `(1, 1)`. A smaller matrix is faster and easier to check by hand: length 2 gives `26 * 26 - 25 = 651` valid strings.

Symmetry is the usual reason for merging. In tilings, mirror-image profiles often have equal counts at every step, and one state can stand for both.

### Worked example: no three equal letters `a` in a row

Strings of the letters `a` and `b`, in which `aaa` never appears. The states are the number of `a` at the end: 0, 1 or 2.

- With `b` you go from any state to state 0.
- With `a` you go from 0 to 1 and from 1 to 2. From 2 it is forbidden.

So the matrix is `[[1, 1, 0], [1, 0, 1], [1, 0, 0]]`. Start with the row `(1, 0, 0)` for the empty string and step:

| length | state 0 | state 1 | state 2 | total |
|:---:|:---:|:---:|:---:|:---:|
| 0 | 1 | 0 | 0 | 1 |
| 1 | 1 | 1 | 0 | 2 |
| 2 | 2 | 1 | 1 | 4 |
| 3 | 4 | 2 | 1 | 7 |
| 4 | 7 | 4 | 2 | 13 |
| 5 | 13 | 7 | 4 | 24 |

At length 3 there are 8 strings, and only `aaa` is missing: 7. ✓ Each total is the sum of the three before it: `4 + 7 + 13 = 24`. The matrix has found a recurrence for you.

Here the exponent is `n`, not `n - 1`, since the start is the **empty** string. Both ways are fine. What matters is that you know which one you use.

### Worked example: divisible by three

How many numbers with `n` digits, each digit 1 or 2, are divisible by 3? The state is the remainder of the digits so far. If the remainder is `r` and the digit `d` follows, the new one is `(10 r + d) mod 3`, which here is `(r + d) mod 3`.

From every remainder one arrow goes to each of the **two others**. That is the triangle from [[ALG-01.03]]. So the answer is the number of closed walks on a triangle: `(2^n + 2 (-1)^n) / 3`.

- `n = 2`: `(4 + 2) / 3 = 2`, the numbers 12 and 21. ✓
- `n = 3`: `(8 - 2) / 3 = 2`, the numbers 111 and 222. ✓
- `n = 4`: `(16 + 2) / 3 = 6`: the arrangements of 1, 1, 2, 2.

For divisibility by `m` in general you need `m` states and `O(m³ log n)` steps. That is comfortable up to about `m = 100`. For `m = 1,000` it is too much. Then **doubling** helps: let `c_L[r]` be the number of strings of length `L` with remainder `r`. A string of length `2L` is two halves, and its remainder is `r1 · 10^L + r2`. Combining two halves costs only `m²`, so the total is `O(m² log n)`. The structure "remainder" is much richer than an arbitrary matrix, and you should use that.

### Ask this before you type a matrix

- How many states are there **after** merging the equal ones?
- Is one step always the same? If not, does it repeat after a period?
- Do I need the full matrix, or only a vector?
- Is there a hidden structure, such as remainders or a chain, that allows doubling with `m²`?

### Where the picture breaks

> [!picture] Where the machine gets too big
> The state must be small and fixed.
>
> | The picture says | What to remember |
> |---|---|
> | a few circles | thousands of states make `k^3` too slow |
> | the same arrows each step | position-dependent rules break the power |
> | counting walks | maximising needs max-plus |
> | linear updates | a `max` mixed with sums is not a matrix over one semiring |

### Mistakes and misconceptions

> [!watch] One power too many
> A string of length `n` has `n - 1` neighbouring pairs. For length 3 without `bb` the answer is 5. With the exponent 3 you get 8, the count for length 4. Test with `n = 1`: the exponent must be 0 and the answer `k`.

> [!watch] Forbidding a pair in both orders
> "`ab` is forbidden" says nothing about `ba`. Of the four strings of length 2, three remain. If you clear both entries, only `aa` and `bb` are left. Set `T[a][b] = 0` alone, with the first letter as the row.

> [!watch] Returning a single entry
> For length 3 without `bb` the matrix squared is `[[2,1],[1,1]]`. The entry (a, a) counts only strings that begin **and** end with `a`: 2 of 5. Add up all entries, because every start and every end is allowed.

> [!watch] Forgetting the empty string
> For `n = 0` the exponent is -1, and the loop over the binary digits never ends. There is exactly one empty string, so return 1 before anything else.

> [!watch] Subtracting for each forbidden pair
> If `bb` stands twice in the input, `T[b][b] -= 1` leads to -1. For length 2 you then get 2 instead of 3. Assign 0. That gives the same result however often a pair is listed.

> [!watch] A state that remembers too little
> To forbid `aba` it is not enough to know the last letter. After `b` you must know whether an `a` stood before it. Use the last two letters as the state. For several long patterns, use the automaton of their prefixes.

> [!watch] A state that is too large
> The last two of 26 letters give 676 states. One matrix product then takes 3·10^8 steps, and 60 of them 2·10^10. Keep only what matters: "how much of a forbidden pattern has been matched" needs a handful of states.

### Check yourself

**1. Predict.** Length 4, forbid `bb`.

<details class="answer">
<summary>Fibonacci</summary>

`8`. The counts follow the Fibonacci rule 2, 3, 5, 8, because a word ends in `a`, or in `ab` after a shorter word.

</details>

**2. True or false.** Forbidding all pairs leaves `k` strings of length 1.

<details class="answer">
<summary>No step</summary>

True. A string of length 1 has no pair. From length 2 on, nothing is left.

</details>

**3. Find the bug.** `t[x][y] -= 1;` for each listed pair.

<details class="answer">
<summary>Repeats</summary>

A pair that is listed twice makes the entry `-1`, and the counts go wrong. Assign 0 instead.

</details>

**4. What changes if...** the password must contain at least one `ab`?

<details class="answer">
<summary>Complement or a flag</summary>

Count all strings and subtract those that avoid `ab`. What remains contains it at least once.

</details>

**5. Compute by hand.** Length 2 over 3 letters with `aa` forbidden.

<details class="answer">
<summary>9 - 1</summary>

`8`: there are `3 · 3 = 9` strings, and only `aa` is lost.

</details>

**6. Explain it back.** What makes a DP a matrix power?

<details class="answer">
<summary>Same linear step</summary>

The new row must come from the old one by the same fixed sums in every step. Then one matrix describes the step, and its power describes many steps.

</details>

### Worked example: three states

Forbid `bb` and `cc` over letters `a, b, c`. From `a` you may go to all three; from `b` to `a` or `c`; from `c` to `a` or `b`. The matrix is `[[1,1,1],[1,0,1],[1,1,0]]`. Starting with `(1,1,1)`, the next counts are `(3, 2, 2)`, total `7 = 9 - 2`. Then `(7, 5, 5)`, total `17`.

Letters `b` and `c` always have equal counts, so two states suffice: `x_new = x + 2y`, `y_new = x + y`, where `y` is the count for one of them. From `(1,1)`: `(3,2)`, `(7,5)`, with totals `x + 2y = 7, 17`. ✓

### Debugging a transition

Run the plain DP for lengths up to 10 and compare with the matrix version. The DP is five lines and shares no code with the matrix, so agreement is strong evidence.

### Change one thing

Every tenth letter must be a vowel. Predict. Build one matrix for an ordinary step and one for a tenth step, multiply ten into a period matrix, raise it, and finish the remainder step by step.

### Variants and extensions

- **Several forbidden words.** The states are the nodes of an Aho–Corasick automaton ([[STR-04.07]]). Its transition table is the matrix.
- **Tilings of long, thin grids.** The state is the profile of one column, `2ʷ` states for width `w`. With `w ≤ 6` or so, matrix powers handle a length of `10¹⁸` ([[DP-10.09]]).
- **Sum over all lengths** with the block matrix.
- **Matrices in segment trees** when letters are fixed per position and change.

### What to practise next

- Draw the automaton for forbidding `aba`.
- Count the `3 x 4` tilings with code.
- Then try the practice pack.

### Quick recap

- Slow DP first, then read off the matrix.
- Strings with forbidden pairs are walks.
- Exponent `n - 1`, sum everything.
- State must be small.
