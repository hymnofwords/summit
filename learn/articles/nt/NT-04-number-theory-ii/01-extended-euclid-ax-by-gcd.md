---
id: NT-04.01
title: "Extended Euclid (ax + by = gcd)"
level: L4
hard: false
prereqs: [NT-03]
cues: ["ax + by = gcd", "extended Euclidean algorithm", "Bezout coefficients", "find x and y", "two step lengths", "smallest positive combination", "which totals can two jumps reach", "inverse modulo a composite"]
---

> [!story] The two measuring rods
> A carpenter has two unmarked rods, 39 cm and 15 cm long. Laying them end to end, forwards or backwards, along a board, what is the shortest length that can be marked off? Trying combinations by hand soon finds 9, then 6, then 3, and then nothing smaller ever turns up.
>
> The number 3 is the greatest common divisor of 39 and 15. The harder question is *how many of each rod*, and in which direction. One answer is two long rods forwards and five short rods back: `2 x 39 - 5 x 15 = 3`. This section finds such an answer for any two lengths, in about as many steps as it takes to find the gcd.

You already know Euclid's algorithm: `gcd(a, b) = gcd(b, a % b)`. It tells you *what* the gcd is and throws away the reason. The extended version keeps a receipt: two whole numbers `x` and `y` with `a*x + b*y = gcd(a, b)`. One of them is usually negative. That receipt is what lets you solve equations in whole numbers and divide under a modulus that is not prime.

### The picture: change given backwards

> [!picture] Rebuilding a receipt from the bottom
> Picture a chain of clerks. Each one has two piles of coins and passes a smaller problem down: "I cannot answer with 39 and 15, ask with 15 and 9." The last clerk has an easy job, because one pile is empty. Then each clerk turns the answer from below into an answer for their own two piles.
>
> | With the clerks | In the program |
> |---|---|
> | the two piles a clerk holds | the pair `(a, b)` |
> | passing a smaller problem down | the recursive call on `(b, a % b)` |
> | the last clerk, one pile empty | the base case `b == 0` with `x = 1`, `y = 0` |
> | the answer handed back up | `x1`, `y1` for the smaller pair |
> | rewriting it for your own piles | `x = y1`, `y = x1 - (a / b) * y1` |

![Five boxes from (39, 15) down to (3, 0), and beside each one the pair x, y that makes 3 from it. The bottom pair is x = 1, y = 0, and the pairs are rebuilt upwards to x = 2, y = -5.](img/euclid.svg)

### The idea in plain words

**Every remainder is a mix of the two starting numbers.** When Euclid divides `39 = 2 x 15 + 9`, the remainder `9` equals `39 - 2 x 15`. The next remainder is built from `15` and `9`, so it is also a mix of `39` and `15`. Every number that appears in the chain can be written as "so many of `a` plus so many of `b`". The last nonzero one is the gcd.

You can collect those mixes on the way down, or work them out on the way back up. The recursive program works them out on the way back.

### A tiny example by hand

Take `a = 39` and `b = 15`.

> [!pause] Before the table: predict
> The last call is `gcd(3, 0)`. What `x` and `y` make `3*x + 0*y = 3`? Then guess the pair for `(6, 3)` before reading on.

{{trace: NT-04/bezout.trace.md}}

Read the second table from the top. The answer for `(3, 0)` is `x = 1, y = 0`. One step up, for `(6, 3)`, the rule gives `x = 0, y = 1`: take no sixes and one three. Each step up swaps and corrects, until `(39, 15)` gives `x = 2, y = -5`. Check: `39 x 2 - 15 x 5 = 78 - 75 = 3`.

### The precise version

