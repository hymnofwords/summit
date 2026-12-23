---
id: MTH-01.03
title: "Parity tricks"
level: L1
hard: false
prereqs: [MTH-01.02]
cues: ["parity", "even", "odd", "x & 1", "x % 2", "same parity", "invariant", "chessboard colouring", "odd count"]
---

### Two words that settle many problems

Even and odd look like the smallest idea in mathematics. A child knows them before school. Yet in contests they decide a surprising number of problems without any search at all. "Can this amount be paid with exactly `k` coins of odd value?" "Can the lamps all end up on?" "Can this board be tiled with dominoes?" Each of these is answered by a parity argument, with no simulation and no loop.

The skill has two halves. The first is mechanical: test parity correctly in C++, including for negative numbers, where a common test fails. The second is a way of thinking: ask what stays the same when a process runs, and whether the target state agrees with it in parity. This section teaches both, and the second half leads straight to the proofs of [[MTH-02]].

> [!picture]
> **Everyday picture: shoes at the door.** A pile of shoes is on the mat. Try to put them into left-right pairs. If every shoe finds a partner, the count is even. If one shoe is left on its own, the count is odd.
>
> | Shoes | Maths and C++ |
> |---|---|
> | A pile of `n` shoes | The number `n` |
> | Every shoe has a partner | `n` is even: `n = 2q`, `n % 2 == 0` |
> | One shoe left alone | `n` is odd: `n = 2q + 1`, `n % 2 != 0` |
> | Adding a pile of paired shoes | Adding an even number keeps the parity |
> | Adding one single shoe | Adding an odd number flips the parity |
> | Two odd piles pushed together | The two lonely shoes pair up, so odd + odd = even |
> | An empty pile | `0` is even: nobody is left alone |

![Six shoes make three pairs and are even, seven shoes leave one single and are odd; a table lists the sum and product rules](img/parity.svg)

### Where the picture breaks

Shoes cannot be negative, but numbers can. A negative number is as odd or even as its absolute value, and `−3` is odd. The picture does not warn you that the C++ test `x % 2 == 1` fails for `−3`, because `−3 % 2` is `−1`. The remedy is in the previous section: compare against `0`, not against `1`.

The picture also hides the product. Shoes tell you what happens when you add piles, but multiplication is harder to see. The rule "any product with an even factor is even" has to be learned, or proved, from the algebra.

Finally, real pairs can be sorted into more than two kinds (left shoes, right shoes, mismatched). Parity is exactly two classes. Divisibility by `3` has three classes, by `4` has four, and so on. Everything in this section is the first example of the remainder classes of [[MTH-01.02]], and the sections that follow use the general version.

### The idea in plain words

An integer is even if it splits into two equal whole halves, and odd if one is left over. Only the remainder after dividing by `2` matters, and it is `0` or `1` in the maths convention. In C++, test for *non-zero*, because a negative odd number leaves `−1`.

Then comes the part that makes parity powerful. You rarely need the number. You need only its parity, and parity follows simple rules.

### The precise version

An integer `n` is even if `n = 2q` for some integer `q`, and odd if `n = 2q + 1`.

1. Every integer is exactly one of even or odd.
2. The rules for sums: even + even = even, odd + odd = even, even + odd = odd.
3. The rules for products: even · anything = even, odd · odd = odd.
4. `a + b` and `a − b` always have the same parity.
5. `n` and `n + 1` have opposite parities, so `n · (n + 1)` is always even. This is why `n · (n + 1) / 2` is always a whole number.
6. The parity of a sum of numbers equals the parity of *how many odd numbers* are in it. The even terms do not matter.
7. A product is odd exactly when every factor is odd.
8. In C++: `x % 2 != 0` means odd, `x % 2 == 0` means even. Both work for every sign. `(x & 1) != 0` also means odd, and works for negative numbers because C++20 requires two's complement.

{{code: MTH-01/snippets.cpp region=parity}}

### A tiny example by hand

Sum the list `3, 8, 5, 2, 7` by parity alone.

| Number | Odd? | Odd count so far |
|---:|:---:|---:|
| 3 | yes | 1 |
| 8 | no | 1 |
| 5 | yes | 2 |
| 2 | no | 2 |
| 7 | yes | 3 |

Three odd numbers, so the sum is odd. Check: `3 + 8 + 5 + 2 + 7 = 25`, which is odd. The even terms `8` and `2` could have been any even numbers and the verdict would not change.

### The classic bug, on screen

Here is the first test most beginners write. It looks right, and for positive numbers it is. This is a real run on five inputs, including negatives.

{{code: MTH-01/parity-bug.cpp}}

{{code: MTH-01/parity-bug.run.md}}

The line `-7 is even` is the bug. Since `−7 % 2` is `−1`, the test `x % 2 == 1` is false. Replace the comparison by `!= 0` and every case is right.

{{code: MTH-01/parity-fixed.cpp}}

{{code: MTH-01/parity-fixed.run.md}}

