---
id: ALG-01.05
title: "Dice-sum recurrences"
level: L5
hard: false
prereqs: [ALG-01.04]
cues: ["dice throws summing to n", "number of compositions with parts 1..6", "sum of the last six terms", "n up to 10^18 dice", "order of throws matters", "compositions"]
---

> [!story] The board game designer
> A designer wants to know how many different sequences of die rolls move a token exactly `n` squares. The order matters: rolling 2 then 3 differs from 3 then 2. The board in a marathon mode has `10^18` squares.
>
> The last roll was 1, 2, 3, 4, 5 or 6. Before it, the token was that many squares back. So each count is the sum of the six before.

This is the classic example of turning a counting DP into a matrix power: the recurrence is linear, short and fixed.

### The picture: a sliding frame of six

> [!picture] The last six counts decide the next
> Keep the six most recent counts in a frame. The new one is their total; the oldest drops out.
>
> | In the game | In the maths |
> |---|---|
> | exactly `n` squares | `f(n)` |
> | the last roll `r` | previous position `n - r` |
> | summing over the roll | `f(n) = f(n-1) + ... + f(n-6)` |
> | one way to go nowhere | `f(0) = 1` |
> | no negative squares | `f(negative) = 0` |

![The counts for totals zero to seven; the last is the sum of the previous six.](img/dice.svg)

### The idea in plain words

**Condition on the last roll.** Every sequence totalling `n` has a last roll, and removing it leaves a sequence totalling `n - r`. Count each case and add.

**Then make it a matrix.** The state holds the last six values, so the matrix is `6 x 6`.

### A tiny example by hand

> [!pause] Before the table: predict
> How many sequences total 4?

{{trace: ALG-01/dice.trace.md}}

Totals up to 6 double each time: `1, 2, 4, 8, 16, 32`. At 7 the oldest term, `f(0)`, drops out, so it is `63` and not `64`. At 8 the value is `125`.

Look at one row closely. For a total of 3, the last die shows 1, 2 or 3. Before it the total was 2, 1 or 0. Those can be reached in 2, 1 and 1 ways, which adds up to 4. The four sequences are `1 1 1`, `1 2`, `2 1` and `3`.

For a total of 7 the last die shows 1 to 6, so the earlier total lies between 6 and 1. A last throw of 7 does not exist. That is the reason `f(0)` is missing from the sum.

### The precise version

`f(0) = 1`, `f(n) = 0` for `n < 0`, and `f(n) = f(n-1) + f(n-2) + f(n-3) + f(n-4) + f(n-5) + f(n-6)` for `n > 0`.

The companion matrix has six ones in the first row and ones under the diagonal. Starting from the state `(f(0), f(-1), ..., f(-5)) = (1,0,0,0,0,0)`, the answer is `T^n[0][0]`.

{{code: ALG-01/dice.teach.cpp region=solve}}

Rules to remember:

1. **The start vector is the first column** of the identity, so the answer is a single entry.
2. **No special case for** `n < 6`**.**
3. **Order matters here;** unordered partitions are a different recurrence.
4. **Take counts modulo the given prime.**

### Why it works

**In one breath.** Setting the values before zero to 0 makes one rule true for every positive `n`, and the matrix applies that rule.

**Proof.** For `n > 0`, the sequences totalling `n` split by last roll `r`, giving `f(n - r)` each, where `f` of a negative number is 0 since no sequence has a negative total. So the recurrence holds for all `n > 0`. With state `s_n = (f(n), ..., f(n-5))`, `T s_{n-1} = s_n` as in [[ALG-01.02]], hence `s_n = T^n s_0` with `s_0 = (1,0,0,0,0,0)`. The first entry of `T^n s_0` is `T^n[0][0]`.

**Check on the tiny example.** `f(7) = 1+2+4+8+16+32 = 63`. ✓

### What it costs

`6^3 = 216` multiplications per product, about 60 squarings and 60 extra products: under 30,000 operations for `n = 10^18`.

A loop up to `n` costs `6 n`, fine up to about `10^8`.

### Example problem E1: the marathon board

> **Problem.** Print the number of die sequences that total `n`, modulo `10^9 + 7`.
>
> Limits: `0 ≤ n ≤ 10^18`.
>
> Example: `n = 3` gives `4`; `n = 7` gives `63`.

**Plan.** One matrix power.

**Testing.** The program was compared with the direct loop up to 500.

**Contest version.**

{{code: ALG-01/dice.contest.cpp region=snippet}}

### Changing the dice

**Faces 1 to m:** an `m x m` matrix, `O(m^3 log n)`.

**Faces such as 1, 3, 4:** the top row has ones exactly in columns `0, 2, 3`, size 4.

**Weighted faces:** put the number of faces showing each value in the top row.

