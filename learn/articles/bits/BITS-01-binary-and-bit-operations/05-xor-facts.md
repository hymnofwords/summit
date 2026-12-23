---
id: BITS-01.05
title: "XOR facts"
level: L2
hard: false
prereqs: [BITS-01.04]
cues: ["XOR facts", "xor", "exclusive or", "x ^ x = 0", "xor is its own inverse", "find the unpaired element", "two unpaired numbers", "lowest differing bit", "swap without a temporary", "xor of 0 to n", "addition without carry", "pairs cancel", "xor commutative associative", "xor with all ones", "parity of ones", "xor trick"]
---

### The operator that undoes itself

Of all the bit operators, `^` (xor, "exclusive or") has the richest set of tricks. It is also the one that most often shows up in a contest solution with no visible reason for being there. The reason is a handful of simple facts, and this section lists them with proofs and uses.

On a single bit, `a ^ b` is 1 when the two bits **differ**. That is also addition modulo 2: `0 + 0 = 0`, `0 + 1 = 1`, `1 + 0 = 1`, and `1 + 1 = 0` (with the carry thrown away). Applied to whole numbers, it is addition **without carries**, done in every column independently.

From this one description, five facts follow, and almost every xor trick is one of them in disguise:

1. **Zero changes nothing:** `x ^ 0 = x`.
2. **Anything cancels itself:** `x ^ x = 0`.
3. **Order does not matter:** `a ^ b = b ^ a`, and `(a ^ b) ^ c = a ^ (b ^ c)`.
4. **Xor is its own undo button:** if `y = x ^ k`, then `y ^ k = x`.
5. **Xor with all ones flips every bit:** `x ^ ~0 = ~x`.

Facts 2 and 3 together say that in a long chain of xors, any value that appears an even number of times vanishes, and any value that appears an odd number of times stays once. That sentence alone solves a whole family of problems.

This section works through four such uses: finding the one unpaired number, finding two, adding without `+`, and the xor of all numbers from 0 to `n` in constant time, plus the famous swap without a temporary variable (and why you should not use it).

> [!picture]
> **Everyday picture: a ballroom where equal dancers pair off and leave.** Dancers arrive with a number on their back. Whenever two dancers with the same number meet, they leave the floor together. After everyone has arrived, the floor holds exactly the dancers that had no partner. Which dancers pair up, and in which order they arrive, makes no difference to who is left.
>
> | In the ballroom | In the program |
> |---|---|
> | a dancer with a number | a value in the array |
> | two equal dancers meet and leave | `x ^ x = 0` |
> | dancers arrive in any order | `^` is commutative and associative |
> | an empty floor | the value 0, which `^` leaves alone |
> | the floor after everyone has arrived | the running xor |
> | a dancer with no partner | a value that appears an odd number of times |

![Seven dancers numbered 7, 3, 9, 3, 7, 12 and 9. Arcs join the two 7s, the two 3s and the two 9s, showing that each pair cancels. The dancer numbered 12 has no partner and is left standing. The running xor goes 7, 4, 13, 14, 9, 5, 12.](img/pairs.svg)

### The idea in plain words

**Why the five facts hold.** All five follow from single-bit checks, because xor works column by column. `1 ^ 1 = 0` and `0 ^ 0 = 0` give fact 2. `x ^ 0 = x` is fact 1. The commutative and associative laws hold because "the number of ones is odd" does not depend on grouping. For fact 4: `(x ^ k) ^ k = x ^ (k ^ k) = x ^ 0 = x`. For fact 5: a 1 flips a bit, so xor with all ones flips them all.

**The unpaired value.** Suppose every value in an array appears exactly twice, except one that appears once. Xor all of them together. Each pair cancels (fact 2), zeros can be ignored (fact 1), and the order is irrelevant (fact 3), so the answer is the single unpaired value. This runs in `O(n)` time and `O(1)` memory, with no sorting and no map. The same argument works when the other values appear any even number of times.

**Two unpaired values.** Now two different values `u` and `v` appear once, and the rest appear twice. The xor of everything is `u ^ v`. It is not zero, since `u ≠ v`. So **at least one bit is 1 in it**, and at that position `u` and `v` differ: one has a 1 and the other has a 0. Take the lowest such bit, `bit = all & (−all)` (see [[BITS-02]]), and split the numbers into two groups by that bit. Each pair of equal values lands wholly in one group, since equal numbers have equal bits. And `u` and `v` land in different groups. Xoring each group separately gives `u` in one and `v` in the other. Two passes, `O(n)`, `O(1)` memory.

