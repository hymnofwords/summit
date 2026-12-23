---
id: BITS-02.01
title: "Lowest set bit (x & −x)"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["lowest set bit", "x & -x", "rightmost one bit", "largest power of two dividing x", "trailing zeros of x", "ctz", "lowbit", "isolate the last one bit", "Fenwick tree index jump", "i += i & -i", "two's complement negation", "how many times can I halve x", "which bit is set first from the right", "power of two that divides a number", "ruler function"]
---

> [!story] The weighing scale
> Tessa has a balance scale and one weight of each size: 1, 2, 4, 8, 16, 32 and so on. To weigh a parcel of 44 grams she puts the weights 4, 8 and 32 on the pan, because 4 + 8 + 32 = 44. Her friend asks a quick question: "What is the smallest weight on the pan?" Tessa answers 4 at once, without adding anything up. The pan holds the number 44, and the smallest weight is the part of 44 that has the lowest value. Now picture a program that must answer this question ten million times. It could try the weights 1, 2, 4, ... in turn until one is on the pan. That works, but it is a loop with up to 60 steps for each number. There is a single expression, `x & -x`, that gives the answer in one step.

The lowest set bit of a number is the smallest weight on its pan, the rightmost `1` in its binary form. Many problems hide a question about it: the largest power of two that divides a number, how many times a number can be halved, or where a Fenwick tree should jump next. This article shows the one-line expression, why it works, how it relates to the builtin `ctz`, and two problems where it does real work. It builds on the binary and two's-complement picture of [[BITS-01]], so read that first if `-x` in binary is new to you.

### The picture: a ruler

> [!picture] A ruler with taller ticks at the even marks
> Look at a ruler marked 1 to 16. The tick at 8 is the tallest in the middle of the ruler. The ticks at 4 and 12 are shorter, those at 2, 6, 10 and 14 are shorter again, and the odd marks have the shortest ticks. The height of the tick at `x` is the number of zeros at the end of `x` in binary. The width of the stretch that tick "owns" is the lowest set bit.
>
> | On the ruler | In the program |
> |---|---|
> | mark number `x` | the integer `x` |
> | tick height at `x` | trailing zeros of `x`, written `ctz(x)` |
> | length that the tick owns | `x & -x`, the value of the lowest set bit |
> | odd marks, the shortest ticks | `x & -x = 1` because `x` ends in a 1 |
> | the tallest tick below 17, at 16 | `x & -x = 16` for a power of two, which is its own lowest bit |
> | no tick at the zero mark | `0 & -0 = 0`, nothing to isolate |

![A ruler with sixteen ticks. The ticks at the odd marks are the shortest, the ticks at 2, 6, 10 and 14 are taller, the ticks at 4 and 12 taller again, the tick at 8 is taller and the tick at 16 is the tallest. The ticks at 8 and 12 are highlighted with the notes that 12 is 1100 with two zeros at the end and 8 is 1000 with three.](img/ruler.svg)

The trace below lists every mark from 1 to 16 with its binary form, its lowest set bit and its tick height.

{{trace: BITS-02/ruler.trace.md}}

Read the third column against the second. The binary form of 12 is `01100`, and `12 & -12 = 4` is the value of the rightmost `1`. The fourth column is how many zeros stand to its right: 2, and `2² = 4`. The two columns always say the same thing in two different ways.

### The idea in plain words

**What to compute.** From the binary form of `x`, keep only the rightmost `1` and turn every other bit to `0`. For `44 = 101100` that gives `000100 = 4`.

**The expression.** `x & -x`.

**Why a negative number helps.** In two's complement, `-x` is `~x + 1`: flip every bit, then add one. Take `x = 44 = 101100`. Flipping gives `010011`. Adding 1 gives `010100`. The trailing zeros of `x` became ones when flipped, and adding 1 turned that whole run back to zeros and carried into the place of the lowest `1`, so that place is `1` again in `-x`. Above that place, `-x` is the exact opposite of `x`. Now `x & -x` keeps only the places where both are `1`. Below the lowest set bit both are `0`. At the lowest set bit both are `1`. Above it, they are opposites, so the `&` is `0`. Only one place survives: the lowest set bit.

