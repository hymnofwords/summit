---
id: ADH-10.01
title: "Invariants at 2000+"
level: L6
hard: false
prereqs: [DS-09]
cues: ["invariant", "parity argument", "operations on a board", "replace two by difference", "what never changes"]
---

> [!story] The blackboard
> The numbers 1, 2, 3, …, n stand on a blackboard. In each move you wipe out two of them and write down their difference, without a sign. After `n − 1` moves, one number is left. How small can it be?
>
> For `n = 4` you can play a few games. One ends with 2, another with 0. For `n = 6` your best is 1, however hard you try. Is there a cleverer game that gives 0, or is it impossible? With `n = 100` there are more games than atoms in the universe, so trying does not answer the question.

An **invariant** answers it in two lines. It is a property that no move can change.

### The picture: what the wiping cannot hide

> [!picture] Something survives every move
> The numbers on the board change all the time. One fact about them does not.
>
> | At the blackboard | In the program |
> |---|---|
> | one move | replace `a` and `b` by `|a − b|` |
> | the fact that survives | whether the sum is even or odd |
> | the first board | sum `n(n + 1)/2` |
> | the last number | must be even or odd in the same way |
> | "0 is impossible for n = 6" | the sum 21 is odd |

![First a limit that no game can beat, then a game that reaches it](img/invariant.svg)

### The idea in plain words

A hard constructive problem has two halves. The first half says "nobody can do better than this". The second half says "here is how to do it". An invariant is the most common tool for the first half. For the second half you need a construction. Only both together are a solution.

### A tiny example by hand

Here is one game on the board 1, 2, 3, 4:

{{trace: ADH-10/invariant.trace.md}}

The sums are 10, 4, 2, 2. They fall, but they stay even.

> [!pause] Predict first
> This game ends with 2. Can another game on 1, 2, 3, 4 end with 0? With 1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0 is possible: `4 − 3 = 1` and `2 − 1 = 1`, and then `1 − 1 = 0`. 1 is impossible: the sum is 10 at the start, so the last number must be even.
>
> </details>

### The precise version

**The invariant.** Let `a ≥ b`. The move removes `a + b` from the sum and adds `a − b`. The sum falls by `2b`, an even number. So the parity of the sum never changes.

**The limit.** The final number has the parity of `n(n + 1)/2`. So it is at least 0 if that is even, and at least 1 if it is odd. The sum is even exactly when `n` leaves the remainder 0 or 3 modulo 4.

**The construction.**

1. Pair neighbours from the top: `(n, n − 1)`, `(n − 2, n − 3)`, and so on. Each pair gives 1.
2. If `n` is odd, the number 1 is left over. So now only ones are on the board.
3. Pair the ones: each pair gives 0.
4. Combine the zeros and perhaps a last 1. The result is 0 or 1.

{{code: ADH-10/invariant.teach.cpp region=solve}}

The function returns the moves as pairs of numbers. `zeros` counts the zeros, `rest` says whether a single 1 is left. In the last loop, the zeros are combined with each other, and in the final step with the 1 if there is one.

### Why it works

**In one breath.** The parity forbids anything below the limit, and the pairing reaches it.

**In more detail.** After step 2 there are `m` ones, where `m` is `n/2` rounded up. If `m` is even, all ones disappear in pairs and 0 remains. If `m` is odd, one 1 remains. And `m` is even exactly for `n ≡ 0` or `3 (mod 4)`: for `n = 4j` it is `2j`, for `4j + 3` it is `2j + 2`, for `4j + 1` and `4j + 2` it is `2j + 1`. This agrees with the limit in every case, so no game does better.

**Check on the tiny example.** `n = 4`: `m = 2`, so 0. For `n = 6`: `m = 3`, so 1. ✓

### What it costs

`O(n)` moves are printed, and each takes constant time. The limit itself is a formula. A search over all games would already be hopeless at `n = 12`.

### Example problem E1: the smallest last number

> **Problem.** Start with 1, 2, …, n. In each move replace two numbers by the absolute value of their difference. Print the smallest possible last number and a list of moves that leads to it.
>
> Limits in the local tests: `n ≤ 8`. The construction works for every `n`.
>
> Example: `n = 1` gives 1 with no moves, `n = 4` gives 0.

**From first reading to a plan.** First compute the answers for small `n` with a search: 1, 1, 0, 0, 1, 1, 0, 0. A period of 4 with the values 0 and 1 smells of parity. Then look for a quantity whose parity cannot change. Last, look for a way to make many equal numbers, because equal numbers disappear.

**Testing.** The checker plays the printed moves on a real board and compares the last number with a search over all orders.

{{code: ADH-10/invariant.contest.cpp region=snippet}}

### A list of things to test

At the 2000 level, the invariant is seldom the plain sum. Go through this list, and compute each candidate before and after **one** move:

- the sum modulo 2, 3 or another small number;
- the XOR of all values;
- the greatest common divisor of all values;
- the sum of squares, or the product of `(a + 1)`;
- the number of odd values, or of values above a limit;
- the number of wrong pairs (inversions) modulo 2;
- an **alternating** sum: positions with even index count plus, odd ones minus;
- the sum of the positions, or the number of elements on black cells.

Two examples show how different they can be.

**The product trick.** Replace `a` and `b` by `a + b + ab`. The sum changes wildly. But `(a + 1)(b + 1) = (a + b + ab) + 1`. So the product of all `(value + 1)` is invariant, and the last number is always `(n + 1)! − 1`. The order of the moves does not matter at all.