**Addition without carries.** `a ^ b` is `a + b` with no carries at all. The carries are exactly the columns where both bits are 1, moved one place left: `(a & b) << 1`. So `a + b = (a ^ b) + ((a & b) << 1)`. Applying this again to the two parts keeps pushing the carries left. After at most 64 rounds there is nothing left to carry, and the xor part is the sum. This is how an adder circuit works. In C++, you write `+`.

**The xor of 0 to n.** Let `f(n) = 0 ^ 1 ^ 2 ^ … ^ n`. Group the first answers in fours. You get `0, 1, 3, 0`, then `4, 1, 7, 0`, then `8, 1, 11, 0`. Notice that `f(0)` and `f(4)` differ. What repeats is the **rule** for each position in the group. Use `n % 4` to pick it.

| `n mod 4` | `f(n)` |
|:-:|:-:|
| 0 | `n` |
| 1 | 1 |
| 2 | `n + 1` |
| 3 | 0 |

The reason is that each group of four consecutive numbers `4k, 4k+1, 4k+2, 4k+3` has the same upper bits, and the four low-bit patterns `00, 01, 10, 11` xor to 0. The upper bits appear four times, which is an even number, so they cancel too. So whole blocks of four contribute 0, and only the last, incomplete block matters. The xor of a range `[l, r]` is `f(r) ^ f(l − 1)`, by fact 2 again.

**Swapping without a temporary.** `a ^= b; b ^= a; a ^= b;` swaps two variables. After the first step, `a` holds `a ^ b`. Then `b ^ (a ^ b) = a`. Then `(a ^ b) ^ a = b`. It is a nice demonstration of facts 2 to 4, and a bad idea in practice: it is no faster than `std::swap`, it is harder to read, and if both names refer to the **same** variable it sets that variable to zero.

**Xor as a reversible mix.** Because of fact 4, xor with a key can be undone with the same key. This is the basis of many simple ciphers, hashes and checksums. In contests it appears as "toggle a state" and "undo an update".

### The precise version

The xor of all values leaves the one that has no partner:

{{code: BITS-01/xorfacts.cpp region=one-unpaired}}

When two values are unpaired, split by a bit where they differ:

{{code: BITS-01/xorfacts.cpp region=two-unpaired}}

Addition built from xor and the carry mask:

{{code: BITS-01/xorfacts.cpp region=add-without-plus}}

The xor of the numbers from 0 to `n` in constant time:

{{code: BITS-01/xorfacts.cpp region=xor-up-to}}

And the temporary-free swap, with its self-swap trap:

{{code: BITS-01/xorfacts.cpp region=swap-xor}}

{{trace: BITS-01/xorfacts.trace.md}}

The first table follows the running xor through `7 3 9 3 7 12 9`, ending with 12. The second block takes `5 8 5 2 8 11 2 6`, finds that the xor of everything is 13 (`1101`), and splits by bit 0, giving the groups with xors 11 and 6. The third table adds pairs of numbers by xor and carry. The fourth shows `0 ^ 1 ^ … ^ n` for `n` from 0 to 9 next to `n mod 4`. The last line swaps 25 and 6, and shows that `swapXor(x, x)` gives 0. All routines were checked against direct computation on 3,000 random cases.

### Example 1 · The dancer with no partner

The numbers are `7 3 9 3 7 12 9`. Take the running xor:

| step | value | running xor | binary |
|---:|---:|---:|---|
| 1 | 7 | 7 | 0111 |
| 2 | 3 | 4 | 0100 |
| 3 | 9 | 13 | 1101 |
| 4 | 3 | 14 | 1110 |
| 5 | 7 | 9 | 1001 |
| 6 | 12 | 5 | 0101 |
| 7 | 9 | 12 | 1100 |

The result, 12, is the one without a partner. The intermediate values look random, and they do not mean anything on their own. Only the final one counts. Try shuffling the input in any order, and the ending stays 12.

What if there were no unpaired number? The final result would be 0. What if there were three unpaired numbers `a`, `b` and `c`? The result would be `a ^ b ^ c`, and nothing says which three produced it. The trick answers exactly "xor of the odd-count values", and is only a single number when exactly one such value exists.

### Example 2 · Two unpaired values

The numbers are `5 8 5 2 8 11 2 6`. The pairs are 5, 8 and 2. The unpaired are 11 and 6.

The xor of all eight is `11 ^ 6 = 1011 ^ 0110 = 1101 = 13`. The lowest set bit of 13 is bit 0 (value 1). So at bit 0, the two unknowns differ: 11 has a 1 there, and 6 has a 0.

Split by bit 0:

