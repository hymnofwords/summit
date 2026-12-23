---
id: MTH-01.05
title: "Listing divisors in O(√n)"
level: L1
hard: false
prereqs: [MTH-01.04]
cues: ["divisors", "list all divisors", "number of divisors", "sum of divisors", "divisor pairs", "perfect square", "perfect number", "harmonic sum", "sigma", "i * i <= n"]
---

### From one yes-or-no to the whole list

The last section asked a single question about `n`: does it have a divisor besides `1` and itself? Many problems want more. They ask for *all* the divisors, or how many there are, or their sum. "Split `n` cards into a rectangle: which shapes are possible?" "Choose `a` and `b` with `a · b = n` that are as close as possible." "Is this number perfect?" Each of these starts from the full list of divisors.

Trying every `d` from `1` to `n` costs `O(n)`, and for `n = 10^12` that is far too much. The way out is the symmetry you met at the start of the whole article: divisors come in pairs. If `3` divides `12`, so does `12 / 3 = 4`. Find one half of each pair, and the other half comes free.

This section turns that idea into a loop that costs `O(√n)`, then adds the facts a contest solver needs around it: how many divisors a number can have, how to read the count and the sum straight from the prime factorisation, why perfect squares are special, and why the *average* number of divisors is tiny.

> [!picture]
> **Everyday picture: fold a strip of divisor cards.** Write the divisors of `36` in order, one per card. Space the cards evenly. The strip reads `1, 2, 3, 4, 6, 9, 12, 18, 36`. Fold at `6`. The outer cards `1` and `36` meet. Then `2` meets `18`, `3` meets `12`, and `4` meets `9`. What does each pair multiply to?
>
> | The strip of cards | Maths and C++ |
> |---|---|
> | The fold at `6` | `√36 = 6`, the last candidate to try |
> | A card to the left | A divisor `i` below the square root |
> | The card it meets | Its partner `n / i` |
> | The single card on the fold | Equal partners, so count it once |
> | Finding the left half | Test candidates from `1` while `i <= n / i` |
> | Filling in the other half | For each divisor, compute its partner by division |

![Five factor pairs of 36. The first four pairs give eight divisors. Both entries in the last pair are 6, so count 6 once.](img/divisor-pairs.svg)

### Where the picture breaks

The strip already contains the answers. Your loop starts with a blank strip. It tries **every** whole number up to `6`, including `5`. Since `36 % 5` is `1`, there is no card for `5`. This is why the diagram has five columns even though the loop runs six times.

Why do the outer cards meet? As the small divisor grows, its partner `36 / i` shrinks. The smallest divisor must pair with the largest, the next smallest with the next largest, and so on. For `36`, the two sides meet at `6`. For `12`, the fold falls between `3` and `4`, with no middle card.

Read the diagram across the top, then back along the bottom, skipping the repeated `6`. You get the divisors in increasing order. That is also a plan for the code. Save the large partners in a separate list and reverse it at the end.

### The idea in plain words

Walk `i` upwards from `1`, and stop as soon as `i · i` passes `n`. Whenever `i` divides `n`, you have found two divisors at once: `i` and `n / i`. If those two are the same number, record it once.

### The precise version

For `n ≥ 1`:

1. Set `i = 1`.
2. While `i * i <= n`:
   - if `n % i == 0`, record `i`, and also record `n / i` when `n / i != i`;
   - add `1` to `i`.
3. The recorded numbers are exactly the positive divisors of `n`.

The code keeps the small divisors in one list and the large ones in another. The large ones are found from the smallest partner upwards, which means they come out from largest to smallest, so one `reverse` puts them in order.

{{code: MTH-01/snippets.cpp region=divisors-list}}

### A tiny example by hand

Take `n = 36`. The loop runs for `i = 1` to `6`, because `7 · 7 = 49 > 36`. Here is the trace from a real program.

{{trace: MTH-01/divisors.trace.md}}

The small side is `1, 2, 3, 4, 6` and the large side is `36, 18, 12, 9`. The row for `i = 6` finds `6` only once, since `36 / 6 = 6`. The full sorted list is `1, 2, 3, 4, 6, 9, 12, 18, 36`. Count: `9` divisors. Sum: `91`.