**Reading the number off.** The result is the value `2^k` of the lowest set bit. If you want the index `k`, use `__builtin_ctzll(x)` (the number of trailing zeros). For a power of two `p`, the index is `k = log2(p)`.

**Why use an unsigned word?** In an eight-bit picture, the pattern 10000000 has just one bit set. Its unsigned value is 128. As a signed eight-bit value it means −128, whose positive partner would need more range. On a 64-bit signed word the same trap appears at `LLONG_MIN`. The helper uses `unsigned long long`, so `0ULL - x` wraps modulo the word size. The top bit is safe too.

### A tiny example by hand

Take `x = 12`.

1. Binary form: `01100`.
2. Flip every bit: `10011`.
3. Add one: `10100`. This is `-12` in five bits (`32 - 12 = 20 = 10100`).
4. `01100 & 10100 = 00100`, which is 4.

So the lowest set bit of 12 is 4, and it sits at index 2. Now try `x = 40 = 101000`. Flip: `010111`. Add one: `011000`. Then `101000 & 011000 = 001000 = 8`. The index is 3. A second look at the picture: 40 = 8 · 5, so the largest power of two that divides 40 is 8. That is no accident.

**The link to division.** The lowest set bit of `x` equals the largest power of two that divides `x`. If `x` ends with `k` zeros, then `x = 2^k · m` for an odd `m`, and `2^k` divides `x` while `2^(k+1)` does not (the quotient `m` is odd). Whenever a problem mentions "the largest power of two dividing", "how many times can this number be halved" or "the highest power of 2 that is a divisor", reach for `x & -x` or `ctz`.

### The precise version

The code below is the whole idea. The first function returns the value of the lowest set bit and the second returns its index.

{{code: BITS-02/snippets.cpp region=lowbit}}

Rules to remember:

1. For `x != 0`, `lowBit(x)` is a power of two that divides `x`, and `x / lowBit(x)` is odd.
2. `lowBit(x)` has exactly one bit set, at the index `ctz(x)`.
3. `x - lowBit(x)` is `x` with its lowest set bit removed (the same as `x & (x - 1)`; see [[BITS-02.03]]).
4. `lowBit(0) = 0`, but `ctz(0)` is undefined for the builtin. Test for zero before you call it.

### Why it works

**In one breath.** Negating flips everything above the lowest `1` and keeps the lowest `1` and the zeros below it, so a bitwise `&` of the two numbers can only keep that single place.

**The full argument.** Let `x != 0` have `k` zeros at the end, so `x = A · 2^(k+1) + 2^k`, where `A ≥ 0` stands for all the bits above the lowest `1`.

*Step 1: write down `-x`.* In two's complement, `-x = ~x + 1`. The complement of `x` is `(~A) · 2^(k+1) + (2^k - 1)`: the bits above flip, the lowest `1` becomes `0`, and each trailing zero becomes `1`. Add 1 to this. The `k` trailing ones plus one carry over to `2^k`, so the sum equals `(~A) · 2^(k+1) + 2^k`.

*Step 2: compare place by place.* Below index `k`, both `x` and `-x` have zeros. At index `k`, both have `1`. At each index above `k`, the bits of `x` and `-x` are the bit of `A` and its flip, so exactly one of the two is `1`.

*Step 3: take the `&`.* The result has a `1` at the places where both numbers have a `1`. That is the place `k` only. So `x & -x = 2^k`.

**Check on the tiny example.** For `x = 12`, `k = 2` and `A = 1`. The number `-12` has the high part `~A = ...11110`, `2^k = 100`, and the pattern `10100` in five bits. The `&` with `01100` is `00100 = 4 = 2^2`.

### What it costs