- Bit 0 is **one:** `5 5 11`. The pair of 5s cancels, leaving 11.
- Bit 0 is **zero:** `8 2 8 2 6`. The two 8s and the two 2s cancel, leaving 6.

The two unpaired values are 6 and 11.

Why must each pair stay together? Two equal numbers have identical bits, including bit 0, so they land in the same group. That is what makes each group "all pairs plus one single" and brings us back to the first problem.

A check on the choice of bit: any set bit of `u ^ v` would work, not only the lowest. The lowest is the cheapest to get, as `all & (0 − all)`. For unsigned types, `0 − all` is well defined.

### Example 3 · The xor of 0 to n without a loop

What is `0 ^ 1 ^ 2 ^ … ^ 10`? Here `n = 10` and `10 mod 4 = 2`, so the formula gives `n + 1 = 11`.

Check by blocks: the block `0, 1, 2, 3` xors to 0. The block `4, 5, 6, 7` has the common upper bit `100` four times (cancelling) and the low patterns `00 ^ 01 ^ 10 ^ 11 = 0`, so it xors to 0 too. Left over: `8 ^ 9 ^ 10 = 1000 ^ 1001 ^ 1010`. The upper `1000` appears three times, leaving `1000`; the low parts `00 ^ 01 ^ 10 = 11`. Together `1011 = 11` ✓.

A range: the xor of `l = 5` up to `r = 10`. By fact 2, it is `f(10) ^ f(4)`, since the numbers 0 to 4 appear in both prefixes and cancel. `f(4) = 4` (`4 mod 4 = 0`). So the result is `11 ^ 4 = 1011 ^ 0100 = 1111 = 15`. Check directly: `5 ^ 6 = 3`, `3 ^ 7 = 4`, `4 ^ 8 = 12`, `12 ^ 9 = 5`, `5 ^ 10 = 15` ✓.

> [!why]
> **Why "even count vanishes, odd count stays" is exactly right.** Fix one bit position. The xor of a list of values at that position is 1 exactly when an odd number of the values have a 1 there. Now group the values by their number: if a number appears an even number of times, its bit contributes an even number of ones, which is 0 in the xor. If it appears an odd number of times, it contributes its own bit, once. So at each position the answer depends only on the odd-count values, and the same holds at every position. So the whole xor equals the xor of the values with an odd count. The argument has no step that depends on order or position in the array.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| one unpaired value | `O(n)` | `O(1)` |
| two unpaired values | `O(n)`, two passes | `O(1)` |
| the same by sorting or counting | `O(n log n)` or `O(n)` | `O(1)` or `O(n)` |
| xor of `0 … n` | `O(1)` | `O(1)` |
| xor of any range `[l, r]` of the natural numbers | `O(1)` | `O(1)` |
| add by xor and carry | up to 64 rounds | `O(1)` |

For values up to `10^18`, use `unsigned long long`. The xor of two 60-bit numbers has at most 60 bits, so there is no overflow.

### Where the picture breaks

- **Dancers cancel only if they are equal.** A pair `(3, 5)` does not cancel, it becomes `6`. The picture says what happens with equal numbers only.
- **The floor is one number.** All the dancers who stay are combined into one value. With three or more unpaired dancers you cannot tell who is who from the result.
- **Three of a kind do not vanish.** The picture says "pairs leave", so three equal dancers leave one behind. That is correct for xor (odd count stays), but it changes the story if a problem says "each appears three times, except one".
- **The dancer's number is a whole word.** The picture suggests one label per person. In reality each of the 64 bits cancels on its own, which is why the argument works for every bit at once.
- **Order of arrival is free, but order of questions is not.** If a problem asks about the xor of every prefix or every range, you need to keep the partial results ([[BITS-01.06]]).

### Common mistakes

> [!watch]
> **Assuming the unpaired trick works when values appear three times.** Symptom: a wrong answer on such input. Cause: the trick only cancels pairs, so a value that appears three times counts as one copy. Fix: count bits per position modulo 3, or use a different method.

> [!watch]
> **Using the single-value trick when two values are unpaired.** Symptom: the result is `u ^ v`, not either value. Cause: nothing separates them yet. Fix: split by a bit of `all`, as above.

> [!watch]
> **Choosing a bit of** `all` **when** `all` **is zero.** Symptom: `all & (0 − all)` is 0 and both groups are the same. Cause: no unpaired value, or the two "unpaired" values are equal. Fix: check that the input matches the promise, and assert `all != 0`.

> [!watch]
> **Swapping a variable with itself by xor.** Symptom: the value becomes 0 in a function `swap(a[i], a[j])` with `i == j`. Cause: `a ^= a` is 0. Fix: use `std::swap`, which has no such trap.

