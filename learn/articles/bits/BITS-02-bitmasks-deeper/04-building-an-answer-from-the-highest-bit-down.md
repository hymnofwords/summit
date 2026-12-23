---
id: BITS-02.04
title: "Building an answer from the highest bit down"
level: L3
hard: false
prereqs: [BITS-02.01, BITS-02.02]
cues: ["maximise a bitwise AND", "maximum AND of k numbers", "maximum xor with a limit", "greedy over bits from the top", "decide the highest bit first", "candidate mask contains pattern", "(x & cand) == cand", "largest value under a bound by bits", "tight and free prefix", "answer built bit by bit", "bit b is worth more than all lower bits", "check feasibility of a bit pattern", "keep only the numbers that still qualify", "maximum of x xor a for x at most L"]
---

> [!story] The medal table
> Two teams finish a sports day. Team A won one gold medal and nine bronze medals. Team B won no gold at all, but ten silver and ten bronze. Which team is ahead? In a medal table the answer is Team A, and nobody counts the medals. The rule is to look at gold first. Only if the golds are equal does anyone look at silver, and only then at bronze. One gold outweighs any number of lower medals. Binary numbers are compared in the same way. The number `1000` is 8 and `0111` is 7, even though the second has three ones and the first has one. The highest place decides first.

This habit gives a technique for questions of the form "find the largest number with some property". Decide the highest bit first: try to put a `1` there, check whether the property can still be satisfied, and keep the `1` if so. Then go to the next bit. A kept bit is never taken back, because no combination of lower bits can make up for losing it. This article states the method precisely, proves why it is correct, and applies it twice: to the largest bitwise AND of `k` numbers and to the largest xor with a given number under an upper limit.

### The picture: a medal table

> [!picture] Gold first, then silver, then bronze
> A medal table ranks the teams by their gold medals. A tie is broken by silver, and a tie there by bronze. The medal counts are the bits: a higher bit is a more valuable medal.
>
> | In the medal table | In the program |
> |---|---|
> | gold, silver, bronze | bit `b`, then `b - 1`, then `b - 2`, from the top |
> | one gold beats any number of silvers | `2^b` is more than `2^(b-1) + ... + 1 = 2^b - 1` |
> | decide the gold column first | the loop starts at the highest bit and goes down |
> | "can a team still reach this medal count?" | the feasibility test for the current pattern |
> | a column that has been settled stays settled | a bit that was kept is never taken back |

![A medal table with two rows. Team A has one gold, no silver and nine bronze. Team B has no gold, ten silver and ten bronze. Team A is ahead because the highest column decides first. The note says 1000 is bigger than 0111.](img/medals.svg)

The trace below does it for a small question: choose 3 numbers out of 12, 10, 15, 9 and 6 so that their bitwise AND is as large as possible.

{{trace: BITS-02/greedy.trace.md}}

Read it row by row. Bit 3 (value 8): four of the numbers have it, which is at least 3, so the answer keeps the bit and becomes `1000`. Bit 2: the numbers that contain both `1000` and `0100` are 12 and 15, only two, so the bit is not kept. The same happens at bits 1 and 0. The final answer is 8, which is the AND of 12, 10 and 15.

### The idea in plain words

**The method.** Keep a number `answer`, starting at 0. For each bit `b` from the highest down to 0:

1. Form the candidate `answer | (1ULL << b)`.
2. Ask a yes-or-no question: "can the property still be met with every bit of the candidate?"
3. If yes, keep the candidate as the new `answer`. If no, leave the bit at 0.

**What question to ask.** The question depends on the problem. For the largest AND of `k` numbers, it is "do at least `k` of the numbers contain every bit of the candidate?" A number `x` contains the candidate `c` when `(x & c) == c`.

**Why bits can be decided in this order.** Bit `b` is worth `2^b`. All lower bits together are worth at most `2^b - 1`. If the candidate with bit `b` is reachable, then every answer without the bit is smaller than some answer with it. So we should take the bit. If the candidate is not reachable, no answer has the bit, and it must be 0.