**Probabilities:** use `1/6` in the top row and compute modulo a prime with `inverse(6)`, or in floating point. The value is the chance that the token ever lands exactly on square `n`. It tends to `2/7`, since the average step is `3.5 = 7/2`, so the token lands on about two squares in seven.

### Worked example: ways with limited faces

With a die of faces 1 and 2, `f` is Fibonacci: `1, 1, 2, 3, 5`. With faces 1, 3, 4: `f(0..5) = 1, 1, 1, 2, 4, 6`, since `f(n) = f(n-1) + f(n-3) + f(n-4)`: `f(3) = f(2) + f(0) = 2`, `f(4) = 2 + 1 + 1 = 4`, `f(5) = 4 + 1 + 1 = 6`.

### Sequences that must avoid something

"No two consecutive sixes" changes the state: you must remember whether the last roll was a six. The state becomes pairs of (recent values, flag), and the matrix is twice as large. The general rule: add to the state exactly what the next step needs to know.

### Ordered or not

If `2+3` and `3+2` were the same, you would loop over faces outside and totals inside, as in coin change. That count is not a linear recurrence of order 6 with these coefficients; it is a partition into bounded parts, with its own recurrence of order `21`.

### Worked example: will you land on the trap?

You start on square 0 and roll again and again. What is the chance that you ever stand on square `n`? You reach it with the last roll from one of the six squares before, each with chance `1/6`:

`p(0) = 1`, `p(n) = (p(n-1) + … + p(n-6)) / 6`.

It is the same frame as before, with an average in place of a sum.

| square | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| chance | 0.167 | 0.194 | 0.227 | 0.265 | 0.309 | 0.360 | 0.254 | 0.268 | 0.280 |

Check square 2: either one roll of 2, `1/6`, or two ones, `1/36`. Together `7/36 = 0.194`. ✓

Square 6 is the most dangerous of all. It can be reached in one roll, and also in many small ones. From square 7 on a single roll no longer suffices, and the chance drops.

**Far away** the chance settles at `2/7`, about 0.286. The reason needs no matrix. An average roll moves you 3.5 squares. So on a long walk you stand on one square out of 3.5, which is `1/3.5 = 2/7`. At square 30 the value is already 0.2857. This is a good check for your program, and it shows something else: for large `n`, in decimals, there is nothing left to compute.

### Worked example: a forbidden square

Now nobody may stand on square 4. Count the sequences again and set `f(4) = 0`:

| total | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| free | 1 | 1 | 2 | 4 | 8 | 16 | 32 | 63 | 125 |
| square 4 closed | 1 | 1 | 2 | 4 | 0 | 8 | 16 | 31 | 61 |

There is a check from the other side. The sequences to 8 that **do** stand on 4 consist of a way to 4 and a way of 4 more: `f(4) · f(4) = 8 · 8 = 64`. And `125 - 64 = 61`. ✓

With `n` up to `10^18` and a few closed squares, go in stretches. Raise the matrix to the distance to the next closed square, then set the newest entry of the state to 0, then go on. Use the vector, so that a stretch costs about `60 · 36` steps once the powers `T, T^2, T^4, …` are ready. With 1,000 closed squares that is about two million steps.

If every **tenth** square is closed, one can do better. One period is a fixed product: nine ordinary steps, then one step with "set to 0". Raise this matrix of the period to `n / 10`, and add the rest at the end.

### Two consecutive sixes, with numbers

"No two sixes in a row" needs one more fact in the state: was the last roll a six? Let `x(t)` count the sequences with total `t` that do not end in a six, and `y(t)` those that do.

`x(t) = sum over r = 1..5 of (x(t-r) + y(t-r))` and `y(t) = x(t-6)`.

Up to total 11 nothing changes, since two sixes need 12. At 12 the plain count is 1,936 and the restricted one 1,935: exactly the sequence `6, 6` is missing. At 13 the counts are 3,840 and 3,838, because `1, 6, 6` and `6, 6, 1` drop out. (`6, 1, 6` stays.) At 14 they are 7,617 and 7,612. Such small differences are the best test: you can list the missing sequences by hand.

Printing the first fifteen values of both versions side by side takes one minute and saves many.

A second check is the sum of the first row of the matrix.

### Where the picture breaks

> [!picture] Where the frame stops sliding
> The frame works because every turn is identical.
>
> | The picture says | What to remember |
> |---|---|
> | the last six matter | rules about earlier rolls need more state |
> | same die every turn | alternating dice use a matrix per phase, multiplied together as one period |
> | order counts | unordered counts differ |
> | exactly `n` | "at most `n`" needs a running sum in the state |

### Mistakes and misconceptions

> [!watch] Setting `f(0)` to 0
> Then `f(1) = f(0) = 0`, and everything after it is 0. There is exactly one sequence with total 0: the empty one. It is the start of every other sequence, so `f(0) = 1`.

