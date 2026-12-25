---
id: CMB-02.01
title: "Stars and bars"
level: L4
hard: false
prereqs: [CMB-01]
cues: ["stars and bars", "distribute identical items", "into distinct boxes", "number of solutions of x1 + x2 + ... = n", "non-negative integer solutions", "choose with repetition", "at least one in each box", "non-decreasing sequences"]
---

> [!story] The sticker share
> Four identical stickers go to three children: Asha, Ben and Cara. Only the counts matter, since the stickers look the same. How many ways are there? Listing them by hand, someone writes `4-0-0`, `3-1-0`, `3-0-1` and keeps going, hoping nothing is missed.
>
> There are 15. With 40 stickers and 6 children there are 1,221,759, and no list will help. This section turns the whole question into choosing where to put two marks in a row.

In [[CMB-01]] you counted choices of different things. Here the things are identical and the boxes are different. That single change breaks the product rule, because giving Asha "the first sticker" and "the second sticker" is the same outcome.

### The picture: stickers in a row with dividers

> [!picture] A line of stickers cut by dividers
> Lay the stickers in a row. Put dividers between them. Everything left of the first divider goes to Asha, everything between the dividers to Ben, and the rest to Cara. Each share is one arrangement of the row, and each arrangement is one share.
>
> | In the room | In the maths |
> |---|---|
> | an identical sticker | a star |
> | a divider between children | a bar |
> | the number of children `k` | `k - 1` bars |
> | how many stars before the first bar | `x1` |
> | one complete row | one solution of `x1 + ... + xk = n` |

![Seven stars and two bars in one row, split into groups of 3, 0 and 4.](img/bars.svg)

### The idea in plain words

**A share is a word made of stars and bars.** With `n` stars and `k - 1` bars, the word has `n + k - 1` places. Choosing which places hold the bars decides the whole word. So the count is a single binomial coefficient.

Two bars may sit next to each other. That means a child gets nothing, which is allowed here.

### A tiny example by hand

Take `n = 4` stickers and `k = 3` children.

> [!pause] Before the table: predict
> Before reading, guess the number of rows. Then guess how many of them give the first child nothing.

{{trace: CMB-02/stars.trace.md}}

The table has 15 rows. That is `C(6, 2)`: six places, choose two for the bars. The rows where the first child gets nothing are the ones whose string starts with a bar (written `/` there), five of them.

### The precise version

**Theorem.** The number of solutions of `x1 + x2 + ... + xk = n` in whole numbers `xi >= 0` is `C(n + k - 1, k - 1)`.

**With minimums.** If `xi >= li`, set `yi = xi - li`. Then `y1 + ... + yk = n - (l1 + ... + lk)` with `yi >= 0`. When the right side is negative there are no solutions.

So with at least one each, the count is `C(n - 1, k - 1)`.

{{code: CMB-02/stars.teach.cpp region=solve}}

Rules to remember:

1. **Stars are identical, boxes are different.** If the items differ, the answer is `k^n`, a different problem.
2. **The top of the binomial is** `n + k - 1`**,** the total length of the word.
3. **Hand out compulsory items first,** then count the rest freely.
4. **Factorials must reach** `n + k`**,** so size the table from both.

### Why it works

**In one breath.** Shares and star-bar words are matched one to one, so they are equally many.

**Proof.** Map a solution `(x1, ..., xk)` to the word `x1` stars, a bar, `x2` stars, a bar, and so on, ending with `xk` stars. The word has `n` stars and `k - 1` bars. Going back is just as clear: cut the word at its bars and count the stars in each piece. The two maps undo each other, so the sets have the same size. A word is fixed by the positions of its bars, `C(n + k - 1, k - 1)` choices.

**Check on the tiny example.** `n = 4, k = 3` gives `C(6, 2) = 15`, the number of rows. ✓

**The other binomial.** `C(n + k - 1, n)` counts the same words by placing the stars instead. Both are equal by symmetry, so use whichever reads more naturally.

### What it costs

Precomputing factorials up to `N = n + k` takes `O(N)`, and each query after that is `O(1)`. Under a prime modulus such as `10^9 + 7`, inverses of factorials come from one power and a backward loop, as in [[CMB-01]]. The numbers grow fast: `n = 40, k = 6` is already about 1.2 million.

### Example problem E1: the sticker share

