---
id: NT-03.02
title: "Adding under a modulus"
level: L3
hard: false
prereqs: [NT-03.01]
cues: ["adding under a modulus", "sum modulo m", "wrap around after m", "add then subtract m if too big", "running sum modulo", "prefix sums modulo p", "range sum modulo p", "turns forward and backward on a dial", "negative step in C++ remainder", "lazy reduction of a sum", "how many numbers can be added before overflow", "circular position after n moves", "difference of two prefix remainders", "sum of numbers up to 10^18 modulo", "when % is not needed"]
---

> [!story] The ring tram
> The city tram runs round a ring with eight stops, numbered 0 to 7. When the tram leaves stop 7 the next stop is stop 0 again. Tomasz boards at stop 6 and rides five stops. He does not need to count: 6 plus 5 is 11, and 11 is three stops past the end of the line, so he gets off at stop 3. A friend boards at stop 2 and rides 30 stops. She would go round the ring almost four times, but the answer is the same as if she rode 6: stop 0.

Adding on a ring is the simplest modular operation. The result is the sum, wrapped back into range. This article shows the cheap way to do the wrap, why it needs no division, how many numbers you may add before a reduction is truly needed, and how a signed step such as "turn back 7" behaves in C++. These tools handle dials, circular arrays, prefix sums and almost every counting loop that ends with "modulo `10⁹ + 7`".

### The picture: a ring line

> [!picture] Ride forward, wrap at the end
> A ring line with `m` stops numbered `0` to `m - 1`. Riding `k` stops forward from stop `s` takes you to `(s + k) mod m`. If both `s` and `k` are below `m`, the ride is less than two laps, so you wrap at most once. That means a single comparison is enough: if the sum is `m` or more, take away `m`.
>
> | On the ring | In a program |
> |---|---|
> | `m` stops | the modulus `m` |
> | the stop you stand at | a residue `s` in `0..m-1` |
> | riding `k` stops | adding `k` (reduced first if it is large) |
> | passing the end of the line | the sum reaches `m` or more |
> | wrapping to stop 0 | subtracting `m` once |
> | riding backwards `k` stops | adding `m - k`, the same ride the other way round |
> | the number of laps | thrown away |

![Eight stops numbered 0 to 7 in a row with the line closing from stop 7 back to stop 0. Stop 6 is marked start and stop 3 is marked arrive. The note says 6 plus 5 is 11 and 11 minus 8 is 3.](img/ring.svg)

Here is a dial with ten positions that is turned forward and backward. The third column is the repair for a negative remainder.

{{trace: NT-03/dial.trace.md}}

The turn `-3` leaves `-3` in the second column: C++ keeps the sign. The third column adds `10` and so lands on `7`, which means "go forward 7" and is the same stop as "go back 3". The turn `-26` becomes `4`, because `-26 = -3 · 10 + 4`.

### The idea in plain words

**Adding two residues.** Both numbers are in `0..m-1`, so their sum is in `0..2m-2`. If the sum is below `m`, it is already a residue. If it is `m` or more, subtract `m` once and it is. No division and no `%` is needed. Form `s = a + b`, and if `s >= m`, replace `s` by `s - m`. In code this is the function `addMod` of the last section. A comparison and a subtraction are cheaper than a division.

**Adding many numbers.** Reduce each input, then add. Two choices exist for the running sum.

1. **Reduce at every step.** For residues in `[0, m-1]`, the largest sum before reduction is `2m-2`. With `m = 1000000007` that is 2,000,000,012, which fits a signed 32-bit integer. For larger moduli, check this bound before choosing the type for addition.
2. **Add lazily.** Each residue is below `10⁹ + 7`. A `long long` holds up to `9.2 · 10¹⁸`, so you can add about nine billion residues before overflow. For up to `10⁹` numbers you may keep the plain sum in a `long long` and reduce once at the end. The only requirement is that each term was reduced first.

**Large inputs.** If an input number can be `10¹⁸`, reduce it before adding: `x % MOD`. Adding two raw numbers of `10¹⁸` gives `2 · 10¹⁸`, which still fits, but ten of them overflow.

**Signed steps.** In C++ the remainder `t % m` takes the sign of `t`. For a negative step you get a value in `(-m, 0]`. Two clean repairs:

