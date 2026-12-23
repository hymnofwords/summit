---
id: ADH-08.04
title: "Bit by bit"
level: L5
hard: false
prereqs: [ADH-08.03]
cues: ["XOR of pairs is given", "OR of pairs is given", "build the values one bit at a time", "smallest total satisfying bit conditions"]
---

> [!story] Lost readings
> Five sensors once stored a number each. The numbers are gone. What survives is a list of clues such as "sensor 1 XOR sensor 2 = 5". Rebuild non-negative numbers that fit every clue, with the smallest possible total.
>
> Trying values is hopeless: with 30-bit numbers each sensor alone has a billion choices.

`XOR` compares two numbers column by column, with no carrying. So bit 0 of the answer depends only on bit 0 of the clues, and the same holds for every other bit. One hard problem becomes 30 small ones.

### The picture

> [!picture] A stack of transparent sheets
> Write each number in binary and put bit 0 of everyone on one transparent sheet, bit 1 on the next, and so on. Each clue draws on every sheet, but no line crosses from one sheet to another. You solve the sheets one at a time and then stack them.
>
> | With the sheets | In the problem |
> |---|---|
> | one sheet | one bit position |
> | a dot on a sheet, black or white | that bit of one value |
> | a line between two dots | a clue's bit: same colour or different |
> | swapping black and white on a whole sheet | flipping that bit in every linked value |
> | the stacked sheets | the finished numbers |
>
> **Where the picture breaks:** ordinary addition carries from one column into the next. Then the sheets are glued together.

### The idea in plain words

Pick one vertex in each connected group and imagine its value is known. Every other value follows by XOR-ing clues along paths. If two paths disagree, there is no answer. The only freedom is the starting value, and you can choose each of its bits on its own.

### A tiny example by hand

The clues are v1^v2 = 5, v1^v3 = 6, v1^v4 = 5 and v4^v5 = 2. Let `d` be each value's XOR with v1.

**Predict** the best value for v1 before reading on.

{{trace: ADH-08/04.trace.md}}

Choosing v1 = 0 gives total 23. On bit 2, four of five values have a 1. Setting that bit in v1 flips all five, leaving a single 1. The same test on bit 0 flips again, and bit 1 stays.

![Three rows of five boxes, one row for each bit. Two rows are marked flip and one is marked keep.](img/04.svg)

*Each row is judged alone. Flip it when ones outnumber zeros.*

### The precise version

For a connected group of size $s$, let $d_v$ be the XOR of the clue values along a path from the first vertex to $v$. Every solution is $x_v = d_v \oplus c$ for one number $c$.

For bit $b$, let $o_b$ be the number of vertices with that bit set in $d_v$. The group's smallest total is

$$\sum_b \min(o_b,\; s - o_b)\, 2^b$$

In words: on every bit, pay for the smaller side.

### Why it works

> [!why] All solutions, then the cheapest
> **Every solution has that form.** Fix the first vertex at `c`. A clue on an edge fixes the neighbour as `c ⊕ w`, and so on along any path.
>
> **Each c works if one does.** XOR-ing the same `c` into both ends leaves their XOR unchanged.
>
> **Bits are independent.** The total is a sum over bits, and bit `b` of the total depends only on bit `b` of `c`. So the best `c` is the best choice on each bit, taken together.

The last line is the permission to work bit by bit. State it every time: **which parts of the answer interact?**

### The proof, walked through the example

In the trace, `c` is the value given to v1. Suppose you choose `c = 5`, binary 101. Every value becomes `d XOR 101`: that flips bit 2 and bit 0 of all five numbers and leaves bit 1 alone.

Check one clue after the flip: v4 = 5 XOR 5 = 0 and v5 = 7 XOR 5 = 2, so v4 XOR v5 = 2, as demanded. The flip cancels inside every clue, because both ends get it.

Now check the bit counts. After flipping, bit 2 has one 1 instead of four, bit 0 has two instead of three, and bit 1 still has two. The total is 1 × 4 + 2 × 2 + 2 × 1 = 10. No other `c` can do better, since each of the three rows now has its smaller side lit, and the rows above bit 2 are all zero and stay zero.

