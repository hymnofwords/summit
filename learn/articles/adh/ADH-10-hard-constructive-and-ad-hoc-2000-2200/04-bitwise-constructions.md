---
id: ADH-10.04
title: "Bitwise constructions"
level: L6
hard: false
prereqs: [ADH-10.03]
cues: ["XOR construction", "distinct numbers with given xor", "high bits", "bitwise construction", "fix the last element"]
---

> [!story] The light switches
> A caretaker must choose `n` different panels of switches. Each panel is a pattern of on and off. When all patterns are laid over each other, with two "on" cancelling out, a prescribed picture must appear.
>
> Choosing the patterns at random and hoping does not help: the last one is always forced, and it may be one that is already in use. The trick is to choose almost everything freely and to keep one or two switches **in reserve** that nothing else touches.

### The picture: free choices and a reserve

> [!picture] Keep a switch nobody else uses
> Small patterns use only the switches on the left. The switches far to the right stay free for repairs.
>
> | In the switch room | In the program |
> |---|---|
> | a panel | a number |
> | one switch | one bit |
> | laying patterns over each other | XOR |
> | the prescribed picture | the target `x` |
> | the switches in reserve | bits 17 and 18 |

![Small numbers never touch the high bits, so the repair cannot collide with them](img/xorset.svg)

### The idea in plain words

XOR works on each bit separately. That gives two strong tools. First, the last number can repair everything: whatever the others give, one value makes the total right. Second, numbers that differ in a reserved bit are certainly different. Combine both: fill up with small numbers, repair with large ones.

### A tiny example by hand

Take `n = 5` and `x = 6`.

{{trace: ADH-10/xorset.trace.md}}

The small numbers are 1 and 2, with `1 XOR 2 = 3`. Then come 0 and `A = 2^17 = 131072`. The last number must repair the total: `A XOR 3 XOR 6 = 131077`.

> [!pause] Predict first
> Check the total of 1, 2, 0, 131072 and 131077.
>
> <details class="answer">
> <summary>Answer</summary>
>
> The high bit appears twice and cancels. The low part of the last number is `3 XOR 6 = 5`. So the total is `1 XOR 2 XOR 5 = 3 XOR 5 = 6`. ✓
>
> </details>

### The precise version

Wanted: `n` different numbers that are not negative, with XOR `x`. Let `n ≤ 10^5` and `x ≤ 10^5`, so all small numbers are below `2^17`.

1. `n = 1`: the answer is `x`.
2. `n = 2`: the answer is `0, x`. For `x = 0` it is impossible: two numbers with XOR 0 are equal.
3. `n ≥ 3`: take 1, 2, …, `n − 3` and let `all` be their XOR. Let `A = 2^17`, `B = 2^18`.
   - If `all = x`, add `A, B, A XOR B`. These three have the XOR 0.
   - Otherwise add `0, A, A XOR all XOR x`.

{{code: ADH-10/xorset.teach.cpp region=solve}}

### Why it works

**In one breath.** The high bits keep the three repair numbers apart from the small ones, and the case split keeps them apart from each other.

**The XOR is right.** In the first case the additional numbers have the XOR `A ⊕ B ⊕ (A ⊕ B) = 0`, so the total stays `all = x`. In the second case it is `all ⊕ 0 ⊕ A ⊕ (A ⊕ all ⊕ x) = x`.

**All are different.** The small numbers are 1 to `n − 3`, all different and below `A`. In the first case the three new ones contain a high bit and are pairwise different. In the second case 0 is not among the small ones. `A` and `A ⊕ all ⊕ x` contain bit 17. They would be equal only for `all ⊕ x = 0`, which means `all = x`. That is the other case. ✓

**Check on the tiny example.** `all = 3 ≠ 6`, so the second case. ✓

### What it costs

`O(n)`. The numbers stay below `2^19 = 524,288`. If the statement allows values up to `10^6`, this fits. **Always check the reserve against the allowed range.** With a limit of `10^5` there would be no room for bit 17, and the construction would need another idea.

### Example problem E1: the panels