**When this works.** Two things must hold. First, the goal is to maximise the number (or to minimise it by choosing `0` whenever possible). Second, the feasibility question about a pattern of bits can be answered without knowing the lower bits yet. For AND, this holds because a number either contains a given pattern or not.

**Shrinking the work.** The test for each bit looks at all numbers. After a bit is kept, only the numbers that contain it can ever matter, so the next rounds can drop the others. The loop then runs over fewer and fewer numbers.

### A tiny example by hand

Numbers `12 = 1100`, `10 = 1010`, `15 = 1111`, `9 = 1001`, `6 = 0110`; choose `k = 3`.

- Bit 3: candidate `1000`. Containing it: 12, 10, 15, 9. Four, at least 3. Keep. `answer = 1000`.
- Bit 2: candidate `1100`. Containing it: 12 and 15. Two, fewer than 3. Skip.
- Bit 1: candidate `1010`. Containing it: 10 and 15. Two. Skip.
- Bit 0: candidate `1001`. Containing it: 15 and 9. Two. Skip.

The result is `1000 = 8`. Three numbers that have it: 12, 10, 15 (or 9). Their AND is 8 for 12, 10, 15 and `12 & 10 & 9 = 8` too.

### The precise version

The skeleton is a template: it takes the width in bits and a function that answers the feasibility question for a candidate.

{{code: BITS-02/snippets.cpp region=greedy-high}}

Rules to remember:

1. Start from the highest bit that can matter. For values below `2^60` that is bit 59.
2. The feasibility function gets the whole candidate, not only the new bit.
3. A kept bit stays kept. The function must be written so that if a pattern is feasible, every pattern made of a subset of its bits is feasible as well (otherwise the greedy choice is not safe).
4. The time is the number of bits times the cost of one feasibility check.

### Why it works

**In one breath.** A single higher bit is worth more than all the lower bits together, so a choice that gets a higher bit can never be beaten by a choice that gives it up.

**The full argument.** Let `best` be the largest number that satisfies the property (we want to find it), and suppose that the property is "closed downwards": if a pattern `P` of bits is reachable, any pattern made of some of the bits of `P` is reachable too.

*Claim: after processing bit `b`, `answer` equals the bits of `best` at the places `b` and above.* Use induction on the places, from the top.

*Base.* Before the first bit, `answer` is empty, and so are the bits of `best` above the top bit (we start at a bit that is higher than all numbers).

*Step.* Suppose `answer` equals `best` on the places above `b`. If `best` has bit `b` set, then `best` itself contains the pattern `answer | (1ULL << b)`, so the candidate is feasible, and the loop keeps it. If `best` has the bit clear, we have to show that the candidate is not feasible. Suppose it were: some number `y` reaches the pattern `answer | (1ULL << b)`. Then `y` agrees with `best` on the places above `b` and has a `1` at `b`, where `best` has `0`. So `y > best`, which contradicts that `best` is the maximum. So the candidate is rejected and the bit stays 0.

After the last bit, `answer` equals `best`.

**Check on the tiny example.** The best AND is 8 and the loop produced `1000`. If we had asked for bit 2 first, the pattern `0100` is contained in 12, 15 and 6, three numbers, and would have been accepted, but the ANDs of those three give `0100`, which is smaller than 8. This is the reason to go from the top: the lower candidates would pass but be worth less.

### What it costs

For `n` numbers and `B` bits, each round scans the numbers: `O(n · B)`. With `n = 2 · 10^5` and `B = 60` that is `1.2 · 10^7` steps, a few milliseconds. If a feasibility check is more costly, the total is `B` times that cost.

### Example problem E1: the biggest AND of k numbers

> **Problem.** Choose exactly `k` of `n` numbers so that the bitwise AND of the chosen numbers is as large as possible. Print that largest AND.
>
> Limits: `1 <= k <= n <= 2 · 10^5`, `0 <= a_i < 2^60`.
>
> Sample input: `5 3` then `12 10 15 9 6`. Sample output: `8`.