> **Problem.** Count the ways to give `n` identical stickers to `k` children, where child `i` must get at least `li`. Answer modulo `10^9 + 7`.
>
> Limits: `1 ≤ k ≤ 10^5`, `0 ≤ n ≤ 10^6`, `0 ≤ li ≤ n`.
>
> Example: `3` children, `7` stickers, minimums `0 0 0` gives `36`.

**Plan.** Subtract the minimums. If the remainder is negative, print `0`. Otherwise print `C(rest + k - 1, k - 1)`.

**Testing.** The program was compared with a recursive brute force that tries every count for every child, on small `n` and `k`.

**Contest version.**

{{code: CMB-02/stars.contest.cpp region=snippet}}

**Cost.** `O(n + k)` to build the table, `O(1)` to answer.

### Disguises to recognise

The same count hides in many statements.

| statement | what are the stars and bars |
|:---|:---|
| number of multisets of size `n` from `k` kinds | `n` stars, `k - 1` bars between kinds |
| non-decreasing sequences of length `n` over `k` values | count of each value is a box |
| monomials of degree `n` in `k` variables | the exponent of each variable is a box |
| lattice paths from `(0,0)` to `(n, k-1)` | a right step is a star, an up step is a bar |
| `x1 + ... + xk <= n` | add one extra box for the slack |

The last line is worth a second look. An inequality becomes an equation by adding a child who receives the leftover stickers. The count is `C(n + k, k)`.

**Non-adjacent choices.** To pick `m` of `n` seats with no two neighbours, think of the gaps. The chosen seats split the rest into `m + 1` runs, with the inner runs at least one long. Hand out the compulsory gaps and apply the theorem: the count is `C(n - m + 1, m)`.

### Worked example: at least two apart

Choose 3 of 10 seats in a row so that between two chosen seats at least **two** stay empty. Place the three people first. Two gaps lie between them, and each must hold at least two empty seats. That uses 3 + 4 = 7 seats. The remaining 3 seats are free stars, and they go into four places: before, the two gaps, and after. So `C(3 + 3, 3) = 20`.

Check with a smaller case: 3 of 7 seats leaves no star over, so exactly one way: seats 1, 4 and 7. ✓

The general rule is `C(n - (k-1)·d, k)` for `d` forced empty seats per gap. For 10 seats: `C(10 - 4, 3) = 20`. In every task of this kind, first pay what is compulsory, then share out the rest freely.

### Where the picture breaks

> [!picture] Where the dividers stop helping
> The dividers assume identical stickers, unlimited shares and labelled children.
>
> | The picture says | What to remember |
> |---|---|
> | any number of stickers per child | an upper limit `xi <= ui` needs inclusion–exclusion, [[CMB-02.04]] |
> | children are different | if only the pile sizes matter, you are counting partitions, which has no such formula |
> | stickers are identical | different stickers give `k^n`, or surjections when all must receive one |
> | boxes are in a fixed order | rotations counted as the same need another method |

### Mistakes and misconceptions

> [!watch] Using C(n, k)
> For `n = 4, k = 3` the answer is `15`, and `C(4, 3) = 4`. The word has `n + k - 1` places, not `n`.

> [!watch] Forgetting that k - 1 bars are enough
> Using `k` bars counts `C(n + k, k)`, which is `35` here. A final bar would create a fourth, empty share.

> [!watch] Ignoring a negative remainder
> With minimums `3, 3` and `n = 4`, the rest is `-2`. A table lookup with a negative index crashes. Return zero.

> [!watch] Treating distinct items as identical
> Giving 2 different toys to 2 children has `4` outcomes. The star formula gives `3`, because it cannot tell which toy went where.

> [!watch] Factorial table too small
> The top index is `n + k - 1`. A table of size `n` overflows whenever `k > 1`.

> [!watch] Adding minimums in int
> With `k = 10^5` and minimums near `10^6`, the sum passes `2^31`. Use `long long`.

> [!watch] Using the formula for "at least one each"
> Four stickers for three children: if everybody must get one, there are `C(3, 2) = 3` ways. If somebody may go empty, there are `C(6, 2) = 15`. The two formulas look alike. Test with one sticker and two children: with empty shares allowed it must give 2.

### Check yourself

**1. Predict.** How many ways to give 5 stickers to 2 children?

<details class="answer">
<summary>Count the word</summary>

Six places, one bar: `C(6, 1) = 6`, which is `0..5` for the first child.

</details>