> **Problem.** Print `n` different non-negative numbers with XOR `x`, or `NO`.
>
> Limits in the local tests: `n ≤ 8`, `x ≤ 15`.
>
> Example: `n = 5, x = 6` gives for example `1 2 0 131072 131077`; `n = 2, x = 0` gives `NO`.

**From first reading to a plan.** "Any answer" and "XOR" together suggest a repair at the end. The only danger is a repeated number. So ask: how can I make sure that the repair value is new?

**Testing.** The checker computes the XOR and looks for repeated numbers. For `NO`, all subsets of 0 to 15 are searched.

{{code: ADH-10/xorset.contest.cpp region=snippet}}

### Think bit by bit

Since bits do not influence each other in XOR, AND and OR, many constructions fall apart into independent questions, one for each bit.

**Example: OR and AND are given.** Find two numbers with `a OR b = p` and `a AND b = q`. For one bit there are four cases. OR 1, AND 1: both have it. OR 1, AND 0: exactly one has it. OR 0, AND 0: none. OR 0, AND 1: impossible. So a solution exists exactly when `q` is contained in `p`, that is, `p AND q = q`. For `p = 13 = 1101` and `q = 4 = 0100`: `a = 1100 = 12` and `b = 0101 = 5` is one solution.

**Example: sum and XOR are given.** There is the identity `a + b = (a XOR b) + 2·(a AND b)`. The XOR is the sum without carries, and each carry comes from a bit that both have. So for the sum `s` and the XOR `x`: `a AND b = (s − x)/2`. This must be a non-negative whole number that has no bit in common with `x`. For `s = 9`, `x = 5`: AND `= 2 = 010`, no common bit with `101`. One solution is `a = 2 + 5 = 7`, `b = 2`. Check: `7 + 2 = 9`, `7 XOR 2 = 5`. ✓

### Useful facts for your collection

- `1 XOR 2 XOR … XOR n` follows a pattern of period 4: it is `n, 1, n + 1, 0` for `n mod 4 = 0, 1, 2, 3`.
- For even `a`: `a XOR (a + 1) = 1`. So two such pairs cancel completely. Four numbers in a row, starting with an even one, have the XOR 0.
- `2^k − 1` has all of the lower `k` bits. `m XOR (2^k − 1)` turns them all round.
- Two numbers with a different highest bit are always different.
- The largest possible AND of two different numbers from 1 to n is reached near the top. Look at the common leading bits.

> [!pause] Quick check
> What is the XOR of 6, 7, 8 and 9?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `6 XOR 7 = 1` and `8 XOR 9 = 1`, so 0.
>
> </details>

### Building a permutation with a condition on bits

Arrange the numbers 0 to `n − 1` in a row so that the **largest** XOR of two neighbours is as small as possible (`n ≥ 2`).

First the limit. Let `2^k` be the highest power of two that is at most `n − 1`. Some numbers have bit `k`, others do not. Somewhere in the row, a number with this bit stands next to one without it. Their XOR contains bit `k`, so it is at least `2^k`. No order can avoid that.

Now the construction: `2^k − 1, 2^k − 2, …, 1, 0`, and then `2^k, 2^k + 1, …, n − 1`. Inside each part, bit `k` is the same for all numbers. So it cancels, and each XOR is below `2^k`. At the seam, `0 XOR 2^k` is exactly `2^k`. The limit is reached. For `n = 6` the row is `3 2 1 0 4 5`, with the XORs 1, 3, 1, 4, 1.

The small part runs backwards for one reason only: 0 must stand at the seam. With `0 1 2 3 4 5`, the seam would be `3 XOR 4 = 7`.

### Where the picture breaks

> [!picture] Where the switch room differs
> The reserve works only if the statement leaves room for it.
>
> | The picture suggests | What is true |
> |---|---|
> | there are always unused switches | the largest allowed value may forbid high bits |
> | the last panel can repair everything | true for XOR; for OR and AND a set bit cannot be undone |
> | patterns are chosen one after another | in the proof all are compared with each other |
> | each bit can be treated alone | with sums, carries connect the bits |