> [!why]
> **Why no divisor is missed or counted twice.** Take any divisor `d` of `n`. Its partner is `e = n / d`. Because `d · e = n`, at least one of them is at most `√n` (the argument from [[MTH-01.04]]). So at least one of `d` and `e` is some value `i` visited by the loop, and when that `i` is processed, the code records both `i` and `n / i`, which are exactly `d` and `e`. So every divisor appears. Next, two different values of `i` never produce the same divisor: a visited `i` is at most `√n`, and its partner `n / i` is at least `√n`, so they could only coincide at `i = √n`, which is the case the check `n / i != i` handles. Check on `n = 36`: the loop gives `{1, 36}, {2, 18}, {3, 12}, {4, 9}, {6}`, which are nine different numbers.

### Counting and summing

Often you do not need the list, only how many divisors there are or what they add up to. The loop can keep two totals.

{{code: MTH-01/snippets.cpp region=divisor-count-sum}}

For `n = 84` this gives `12` divisors with sum `224`. Both numbers match the Competitive Programmer's Handbook's example for the number `84`.

### Reading the answer from the factorisation

If you already know the prime factorisation `n = p₁^e₁ · p₂^e₂ ⋯ p_k^e_k`, you can compute both numbers without listing anything.

- **Count.** A divisor picks, for each prime `p_i`, an exponent from `0` to `e_i`. That is `e_i + 1` choices per prime, and the choices are independent, so the count is `(e₁ + 1)(e₂ + 1) ⋯ (e_k + 1)`.
- **Sum.** Each prime contributes the factor `1 + p_i + p_i² + ⋯ + p_i^{e_i}`, and the total is the product of these factors.

Here it is in code, built on the `factorise` function of the previous section.

{{code: MTH-01/snippets.cpp region=divisor-formula}}

Check on `84 = 2² · 3 · 7`. The count is `3 · 2 · 2 = 12`. The sum is `(1 + 2 + 4)(1 + 3)(1 + 7) = 7 · 4 · 8 = 224`. Same as the loop. The test file compares the two methods for every `n` from `1` to `2000`.

When is the formula better? When you must handle many numbers and have their factorisations ready, for instance from a sieve ([[NT-02]]). For a single `n`, the folded loop is simpler and costs the same order.

### Perfect squares have an odd number of divisors

Pair up the divisors of `n` as `(d, n / d)`. Every pair has two different numbers unless `d = n / d`, which means `d² = n`. So the divisors of `n` split into pairs, plus possibly one unpaired middle element, and that exists exactly when `n` is a perfect square. A perfect square so has an odd number of divisors, and every other number has an even number.

Check: `36` has `9`, `100` has `9`, and `12` has `6`. This is the fact that solved the toggling-doors puzzle in [[MTH-01.03]]. Using the formula, the count is a product of factors `(e_i + 1)`, which is odd exactly when every `e_i` is even, which is exactly when `n` is a square.

### How many divisors can a number have?

The loop gives a hard cap. At most `√n` values of `i` are visited, and each gives at most two divisors, so `n` has at most `2√n` divisors. In practice the count is far smaller. Here are the largest counts for numbers up to some limits.

| Up to | Most divisors | Example |
|---:|---:|---|
| `10^3` | `32` | `840` |
| `10^6` | `240` | `720720` |
| `10^9` | `1344` | `735134400` |
| `10^18` | `103680` | a number near `9 · 10^17` |

A handy rule of thumb is that numbers up to `10^9` never have more than about `1500` divisors, and a contest solution may use `O(d(n))` extra work per query safely.

### The average number of divisors

How many divisors does a *typical* number up to `N` have? Count pairs `(d, m)` where `d | m` and `m ≤ N`. For a fixed `d`, the multiples of `d` up to `N` number `N / d`. So the total is `N/1 + N/2 + N/3 + ⋯ + N/N`, which is `N` times the harmonic sum from the Handbook, about `N · ln N`. The average over `N` numbers is about `ln N`: roughly `14` for `N = 10^6`.

{{code: MTH-01/snippets.cpp region=harmonic-count}}

For `N = 10`, the loop gives `10 + 5 + 3 + 2 + 2 + 1 + 1 + 1 + 1 + 1 = 27`. Check by counting divisors of each number from `1` to `10`: `1, 2, 2, 3, 2, 4, 2, 4, 3, 4`, which add up to `27`. The practical meaning is large: listing the divisors of *every* number up to `N` takes only `O(N log N)` total steps, by iterating over `d` and its multiples.