**Theorem (Bezout's identity).** For whole numbers `a, b >= 0`, not both zero, there are integers `x, y` with `a*x + b*y = gcd(a, b)`.

**Algorithm.**
1. If `b = 0`, return `gcd = a`, `x = 1`, `y = 0`.
2. Otherwise solve the pair `(b, a % b)` to get `x1, y1` with `b*x1 + (a % b)*y1 = g`.
3. Return `g`, `x = y1`, `y = x1 - (a / b) * y1`.

{{code: NT-04/bezout.teach.cpp region=solve}}

Rules to remember:

1. **The division** `a / b` **is whole-number division.** It is the same quotient Euclid used to form `a % b`.
2. **The answer is not unique.** Adding `b/g` to `x` and subtracting `a/g` from `y` keeps the total the same.
3. **To get a tidy** `x`**,** reduce it into `0 .. b/g - 1`, then compute `y = (g - a*x) / b`.
4. **Use** `long long`**.** Coefficients stay at most about `b/g` and `a/g` in size, but the products `a*x` can pass `2^31`.

### Why it works

**In one breath.** A solution for the smaller pair can be rearranged, term by term, into a solution for the bigger pair.

**Proof by induction on** `b`**.**

- *Base case.* If `b = 0` then `gcd(a, 0) = a` and `a*1 + 0*0 = a`.
- *Step.* Assume the call on `(b, a % b)` returns `x1, y1` with `b*x1 + (a % b)*y1 = g`. Write `q = a / b`, so `a % b = a - q*b`. Substituting gives `b*x1 + (a - q*b)*y1 = g`. Collect the terms: `a*y1 + b*(x1 - q*y1) = g`. So `x = y1` and `y = x1 - q*y1` work for `(a, b)`.
- *Termination.* The second number strictly falls at every call, so it reaches `0`.
- *The value is the gcd.* The pair `(a, b)` and the pair `(b, a % b)` have the same common divisors, because `a % b = a - q*b`.

**A second use of the same fact.** Any common divisor of `a` and `b` divides `a*x + b*y`. So no whole-number mix of `a` and `b` can ever make a positive number smaller than `g`. That is why the carpenter never gets below 3.

**Check on the tiny example.** `39 x 2 + 15 x (-5) = 3`, and `3` divides both `39` and `15`. ✓

### What it costs

The number of divisions is the same as for plain Euclid. After two steps the larger number has at least halved, so there are at most about `2 log2(b)` calls. For numbers near `10^18` that is around 90 calls, and often far fewer. The memory is the recursion depth, which is tiny. The worst inputs are neighbouring Fibonacci numbers, because every quotient is 1.

### Example problem E1: the stride

> **Problem.** A frog can jump exactly `a` or exactly `b` units, left or right. Starting at 0, what is the closest positive point it can reach? Give one way to reach it: how many jumps of length `a`, counted with sign, and how many of length `b`.
>
> Limits: `1 ≤ a, b ≤ 10^9`.
>
> Example: `39 15` gives distance `3`, for instance `2` jumps of 39 right and `5` jumps of 15 left.

**Plan.** The reachable points are exactly `a*x + b*y`. All are multiples of `g`, and Bezout says `g` itself is reachable. So the answer is `g`, with the coefficients from the extended algorithm. To fix one answer among many, the program prints the one whose `x` is the smallest non-negative.

**Testing.** The program was compared with a brute force that tries `x = 0, 1, 2, ...` until `a*x - g` is divisible by `b`. Random inputs use two numbers that share a random factor, so gcds above 1 appear often.

**Contest version.** The loop form keeps only the coefficient of `a`, and recovers `y` from the equation at the end.

{{code: NT-04/bezout.contest.cpp region=snippet}}

**Reading the loop.** The variables hold two lines of the form `r = a*x + (something)*b`. Each round subtracts `q` copies of the newer line from the older one, exactly as Euclid does with the remainders. The `b` coefficient is never needed until the end.

### Where the picture breaks

> [!picture] Where the clerks stop helping
> The chain of clerks suggests there is one right answer to hand back. There are infinitely many.
>
> | The picture says | What to remember |
> |---|---|
> | each clerk gets one answer from below | the pair `(x, y)` is one of many; shift by `(b/g, -a/g)` |
> | counts of coins are positive | `x` or `y` is usually negative |
> | the clerks solve for the gcd only | to reach another total `c`, multiply by `c/g`, and only if `g` divides `c` |
> | the piles are plain numbers | with negative inputs, decide the signs yourself and take absolute values first |

### Mistakes and misconceptions

> [!watch] Returning x1, y1 unchanged
> Writing `x = x1; y = y1` after the recursive call answers the wrong pair. On `(6, 3)` it gives `x = 1, y = 0`, which makes `6`, not `3`. The swap and the correction are the whole point.

> [!watch] Expecting non-negative coefficients
> `39x + 15y = 3` has no solution with both `x, y >= 0`. A program that searches only non-negative values loops forever. Negative values are normal.

> [!watch] Overflow in the check
> With `a = 10^9` and `x` near `10^9`, the product `a*x` is about `10^18`. It fits in `long long` and not in `int`. Declaring `x` as `int` silently breaks the check.

> [!watch] Taking % of a negative x
> In C++, `-5 % 3` is `-2`, not `1`. To move `x` into range write `x %= step; if (x < 0) x += step;`.

> [!watch] Assuming the gcd can be any sign
> `std::gcd` returns a non-negative result, but a hand-written Euclid on negative inputs may return a negative one. Make inputs non-negative before calling.

> [!watch] Using a mix for the wrong total
> The coefficients solve `a*x + b*y = g`. For `c = 2g` double both. Using them for a `c` that `g` does not divide gives nonsense.

> [!watch] Losing the order of the two numbers
> You swap `a` and `b` at the beginning so that the larger one is first, and forget to swap the result back. For `15x + 39y = 3` you then print `x = 2, y = -5`, but `15 · 2 - 39 · 5 = -165`. The right pair is `x = -5, y = 2`. No swap is needed at all: the first step of Euclid does it by itself.

### Check yourself

**1. Predict.** What does the algorithm return for `(15, 39)`, with the bigger number second?

<details class="answer">
<summary>What happens in the first call?</summary>

The first quotient is `0`, so the first step only swaps the pair. The result is `g = 3` with `x = -5, y = 2`: `15 x (-5) + 39 x 2 = 3`. No special case is needed.

</details>

**2. True or false.** If `a*x + b*y = 1` has a solution, then `gcd(a, b) = 1`.

<details class="answer">
<summary>Which numbers divide the left side?</summary>

True. Any common divisor of `a` and `b` divides the left side, which is `1`. So the only positive common divisor is `1`.

</details>

**3. Find the bug.** A student writes `y = x1 - y1 * (b / a)`. Test it on `(9, 6)`.

<details class="answer">
<summary>Which division did Euclid perform?</summary>

It must be `a / b`. The student's quotient `6 / 9` is `0`. The pair from below, for `(6, 3)`, is `x1 = 0, y1 = 1`, so the student returns `x = 1, y = 0`, which makes `9`, not `3`. With the right quotient `9 / 6 = 1` the result is `x = 1, y = -1`, which makes `3`.

</details>

**4. What changes if...** you want `a*x + b*y = 9` with `a = 39`, `b = 15`?

<details class="answer">
<summary>Is 9 a multiple of the gcd?</summary>

Yes, `9 = 3 x 3`. Multiply the known pair by `3`: `x = 6, y = -15`. Check: `234 - 225 = 9`.

</details>

**5. Compute by hand.** Find `x, y` for `15x + 11y = 1`.

<details class="answer">
<summary>Run the divisions down, then rebuild</summary>

The chain is `(15, 11), (11, 4), (4, 3), (3, 1), (1, 0)`. Rebuilding gives `x = 3, y = -4`: `45 - 44 = 1`.

</details>

**6. Explain it back.** Why can the clerks never hand back a positive total smaller than the gcd?

<details class="answer">
<summary>What divides every mix?</summary>

The gcd divides `a` and `b`, so it divides every mix `a*x + b*y`. A positive multiple of the gcd is at least the gcd.

</details>

### Worked example: a second rebuild, with quotients of 1

The pair `(21, 13)` is two neighbouring Fibonacci numbers, the slowest kind of input. The divisions are `21 = 1 x 13 + 8`, `13 = 1 x 8 + 5`, `8 = 1 x 5 + 3`, `5 = 1 x 3 + 2`, `3 = 1 x 2 + 1`, `2 = 2 x 1 + 0`. Six divisions for numbers this small.

Now rebuild from `(1, 0)` with `x = 1, y = 0`. Each step uses `x = y1` and `y = x1 - q*y1`.

| pair | quotient | x | y | check |
|:---:|:---:|:---:|:---:|:---:|
| (2, 1) | 2 | 0 | 1 | 1 |
| (3, 2) | 1 | 1 | -1 | 3 - 2 = 1 |
| (5, 3) | 1 | -1 | 2 | -5 + 6 = 1 |
| (8, 5) | 1 | 2 | -3 | 16 - 15 = 1 |
| (13, 8) | 1 | -3 | 5 | -39 + 40 = 1 |
| (21, 13) | 1 | 5 | -8 | 105 - 104 = 1 |

The coefficients are again Fibonacci numbers. They grow as fast as they can, yet stay below the inputs: `|x| <= b/2` and `|y| <= a/2`. That bound is why `long long` is enough whenever the inputs fit.

### How large can the coefficients get?

Suppose `a` and `b` are both near `10^18`. The bound above says the final `x` and `y` are at most about half the other input. The intermediate values obey the same bound, so the loop never overflows. The danger is only in what you do afterwards, such as multiplying a coefficient by a large `c`. That product needs a 128-bit type or a reduction first.

A second way to see the algorithm is with a small table of two rows. Each row is a statement `r = a*x + b*y`. The first two rows are `a = a*1 + b*0` and `b = a*0 + b*1`, which are true facts about the inputs. Subtracting a multiple of one true statement from another gives a true statement. Euclid chooses the multiple so that `r` shrinks. When `r` reaches zero, the row above holds the gcd together with its coefficients. No recursion and no rebuild are needed, and the invariant is visible on every line.

### Change one thing

Give the frog a third jump length `c`. Predict the closest positive point before reading on. The answer is `gcd(a, b, c)`: first combine `a` and `b` into their gcd, then combine that with `c`. The coefficients compose, because each step's mix can be substituted into the next.

### Variants and extensions

- **Inverse modulo** `m`**.** With `g = 1`, the coefficient of `a` in `a*x + m*y = 1` is the inverse of `a`. Section [[NT-04.03]].
- **Equations** `a*x + b*y = c`**.** Section [[NT-04.02]] solves them and counts the answers.
- **Several numbers.** Fold the gcd over the list, keeping one coefficient per element.
- **Huge numbers.** The same loop works on big integers, since it only divides and subtracts.
- **Binary gcd.** A version that halves instead of dividing also exists; it matters for very large numbers, not for `long long`.

### What to practise next

- Run the two tables by hand for `(89, 55)` and see why Fibonacci pairs take so many steps.
- Write the loop version from memory and test it against the recursive one.
- Continue with whole-number solutions of `a*x + b*y = c`.

### Quick recap

- `a*x + b*y = gcd(a, b)` always has a solution in integers.
- Base case `b = 0`: `x = 1, y = 0`.
- Step up: `x = y1`, `y = x1 - (a/b)*y1`.
- No mix can beat the gcd, and the gcd is always reachable.
- About `2 log2(b)` steps.