### Mistakes and misconceptions

> [!watch] Repairing without checking for repeats
> Take 1, 2, 3, 4 and the target 6. Their XOR is 4, so the repair is `4 XOR 6 = 2`, and 2 is used already. Use a reserved bit, or avoid the collision by a case split.

> [!watch] Forgetting the case `all = x`
> In the second case the last two numbers would both be `A`. For `n = 5, x = 3` the program would print 131072 twice. This is a rare input for random tests: put it into your edge cases.

> [!watch] Saying `NO` too often
> Only `n = 2, x = 0` is impossible. For `n = 3, x = 0`, the numbers `A, B, A XOR B` work.

> [!watch] A reserve that is too low
> With `A = 2^10` and `n = 5,000`, the small numbers reach bit 12. The value `A = 1024` is then one of the small numbers. The reserve must lie above every value that is used, including `x`.

> [!watch] Confusing XOR with `^` as a power
> `2^17` looks like the reserved high bit, but in C++ it is `2 XOR 17 = 19`. This "large" number may already be among the small ones, and then a value appears twice. Write `1 << 17`, which is 131072.

> [!watch] Comparing without brackets
> `a ^ b == x` is read as `a ^ (b == x)`. The comparison comes first. Write `(a ^ b) == x`.

> [!watch] Forgetting that `s − x` must be even
> For the sum 8 and the XOR 5, `(8 − 5)/2` is 1 in integer division, and the program would return numbers with the sum 7. Check the parity first.

### Check yourself

**1. Predict.** What is `1 XOR 2 XOR … XOR 7`?

<details class="answer">
<summary>Answer</summary>

0. The XOR of 1 to `n` is 0 whenever `n mod 4 = 3`, and `7 mod 4 = 3`.

</details>

**2. Compute by hand.** `n = 4`, `x = 1`: what does the program print?

<details class="answer">
<summary>Answer</summary>

Small numbers: only 1, so `all = 1 = x`. It adds `A, B, A XOR B`: 1, 131072, 262144, 393216.

</details>

**3. Compute by hand.** Find `a` and `b` with sum 10 and XOR 4.

<details class="answer">
<summary>Answer</summary>

AND `= 3 = 011`, XOR `= 100`. No common bit. So `a = 7`, `b = 3`.

</details>

**4. True or false.** For OR in place of XOR, the last number can repair every target.

<details class="answer">
<summary>Answer</summary>

False. If a bit is set in any earlier number, it stays set. All numbers must be contained in the target.

</details>

**5. Find the bug.** A program uses `A = 1 << 31` as an `int`.

<details class="answer">
<summary>Answer</summary>

This is the sign bit. The number becomes negative, and the statement asks for non-negative numbers. Use a lower bit or `1LL << 40` with 64 bits, if the range allows it.

</details>

**6. What changes if.** the numbers must be **positive**?

<details class="answer">
<summary>Answer</summary>

The 0 in the second case is forbidden. For `n ≥ 4` use another free number instead, or change the repair: add `A`, `B` and `A XOR B XOR all XOR x`. These are different from each other and from the small ones.

</details>

**7. Explain it back.** Why does a reserved bit guarantee different numbers?

<details class="answer">
<summary>Answer</summary>

The small numbers have a 0 there, the repair numbers a 1. Numbers that differ in one bit are different.

</details>

### Change one thing

The numbers must be different **and** at most `10^5`, with `n` up to 1,000. Predict whether the method still works.

Yes, with a lower reserve. The small numbers stay below 1,024, that is, below bit 10. If `x` is below 1,024 too, use the bits 10 and 11. If `x` may be up to `10^5`, no bit is free. Then choose the small numbers and test a few values for the last three until all are different. With so much room, a few tries are enough.

### Quick recap

- The last number can always repair an XOR.
- A reserved bit prevents collisions; check the allowed range.
- Treat each bit separately, except when sums are involved.
- `a + b = (a XOR b) + 2(a AND b)`.
- Put the special cases `n = 1, 2` and `all = x` into the tests.
