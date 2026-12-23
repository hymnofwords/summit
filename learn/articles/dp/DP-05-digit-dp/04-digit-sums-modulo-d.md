---
id: DP-05.04
title: "Digit sums modulo D"
level: L5
hard: false
prereqs: [DP-05.03]
cues: ["digit sum divisible by d", "sum of digits modulo", "huge upper bound given as a string", "remainder state in digit dp", "count numbers whose digit sum is a multiple", "answer modulo 1e9+7"]
---

> [!story] The lucky draw of sums
> A lottery prints tickets 0 to N. A ticket is **winning** when the sum of its digits leaves remainder r on division by D. Prizes are paid in proportion to the ticket number, so the organiser needs both how many tickets win and the total of their numbers.
>
> N is a number with up to a thousand digits, typed as text. The two answers are printed modulo 10^9 + 7.

A digit sum of an L-digit number can be as large as 9L. That is small, so you could keep the exact sum. But you only care about it modulo D. A state with the remainder is smaller, and it can hold one extra idea: how to total the values too.

### The picture: a clock face

> [!picture] A counter that wraps around
> A turnstile counts visitors, but its face shows only D positions. After D − 1 it returns to 0. You cannot tell how many times it wrapped, and you do not need to.
>
> | At the turnstile | In the program |
> |---|---|
> | a position on the face | the remainder `rem` of the digit sum |
> | a digit d arriving | turning the face forward by d |
> | the hidden number of full turns | forgotten |
> | the winning position | remainder r |

**Where the picture breaks.** A turnstile shows one position at a time. The program keeps all D positions together, each with its own tally of prefixes. It also carries the sum of the values, which the face cannot show.

### The idea in plain words

Two beginnings whose digit sums leave the same remainder can be finished in the same ways. So keep the remainder only. For each remainder, store how many finishes work and the total of those finishes. When a digit goes in front, its worth depends on its place, and every finish gains that worth once.

![Three boxes, one per remainder, with arrows showing how a digit 4 moves each box.](img/04.svg)

### A tiny example by hand

Take N = 25, D = 3 and r = 0. Predict before reading on: what is the total of the winning numbers?

Split by the tens digit. Each row lists the units that complete a remainder of 0.

{{trace: DP-05/04.trace.md}}

The three rows sum to 108, and both programs agree. The second table is the reusable part, taken from a limit of 99999. For two free positions left (position 3), it says how many suffixes reach remainder 0 from each starting remainder, and the total of those suffixes.

> [!pause] Recap: remainder, count and sum of suffixes
> Which of the three tens rows uses a tight units range?

<details class="answer">
<summary>Answer</summary>

The row with tens 2, because its units may only go to 5.

</details>

### The precise version

A **state** is (`pos`, `rem`, `tight`). Its value is a pair (count, total) over all allowed suffixes from `pos` that make the final remainder r. The total is the sum of the **suffix values**, read as numbers with `L − pos` digits.

Placing digit d at `pos` puts it `L − 1 − pos` places from the right, so it is worth $d \cdot 10^{L-1-pos}$ to every number in the branch. If the branch has count c and total t:

$$\text{count} = \sum_d c_d, \qquad \text{total} = \sum_d \big(t_d + d \cdot 10^{L-1-pos} \cdot c_d\big).$$

In words: add up the counts. Each branch's totals carry over, and every member of the branch also gets the value of the new digit.

{{code: DP-05/residue.hpp region=memo}}

The base case: with no digits left, one suffix of value 0 exists, and it counts if `rem = r`. Note that `power` is built modulo MOD, and every product is reduced before the next one.

**Why the factor** `rest.count` **is there.** A new digit stands in front of every completion. A branch with 9 completions gets the digit's place value 9 times. The slip table in [[DP-05.01]] shows that adding it once gives 68 instead of 108.

### The forward version

The memo works backwards from the end. You can also walk left to right and keep the free prefixes only. There is exactly one tight prefix at any time, so it needs no array.

For each new digit, a free prefix with remainder q and value v becomes remainder `(q + d) mod D` and value `10v + d`. For a group of prefixes: the new total is `10 × total + d × count`. The tight prefix may also drop below its limit digit and join the free group.

{{code: DP-05/residue.hpp region=forward}}

**The forward walk on N = 25, D = 3.** The first digit is 2. The free group starts with the digits 0 and 1 dropped below it: the value 0 has remainder 0, and the value 1 has remainder 1. The tight prefix is 2. At the second digit, every free value is extended by ten digits. Value 0 becomes 0 to 9, and value 1 becomes 10 to 19. The tight 2 drops to 20 to 24 and keeps 25 for itself. Among these 26 numbers, remainder 0 keeps exactly the nine listed in the table above, and their total is 108.

This uses two arrays of size D and no recursion. It is often the better choice when the answer is a sum.

### Why it works

> [!why] The remainder is the only memory
> Every future decision depends on the sum only through its remainder. Prefixes with equal remainder are interchangeable.

**What is being proved.** A digit sum's remainder after adding digits depends only on the remainder before.

**Steps.** Write the prefix sum as $S = qD + \rho$ with $0 \le \rho < D$. After adding the suffix sum T, the total is $qD + \rho + T$, which leaves the same remainder as $\rho + T$. So the set of winning suffixes depends on $\rho$ alone, not on q. That is why the state may forget everything except ρ.

**The totals.** A number built from prefix value P and a suffix of value s has value $P \cdot 10^{m} + s$, with m suffix digits. Summed over completions, that is $P \cdot 10^m \cdot c + t$. The recursion adds digits one at a time, which builds this expression term by term.