> [!why]
> **Why the product rules hold.** Write two odd numbers as `2a + 1` and `2b + 1`. Their product is `4ab + 2a + 2b + 1 = 2(2ab + a + b) + 1`. That has the form `2q + 1`, so the product is odd. Now take an even number `2a` and any integer `b`. Their product is `2(a · b)`, which has the form `2q`, so it is even. The sum rules follow the same way: `(2a + 1) + (2b + 1) = 2(a + b + 1)`. Check with numbers: `3 · 5 = 15` is odd, `3 · 4 = 12` is even, and `3 + 5 = 8` is even.

### Parity and bits

The lowest bit of a number in binary is its parity. That gives three bit tricks, each one operation.

- `x & 1` is `1` when `x` is odd and `0` when it is even.
- `x >> 1` halves `x`, rounding down (see [[MTH-01.02]] for negatives).
- `x ^ 1` flips the lowest bit, so it swaps `0 ↔ 1`, `2 ↔ 3`, `4 ↔ 5`. It pairs every even number with the next odd one, and is handy for edges stored in pairs.

{{code: MTH-01/snippets.cpp region=parity-rules}}

On `(r + c) % 2`: the sum of the row and column is even on one colour of a chessboard and odd on the other. Two squares have the same colour exactly when their coordinate sums have the same parity. This is the grid habit of [[LNG-12]] seen as parity.

{{code: MTH-01/snippets.cpp region=parity-flip}}

### Counting by parity

Parity turns pair counting into counting two groups. Suppose `e` numbers are even and `o` are odd. A pair has an even sum exactly when both numbers have the same parity. So the number of pairs `(i, j)` with `i < j` and an even sum is `e(e − 1)/2 + o(o − 1)/2`.

{{code: MTH-01/snippets.cpp region=even-pairs}}

The loop looks at each number once, so this is `O(n)`. The brute-force version tests every pair and costs `O(n²)`.

### Worked example 1: the lamp row

A row of lamps starts all off. You press a switch `k` times in total, and each press toggles the lamp it belongs to. One lamp receives `5` presses. Is it on?

Each press flips the state. After an even number of flips the lamp is back where it began. After an odd number it is the opposite. `5` is odd, so the lamp is on. Nothing else about the order or timing matters.

Now ask about three lamps pressed `3`, `4` and `7` times. Their states are on, off, on. The lamps that are on are those with an odd press count. This is the parity half of a bitmask, and you will meet it again whenever "toggle" appears.

### Worked example 2: pairs with an even sum

Take `[3, 8, 5, 2, 7]`. The odd numbers are `3, 5, 7`, so `o = 3`. The even numbers are `8, 2`, so `e = 2`.

1. Pairs of odds: `3 · 2 / 2 = 3` (these are `3+5`, `3+7`, `5+7`).
2. Pairs of evens: `2 · 1 / 2 = 1` (this is `8+2`).
3. Total: `4`.

Check by listing every pair sum: `3+8=11`, `3+5=8`, `3+2=5`, `3+7=10`, `8+5=13`, `8+2=10`, `8+7=15`, `5+2=7`, `5+7=12`, `2+7=9`. The even sums are `8, 10, 10, 12`, which is four of them. The formula and the brute force agree. The test file also compares the formula with a brute force on 256 different arrays, including negative values.

### Example problem: the missing corners

Take an `8 × 8` chessboard, remove two opposite corners, and ask whether the remaining `62` squares can be covered by `31` dominoes of size `1 × 2`.

Colour the board in the usual two colours. Every domino covers exactly one square of each colour, because its two cells are neighbours and neighbours have opposite colours. So `31` dominoes cover `31` of each colour. But opposite corners, `(0, 0)` and `(7, 7)`, share a colour (`0 + 0 = 0` and `7 + 7 = 14` are both even). After removing them, the board has `30` squares of that colour and `32` of the other. `30 ≠ 32`, so the tiling is impossible.

No search of tilings was needed. The invariant is simple: *every domino covers one square of each colour*. The impossibility comes from the final count disagreeing with it. This habit, finding a quantity that a move cannot change, is the core of an invariant argument.

### What it costs

A parity test is one operation. A pass over `n` numbers to count odds is `O(n)`. Arguments by parity usually cost nothing at run time, because they replace a search. The price is thinking time, spent on finding the right invariant.

### Common mistakes

> [!watch]
> **Testing oddness with** `== 1`. Symptom: negative odd numbers are called even. Cause: `−3 % 2` is `−1` in C++. Fix: write `x % 2 != 0`, or `x & 1`.

> [!watch]
> **Believing zero is neither.** Symptom: a special case for `0` that gives the wrong parity of a sum. Cause: `0 = 2 · 0`, so it is even. Fix: let the general rule handle it, with no special case.

> [!watch]
> **Saying "odd + odd = odd".** Symptom: parity reasoning that gives wrong feasibility answers. Cause: mixing up the sum rule with the product rule, where odd · odd *is* odd. Fix: think of two lonely shoes pairing up.

> [!watch]
> **Using** `x / 2 * 2 == x` **on unsigned or mixed types.** Symptom: wrong answers when `x` is stored in an `unsigned` type and mixed with negatives. Cause: conversions change the value before the test. Fix: stay in a signed type, and test `x % 2`.

