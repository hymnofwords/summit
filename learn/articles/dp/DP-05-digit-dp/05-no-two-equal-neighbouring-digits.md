---
id: DP-05.05
title: "No two equal neighbouring digits"
level: L5
hard: false
prereqs: [DP-05.04]
cues: ["neighbouring digits must differ", "no repeated adjacent digit", "previous digit as dp state", "k-th number with a digit rule", "find the k-th smallest valid number", "unrank numbers by digits"]
---

> [!story] The safe ticket machine
> A ticket machine avoids printing a digit twice in a row, because a smeared print can merge them. It skips 11, 22, 100 and 1220 and prints the other numbers in order. The operator asks: "what is the 1,000,000,000,000th ticket?"
>
> Counting up one by one would take far too long.

The rule looks at pairs of neighbours, so the past matters only through the **last digit**. That gives a tiny state. The twist is that the question asks for a particular number rather than a count. The same count table answers it.

### The picture: painting a fence

> [!picture] No two planks alike
> A painter colours a fence plank by plank and never gives two neighbours the same colour. To choose the next colour, the painter looks only at the previous plank. The rest of the fence is irrelevant.
>
> | On the fence | In the program |
> |---|---|
> | the previous plank's colour | `prev`, the last digit written |
> | the colours still allowed | every digit except `prev` |
> | planks left to paint | `len`, the digits still to write |
> | the first plank, with no neighbour | `prev = 10`, no digit forbidden |

**Where the picture breaks.** A painter can choose any colour for the first plank. A number cannot begin with 0, so the first digit has its own rule. And planks have no order of preference, while we need the numbers in increasing order.

### The idea in plain words

Count how many ways there are to finish, given the number of digits left and the last digit. To find the k-th number, walk the choices from small to large. Ask each choice how many numbers it holds. If k is larger, skip the whole block and lower k. If not, take that digit and go deeper.

### Counting the strings

Start with strings of fixed width, where zeros are real digits, as in a lock code. Let `ways[len][prev]` be the number of ways to write `len` more digits after `prev`.

$$\text{ways}[len][prev] = \sum_{d \ne prev} \text{ways}[len-1][d], \qquad \text{ways}[0][prev] = 1.$$

In words: pick any digit other than the previous one, then finish from there.

{{code: DP-05/neighbours.hpp region=table}}

Because every digit but one is allowed, each row is the same for all digits: 9 to the power of `len`. The third column below is the case with nothing forbidden, which has ten choices first and nine after.

### A tiny example by hand

Find the 100th ticket. Predict first: how many digits will it have?

There are 9 one-digit tickets, 1 to 9, and 81 two-digit tickets. So the first 90 tickets have one or two digits. The 100th is the 10th ticket of three digits.

{{trace: DP-05/05.trace.md}}

The first table is `ways`. The second table follows k. Each "skip" removes a whole block and lowers k. The digit `11` is illegal, so it is passed over without lowering k. The answer is 120.

![Whole blocks of one, two and three digits are skipped until block three holds the hundredth number.](img/05.svg)

> [!pause] Recap: skip blocks while k is bigger than their size
> In the block of three digits beginning with 1, how large is each sub-block for the second digit?

<details class="answer">
<summary>Answer</summary>

Nine, one for each allowed third digit. The second digit 1 has size 0, because it repeats.

</details>

### The precise version

**Input.** k ≥ 1. **Output.** The k-th smallest positive integer whose neighbouring digits differ.

1. For length 1, 2, 3, …: for first digit 1 to 9: let `block = ways[length − 1][first]`. If k > block, subtract it and continue. Otherwise, fix this length and first digit.
2. For each remaining position, try digits 0 to 9 in order, skipping `prev`. If k exceeds `ways[left − 1][d]`, subtract it. Otherwise take d, set `prev = d` and go to the next position.
3. When no position is left, the written string is the answer.

{{code: DP-05/neighbours.hpp region=kth}}

The length loop works because a shorter positive integer is always smaller than a longer one. The inner order works because numbers of equal length sort by their first differing digit.