One negation and one `&`: a single machine instruction on most CPUs (the instruction is called `BLSI` on newer x86 chips, but the compiler picks the best form on its own). `ctz` is also a single instruction (`TZCNT` or `BSF`). Both are constant time. They remove the 60-step loop that a bit-by-bit search would need.

### Example problem E1: the relay chain

> **Problem.** The houses of a long street are numbered `1` to `n`. A message is handed to house `i`. Each house that holds the message passes it on to house `i + (the value of the lowest set bit of i)`, as long as that number is at most `n`. Otherwise the message stops there. For `q` queries `(i, n)` print how many houses receive the message (the starting house counts) and the number of the last one.
>
> Limits: `1 <= q <= 2 · 10^5`, `1 <= i <= n <= 10^18`.
>
> Sample input: `3` then `5 13`, `1 16` and `12 12`. Sample output: `3 8`, `5 16` and `1 12`.

The trace under "The picture" shows the shape. The chain for 5 in a street of 13 houses is 5, 6, 8. The next jump from 8 lands on 16, which is past the end.

**Plan.**
1. **Jump.** Add `lowBit(i)` to `i`.
2. **Count.** Add one to the counter for each house visited, and remember it as the last one.
3. **Stop.** When the next house exceeds `n`.

How long can the chain be? Each jump adds the lowest set bit, which carries upwards: the lowest `1` and the run of `1`s directly above it turn into zeros, and the next `0` becomes `1`. The new number has at least one more trailing zero than the old one. Since `n ≤ 10^18 < 2^60`, the lowest set bit doubles at least once per step and cannot pass `2^60`, so a chain has at most about 60 houses. That is why this is fast even for `10^18`.

{{code: BITS-02/chain.teach.cpp region=solve}}

The program was compared with a brute-force program that uses a different formula for the same jump: `(i | (i - 1)) + 1`, which fills the trailing zeros with ones and then carries. The 1,000 random inputs have 1 to 5 queries each, with `n` up to 40, up to 100,000 or up to about `10^18`, and the starting house either random, the first house, or the last one. The hand-made inputs include a street of one house, houses that are powers of two such as `2^59`, the pair `(999999999999999999, 10^18)` and queries where the first jump already leaves the street.

**Cost.** `O(log n)` per query, and about 60 steps in the worst case.

**Contest version.** The loop header does the jump.

{{code: BITS-02/chain.contest.cpp region=snippet}}

The measured chain lengths below come from running the jump from every start in a street of `n` houses. The longest chain is close to `log2(n)`, and the average is about half of it.

{{code: BITS-02/chain.run.md}}

### Example problem E2: the halving game

> **Problem.** There are `n` positive integers. A move picks one even number and halves it. The game ends when all the numbers are odd. Print the total number of moves that can be made, and the largest power of two that divides any one of the numbers.
>
> Limits: `1 <= n <= 2 · 10^5`, `1 <= a_i <= 10^18`.
>
> Sample input: `3` then `12 40 7`. Sample output: `5 8`.

**Plan.**
1. **Moves for one number.** A number with `k` zeros at the end can be halved exactly `k` times: each halving removes one trailing zero, and when none are left the number is odd. So the moves for `a` are `ctz(a)`.
2. **Total.** The order of the moves does not matter, so the answer is the sum of `ctz(a_i)`.
3. **Largest power of two.** For each number it is `a & -a`. Take the maximum.

For `12 = 1100` we get 2 moves, for `40 = 101000` we get 3 and for `7` we get none, 5 in total. The largest of the lowest bits is `8` from 40.

{{code: BITS-02/halvings.teach.cpp region=solve}}

The program was compared with a brute-force program that really halves each number in a loop and doubles a power-of-two counter each time. The 1,000 random inputs have 1 to 7 numbers that are small, built as odd numbers times a power of two (up to `2^59`), or random up to `10^18`. The hand-made inputs include a single 1, `2^59`, a group of only odd numbers, `(10^18, 10^18 - 1)` and the two numbers `2^58, 2^59`.

**Cost.** `O(n)`, with one machine instruction per number.