> [!watch]
> **Parity of a sum that ignores which terms are odd.** Symptom: you count how many terms there are, not how many are odd. Cause: confusing "number of terms" with "number of odd terms". Fix: count only the odd terms; evens drop out.

> [!watch]
> **Claiming an impossibility from one failed attempt.** Symptom: "I tried and could not, so it is impossible." Cause: a failed search proves nothing. Fix: prove it with an invariant, such as the colour count above, or search by brute force on a small case first.

> [!watch] **Using parity where a stronger invariant is needed.** Symptom: "both counts are even, so it must be possible". Cause: equal parity only means that parity does not forbid it. With steps of `+4` you never get from `0` to `2`, although both are even. Fix: a matching parity is a permission to go on searching, not a proof. Look at the remainder modulo the step as well.


### A bigger example: toggling rooms

There are `n` rooms in a corridor, and `n` people walk through it. Person `k` flips the door state of every room whose number is a multiple of `k`. All doors begin closed. After everyone has passed, which doors are open?

Room `r` is flipped once for each divisor of `r`. It ends open exactly when `r` has an odd number of divisors. In [[MTH-01.05]] you will see that divisors come in pairs, except when `r` is a perfect square, where the middle divisor pairs with itself. So the open doors are exactly the perfect squares. For `n = 10` the open doors are `1, 4, 9`.

The whole solution is a parity argument followed by one fact about divisors. The code is a loop `for (i = 1; i * i <= n; ++i)` that counts perfect squares, or the single value `isqrt(n)`.

### Check yourself

1. **Q1:** Is `0` even or odd? Is `−4` even or odd?

<details class="answer">
<summary>Show answer</summary>

Both are even: `0 = 2 · 0` and `−4 = 2 · (−2)`.

</details>

2. **Q2:** What is the parity of `17 + 22 + 31 + 8 + 5`?

<details class="answer">
<summary>Show answer</summary>

The odd terms are `17, 31, 5`, which is three, so the sum is odd. Check: the sum is `83`.

</details>

3. **Q3:** For which `n` is `n · (n + 1) · (n + 2)` odd?

<details class="answer">
<summary>Show answer</summary>

Never. Among two consecutive numbers one is even, so the product always contains an even factor.

</details>

4. **Q4:** An array has `5` even and `4` odd numbers. How many pairs `i < j` have an even sum?

<details class="answer">
<summary>Show answer</summary>

An even sum requires two even values or two odd values. Choosing two different positions within each group gives `5 · 4 / 2 = 10` and `4 · 3 / 2 = 6`. Divide by two because only the order `i < j` counts. The total is 16.

</details>

5. **Q5:** A `6 × 6` board has the opposite corners `(0, 0)` and `(5, 5)` removed. Can the rest be covered with `1 × 2` dominoes?

<details class="answer">
<summary>Show answer</summary>

No. Colour by `(r + c) % 2`. Both corners have an even sum (`0` and `10`), so removing them leaves `16` squares of that colour and `18` of the other. Each domino covers one of each colour, so equal counts are needed.

</details>

6. **Q6:** A move flips exactly two of ten coins. All show heads. Can you reach exactly one tail?

<details class="answer">
<summary>Answer</summary>

No. Each move changes the number of tails by `−2`, `0` or `+2`, so it always stays even. One tail would be odd.

</details>

### Variants and extensions

- **Parity of a permutation.** A swap of two elements flips the parity of the permutation, so a given permutation is reachable from the identity by an even or odd number of swaps. This is the basis of many puzzle results.
- **Parity of a sum of a range.** Prefix counts of odd numbers let you decide the parity of any subarray sum in constant time. You will see prefix tools in the data-structure articles.
- **Mod 3 and mod 4 colourings.** Colouring a grid by `(r + c) % 3` or by `(r % 2, c % 2)` proves impossibility results for triominoes and larger tiles in the same way.
- **Parity in games.** Many two-player games are decided by whether a pile size is even or odd, and strategies pair moves up exactly like shoes.

### What to practise next

- **Drill 1:** read `n` numbers (some negative) and print how many are odd, using `x % 2 != 0`.
- **Drill 2:** count the pairs `i < j` with an even sum, with `n` up to `2 · 10^5`.
- **Drill 3:** given `n` and `k`, decide whether `n` can be written as a sum of `k` odd positive numbers, and justify the rule with parity.
- **Try online:** `AtCoder ABC 159 A — The Number of Even Pairs` and `AtCoder ARC 116 A — Odd vs Even` (linked in the Practice panel).

### Quick recap

- Even means `n = 2q`, odd means `n = 2q + 1`. Zero is even.
- Test odd with `x % 2 != 0` or `x & 1`, never `x % 2 == 1`.
- A sum's parity depends only on how many odd terms it has. A product is odd only if every factor is odd.
- Invariants: find a quantity the process cannot change, then compare it with the target.
- Count same-parity pairs with `e(e − 1)/2 + o(o − 1)/2`.