### Worked example 1: all rectangles for 60 tiles

You have `60` tiles and want every rectangle `a × b` with `a ≤ b`. The divisors of `60`: the loop runs `i = 1 … 7` (`8 · 8 = 64 > 60`). It finds `1, 2, 3, 4, 5, 6`, with partners `60, 30, 20, 15, 12, 10`. The seven-row check, `60 % 7 = 4`, finds nothing. The rectangles are `1 × 60`, `2 × 30`, `3 × 20`, `4 × 15`, `5 × 12`, `6 × 10`. The one closest to a square is `6 × 10`, which is the pair found at the *largest* `i` that divides `n`.

That last remark is a useful trick. The largest divisor of `n` that is at most `√n` gives the most balanced split. If the loop is run to the end, the last hit is the answer.

### Worked example 2: classifying 28, 12 and 15

The proper divisors of `n` are the divisors other than `n` itself. Their sum compared with `n` gives three classes.

| `n` | Proper divisors | Sum | Class |
|---:|---|---:|---|
| `28` | `1, 2, 4, 7, 14` | `28` | perfect |
| `12` | `1, 2, 3, 4, 6` | `16` | abundant (sum above `n`) |
| `15` | `1, 3, 5` | `9` | deficient (sum below `n`) |

For `28`, the loop finds `1 + 28`, `2 + 14`, `4 + 7`, so the total including `28` is `56`, and `56 − 28 = 28`. The sum of all divisors is twice `n` exactly when `n` is perfect.

### Example problem: a hundred queries

You get up to `500` numbers, each between `2` and `10^9`. For each, print `perfect`, `abundant` or `deficient`. For one number the loop visits at most `31 623` values of `i`. Over `500` queries that is about `1.6 · 10^7` remainders, which runs in a fraction of a second.

Two details decide whether the program is correct. The sum of the proper divisors is `σ(n) − n`, where `σ(n)` is the sum of all divisors, so you must subtract `n`. And use `long long`: the sum of divisors of a number near `10^9` can be above `2 · 10^9`, which does not fit in `int`. For numbers near `10^18`, the sum itself can exceed `9.2 · 10^18` and overflow even `long long`, so move to `unsigned long long` or `__int128` if limits go that high.

### What it costs

Time is `O(√n)`: one remainder per value of `i`. Memory is `O(d(n))` for the list, at most about `10^5` numbers even for `10^18`. Sorting the list afterwards costs `O(d(n) log d(n))`, but the two-list method avoids it. If you only need the count or the sum, keep two numbers and use `O(1)` memory.

### Common mistakes

> [!watch]
> **Adding** `i` **and** `n / i` **without the equality check.** Symptom: perfect squares report one divisor too many, and the sum is too big by `√n`. Cause: the middle divisor is added twice. Fix: add `n / i` only when it differs from `i`.

> [!watch]
> **Looping while** `i * i < n`. Symptom: perfect squares miss their square root, so `36` loses `6`. Cause: the strict inequality stops one step early. Fix: use `i * i <= n`.

> [!watch]
> **Looping** `i` **up to** `n`. Symptom: time limit exceeded for `n` near `10^12`. Cause: the loop is `O(n)` instead of `O(√n)`. Fix: stop at `i * i <= n` and recover the other half with `n / i`.

> [!watch]
> **Assuming the list comes out sorted.** Symptom: the answer "the third smallest divisor" is wrong. Cause: the large divisors are found in decreasing order. Fix: collect them separately and reverse, or sort.

> [!watch]
> **Using** `int` **for the sum.** Symptom: the printed sum is negative or too small for large `n`. Cause: `σ(n)` is often above `2n`, and overflows `int` once `n` passes about `10^9`. Fix: use `long long`, and `__int128` near `10^18`.

> [!watch]
> **Using** `n / i == i` **with a mix of types.** Symptom: wrong equality when `i` is `int` and `n` is `long long`, for `n` above `4 · 10^9`. Cause: `i * i` overflows in `int` before the comparison. Fix: declare `i` as `long long`.

> [!watch] **Expecting twice as many divisors as loop rounds.** Symptom: an array for the divisors is far too large, or a time estimate is wrong by a factor of thousands. Cause: the loop makes `√n` rounds, but only few of them find something. For `n = 10^12` it makes `10^6` rounds, and no number up to `10^12` has more than `6720` divisors. Fix: collect them in a vector, and do not reserve by `√n`.