> [!watch] Doubling for ever
> 1, 2, 4, 8, 16, 32 look like powers of two. But `f(7)` is 63, not 64, because a single die cannot show 7. The rule `2^(n-1)` ends at `n = 6`. Always continue a pattern to the point where the oldest term drops out.

> [!watch] A matrix with seven rows
> The next value needs the last six, `f(n-1)` to `f(n-6)`. A seventh component does no harm to the result if it is wired correctly, but it raises the cost by a factor of 1.6. Wired wrongly, it adds `f(n-7)`, as if there were a face 7.

> [!watch] Counting sets instead of sequences
> For total 3 the sequences are 1+1+1, 1+2, 2+1 and 3: four. As sets, 1+2 and 2+1 are the same, and only three remain. The recurrence asks for the **last** roll, so it counts orders. For sets, use the coin method, one face after the other.

> [!watch] Mixing two ways to start
> If the state starts with `f(0) = 1` and five zeros in front of it, the exponent is `n`. If it starts with `f(5) … f(0)`, the exponent is `n - 5`. Taking `n - 6` with the first state gives 2 for `n = 8` instead of 125. Write the start state next to the exponent.

> [!watch] Forgetting the modulus
> `f(n)` nearly doubles each time. `f(64)` is still near 8·10^18, and a few steps later 64 bits are too small. Reduce in every multiplication, not only at the end.

> [!watch] Turning the count into a probability by dividing
> "What is the chance that the running total ever hits 2?" The sequences are 2 and 1+1, so `f(2) = 2`, but they have different lengths: the chances are `1/6` and `1/36`, together `7/36`. Use the same recurrence with a weight `1/6` for each roll.

### Check yourself

**1. Predict.** `f(5)`?

<details class="answer">
<summary>Doubling</summary>

`16`: up to 6 each value is twice the last, and `f(4) = 8`.

</details>

**2. True or false.** `f(8) = 2 f(7) - f(1)`.

<details class="answer">
<summary>Sliding</summary>

True: add `f(7)`, drop `f(1) = 1`: `126 - 1 = 125`.

</details>

**3. Find the bug.** The top row is `1 1 1 1 1 0`.

<details class="answer">
<summary>Faces</summary>

The last 0 leaves out the face 6. All six faces need a 1.

</details>

**4. What changes if...** the die has two faces labelled 1?

<details class="answer">
<summary>Weights</summary>

The coefficient of `f(n-1)` becomes 2, since a last step of 1 can happen in two ways.

</details>

**5. Compute by hand.** `f(3)` for faces 1, 3, 4.

<details class="answer">
<summary>111 and 3</summary>

`2`: 1+1+1 and 3. The sum is `f(2) + f(0) = 1 + 1`.

</details>

**6. Explain it back.** Why is the exponent exactly `n`?

<details class="answer">
<summary>Start</summary>

The state at 0 is the starting column, and each multiplication advances one.

</details>

### Worked example: watching the matrix for two faces

With faces 1 and 2 the matrix is `[[1,1],[1,0]]` and the start is `(1, 0)`. After one step `(1, 1)`, after two `(2, 1)`, after three `(3, 2)`. The top entry is `1, 2, 3, 5, ...`, the number of ways to total `1, 2, 3, 4`.

### From counting to sampling

The counts also let you pick a random valid sequence fairly: with total `n` left, choose face `r` with chance `f(n - r) / f(n)`. That is the unranking idea of [[CMB-03]] applied to compositions.

### A closed form, and why not to use it

`f` behaves like `c * x^n`, where `x` is the largest root of `x^6 = x^5 + x^4 + x^3 + x^2 + x + 1`, about `1.98`. Floating point loses accuracy long before `n = 100` and cannot give a residue. The matrix power is exact.

### Change one thing

Count sequences totalling **at most** `n`. Predict the matrix. Add one more state holding the running sum `S(n) = S(n-1) + f(n)`, making a `7 x 7` matrix.

### Variants and extensions

- **Tilings** of a strip with several tile lengths.
- **Landing on a square.** Divide by 6 in each step instead of counting. For a fair die, the chance to land on a far square tends to `1/3.5 = 2/7`.
- **Rules between throws.** "Never the same number twice in a row" needs the last number in the state. The vector becomes six times longer.
- **Dice that change in turn.** If throws use dice A, B, A, B and so on, multiply the two matrices once and take powers of the product.

### What to practise next

- Verify `f(9) = 248` by hand.
- Build the at-most version.
- Continue with DP speed-up.

### Quick recap

- Sum of the previous six.
- `f(0) = 1`, negatives zero.
- `T^n[0][0]`.
- State grows with memory of the past.