- **Reduce, then repair the sign.** For a positive modulus use `long long r = t % m;` followed by `if (r < 0) r += m;`. This adds m only when the result is negative. Adding m to an already positive remainder can overflow when m is close to the type limit.
- **Move from a known position.** Let position and r both be in `[0, m)`. If their sum fits in the type, add them and subtract m once if needed. For a large modulus, compare `position >= m - r` first. If true, use `position -= m - r`. Otherwise the sum is below m, so `position += r` is safe.

**Differences of prefix remainders.** To get the remainder of the sum from l through r, subtract `P[l-1]` from `P[r]`. If the result is negative, add p. With p = 7 and prefix remainders 5 and 2 in time order, the difference is −3, so the answer is 4. The actual range sum could be 4, 11 or 18. The remainders alone cannot tell you which.

**Can the sum fit?** Adding two residues gives at most `2m - 2`. For m = 1,000,000,007 this is 2,000,000,012, within a signed 32-bit integer. At m = 1,500,000,000 the worst case is 2,999,999,998. Widen before adding or use the comparison above. Taking a remainder after signed overflow is too late.

### A tiny example by hand

The ring has 8 stops. Tomasz starts at stop 6.

- Ride 5: `6 + 5 = 11 ≥ 8`, so `11 - 8 = 3`.
- Ride 7 more: `3 + 7 = 10 ≥ 8`, so `10 - 8 = 2`.
- Ride backwards 3, which is riding forward `8 - 3 = 5`: `2 + 5 = 7 < 8`, so he stops at 7.

Check with plain numbers: `6 + 5 + 7 - 3 = 15`, and `15 mod 8 = 7`. The same stop.

For the dial in the trace, `m = 10`: the six turns `7, -3, 15, -26, 10, -4` sum to `-1`, and `-1 mod 10 = 9`. The last row of the trace says position 9. The fifth turn, `10`, is a whole lap, so the dial stays on 3.

### The precise version

The loop that carries a dial through a list of turns, with the two helper functions:

{{code: NT-03/dial.teach.cpp region=solve}}

`normalise` handles the sign. `turn` takes the already clean position and the clean turn, and one comparison finishes the job.

For prefix sums with subtraction at the end:

{{code: NT-03/rangemod.teach.cpp region=solve}}

Each `a` is reduced before it is added, and the final subtraction uses `+ MOD` to avoid a negative answer.

### Why it works

**In one breath.** A sum of two residues is at most `2m - 2`, so one subtraction of `m` always brings it back, and the result differs from the true sum only by a multiple of `m`.

**The full argument.** Take residues `a` and `b` with `0 ≤ a, b ≤ m - 1`.

*Claim 1: the corrected sum is the right remainder.* The true sum `a + b` lies in `0..2m - 2`. If it is below `m`, it is its own remainder. If it is `m` or more, then `a + b - m` lies in `0..m - 2`, and differs from `a + b` by exactly `m`, so it is the remainder.

*Claim 2: the cleaned step is in `0..m-1`.* For any integer `t`, the C++ value `r = t % m` satisfies `|r| < m` and `r` has the same sign as `t` (or is 0). If `r ≥ 0` it is already a residue. If `r < 0` then `r + m` lies in `1..m - 1` and differs from `t` by a multiple of `m`.

*Claim 3: lazy addition is safe.* If each of `n` terms is at most `m - 1`, the plain sum is at most `n (m - 1)`. For `m ≈ 10⁹` and `n ≤ 9 · 10⁹` this stays below `9.2 · 10¹⁸`, so no overflow occurs. The remainder of the plain sum equals the sum of the remainders modulo `m`, by [[NT-03.01]].

**Check on the tiny example.** For `a = 6, b = 5, m = 8`: `a + b = 11 ≥ 8`, and `11 - 8 = 3`, the stop on the picture.

### What it costs

One addition, one comparison and one subtraction per number: a few cycles. A loop over `10⁷` numbers runs in a few milliseconds. Lazy summation (one `%` at the end) is faster still, but only a little: a division by a constant is cheap on modern machines.

### Example problem E1: the safe dial

> **Problem.** A dial shows positions `0` to `m - 1` and starts at 0. You are given `n` turns. A positive turn rotates forward, a negative one backward. After each turn the dial shows a position. Print the final position and the number of turns after which the dial shows `0`.
>
> Limits: `1 <= m <= 10^9`, `1 <= n <= 2 · 10^5`, `|t_i| <= 10^18`.
>
> Sample input: `10 6` and `7 -3 15 -26 10 -4`. Sample output: `9 0`.

