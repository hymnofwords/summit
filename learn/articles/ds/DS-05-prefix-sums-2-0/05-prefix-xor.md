---
id: DS-05.05
title: "Prefix XOR"
level: L3
hard: false
prereqs: [DS-05.02]
cues: ["prefix XOR", "XOR of a range", "XOR is its own inverse", "x xor x is zero", "range XOR in O(1)", "XOR difference array", "flip a range of lamps", "parity of covering operations", "stretches with XOR zero", "equal prefix XOR values", "XOR instead of plus", "toggle marks at both ends", "XOR precedence in C++", "missing number by XOR", "bitwise parity"]
---

> [!story] The switch panel
> Ravi looks after a corridor with `n` lamps, all dark in the morning. The control panel has buttons, and every button is marked with two lamp numbers, `l` and `r`. Pressing it **flips** every lamp from `l` to `r`: a dark one lights up and a lit one goes dark. Pressing the same button twice puts everything back. At the end of a busy day he has a list of the buttons that were pressed, and he wants to know how many lamps are lit now.

A lamp is lit when it was flipped an **odd** number of times. Order does not matter, and two flips cancel. This is exactly how XOR behaves: `x ^ x = 0` and `x ^ 0 = x`. So the tools of this chapter carry over, with XOR in place of plus. This article shows XOR prefix sums, the difference-array trick for flips, and the same "equal prefix values" idea as before.

### The picture: a panel of two-way switches

> [!picture] Marks at the two ends, parity along the row
> Ravi does not walk along the corridor for each button. For each button he puts a small tag on lamp `l` and another on the lamp right after `r`. A tag means "from here on, the flipping state changes". At the end he walks the corridor once, keeping a single bit in his head: *am I inside an odd number of buttons' ranges?* Every tag he passes flips the bit. The bit at a lamp is the lamp's state.
>
> | At the panel | In a program |
> |---|---|
> | a button for lamps `l` to `r` | an operation `(l, r)` |
> | a tag at lamp `l` and a tag at lamp `r + 1` | `flip[l] ^= 1` and `flip[r + 1] ^= 1` |
> | two tags on the same lamp | the two XORs cancel: `1 ^ 1 = 0` |
> | the bit in Ravi's head while he walks | the running XOR `state ^= flip[i]` |
> | a lamp that is lit | `state == 1` |
> | pressing a button twice | the same two XORs twice, which cancel |

![Eight lamps and three operations: flip lamps 2 to 5, 4 to 7 and 1 to 3. A row of marks shows ones at lamps 1, 2, 6 and 8, and the running parity below shows lamps 1, 6 and 7 lit.](img/switches.svg)

The trace shows the same eight lamps. Two of the marks look odd: lamp 1 has a mark although the first button starts at lamp 2. That is the third button, which flips lamps 1 to 3. Several tags on one lamp cancel in pairs.

{{trace: DS-05/lamps.trace.md}}

### The idea in plain words

**XOR in three facts.** For numbers written in binary, `a ^ b` compares them bit by bit and gives 1 where the bits differ. Three facts are all we need:

1. `a ^ a = 0`. Anything XORed with itself disappears.
2. `a ^ 0 = a`. Zero does nothing.
3. The order and the grouping do not matter: `(a ^ b) ^ c = a ^ (b ^ c)` and `a ^ b = b ^ a`.

**Prefix XOR.** Let `P[0] = 0` and `P[i] = a[0] ^ a[1] ^ ... ^ a[i-1]`. The XOR of the stretch `a[l..r]` is then `P[r+1] ^ P[l]`. The proof is a cancellation: `P[r+1]` holds all of `a[0..r]`, `P[l]` holds all of `a[0..l-1]`, and the XOR of the two removes the common part, because every value that appears in both appears twice and disappears. This is the plus-minus of [[DS-02.01]] with one big simplification: **XOR is its own inverse**, so "remove" and "add" are the same operation.

**XOR difference array.** To flip the range `l..r`, put a tag at `l` and a tag at `r + 1`. The running XOR of the tags is the state of each cell. This is [[DS-02.03]] with XOR instead of plus, and [[DS-05.04]] with XOR in two dimensions.

**Equal prefix values.** The XOR of a stretch is zero exactly when `P[r+1] == P[l]`. So everything that [[DS-05.02]] did with equal balances works for XOR, including counting the stretches with XOR zero by looking at earlier equal prefix values.

**What does not carry over.** XOR is not monotone. The XOR of a longer stretch is not larger than that of a shorter one, and it can be smaller (`1 ^ 1 = 0`). So two pointers ([[SRC-06.04]]) does not work on "the XOR is at most `k`".

### A tiny example by hand