**Check.** The hand table gave 18 + 45 + 45 = 108 for N = 25 and D = 3.

### What it costs

The work is L × D × 10 for the memo version, or L × D × 10 for the forward one too. With L = 1000 and D = 100 that is 10^6, very fast. Memory is L × D pairs for the memo, which for 1000 × 100 is 1.6 MB, and 2D pairs forward.

The recursion depth is L, so 1000 nested calls. That is safe on the judges. The forward version avoids the question entirely.

Exact values would be astronomically large, so all sums are modulo 10^9 + 7. Note that the **remainder r** of the digit sum and the **answer modulo MOD** are two different reductions. Do not mix them.

### Example problem E1 · Both kinds of divisibility

A shop code is a number from 0 to N, with N ≤ 10^18. It is **stamped** when the number itself is divisible by m and its digit sum is divisible by D. Count the stamped codes, with m, D ≤ 100.

**Read the clue.** Two remainders at once, one of the value and one of the digit sum.

**The value remainder.** Appending digit d to a prefix with value v turns its remainder `v mod m` into `(10v + d) mod m`. It needs only the old remainder, just like the digit sum.

**State.** (`pos`, `value mod m`, `sum mod D`, `tight`). Its size is 19 × 100 × 100, about 190,000 free states, times 10 digits. That is about 2 × 10^6 operations.

**Transition.** `next_value = (value * 10 + d) % m` and `next_sum = (sum + d) % D`. At the end, count the number if both remainders are 0.

**Check by hand.** For N = 30, m = 3, D = 3: divisible by 3 forces the digit sum divisible by 3 too, so the answer is the count of multiples of 3 from 0 to 30, which is 11.

**Lesson.** Each independent rule adds one dimension to the state, and the sizes multiply. Check the product before writing code. The practice set has this problem.

### A quick estimate as a check

For large `N` the remainders of the digit sum are spread nearly evenly. So about `N / D` numbers win, and their total is close to `N² / (2D)`. For `N = 10^6` and `D = 7` that means about 142,857 numbers. If your program prints a tenth of it, a digit is missing.

### Where the picture breaks

The clock face hides full turns, which is right only if the question never asks for the exact sum. If a rule says "digit sum at most 50", the remainder forgets too much. Keep the true sum, which has at most 9L + 1 values. If a rule combines the sum with a comparison, such as "sum equals product", ask what really must be remembered.

### Mistakes and misconceptions

> [!watch] Adding the place value only once
> You put a 4 at the hundreds, and the branch below has 7 good endings. Each of these seven numbers contains the 400. So the sum grows by `7 · 400 = 2800`, not by 400. Multiply the place value by the count that the branch returns.

> [!watch] Mixing the two reductions
> `rem` is reduced modulo D and the answers modulo MOD. Using MOD on `rem`, or D on a count, gives nonsense.

> [!watch] Multiplying three large values at once
> `d * power * count` can overflow `long long`. Reduce after the first product, as the code does.

> [!watch] Using the exact sum when only the remainder matters
> It works but makes the table up to 9L + 1 wide. For D = 3 the remainder is much smaller.

> [!watch] A remainder where the sum itself is wanted
> "Digit sum at least 10" for 55 (sum 10) and 1 (sum 1): modulo 9 both have the remainder 1. The state must hold the sum itself. For 18 digits it is at most 162, so the table stays small.

> [!watch] Reading the limit as a number
> `N` has 1,000 digits. `cin >> n` with a `long long` fails, and `n` is the largest value of the type. Read a `string`, and take each digit as `s[i] − '0'`.

> [!watch] Counting 0 when the range starts at 1
> Zero has digit sum 0, so it wins whenever r = 0. Subtract it if the range excludes it.

### Check yourself

**1. Predict.** What does the residue program print for `0 5 0`?

<details class="answer">
<summary>Zero wins</summary>

`1 0`: one winning number, 0, with value 0.

</details>

**2. Work it out.** With D = 9, what is the remainder of 123456?

<details class="answer">
<summary>Nines</summary>

The digit sum is 21, and 21 mod 9 is 3. The number itself also leaves 3 modulo 9.

</details>

**3. Explain it back.** Why does the digit sum modulo D need no history?

<details class="answer">
<summary>Modular closure</summary>

Adding a digit changes the remainder in a way that depends only on the old remainder and the digit.

</details>

**4. Find the bug.** `all.total += rest.total + d * power[len - 1 - pos];` drops the factor. What input shows it?

<details class="answer">
<summary>Any big branch</summary>

N = 25, D = 3, r = 0: it gives 68 instead of 108.

</details>

**5. Compare.** When is the forward version preferable?

<details class="answer">
<summary>Memory and depth</summary>

When L is large. It keeps only two arrays of size D and uses no recursion.

</details>

**6. Design.** How would you count numbers whose value is divisible by m, with no digit sum rule?

<details class="answer">
<summary>Value remainder</summary>

The state is (position, value mod m, tight). The transition is (10q + d) mod m.

</details>

**7. True or false.** "The total of the suffixes depends on the prefix."

<details class="answer">
<summary>Independent</summary>

False. The stored total is of suffix values only. The prefix value is added by the parent as it chooses each digit.

</details>

**Change one thing.** Set D = 1 and r = 0. Predict the two outputs for N = 25, then run. Every number wins, so the count is N + 1 and the total is N(N + 1)/2.