**Plan.**
1. **Greedy from the top.** For `b` from 59 down to 0, form `candidate = answer | (1LL << b)`.
2. **Feasibility.** Count the numbers `x` with `(x & candidate) == candidate`. If the count is at least `k`, the candidate is reachable: choose any `k` of those numbers and their AND contains the whole candidate.
3. **Keep or skip.** Keep the bit when the count is at least `k`.

The count being at least `k` is the whole condition: if `k` numbers contain the pattern, the AND of those `k` numbers contains it as well, and its value is at least the candidate. The loop finds the largest pattern for which this holds, so its result is the answer.

{{code: BITS-02/andk.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every subset of `k` numbers for small `n`. The 1,000 random inputs have 1 to 9 numbers and a random `k`. The numbers are below 16, below 1,024 or random below `2^60`, and in the last case many of them share a few high bits. The hand-made inputs include one number 0, one number `2^60 - 1`, the sample for `k = 2` from `5 3 6`, `k = n` with four numbers (the AND of all), `k = 1` with powers of two (the answer is the largest number) and a mix of high and low values.

**Cost.** `O(60 · n)` time and `O(n)` memory.

**Contest version.** After a bit is kept, only the numbers that contain it matter. Remove the others from the list, so that later rounds are shorter. In each round, count the numbers that have the single new bit, because every number still in the list already contains the whole `answer`.

{{code: BITS-02/andk.contest.cpp region=snippet}}

### Example problem E2: the best xor under a limit

> **Problem.** For each query `(a, L)` find the largest value of `x xor a` over all integers `x` with `0 <= x <= L`.
>
> Limits: `1 <= q <= 2 · 10^5`, `0 <= a, L <= 10^18`.
>
> Sample input: `3` then `9 5`, `6 0` and `2 100`. Sample output: `13`, `6` and `102`.

For `(9, 5)`: the allowed `x` are 0 to 5, and `x xor 9` is 9, 8, 11, 10, 13, 12. The largest is 13, from `x = 4`. For `(6, 0)` only `x = 0` is allowed. For `(2, 100)` the best is `x = 100`, which gives `100 xor 2 = 102`.

The loop over all `x` is far too slow when `L` is `10^18`, so build the best `x` from the top bit. The question is no longer about counting. It is about the limit `L`.

**Plan.**
1. **Tight and free.** While the bits chosen so far of `x` are equal to the top bits of `L`, `x` is *tight*: it must not go above `L`. As soon as `x` has a `0` in a place where `L` has a `1`, `x` is *free*: it is below `L` for good, and every later bit may be chosen freely.
2. **A free bit.** Pick the bit of `x` that makes `x xor a` have a `1` there: the opposite of the bit of `a`.
3. **A tight bit.** If the wish is `1` and `L` has a `1` at that place, take it and stay tight. If the wish is `1` but `L` has a `0`, `x` must have `0` there (anything else would pass `L`). If the wish is `0` and `L` has `1`, put `0` and become free. If the wish is `0` and `L` has `0`, put `0` and stay tight.

This is the same top-down idea. Each bit is settled in turn, and it is settled in the direction that gives the biggest `x xor a`, as long as the limit allows.

{{code: BITS-02/xorlimit.teach.cpp region=solve}}

Walk the sample `(a, L) = (9, 5)`, that is `a = 1001`, `L = 0101`. At bit 3, the wish is `0` (since `a` has a `1`), `L` has `0`: put 0, still tight. At bit 2, the wish is `1`, `L` has `1`: take it, `x = 100`. At bit 1, the wish is `1`, but `L` has `0`: `x` must have `0`. At bit 0, the wish is `0`, `L` has `1`: put `0` and become free. The result is `x = 4` and `x xor 9 = 13`.

The program was compared with a brute-force program that tries every `x` from 0 to `L` for small `L`. The 1,000 random inputs have 1 to 5 queries each, with `L` below 40, below 2,000 or below 100,000, and `a` either small or up to `10^18`. The hand-made inputs include `L = 0` for three values of `a`, `L = 1` with `a = 0, 1, 2`, the queries `(5, 6)`, `(0, 7)` and `(7, 7)`, large values of `a` with `L` of 1,000, 524,288 and 65,535, and two mid-size queries with `L` near 100,000.

**Cost.** `O(61)` per query.

**Contest version.** There are only about 62 candidates for the best `x`. Either `x = L`, or `x` agrees with `L` above some bit `i` where `L` has a `1` and `x` has a `0`, and the bits below `i` are free and chosen as the opposite of those of `a`. Try each and take the largest.

{{code: BITS-02/xorlimit.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] A medal table has a fixed set of columns
> A medal table is a good picture of "the highest place decides first". It leaves out the part where the greedy choice needs a test, and it hides the case where the choices depend on each other.
>
> | The medal table says | The program must also know |
> |---|---|
> | the best team is the one with the most gold | the "best" number is only found if "can this pattern still be reached?" can be answered correctly |
> | every column is independent | bits of a candidate must all be present in the same chosen numbers; the feasibility test looks at the whole pattern |
> | medals are never lost | the greedy only works when a pattern that is reachable stays reachable when bits are removed |
> | three columns | the loop must start above the highest bit that can matter, or the answer misses its top bit |

### Mistakes and misconceptions

> [!watch] Testing only the new bit
> The candidate must include all the bits kept so far: `answer | (1ULL << b)`. If you test only `1 << b`, the chosen numbers may not agree with the earlier decisions, and the answer can be larger than possible.

> [!watch] The count must be at least `k`, not exactly `k`
> The test is `count >= k`. With more than `k` numbers containing the pattern you may pick any `k` of them, and their AND still contains it.

> [!watch] Starting from too low a bit
> If the numbers go up to `2^60`, the loop must start at bit 59. If it starts at bit 30 the answer misses all the high bits. Use the right bound from the limits.

> [!watch] A 32-bit constant
> A 60-bit candidate needs a wide left operand. In `1 << b` the left operand is int. With a 32-bit int, bit 31 is the sign bit and shifts of 32 or more are undefined. For these candidates use `1ULL << b` and keep the answer unsigned.

> [!watch] Mixing up the two phases of the limit problem
> When `x` is tight, a bit of `x` may be 1 only where `L` has a 1. When `x` is free, there is no limit. Forgetting that a free `x` gets the opposite bit of `a` at every place gives an answer that is too small.

> [!watch] The greedy does not work for every goal
> Taking the highest bit first is right when the goal is "the biggest number" and a pattern that can be reached remains reachable when bits are removed. For a goal such as "the smallest sum of the chosen numbers" the top bit does not settle anything on its own, and another method is needed.

> [!watch] Set the counter back to 0 for each bit
> For 6, 5, 3 and `k = 2` the largest AND is 4. If the counter is declared outside the loop over the bits, the matches of the top bit are still in it when the next bits are tested. Every bit is then kept, and the program prints 7. Declare the counter inside the loop.

### Check yourself

**1. Run the method by hand.** Numbers `6 = 110`, `5 = 101`, `3 = 011`; choose `k = 2`. What is the largest AND?

<details class="answer">
<summary>Show answer</summary>

Bit 2: candidate `100`; numbers containing it: 6 and 5, two, enough. Keep: `answer = 100`. Bit 1: candidate `110`; numbers containing it: only 6. One, not enough. Skip. Bit 0: candidate `101`; numbers containing it: only 5. Skip. The answer is `100 = 4`, the AND of 6 and 5.

</details>

**2. Spot the bug.** A solution counts, at each bit, the numbers that have that single bit, and keeps the bit when the count is at least `k`. It never drops numbers and never tests the whole pattern. On the input `3 2` with the numbers `7 5 3`, it prints 7. What is the true answer, and what went wrong?

<details class="answer">
<summary>Show answer</summary>

The pairs give `7 & 5 = 5`, `7 & 3 = 3` and `5 & 3 = 1`, so the true answer is 5.

The buggy program finds that bit 2 is in two numbers (7 and 5), bit 1 is in two numbers (7 and 3) and bit 0 is in all three, so it keeps all three bits and prints 7. But the two numbers that have bit 2 are not the two numbers that have bit 1. The test must look at the whole pattern: `(x & (answer | bit)) == (answer | bit)`. With it, bit 1 is tested as `110`, which only 7 contains, and it is rejected.

</details>

**3. Count the candidates.** In the best-xor-under-a-limit problem, how many positions of `L` do you need to look at when `L = 100 = 1100100`?

<details class="answer">
<summary>Show answer</summary>

The ones of `L` are at indices 2, 5 and 6, so there are three places where `x` can drop below `L`, plus the case `x = L`. That is four candidates for the best `x`. The method with 61 bits visits all places, but only these four can matter.

</details>

**4. Predict.** For the query `(a, L) = (6, 0)`, what happens in the loop?

<details class="answer">
<summary>Show answer</summary>

`L = 0` has no `1`, so `x` stays tight all the way and every bit of `x` is 0. The result is `0 xor 6 = 6`.

</details>

**5. Find the flaw.** Someone claims: "to get the biggest AND, go from the lowest bit up, since a low bit is easier to satisfy". Give a small example where this fails.

<details class="answer">
<summary>Show answer</summary>

Take `k = 2` and the numbers `1001`, `1000` and `0001`. The best pair is `1001` and `1000`, with the AND `1000 = 8`.

Going from the bottom, bit 0 is contained by two numbers (`1001` and `0001`), so it is kept first. Then bit 3 is tested together with it: the pattern `1001` is contained by one number only, so it is rejected. The program ends with `0001 = 1`, which is much smaller than 8. A low bit that is easy to satisfy can use up the numbers that a high bit needs. The high bit has to be decided first because it is worth more than all the low bits together.

</details>

**6. Design.** For many queries `(L, m)`, find the largest `y` with `0 <= y <= L` and `y & m == 0` (no bit in common with the mask `m`). Does the top-down idea apply?

<details class="answer">
<summary>Show answer</summary>

Yes. Go through the bits from the top, with the same tight and free states as in E2. At a place where `m` has a `1`, `y` must have `0`. Otherwise, take a `1` if that is allowed: when `y` is free always, and when it is tight only if `L` has a `1` there. A `0` placed under a `1` of `L` makes `y` free.

Taking a `1` whenever it is allowed is safe, since later bits can always be set to 0 and the mask condition is met. The cost is 61 steps per query.

</details>

### Variants and extensions

- **Binary search on the answer.** For some problems "can we reach at least `X`?" can be answered for any `X`, and the largest feasible `X` is found by binary search. The bit-by-bit method is a special case that goes through `X` one bit at a time and needs about the same number of questions, but the questions are about patterns instead of thresholds.
- **Minimising instead.** To find the smallest number with a property, go from the top and write `0` whenever it is still possible to satisfy the property.
- **Counting with a limit.** The tight and free states of E2 are the heart of digit dynamic programming, where one counts numbers up to `L` with some property by moving through the digits.
- **Two numbers at once.** Some problems keep a tight flag for two limits at the same time. The idea is the same, with more states.
- **Non-binary digits.** In base 10 the same top-down thinking decides the digits of the largest number that fits a limit. A digit is worth more than all the digits to its right.

### What to practise next

- Continue with [[BITS-02.05]], where xor of a subarray becomes a question about two prefixes.
- Write the best-xor-under-a-limit function and test it against the loop over every `x` for all `a` and `L` below 64.
- Take the biggest-AND problem and change the question to the smallest OR of `k` numbers. Decide which direction to go through the bits.

### Quick recap

- Decide the bits from the top: one high bit outweighs all lower bits together.
- For each bit, try the candidate `answer | (1ULL << b)`, ask whether it is still reachable, and keep it if so. A kept bit is never undone.
- The largest AND of `k` numbers: keep the bit if at least `k` numbers contain the whole candidate pattern.
- The largest xor under a limit: stay tight while `x` equals the prefix of `L`, become free as soon as `x` drops below it.
- Work with 64-bit constants and start at the highest bit allowed by the limits.