**Lamps.** Eight lamps and three buttons: `2..5`, `4..7` and `1..3`. The tags are on lamps 2 and 6, on 4 and 8, and on 1 and 4. Lamp 4 has two tags, so they cancel. The remaining tags are on lamps 1, 2, 6 and 8. Walking along with a bit that starts at 0:

- lamp 1: tag, the bit becomes 1: lit.
- lamp 2: tag, the bit becomes 0: dark.
- lamps 3 to 5: no tags, the bit stays 0: dark.
- lamp 6: tag, the bit becomes 1: lit.
- lamp 7: no tag: lit.
- lamp 8: tag, the bit becomes 0: dark.

Three lamps are lit (1, 6 and 7), and the trace shows the same.

**Stretches with XOR zero.** The values `5 1 4 4 1 5` have prefix XORs `0, 5, 4, 0, 4, 5, 0`. The value 0 appears at moments 0, 3 and 6 (three pairs), 4 appears at moments 2 and 4 (one pair), and 5 at moments 1 and 5 (one pair). That is five stretches with XOR zero.

{{trace: DS-05/xorzero.trace.md}}

### The precise version

The prefix XOR as a small type with a query. The query takes inclusive 0-based ends:

{{code: DS-05/snippets.cpp region=xor-prefix}}

The lamp program uses the difference idea:

{{code: DS-05/lamps.teach.cpp region=solve}}

And the counting program is the one from [[DS-05.02]] with `^=` instead of `+=`:

{{code: DS-05/xorzero.teach.cpp region=solve}}

One C++ detail is worth a warning. The precedence of `==` is **higher** than that of `^`. The test `p[i] ^ p[j] == 0` means `p[i] ^ (p[j] == 0)`, which is almost always true. Write `(p[i] ^ p[j]) == 0`, or compare `p[i] == p[j]` directly.

### Why it works

**In one breath.** XOR cancels equal values, so a prefix XOR holds each element until it is "undone" by the second copy, and what remains is the XOR of the stretch in between.

**The full argument.** We prove three facts.

*Claim 1: `XOR(a[l..r]) = P[r+1] ^ P[l]`.* We have `P[r+1] = P[l] ^ X`, where `X` is the XOR of `a[l..r]`, because `P[r+1]` is `P[l]` followed by the elements `a[l], ..., a[r]` and XOR is associative. XORing both sides with `P[l]` gives `P[r+1] ^ P[l] = P[l] ^ X ^ P[l] = X`, since `P[l] ^ P[l] = 0`.

*Claim 2: the lamp program is right.* The state of lamp `i` is the parity of the number of buttons with `l <= i <= r`. A button contributes a tag at `l` and another at `r + 1`. For a lamp `i` inside the range, the button's tags to the left of or at `i` number one (the tag at `l`), and for a lamp outside the range they number 0 (before `l`) or 2 (at or after `r + 1`). Parity is the same as the count of tags at or before `i`, because 0 and 2 are both even. So the running XOR of the tags gives the parity.

*Claim 3: the stretch `a[l..r]` has XOR zero if and only if `P[l] = P[r+1]`.* By Claim 1 its XOR is `P[r+1] ^ P[l]`, and `x ^ y = 0` exactly when `x = y`. The rest is the counting argument of [[DS-05.02]]: every pair of equal prefix values is one stretch.

**Check on the tiny example.** The XOR of `1 4 4` is `1`, and in the prefix table `P[4] ^ P[1] = 4 ^ 5 = 1`. The stretch `4 4` has XOR 0, and `P[4] = P[2] = 4`.

### What it costs

Prefix XOR costs `O(n)` to build and `O(1)` per query. The lamp program costs `O(n + q)`. The counting program costs `O(n log n)` with a map, or `O(n)` on average with a hash, or `O(n log n)` with a sort. XOR values fit in the same type as the inputs, so there is no overflow: the XOR of numbers below `2^30` is below `2^30`.

### Example problem E1: the switch panel