> [!watch]
> **Off-by-one in range xor.** Symptom: wrong results for ranges starting at 0 or at 1. Cause: the xor of `[l, r]` is `f(r) ^ f(l − 1)`, not `f(r) ^ f(l)`. Fix: write `f(l − 1)`, and handle `l = 0` explicitly (define `f(−1) = 0`).

> [!watch]
> **Mixing up xor with addition modulo 2 in more than one column.** Symptom: reading `a ^ b` as "a plus b" and getting wrong sums. Cause: xor ignores carries. Fix: remember that `a + b = (a ^ b) + 2·(a & b)`.

> [!watch] **Expecting xor to keep an order.** Symptom: after `x ^ k` for all numbers, a sorted list is no longer sorted. Cause: `1 < 2`, but with `k = 3` you get `1 ^ 3 = 2` and `2 ^ 3 = 1`. Fix: sort again, or decide bit by bit from the top. Equality survives the xor, "smaller" does not.


### Check yourself

**What did the cancellation really prove?** A list is supposed to contain pairs and one unpaired value. Its XOR is 7. Does that result alone certify that the input followed the rule?

<details class="answer">
<summary>Show the reasoning</summary>

The lists [5, 5, 7] and [1, 2, 4] both give 7. Only the first has the promised pairs. Equal values cancel, so the method recovers the survivor when the promise holds. It cannot check the promise, and the result need not even appear in the list.

</details>

1. **Q1:** What is `6 ^ 6 ^ 9 ^ 4 ^ 9`?

<details class="answer">
<summary>Show answer</summary>

The two 6s cancel and the two 9s cancel. Only 4 remains.

</details>

2. **Q2:** If `y = x ^ 13`, how do you get `x` back?

<details class="answer">
<summary>Show answer</summary>

`x = y ^ 13`, because `y ^ 13 = x ^ 13 ^ 13 = x ^ 0 = x`.

</details>

3. **Q3:** An array has each value twice except `u` and `v`, and the xor of everything is `0110`. Which bits can split `u` from `v`?

<details class="answer">
<summary>Show answer</summary>

Bits 1 and 2, the positions of the ones in `0110`. At each of them one of `u`, `v` has a 1 and the other a 0. Bit 1 is the lowest such bit.

</details>

4. **Q4:** What is `0 ^ 1 ^ 2 ^ … ^ 20`?

<details class="answer">
<summary>Show answer</summary>

`20 mod 4 = 0`, so the answer is `n = 20`. Check: the blocks of four up to 19 give 0, and the remaining number is 20.

</details>

5. **Q5:** Why does `a ^= b; b ^= a; a ^= b;` fail when `a` and `b` are the same variable?

<details class="answer">
<summary>Show answer</summary>

The first step does `a ^= a`, which sets it to 0. Then `b` (the same variable) is 0, and both later steps keep it at 0. The original value is lost.

</details>

### Variants and extensions

- **Each value appears three times except one.** Count the ones at each bit modulo 3. The leftover bits form the answer.
- **Xor of a subarray.** Keep prefix xors, so the xor of any stretch is the xor of two prefixes ([[BITS-01.06]]).
- **Checksums.** Xoring a message into a single word gives a cheap check for an odd number of damaged bits ([[BITS-01.08]]).
- **Undoing updates.** A change made by xor can be reverted by repeating it.
- **Toggling.** A flag or lamp flipped repeatedly is `state ^= 1`; the final state depends only on the parity of the flips.

### What to practise next

- **Drill 1:** by hand, find the unpaired value in `4 9 4 6 9 2 6` using binary and the running xor.
- **Drill 2:** write `twoUnpaired` and test it against a version that counts with a map, on 1,000 random arrays ([[CON-03.07]]).
- **Drill 3:** write `xorUpTo` and test it against a loop for every `n` below 10,000, then test the range version `f(r) ^ f(l − 1)`.

### Quick recap

- Five facts: `x ^ 0 = x`, `x ^ x = 0`, commutative and associative, self-inverse, and `x ^ ~0 = ~x`.
- Xor of a list keeps the values with an odd count and drops the even ones.
- One unpaired value: xor everything. Two: split by a bit where their xor is 1, then xor each group.
- Xor is addition without carries: `a + b = (a ^ b) + 2·(a & b)`.
- `0 ^ 1 ^ … ^ n` is `n`, 1, `n + 1`, 0 for `n mod 4` equal to 0, 1, 2, 3.
- Do not swap with xor in real code; it breaks on a variable swapped with itself.