### A bigger example: closest factor pair

A banner of area `n` must be a rectangle with integer sides, and the perimeter must be as small as possible. For `n = 360 360`, the divisors near `√n ≈ 600.3` are `585` and `616`, since `585 · 616 = 360 360`. The loop finds the largest divisor at most `600`, which is `585`, and its partner is `616`. The perimeter is `2 · (585 + 616) = 2402`.

Notice how the shape of the argument is the same as for a prime test. The loop bound `√n` is not an arbitrary choice: it is the point where the two halves of every pair meet. Once you see the fold, many problems collapse to a single pass.

### Check yourself

1. **Q1:** List the divisors of `100`, and say how many there are.

<details class="answer">
<summary>Show answer</summary>

`1, 2, 4, 5, 10, 20, 25, 50, 100`. There are `9`, which is odd because `100 = 10²` is a perfect square.

</details>

2. **Q2:** How many divisors does `2^5 · 3^2 · 7` have, and what is their sum?

<details class="answer">
<summary>Show answer</summary>

Count: `(5 + 1)(2 + 1)(1 + 1) = 36`. Sum: `(1 + 2 + 4 + 8 + 16 + 32)(1 + 3 + 9)(1 + 7) = 63 · 13 · 8 = 6552`.

</details>

3. **Q3:** For `n = 10^12`, how many iterations does the loop run?

<details class="answer">
<summary>Show answer</summary>

`10^6` iterations, since `i * i <= 10^12` holds for `i ≤ 10^6`.

</details>

4. **Q4:** Why must `n / i != i` be checked, but `n / i` never needs a check against another earlier value?

<details class="answer">
<summary>Show answer</summary>

Earlier values of `i` are smaller than the current `i`, and their partners are larger than the current partner, so they are all different from it. Only the case `i = n / i` makes a value its own partner.

</details>

5. **Q5:** A number has exactly `3` divisors. What do you know about it?

<details class="answer">
<summary>Show answer</summary>

The count is odd, so it is a perfect square. A product of factors `(e + 1)` equal to `3` means a single prime with exponent `2`. So it is the square of a prime, such as `4, 9, 25, 49`.

</details>

6. **Q6:** Which numbers have an odd number of divisors, and why?

<details class="answer">
<summary>Answer</summary>

The perfect squares. Divisors come in pairs `i` and `n / i`. Only when `i = n / i` does one stand alone, and that means `n = i · i`. For `36` there are `9`.

</details>

### Variants and extensions

- **Only the divisors up to a bound.** Stop the loop early, or filter the list afterwards. For "the smallest divisor above `k`", scan the sorted list.
- **Divisors of every number up to** `N`. Loop over `d = 1 … N` and push `d` into the list of every multiple. Total cost is `O(N log N)`, as the harmonic count above shows ([[NT-02]]).
- **Divisors from a factorisation.** Build the list by multiplying through prime powers recursively. This costs `O(d(n))` once the factorisation is known, which is better when `n` is huge but its primes are few.
- **Counting divisor pairs with a property.** Problems such as "count pairs `(a, b)` with `a · b = n` and `a ≤ b`" are the loop itself: the answer is `⌈d(n) / 2⌉`.
- **Common divisors.** The divisors of both `a` and `b` are exactly the divisors of `gcd(a, b)`, so list the divisors of the gcd. The next section shows how to compute it.

### What to practise next

- **Drill 1:** read `n ≤ 10^12` and print its divisors in increasing order.
- **Drill 2:** print the number of divisors and their sum for each of `t` numbers up to `10^9`.
- **Drill 3:** given `a` and `b`, find the `k`-th largest common divisor.
- **Try online:** `AtCoder ABC 120 B — K-th Common Divisor` and `Codeforces 1203C — Common Divisors` (linked in the Practice panel).

### Quick recap

- Divisors come in pairs `(i, n / i)`. Loop `i` while `i <= n / i` and record both.
- Record `n / i` only when it differs from `i`; perfect squares have an odd count.
- Keep the large halves in a second list and reverse it to get a sorted result.
- From the factorisation: count `∏ (e_i + 1)`, sum `∏ (1 + p_i + ⋯ + p_i^{e_i})`.
- Averages are small (about `ln N`), and no number up to `10^9` has more than `1344` divisors.