The positions in the trace are 7, 4, 9, 3, 3, 9: the dial never shows 0, so the count is 0.

**Plan.**
1. **Clean each turn.** Compute `t % m`, and add `m` if it is negative.
2. **Move.** Add to the position, subtract `m` once if the sum reaches `m`.
3. **Count.** After each turn, add 1 to a counter if the position is 0.

{{code: NT-03/dial.teach.cpp region=solve}}

The program was compared with a brute-force program that keeps the exact running sum in 128 bits and takes one remainder per step. The 1,000 random inputs have 1 to 8 turns, a dial of size 1 to 10, 360, `10⁹` or a random value up to `10⁹`, and turns from small signed numbers to values near `±10¹⁸` with occasional whole laps. The hand-made inputs include a dial of size 1 (it always shows 0), the sample, the pair `10¹⁸`, `-10¹⁸`, the turns `-360, 360, -1` on a 360-dial, the turns `-7, -14, -1, 1` on a 7-dial, the turn `-10¹⁸` followed by `-1` and `1`, and five turns of 1 on a dial of size 2.

**Cost.** `O(n)` time, `O(1)` memory.

**Contest version.** One running `position`, two comparisons for the sign and the wrap, no second `%`.

{{code: NT-03/dial.contest.cpp region=snippet}}

### Example problem E2: range sums that overflow

> **Problem.** You are given `n` numbers `a_i` and `q` queries `l r`. For each query print the sum `a_l + ... + a_r` modulo `1 000 000 007`.
>
> Limits: `1 <= n, q <= 2 · 10^5`, `0 <= a_i <= 10^18`.
>
> Sample input: `3 2`, then `1000000007 1000000007 1000000007`, then `1 3` and `2 2`. Sample output: `0` and `0`.

**Plan.**
1. **Prefix remainders.** `P[i] = (P[i-1] + a_i mod MOD) mod MOD`.
2. **Query.** `(P[r] - P[l-1] + MOD) % MOD`.
3. **Output.** One line per query.

{{code: NT-03/rangemod.teach.cpp region=solve}}

An exact prefix sum would reach `2 · 10²³` and overflow. The reduced one stays below `10⁹ + 7`.

The program was compared with a brute-force program that adds the numbers of every range in 128 bits. The 1,000 random inputs have 1 to 8 numbers (small, around `10⁹`, or up to `10¹⁸`) and 1 to 6 random ranges. The hand-made inputs include a single number, three copies of the modulus, a mix of `999999999`, `2`, `1000000006` and `1` with all adjacent and the whole ranges, three copies of `10¹⁸`, and a row of zeros.

**Cost.** `O(n + q)`.

**Contest version.** Use `if` instead of `%` for both the build and the query.

{{code: NT-03/rangemod.contest.cpp region=snippet}}

### Where the picture breaks

- **A ring has stops, not sizes.** The stop number says where you are, not how much you have ridden in total. If a problem asks for the total ridden, you need it separately.
- **Both numbers must already be on the line.** The one-subtraction rule needs `a` and `b` below `m`. A turn of `10¹⁸` must be reduced before it is added.
- **A tram only runs forward.** The picture rides forward. Riding backwards is adding `m - k`, which is subtraction, and the sign rules of C++ make it easy to get wrong.
- **Eight stops is a small ring.** For a modulus of `10⁹` you never walk the ring: you jump. The picture shows what the numbers mean, not how the program moves.

### Mistakes and misconceptions

> [!watch] Reducing a negative number with a single `%`
> `t % m` stays negative when `t` is. If you then use it as an array index or print it, you get `-3` instead of `m - 3`. Always add `m` and reduce again, or fix with an `if`.

> [!watch] Adding without reducing the input first
> Three numbers of `10¹⁸` add up to `3 · 10¹⁸`, and ten overflow `long long`. Reduce every input number first. After that, the lazy sum is safe.

> [!watch] Using `int` for the position
> The sum of two residues below `10⁹` fits in `int`, but the turn `t` may not, and a lazy sum certainly does not. Use `long long` for every quantity that holds a residue or a turn.

> [!watch] Subtracting in the prefix difference without the fix
> `P[r] - P[l-1]` is negative whenever the true sum wrapped past a multiple of `p` between `l-1` and `r`. Add `MOD` (once) before the final `%`.

> [!watch] Counting the starting position
> In the dial problem the dial starts at 0, but the count is of positions **after** a turn. Checking the position before the loop adds a false 1 to the count.