That last remark matters for the code. The loop runs over 30 bits even though the clues here use three. On the unused bits `ones` is 0, the smaller side is 0, and nothing is added. No special case is needed.

**Why is d well defined?** Because the search either agrees on every second visit or stops with −1. You never silently keep the first value found.

### What it costs

A search over the graph is $O(n + m)$. Counting the bits adds $O(30 n)$. The total can reach $2 \times 10^5 \times 2^{29}$, about $10^{14}$, so it needs `long long`.

### The code

{{code: ADH-08/xor.hpp region=solve}}

The contradiction test is one line: a vertex reached a second time must get the same `d`. A clue from a vertex to itself passes only when its value is 0.

### Example problem E1: the largest values with OR clues

> **Problem.** `n` hidden numbers below 2^30 and clues `x[u] OR x[v] = w`. Print the largest values that fit, or NO.

**Natural attempt.** Start at 0 and OR each `w` into both ends. The clues `x1 OR x2 = 6` and `x1 OR x1 = 1` give 7 and 6. But the second clue says `x1 = 1`, and 1 is not inside 6. The answer is NO.

**Look at one bit.** An OR is 0 only when both bits are 0. So each 0 in `w` **forces** two zeros. A 1 in `w` forces nothing yet: either end may supply it. So make every bit 1 unless some clue forbids it.

That choice is the largest possible. If it fails some clue, then that clue wants a 1 where both ends are forbidden, and no other choice can help.

{{code: ADH-08/orclue.hpp region=solve}}

This costs $O(n + m)$, with all bits handled at once by the machine's `&` and `|`.

Notice the two styles. XOR clues tie bits together along paths. OR clues split into forced bits and free bits. In both, the positions never talk to each other.

### From the highest bit down

A second meaning of "bit by bit" is greedy: decide the top bit of the answer first, then the next. A single 1 in position `b` is worth more than all lower positions together, since $2^b > 2^{b-1} + \dots + 1$. So try to set it, check that some completion still exists, and keep it or drop it. [[BITS-02.04]] teaches that pattern. You need a fast check for "can this prefix still be completed?".

### One bit of the OR example, slowly

Take clues `x1 OR x2 = 6` (binary 110) and `x2 OR x3 = 3` (binary 011).

| Bit | Clue on 1 and 2 | Clue on 2 and 3 | Forced to 0 | x1, x2, x3 get | Clues satisfied? |
|---|---|---|---|---|---|
| 2 | 1 | 0 | x2, x3 | 1, 0, 0 | yes, x1 supplies the 1 |
| 1 | 1 | 1 | none | 1, 1, 1 | yes |
| 0 | 0 | 1 | x1, x2 | 0, 0, 1 | yes, x3 supplies the 1 |

Reading each value down the columns gives `x1 = 110`, `x2 = 010` and `x3 = 011`, that is 6, 2 and 3. Check: 6 OR 2 = 6 and 2 OR 3 = 3.

A failure looks like this: a clue bit is 1, but **both** its ends were forced to 0 by other clues. Nothing can supply the 1.

### Which operators split, and which do not

| Operator | Do bits interact? | What a clue forces |
|---|---|---|
| XOR | no | the two bits equal, or differ |
| OR | no | 0 forces both ends to 0 |
| AND | no | 1 forces both ends to 1 |
| + and − | yes, by carry or borrow | nothing bit by bit |

A mix of XOR clues alone is solved with paths. A mix of OR and AND clues forces many bits, but a free pair may still need "at least one of these", which links vertices to each other. That general form is a satisfiability problem on two-literal clauses, taught later with strongly connected components. When all clues are OR, making every unforced bit 1 satisfies every "at least one" at once, which is why this case is easy.

Addition can sometimes be turned into bit facts. For two numbers, `a + b = (a XOR b) + 2 (a AND b)`. Given the sum and the XOR, the AND is therefore half of what is left over. That leftover must be even and not negative, and the AND can have no 1 where the XOR has a 1.

### Worked example: a sum over all pairs