The first digit is never 0, so no `started` flag is needed here. Each length is handled on its own. This is the "count per length" method from [[DP-05.03]].

### Why it works

> [!why] The blocks cover the list in order
> All numbers with the same beginning stand next to each other in increasing order. So a whole block can be skipped by its size.

**What is being proved.** The function returns the k-th ticket.

**Invariant.** At each step, the answer is the k-th smallest ticket among those that begin with the digits written so far (and have the chosen length).

**Start.** With nothing written, "the k-th ticket overall" is the definition.

**Step.** The tickets beginning with the current prefix split by their next digit into groups. In increasing order, all of group 0 comes first, then group 1, and so on. Group d has `ways[left − 1][d]` tickets if d ≠ prev, and none otherwise. If k exceeds the group size, the k-th ticket is not in it, and it is the (k − size)-th ticket of what remains. So subtract. When k is at most the size, the ticket is inside that group, so we write d and keep the same k.

**End.** After the last position, exactly one ticket begins with the whole string, and k is 1.

**Check.** The trace ended at 120 with k = 1.

### A count for ranges

The same table counts tickets up to a limit, with the walk of [[DP-05.01]]. Add the full blocks of every shorter length. Then walk the limit: at each position, add the block of every smaller digit that differs from the previous one. If two neighbouring digits of the limit are equal, stop there, since no longer prefix of the limit is allowed. Finally add 1 if the whole limit is valid. Then [[DP-05.02]] turns it into a range count.

**Worked count up to 225.** Lengths one and two hold 9 and 81 tickets. For three digits, first digit 1 is below the limit's 2, so it adds a full block of 81. Now the walk keeps the first digit 2. At the second position the limit digit is also 2. The digits 0 and 1 are below it and each adds 9 tickets. Digit 2 would repeat, so the walk stops here. The total is 9 + 81 + 81 + 18 = 189. A direct loop over 1 to 225 gives the same.

The early stop is the subtle line. A tight prefix that repeats a digit is dead, but the smaller digits **at** that position were already counted.

### What it costs

The table has 20 lengths, 11 values of `prev` and 10 digits: about 2,000 steps. Building one answer takes at most 19 positions of 10 tries. So a query is under 200 steps after the table.

Overflow: there are 9^19 ≈ 1.35 × 10^18 tickets of 19 digits. The code supports k up to 10^18, so no block it adds exceeds the `long long` range.

### Example problem E1 · The distant cousin rule

Now neighbouring digits must differ by **at least two**. Which ticket is k-th, with k up to 10^15?

**What changes?** Only the allowed test. Replace `d != prev` with `|d − prev| ≥ 2`, and allow everything when `prev = 10`.

**Table.** Rows are no longer equal. The digit 0 has 8 partners (2 to 9), and so does 9 (0 to 7), while the middle digits have 7. So `ways[len][prev]` really depends on `prev`. The table still costs a few thousand steps.

**Size.** About 7 choices per digit, so 19 digits give about 10^16 tickets. That covers k up to 10^15.

**Walk.** The same: skip blocks, then descend. The practice set has this problem.

**Check.** The first ten tickets are 1 to 9, then 13. Then 14, 15 and so on. The number 10 is skipped, since 1 and 0 differ by one.

### The same rule in binary: Fibonacci sums

Take the numbers `1, 2, 3, 5, 8, 13, 21, 34, 55, 89, …`. **Zeckendorf's theorem** says: every positive whole number is a sum of different numbers from this list with no two neighbours of the list, and there is only one such sum. For example `100 = 89 + 8 + 3`.

Finding it is greedy: take the largest number that fits, subtract, repeat. After taking `F`, the rest is smaller than the number just below `F`. Otherwise the next larger number would have fitted. So a neighbour is never taken.

Write 1 for "taken" and 0 for "not taken". You get a string of 0s and 1s without two neighbouring 1s. That is the fence of this lesson with a slightly weaker rule: only the pair `11` is forbidden. Such strings of length `n` are counted by the same list: 2, 3, 5, 8, … for `n = 1, 2, 3, 4`.