> **Problem.** A corridor has `n` lamps, all dark. A list of `q` buttons is pressed in turn. Button `i` flips every lamp from `l_i` to `r_i` (1-based, inclusive). Print how many lamps are lit at the end.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= q <= 2 · 10^5`, `1 <= l_i <= r_i <= n`.
>
> Sample input: `8 3`, then the buttons `2 5`, `4 7` and `1 3`. Sample output: `3`.

**Plan.**
1. **Tags.** Two XORs per button, on `l` and on `r + 1`.
2. **Walk.** Keep one bit, `state`. XOR it with the tag of each lamp.
3. **Count.** Add up the lamps whose state is 1.

{{code: DS-05/lamps.teach.cpp region=solve}}

The sample gives 3, as in the trace.

The program was compared with a brute-force program that flips each lamp of each button one by one. The 1,000 random inputs have up to 12 lamps and up to 9 buttons (sometimes none), and in a third of them many buttons end at the last lamp. The hand-made inputs include no buttons, one lamp with one button, one lamp with the same button twice, one button over the whole corridor, the same whole-corridor button twice, three overlapping buttons on six lamps, two buttons that do not overlap, and four buttons on seven lamps with one of length 1.

**Cost.** `O(n + q)` time, `O(n)` memory.

**Contest version.** A second route sorts the endpoints (each button gives the events `l` and `r + 1`) and sweeps: between two neighbouring events the parity is constant, so the length of the gap is added when the parity is odd. It costs `O(q log q)` and does not store an array over the lamps, which matters when `n` is huge. It passed the same tests.

{{code: DS-05/lamps.contest.cpp region=snippet}}

### Example problem E2: the matching switches

> **Problem.** You are given `n` non-negative integers. Print how many blocks of consecutive numbers (at least one number each) have a XOR equal to zero. Two blocks are different if they start or end at different positions.
>
> Limits: `1 <= n <= 2 · 10^5`, each number below `2^30`.
>
> Sample input: `6` and `5 1 4 4 1 5`. Sample output: `5`.

The prefix XORs are `0 5 4 0 4 5 0`, and the five pairs of equal values are the five blocks (see the trace above).

{{code: DS-05/xorzero.teach.cpp region=solve}}

The program was compared with a brute-force program that XORs every block. The 1,000 random inputs have 1 to 14 numbers, from the set `{0, 1}`, from 0 to 7 and from 0 to `2^30`. The hand-made inputs include a single zero, a single non-zero number, three equal numbers, `1 2 3 0`, two numbers `2^30 - 1` that cancel, six equal ones, `7 1 6 0 3`, and four zeros.

**Contest version.** Sort the prefix XORs and add `c(c - 1)/2` for every group of `c` equal values. It passed the same tests.

{{code: DS-05/xorzero.contest.cpp region=snippet}}

### Where the picture breaks

- **Lamps have two states; numbers have many bits.** The picture is the one-bit case. For a `30`-bit number, the XOR works on all thirty bits at once, and each bit behaves like a separate lamp.
- **A tag is a toggle, not a count.** Two tags on one lamp cancel, which is the point for lamps. If you need to know **how many** buttons covered a lamp, use the plain difference array of [[DS-02.03]], not XOR.
- **Ravi walks in one direction.** The running XOR needs the tags in order. A program that sorts or scans the tags out of order loses the parity.
- **XOR has no size.** A real corridor has "longer" and "shorter" ranges. The XOR of a long range is not larger than that of a short one, so ideas that depend on size, such as two pointers, do not apply.

### Mistakes and misconceptions

> [!watch] Using plus where XOR is meant
> For lamps, counting the tags with `+=` and testing `> 0` calls a lamp that was flipped twice "lit". Use `^=`, so that two flips cancel. The difference shows up only when two buttons cover the same lamps.

> [!watch] The precedence of `==` and `^`
> `a ^ b == 0` parses as `a ^ (b == 0)`. For `a = 5` and `b = 3` the value is `5 ^ 0 = 5`, which is true. Put brackets around the XOR, or compare `a == b`. Compilers often warn about this one; read the warnings.

> [!watch] No spare index for `r + 1`
> A button that ends at lamp `n` writes a tag at `n + 1`. The array needs `n + 2` entries. This is the same spare-cell rule as in the 1D and 2D difference arrays.

> [!watch] Forgetting the initial `seen[0] = 1`
> In the counting program the empty prefix has XOR 0, and it counts as an earlier moment. Without `seen[0] = 1`, the blocks that start at the first number are missed.

> [!watch] Expecting XOR to grow with the block
> The XOR of a longer block can be smaller than that of a shorter one. Do not binary search on prefix XORs, and do not move two pointers by comparing a XOR to a limit.

> [!watch] Mixing XOR and sums in one formula
> The range formula is `P[r+1] ^ P[l]`. Writing `P[r+1] - P[l]` gives a number that is not the XOR. A prefix **sum** array and a prefix **XOR** array are different arrays.

> [!watch] Negative numbers
> XOR on negative numbers works on their two's complement form. The formulas still hold, but the values look odd, and the sign bit takes part. Many tasks promise non-negative numbers; if yours does not, think about the sign bit.

### Check yourself

**1. Predict.**
In the lamp trace, why is lamp 7 lit?

<details class="answer">
<summary>Show answer</summary>

Only the button `4..7` covers lamp 7. The buttons `2..5` and `1..3` stop before it. One covering button is an odd number, so the lamp is lit. In the table, the running XOR after the tag on lamp 6 is 1 and stays 1 on lamp 7, until the tag on lamp 8.

</details>

**2. Find the bug.**
A student counts the tags with `flip[l]++` and `flip[r + 1]++`, takes a plain running total and calls a lamp lit when the total is positive. What does the program print for 3 lamps and the buttons `1 3`, `1 3`?

<details class="answer">
<summary>Show answer</summary>

The tags are `flip[1] = 2` and `flip[4] = 2`. The running total at lamps 1 to 3 is 2, which is positive, so the program says all three lamps are lit. In truth, two flips cancel and no lamp is lit. With XOR, `flip[1] = 1 ^ 1 = 0`, the state stays 0, and the answer is 0.

</details>

**3. The precedence trap.**
What does `if (p[i] ^ p[j] == 0)` evaluate for `p[i] = 5` and `p[j] = 3`, and what was probably intended?

<details class="answer">
<summary>Show answer</summary>

Equality binds more tightly than XOR. The expression groups as `5 ^ (3 == 0)`, which is `5 ^ 0 = 5`, so the branch runs. The intended test `(5 ^ 3) == 0` is false because the XOR is 6. Writing `p[i] == p[j]` avoids the precedence trap.

</details>

**4. A classic.**
The array `1 2 4 5` is the numbers 1 to 5 with one missing. How does XOR find the missing number, and what is it?

<details class="answer">
<summary>Show answer</summary>

XOR all the numbers 1 to 5 and all the numbers in the array. Every number that is present appears twice and cancels, and the missing number appears once and is left. `(1^2^3^4^5) ^ (1^2^4^5) = 3`. The missing number is 3, and the method needs no extra memory and cannot overflow.

</details>

**5. Count by hand.**
For the values `5 1 4 4 1 5`, list the five blocks with XOR zero.

<details class="answer">
<summary>Show answer</summary>

With positions 1 to 6, the prefix XORs are `0, 5, 4, 0, 4, 5, 0` at moments 0 to 6. The pairs of equal values are moments `(0, 3)`, `(0, 6)`, `(3, 6)`, `(2, 4)` and `(1, 5)`. The blocks are positions 1 to 3 (`5 1 4`), 1 to 6 (the whole row), 4 to 6 (`4 1 5`), 3 to 4 (`4 4`) and 2 to 5 (`1 4 4 1`).

</details>

**6. Why not two pointers?**
Give a short example that shows the XOR of a longer block can be smaller than that of a shorter block inside it.

<details class="answer">
<summary>Show answer</summary>

Take the values `1 1`. The block `[1]` has XOR 1, and the longer block `[1 1]` has XOR 0. A rule such as "the XOR is at most `k`" is so not closed under growing or shrinking in the sense of [[SRC-06.04]], and a two-pointer sweep can miss blocks.

</details>

### Variants and extensions

- **XOR of any range.** `P[r+1] ^ P[l]` in `O(1)` after one pass. For updates in between, a binary indexed tree works with XOR as well.
- **Flip a range, then ask about single lamps.** The tags and the running XOR do it. For questions mixed with updates, use a tree.
- **Two dimensions.** XOR marks at the four corners of a rectangle and a 2D running XOR ([[DS-05.04]]).
- **Pairs with a given XOR.** For "how many pairs `(i, j)` have `a[i] ^ a[j] = x`", store counts in a map and look up `a[j] ^ x`. This is a different use of the same cancellation.
- **Bit by bit.** Sums, ANDs and ORs of ranges can be handled per bit with one prefix count per bit position; XOR is the case where the per-bit parity is all that matters.
- **The missing number.** XOR of all expected values with all present values leaves the missing one, as in fold 4.

### What to practise next

- **Drill 1:** write `PrefixXor` and test every range of 100 random arrays against a loop.
- **Drill 2:** use XOR tags for a 2D board and flip rectangles, then count the cells that are on.
- **Drill 3:** find the XOR of all numbers in a list where every number appears twice except one, and explain why it works.

### Quick recap

- XOR is its own inverse: `a ^ a = 0`, `a ^ 0 = a`, and order does not matter.
- Prefix XOR: `P[i+1] = P[i] ^ a[i]`, and the XOR of `a[l..r]` is `P[r+1] ^ P[l]`.
- Flipping a range is two XOR tags, at `l` and `r + 1`, and a running XOR gives the state of each cell.
- A block has XOR zero exactly when its two end prefix values are equal, so counting them is the counting of [[DS-05.02]].
- XOR is not monotone: longer does not mean larger, so two pointers and binary search do not apply.
- In C++ write `(a ^ b) == c`: `==` binds tighter than `^`.