Add up `x XOR y` over all pairs of 1, 2, 3. Directly: 3 + 2 + 1 = 6. Bit by bit, a pair pays `2^b` exactly when one of its numbers has the bit and the other has not. Bit 0 is set in 1 and 3, not in 2: two mixed pairs, 2 · 1 = 2. Bit 1 is set in 2 and 3, not in 1: two mixed pairs, 2 · 2 = 4. Together 6. ✓

For a million numbers this takes thirty short passes instead of half a trillion pairs.

### Where the picture breaks

Replace XOR with `+`. Now `x + y = 6` can be 0 + 6 or 3 + 3. The second carries from bit 0 to bit 1. Sheets glued by carries cannot be solved alone. The identity `x + y = (x XOR y) + 2 (x AND y)` is the usual way to separate them again.

### Mistakes and misconceptions

> [!watch] Leaving the first value at 0
> The table with `v1 = 0` gives the total 23. It is a valid solution, but not the smallest. XOR-ing the same number into the whole group keeps all clues true, and the right choice brings the total down to 10. Decide each bit by the majority.

> [!watch] Trying only the d values as starts
> Choosing `c` among 0, 5, 6, 7 gives at best 10 here. That is luck. The rule is per bit, and `c` need not equal any `d`.

> [!watch] Skipping the contradiction check
> The triangle with every clue equal to 1 has no answer, since 1 ^ 1 ^ 1 is not 0.

> [!watch] Skipping a clue that joins a vertex to itself
> `x1 ^ x1 = 3` can never be true, because the left side is 0. In the adjacency list it looks like an edge to a visited vertex, and code that skips the parent or itself overlooks it. Test every edge, loops too: `d[u] ^ d[v]` must equal the clue.

> [!watch] One search from vertex 1
> The clues are `v1 ^ v2 = 5` and `v3 ^ v4 = 1`. A search from 1 never reaches 3 and 4. Both keep the value 0, and `0 ^ 0` is not 1. Start a search from **every** vertex that has not been seen. Each group may choose its own first value, and the bits are optimised for each group alone.

> [!watch] The total in 32 bits
> 200,000 values of up to 2^29 add up to about 10^14. Each single value fits in an `int`, and small tests pass. Use `long long` for the total, and also for "count times value of the bit".

> [!watch] Building OR values upwards from zero
> The naive 7 and 6 satisfy `x1 OR x2 = 7`, not 6. Start with all ones and remove.

### Check yourself

**1. A group** of three has `d` = 0, 1, 1. What is the smallest total?

<details class="answer">
<summary>Count ones on bit 0</summary>

Two ones, one zero. Pay for the smaller side: 1, using c = 1.

</details>

**2. How many** solutions does a consistent connected group have if values are below 2^30?

<details class="answer">
<summary>What is free?</summary>

`2^30`: the first value can be chosen freely, and it fixes all the others.

</details>

**3. True or false:** OR clues can have two different largest answers.

<details class="answer">
<summary>Compare bit by bit</summary>

False. OR-ing two valid answers gives a valid answer, so there is one largest.

</details>

**4. Compute.** Clues `x1 OR x2 = 5`, `x2 OR x3 = 6`. Largest x2?

<details class="answer">
<summary>Intersect the two masks</summary>

`5 AND 6 = 4`: `x2` may only have bits that both results contain. Then `x1 = 5` and `x3 = 6` satisfy both clues.

</details>

**5. Why** does an isolated vertex cost nothing?

<details class="answer">
<summary>Its group has size 1</summary>

One side of every bit is empty, so c = d and the value is 0.

</details>

**6. What breaks** if clues are `x[u] - x[v] = w`?

<details class="answer">
<summary>Think of borrowing</summary>

Bits borrow from each other. The path idea still works with differences, as in lesson .08, but the choice of start is no longer per bit.

</details>

### Change one thing

Ask for the **largest** total with every value below 8. Keep everything, and on each bit pay for the larger side. Predict the total for the trace before you code it.

**Book shelf.** These ideas are contest craft rather than a chapter. [[BITS-01]] gives the operators, and [[book:CPH:105|the bit manipulation chapter (p. 95)]] has the basics.

> [!pause] Before moving on
> Ask which parts of an answer interact. If the bits do not, solve one and repeat. Next, a single bit of information decides a whole puzzle.