**The greatest common divisor.** From two numbers you may write their difference on the board, keeping both. Every new number is a multiple of `gcd` of the old ones. And by Euclid's method the `gcd` itself can be reached. So exactly the multiples of `g` up to the maximum can appear: `max/g` numbers in total.

> [!pause] Quick check
> You may add 1 to two neighbours in a row of numbers at the same time. Which sum does not change?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The alternating sum `a0 − a1 + a2 − a3 …`. Two neighbours have opposite signs, so `+1` and `−1` cancel. If all numbers are to become equal, this sum tells which common value is possible.
>
> </details>

### Semi-invariants: a value that moves in one direction

Sometimes nothing stays the same, but something can only fall. Examples are the maximum of the board, the number of components, or the sum. This gives two kinds of statement:

- **The process ends.** A whole number that falls with each move and is never negative allows only so many moves.
- **Some states can never come back.** If the maximum cannot rise, a value above the first maximum is out of reach.

[[GRD-03.07]] uses such a value, a potential, to count moves exactly. Engel's book opens with a long collection of invariants and semi-invariants [[book:ENG:15|(chapter 1)]].

### Where the picture breaks

> [!picture] Where the blackboard misleads
> One surviving fact is not the whole truth.
>
> | The picture suggests | What is true |
> |---|---|
> | if parity allows it, it is possible | an invariant only forbids; you still need a construction |
> | there is one invariant per problem | there may be several, and you may need two together |
> | the invariant is visible at once | you often find it from a table of small answers |
> | all moves must be treated alike | check every kind of move separately |

### Mistakes and misconceptions

> [!watch] Stopping after the invariant
> "The sum is even, so 0 is possible" is not a proof. For the board `4, 1, 1` the sum is 6, even. The possible last numbers are `|4 − 1| − 1 = 2` and `4 − 0 = 4`. Zero is not among them. The board 1 … n has enough structure for the construction; another one may not.

> [!watch] Testing the invariant on one move only
> The sum's parity survives `|a − b|` and also `a + b`. It does not survive `a·b`: 1 and 1 become 1, and the sum changes from 2 to 1. If a problem has two kinds of moves, both must keep the property.

> [!watch] Using an invariant that is too weak
> Sometimes parity allows a goal that remains impossible. In the sliding puzzle with 15 tiles, the parity of the inversions alone says nothing; it must be combined with the row of the empty cell.

> [!watch] Claiming a period from few values
> The answers 1, 1, 0, 0 for `n ≤ 4` fit a period of 4. They also fit "0 for all n ≥ 3". Compute at least two full periods, then prove it.

> [!watch] Printing moves that no longer exist
> In step 3 the pairs `(1, 1)` are taken from the board. If a program prints one pair too many when the number of ones is odd, the checker finds that no second 1 is there. Replay the moves on a real board in your test.

> [!watch] Forgetting `n = 1`
> There are no moves, and the last number is 1. A construction that begins by pairing `(n, n − 1)` would use the number 0, which is not on the board.

> [!watch] Overlooking overflow in the test
> `n(n + 1)/2` for `n = 10^5` is about `5·10^9`. The parity computed from an overflowed `int` can be wrong. Use the remainder of `n` modulo 4.

### Check yourself

**1. Predict.** What is the smallest last number for `n = 10`?

<details class="answer">
<summary>Answer</summary>

1. The sum is 55, odd. In the construction there are 5 ones, and one is left.

</details>

**2. Compute by hand.** Which moves does the construction make for `n = 5`?

<details class="answer">
<summary>Answer</summary>

(5, 4) gives 1 and (3, 2) gives 1, and the number 1 is left over. Of the three ones, two give 0. Then 1 and 0 give 1.

</details>

**3. True or false.** If two boards have the same invariant, one can be reached from the other.

<details class="answer">
<summary>Answer</summary>

False. The invariant is only a necessary condition. The other direction needs a construction.

</details>

**4. Find the bug.** "The sum falls in every move, so the last number is 0 for large n."

<details class="answer">
<summary>Answer</summary>

A falling sum shows only that the end value is not larger than the start. For `n = 5` the parity forbids 0.

</details>

**5. What changes if.** a move writes `a + b` instead of the difference?

<details class="answer">
<summary>Answer</summary>

The sum itself is invariant, not only its parity. The last number is always `n(n + 1)/2`.

</details>

**6. What changes if.** you want the **largest** possible last number?

<details class="answer">
<summary>Answer</summary>

The parity is the same. The largest value is close to `n`: keep `n`, and make the other numbers as small as possible first, which leaves 0 or 1. So it is `n` or `n − 1`, whichever has the right parity.

</details>

**7. Explain it back.** Why does a solution need two halves?

<details class="answer">
<summary>Answer</summary>

The invariant shows that nothing better exists. The construction shows that the value is reached. Without the first, a better way might exist. Without the second, the limit might be out of reach.

</details>

### Change one thing

The board has the numbers `a_1, …, a_n`, not 1 to n. Predict which part of the solution fails.

The construction. The parity argument works for all boards. But without neighbours that differ by 1 you cannot make ones at will. The question becomes: can the numbers be split into two groups with nearly equal sums? That is a subset-sum problem, and the last number is the smallest difference.

### Quick recap

- Look for a quantity that no single move changes.
- It gives a limit; the construction must reach it.
- Find candidates from a table of small answers.
- Check each type of move.
- Quantities that only fall show that a process ends.