**Contest version.** The `<bit>` header function `std::countr_zero` has the same meaning as the builtin, and the largest power of two is `1 << zeros`.

{{code: BITS-02/halvings.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] The ruler is a picture, not a proof
> The ruler explains why a tick height and a lowest bit go together. It does not tell you about signs, zero, or types, and it hides that the chain jump moves to a mark that is taller.
>
> | The ruler says | The program must also know |
> |---|---|
> | every mark has a tick | `0` has no lowest set bit: `x & -x = 0`, and `ctz(0)` is undefined |
> | marks are positive | negative numbers have a lowest set bit too: `-8 & 8 = 8`, but do not do bit tricks on negative values without need |
> | tick height counts zeros | for the number `x` itself, `x & -x` is a value, not a count: `12 & -12 = 4`, not 2 |
> | the ruler stops at 16 | a 64-bit number has 64 places, but a `long long` has only 63 value bits and the sign bit; use unsigned for the top bit |

### Mistakes and misconceptions

> [!watch] `x & -x` is a value, not an index
> `12 & -12` is 4, the value of the bit, and not 2, its position. To get the position use `__builtin_ctzll(x)`, or `std::countr_zero(x)`. Mixing them is the most common slip, because both answers "describe the lowest bit".

> [!watch] Never call `ctz` on zero
> `__builtin_ctz(0)` and `__builtin_ctzll(0)` have undefined behaviour. The compiler may return garbage or assume the case never occurs. Test `x != 0` first. The C++20 function `std::countr_zero` is safe: it returns the width of the type for 0.

> [!watch] Use the right width
> `__builtin_ctz` takes a 32-bit `unsigned int`. If you pass a `long long` it is cut down to 32 bits and you get the answer for the low half only. A value like `2^40` then looks like 0. Use the `ll` versions for 64-bit numbers.

> [!watch] `-x` on an unsigned type is fine
> Keep the subtraction unsigned. For a 64-bit mask x, `x & (0ULL - x)` isolates the lowest one, including the case where only bit 63 is set. Casting that word to a signed type before negation reintroduces the very overflow we want to avoid.

> [!watch] Do not read the jump as "add 1 to the index"
> In `i += i & -i`, the lowest bit moves to a strictly higher place, but not necessarily to the next one. From 7 (`111`) the jump to 8 skips three places at once. The chain length is bounded by the number of bits, not by the size of the street.

> [!watch] The largest power of two dividing `x` is not `x`'s highest bit
> The lowest set bit and the highest set bit are different things. For `x = 12`, the lowest set bit is 4 and the highest is 8. The word "largest" in "largest power of two that divides `x`" refers to the divisors of `x`, and among those the largest is the lowest set bit.

> [!watch] The jump from 0 never ends
> `0 & -0` is 0, so `i += i & -i` stays at 0 for ever. A loop that begins with `i = 0` hangs without printing anything. Number the houses from 1. If your data begins at 0, add 1 before the first jump.

### Check yourself

**1. Evaluate by hand.** What is `x & -x` for `x = 96`?

<details class="answer">
<summary>Show answer</summary>

`96 = 1100000` in binary. There are five zeros at the end and the lowest `1` is at index 5, so `x & -x = 2^5 = 32`.

Check by division: `96 = 32 · 3`, and 3 is odd.

</details>

**2. Spot the type error.** A solution reads `x` as a `long long` and writes `int k = __builtin_ctz(x);`. For `x = 2^40` the program prints 0 although the right answer is 40. Why?

<details class="answer">
<summary>Show answer</summary>

`__builtin_ctz` takes a 32-bit `unsigned int`. The call silently cuts `2^40` down to its low 32 bits, which is 0. The result for 0 is undefined, and in practice you see 0 or 32. Use `__builtin_ctzll(x)`, which takes 64 bits, or `std::countr_zero` on an unsigned 64-bit value.

</details>

**3. Count the jumps.** In a street with `n = 20`, how many houses receive the message that starts at house 1? Which is the last?

<details class="answer">
<summary>Show answer</summary>

The chain is `1 -> 2 -> 4 -> 8 -> 16`, and the next jump goes to 32, which is above 20. So 5 houses receive it and the last one is 16.

Notice that starting from 1 the chain is the powers of two, because the lowest bit of a power of two is the number itself, so each jump doubles it.

</details>

**4. Predict.** What are `x & -x` for `x = 7`, `x = 8` and `x = 9`? What does the answer say about the parity of `x`?

<details class="answer">
<summary>Show answer</summary>

`7 & -7 = 1`, `8 & -8 = 8`, `9 & -9 = 1`. For odd `x` the answer is always 1, because the lowest bit of an odd number is at index 0. For even `x` the answer is at least 2. So `(x & -x) == 1` is a test for oddness, although `x & 1` is the cheaper way to write it.

</details>

**5. Find the flaw.** A student wants the position of the lowest set bit of 12, and writes `cout << (x & -x);`. The program prints 4 where the expected answer is 2. What went wrong, and what is the fix?

<details class="answer">
<summary>Show answer</summary>

The expression gives the value of the lowest set bit, `2^2 = 4`, and not its position. The position is the number of trailing zeros: write `__builtin_ctzll(x)` or `std::countr_zero(x)`, which print 2.

If only the value is needed, for example as the size of a Fenwick block, the original expression is right.

</details>

**6. Design.** You have `10^7` numbers, each up to `10^18`, and want the sum of all their lowest set bits. How would you write it, and what does it cost?

<details class="answer">
<summary>Show answer</summary>

Loop through the numbers and add `x & -x` to a total. The cost is `O(n)`, a few instructions per number.

Watch the size of the total. A single lowest bit can be as large as `2^59`, and `10^7` of them can reach about `5.8 · 10^24`, which does not fit in 64 bits, signed or unsigned. Either use `__int128` for the sum, or reduce modulo some number if the problem asks for that.

</details>

### Variants and extensions

- **Fenwick trees.** The jump `i += i & -i` moves up to the next node that covers position `i`, and `i -= i & -i` strips one block when summing a prefix. Both are exactly the chain above, and both finish in `O(log n)` steps. The Fenwick tree is built on this idea and is taught in [[DS-07]].
- **Isolating the highest bit.** For unsigned x, C++20 offers `std::bit_floor(x)`. It returns zero for zero. For a nonzero 64-bit word the equivalent index calculation is `1ULL << (63 - __builtin_clzll(x))`.
- **The lowest zero bit.** `~x & (x + 1)` isolates the lowest `0`. Adding 1 to `x` flips the trailing ones to zeros and the lowest zero to one.
- **Odd part and even part.** `x / (x & -x)` is the odd part of `x`. The pair (odd part, power of two) is a standard way to write every positive integer.
- **Sets as masks.** If a mask stands for a set, `x & -x` is "the smallest element of the set" as a one-element mask. Many subset loops use it to peel off one element at a time ([[BITS-02.03]]).

### What to practise next

- Read the next two sections of this article, which build on the same `x & (x - 1)` and `ctz` ideas: [[BITS-02.02]] and [[BITS-02.03]].
- Re-write two old solutions that loop over 60 bit positions so that they use `ctz` or `x & -x`, and check that the answers stay the same.
- Find the lowest bit of random numbers by hand until `x & -x` and the binary form agree every time.

### Quick recap

- `x & -x` keeps only the lowest set bit of `x`. The result is a value `2^k`, not the index `k`.
- The index is `ctz(x)`; use the 64-bit builtin for 64-bit numbers and never call it on 0.
- The lowest set bit is the largest power of two that divides `x`, and `x` can be halved exactly `ctz(x)` times.
- Why it works: negation flips everything above the lowest `1` and keeps the lowest `1`, so `&` keeps one place.
- The jump `i += i & -i` makes the lowest bit strictly larger each time, so chains are at most about 60 steps long.