**2. True or false.** With at least one each, `n` stickers and `k` children give `C(n - 1, k - 1)`.

<details class="answer">
<summary>Subtract one per child</summary>

True. The rest is `n - k`, and `C(n - k + k - 1, k - 1) = C(n - 1, k - 1)`.

</details>

**3. Find the bug.** A program prints `C(n + k, k - 1)`.

<details class="answer">
<summary>Test n = 0, k = 2</summary>

With no stickers there is one share. The program gives `C(2, 1) = 2`. The top must be `n + k - 1`.

</details>

**4. What changes if...** the sum must be at most `n`?

<details class="answer">
<summary>Add a box</summary>

Add a slack box, giving `k + 1` boxes: `C(n + k, k)`.

</details>

**5. Compute by hand.** Choose 3 of 7 seats in a row, no two adjacent.

<details class="answer">
<summary>Use C(n - m + 1, m)</summary>

`C(5, 3) = 10`.

</details>

**6. Explain it back.** Why does choosing bar positions fix the whole word?

<details class="answer">
<summary>What is left after the bars?</summary>

All other places must be stars, so nothing remains to choose.

</details>

### Worked example: conditions that reshape the variables

**Odd shares.** Count solutions of `x1 + x2 + x3 = 11` where every part is odd and positive. Write `xi = 2yi + 1` with `yi >= 0`. Then `2(y1 + y2 + y3) + 3 = 11`, so `y1 + y2 + y3 = 4`. That is the sticker question again: `15` solutions. If `n` and `k` have different parity, the equation for `y` has a fraction on the right, and the answer is `0`.

**At least two each.** Three children, ten stickers, at least two each: hand out six first, leaving four, so `15` again. Three different-looking questions share one count, because each reduces to four free stickers among three.

**Mixed limits.** `x1 >= 2`, `x2 >= 0`, `x3 >= 1` with `n = 6`: the rest is `3`, so `C(5, 2) = 10`.

The habit is the same every time. Change variables until each new variable is "zero or more", then count bars.

### The same count as a table

A DP gives the same numbers and shows why the formula is a binomial. Let `W(k, n)` be the ways for `k` boxes and `n` stars. The last box takes either nothing, giving `W(k-1, n)`, or at least one star. In the second case remove that star: `W(k, n-1)`. So `W(k, n) = W(k-1, n) + W(k, n-1)`.

| k \ n | 0 | 1 | 2 | 3 | 4 |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 1 | 1 | 1 | 1 |
| 2 | 1 | 2 | 3 | 4 | 5 |
| 3 | 1 | 3 | 6 | 10 | 15 |

The table is Pascal's triangle turned on its side. The entry for `k = 3, n = 4` is `15`, matching the trace.

This recurrence is worth knowing for a second reason. When the boxes have different rules, such as "box 2 holds at most 3", the formula breaks but the DP still works, with a sum over allowed amounts and prefix sums to keep it fast.

### Summing over n

Adding a row of this table gives the next row: `W(k+1, n) = W(k, 0) + ... + W(k, n)`. In binomials that is the hockey-stick identity of [[CMB-01]]. It says that "at most `n` stickers to `k` children" equals "exactly `n` stickers to `k+1` children", which is the slack-box trick in another costume.

### Change one thing

Make the stickers come in two colours, 4 red and 3 blue, shared independently. Predict the count for three children. Each colour is its own star-bar problem, so multiply: `C(6, 2) x C(5, 2) = 150`.

### Variants and extensions

- **Upper limits.** If a box may hold at most `c` items, count without the limit and subtract the cases where a box breaks it: give that box `c + 1` items first ([[CMB-02.04]]).
- **Ordered partitions of** `n` into any number of positive parts number `2^(n-1)`.
- **Multisets** of size `n` from `k` kinds are exactly these words.
- **Non-decreasing arrays.** An array `a₁ ≤ a₂ ≤ … ≤ aₖ` with values `1…n` is fixed by how often each value occurs. So there are `C(n + k − 1, k)`.

### What to practise next

- Write all words for `n = 3, k = 3` and match them with shares.
- Derive `C(n - m + 1, m)` for non-adjacent seats yourself.
- Continue with Catalan numbers.

### Quick recap

- `x1 + ... + xk = n`, `xi >= 0`: `C(n + k - 1, k - 1)`.
- Subtract minimums first.
- `<= n` adds a slack box.
- Identical items, labelled boxes.