Where does it show up? In "in how many ways is `n` a sum of different Fibonacci numbers", in problems where a move splits `F` into the two numbers below it, and in the game of Fibonacci Nim. Start with the greedy sum and ask what each taken number can be replaced by.

### Variants

**At most one repeated pair.** Add a flag "used the one repeat". The state is (`len`, `prev`, `used`). A repeat is allowed only when `used` is false, and it sets it.

**Palindrome-free.** Forbid both the last digit and the one before it, to block 2-long and 3-long palindromes. Any longer palindrome contains a short one in its middle. The state keeps two previous digits. This is the problem on [[book:PAPS:171|(p. 159 printed)]].

**Hill numbers.** Digits rise then fall, never the other way. Keep the previous digit and a flag "has started falling". [[book:CP4-2:67|(p. 331 printed)]] describes this with state (position, previous digit, rising, lower).

Compare the first 200 tickets with a plain loop.

### Where the picture breaks

A painter only needs the last plank. Rules such as "no digit appears three times" or "no palindrome of length 5" need more memory, such as counts or several previous digits. The state grows by a factor of about ten per remembered digit. Check the size before committing.

### Mistakes and misconceptions

> [!watch] Subtracting something for a forbidden digit
> You look for the ticket with the number `k`. After a 3 comes the digit 3 again: behind it there are 0 tickets. If you still subtract a full block of 9, you end 9 tickets too far. Skip the digit without changing `k`.

> [!watch] Using `>=` instead of `>`
> With `k >= block` the last ticket of a block is skipped. For k = 9 you would leave the one-digit block.

> [!watch] Allowing a leading zero
> The first digit must be 1 to 9. A 0 would produce shorter numbers inside a longer block.

> [!watch] Not passing on the last digit
> With 1, 2, 2 the neighbours at the end are equal. If the function always receives the **first** digit as `prev`, it compares 2 with 1 and lets the number pass. Hand over the digit you have just placed.

> [!watch] Counting zero as a ticket
> The list here begins at 1. If the statement includes 0, shift k by one.

> [!watch] The limit itself has two equal digits
> For `N = 3552` the tight path goes 3, 5, 5. From the second 5 on, nothing with this beginning is valid. If you walk on, tickets such as 3551 are counted. Stop the tight path there; what was counted before stays.

> [!watch] Building the table with too few lengths
> A k near 10^18 needs lengths up to 19. Size the table for the largest.

### Check yourself

**1. Predict.** What is the 10th ticket?

<details class="answer">
<summary>After 9</summary>

10. After 1 to 9 comes 10, which has no equal pair.

</details>

**2. Compute.** How many three-digit tickets exist?

<details class="answer">
<summary>Nine cubed</summary>

729, which is 9 × 9 × 9.

</details>

**3. Explain it back.** Why does the state need only the previous digit?

<details class="answer">
<summary>Local rule</summary>

Whether a new digit is allowed depends only on its neighbour. Earlier digits cannot change that.

</details>

**4. Find the bug.** In the walk, `prev = d` is missing. What can go wrong?

<details class="answer">
<summary>Stale neighbour</summary>

The later digits are compared with the first digit only. Repeats such as 1 0 0 can then appear, and the block sizes no longer match the walk.

</details>

**5. Choose.** Why can we not handle all lengths with one padded walk here?

<details class="answer">
<summary>Zero role</summary>

Padding zeros are blank, but the rule would see `00` as an equal pair. A started flag or per-length counting fixes it.

</details>

**6. Design.** How would you find the k-th ticket at or above A?

<details class="answer">
<summary>Offset the rank</summary>

Count the tickets below A with the walk, then ask for that count plus k.

</details>

**Change one thing.** Allow every digit, both when building the table and in the walk. Predict the 100th ticket before running. Every number is then a ticket, so the answer is 100.

### Quick recap

A neighbour rule keeps the last digit. A count table answers "how many finish from here". Skipping blocks by their size turns a count into the k-th number.