> [!watch] Reducing the whole sum with a single `%` too late
> A lazy sum is only safe if each term was reduced. A term of `10¹⁸` added a few times overflows before the closing `%`.

> [!watch] Mixing the modulus with the size of the array
> It is easy to write `% n` for the ring of `n` stops and `% MOD` for the answer in the same loop. Keep the two moduli apart: name them.

### Check yourself

**1. Predict.**
On a ring of 12 stops you start at stop 9 and ride 7 stops, then 8 stops. Where do you end?

<details class="answer">
<summary>Show answer</summary>

`9 + 7 = 16 ≥ 12`, so `16 - 12 = 4`. Then `4 + 8 = 12 ≥ 12`, so `12 - 12 = 0`. The final stop is 0. Check: `9 + 7 + 8 = 24`, and `24 mod 12 = 0`.

</details>

**2. Find the bug.**
A program computes `position = (position + t) % m` for `t = -3`, `position = 1`, `m = 10`. What does it print?

<details class="answer">
<summary>Show answer</summary>

`1 + (-3) = -2`, and `-2 % 10 = -2` in C++. The program prints `-2` instead of `8`. The fix is `((position + t) % m + m) % m`, or the cleaner `normalise` first.

</details>

**3. Another bug.**
A program adds 500,000 numbers, each up to `10¹⁸`, into one `long long`, and takes `% MOD` at the end. What happens?

<details class="answer">
<summary>Show answer</summary>

It depends on the input. Nine terms of `10¹⁸` fit in a signed 64-bit sum. A tenth takes it to `10¹⁹`, causing undefined behaviour before `%` runs. Add `x % MOD` instead. For `MOD = 1,000,000,007`, each residue is at most `1,000,000,006`, so even `500,000` residues total at most `500,000,003,000,000`. You can safely reduce that sum once at the end.

</details>

**4. Count by hand.**
How many residues `a` in `0..9` make `a + 6` wrap (that is, reach 10 or more) on a ring of 10?

<details class="answer">
<summary>Show answer</summary>

The sum reaches 10 or more when `a ≥ 4`: that is `a = 4, 5, 6, 7, 8, 9`, six values.

</details>

**5. Bound the sum.**
What is the largest value of `a + b` for two residues modulo `998244353`, and does it fit in a 32-bit `int`?

<details class="answer">
<summary>Show answer</summary>

`2 · 998244352 = 1,996,488,704`, which is below `2,147,483,647`. It fits in a signed 32-bit `int`.

</details>

**6. Which turn is it?**
A dial of size 100 receives the turns `-100`, `250` and `-1`. What is the final position?

<details class="answer">
<summary>Show answer</summary>

The turns reduce to `0`, `50` and `99`. Position: `0`, then `50`, then `50 + 99 = 149 ≥ 100`, so `49`. Check: `-100 + 250 - 1 = 149`, and `149 mod 100 = 49`.

</details>

### Variants and extensions

- **Circular arrays.** Moving `k` places in an array of length `n` is adding `k` modulo `n`. The same code works with `m = n`.
- **Prefix sums modulo** `m` **with equal remainders.** Counting how often a prefix remainder repeats is a classic in [[DS-05]].
- **Sums of squares or cubes.** Use the same lazy or eager pattern: each term must be reduced before it is added.
- **Time of day.** Adding minutes to a clock is the ring with `m = 1440`.
- **Running average.** Averages need division, which comes in [[NT-03.06]].

### What to practise next

- **Drill 1:** simulate a dial of size 360 with 20 random turns, and compare with a program that keeps the exact sum.
- **Drill 2:** write `addMod` and `subMod` without any `%`, and test them on all pairs of residues for `m = 7`.
- **Drill 3:** list the `n` up to 1000 for which `1 + 2 + ... + n` leaves remainder 0 modulo 1000, using only a reduced running sum.

### Quick recap

- Adding two residues gives at most `2m - 2`: subtract `m` once if the sum reaches `m`.
- For a negative turn, take `t % m` for positive m. Add m only if the result is negative.
- To delay reduction across k terms, prove that `k · (m - 1)` fits the accumulator. Dividing the accumulator limit by `m - 1` gives the safe count for m greater than one.
- A difference of two remainders can be negative: add the modulus before the last `%`.
- The number of laps is thrown away: the position is all you keep.
- `int` is enough for the sum of two residues below `2³⁰`, but not for turns or lazy sums.
