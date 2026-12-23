---
id: DP-05.03
title: "Leading zeros"
level: L5
hard: false
prereqs: [DP-05.02]
cues: ["leading zeros in digit dp", "started flag", "count digit zeros written", "numbers with all digits different", "different lengths in digit dp", "padding zeros are not digits"]
---

> [!story] The page numbers
> A printer numbers a book's pages from 0 to N and charges for every zero printed. Page 100 costs two zeros. Page 7 costs none. The printer wants the bill before printing.

The methods of [[DP-05.01]] write every number with the same number of digits, padded with zeros in front. For N = 100, the number 7 is read as `007`. A count of zeros would then charge page 7 two zeros that never reach the paper.

The same trap appears elsewhere. A rule such as "all digits are different" would reject 7, because `007` has two equal digits. A rule about neighbouring digits would reject it for the same reason.

### The picture: the protective stars on a cheque

> [!picture] Filling the empty boxes
> A cheque has a fixed row of boxes for the amount. A careful clerk writes stars in the unused boxes on the left, so nobody can add digits. The stars are not part of the amount. Once the first real digit appears, every later box holds a real digit, including zeros.
>
> | On the cheque | In the program |
> |---|---|
> | a box holding a star | a padding zero, `started` is false |
> | the first real digit | the digit that sets `started` |
> | a zero after that digit | a real zero, counted and checked |
> | a row of only stars | the number 0, written specially |

**Where the picture breaks.** A cheque's stars are written by the clerk in advance. In the program, a zero is a star only while nothing real has been written. The same digit 0 plays two roles, decided by the past.

### The idea in plain words

Give the state one more switch: has a real digit appeared? While it has not, a zero is only filling and the rule ignores it. The moment a non-zero digit appears, the switch stays on for good. The number made only of fillers is zero itself, and you handle it by hand.

![The numbers 7, 40 and 105 in three boxes each, with blanks and written zeros.](img/03.svg)

### A tiny example by hand

Count the zeros written from 0 to 104. Predict: how many zeros appear in 100 to 104?

The top call has three choices for the hundreds box. Leave it blank and you describe 0 to 99. Put 1 and you describe 100 to 104. The blank path covers 100 strings, but the all-blank one is the number 0.

{{trace: DP-05/03.trace.md}}

The blank branch finds nine zeros, in 10, 20, up to 90. The branch with 1 finds six: two in 100 and one in each of 101 to 104. That is 15. The number 0 writes one more zero, giving 16. The second table shows other limits, including distinct digits, which come below.

> [!pause] Recap: blank zeros are free and written zeros are counted
> How many zeros does the bill for 0 to 10 contain?

<details class="answer">
<summary>Answer</summary>

Two: in the number 0 and in the number 10.

</details>

### The precise version

The state is (`pos`, `tight`, `started`, pair). The pair is (numbers, zeros written), as in [[DP-05.02]].

A digit `d` placed at a position is a **written zero** only when `d = 0` and `started` is already true. The next state has `started` or `d ≠ 0`.

```pseudo
go(pos, tight, started):
    if pos = L: return (numbers 1, zeros 0)
    for digit from 0 to top:
        next_started = started or digit != 0
        sub = go(pos + 1, tight and digit = top, next_started)
        add sub.numbers to numbers
        add sub.zeros to zeros
        if digit = 0 and started: add sub.numbers to zeros
```

The top call is not started and tight. The all-blank path counts as one "number" with no zeros, but 0 is written `0`. Add 1 at the end.

{{code: DP-05/zeros.hpp region=started}}

Only free and started states are memoised. A free state that has not started is visited once per position, so it does not matter much either way.

### Why it works

> [!why] Fixed width, honest meaning
> Padding gives every number the same width, so one recursion covers all lengths. The `started` flag makes the rule see the number as it is written, not as it is padded.

**What is being proved.** Every number in [1, N] appears on exactly one path. On that path the rule sees exactly its written digits.

**Steps.** Pad x with zeros to L digits. This gives one path. The first non-zero digit on it is the first written digit of x, because the padding is all zeros and a number's first written digit is not zero. Before it, `started` is false and the zeros are ignored. From it onwards `started` is true, so every digit, zero or not, is seen. The path with no non-zero digit is x = 0.

**Check.** For 105 the path is 1, 0, 5. The 1 starts it, the 0 is written and counted, the 5 is counted as a digit. One zero, as the figure shows.

### A second rule: all digits different

To count numbers with no repeated digit, the extra data is the **set** of digits used. A set of ten digits fits in ten bits of an integer: bit d is 1 when digit d has been written. This is the mask idea of bitmask DP, on just ten items.

The started flag comes free here. A padding zero never sets a bit, so `mask = 0` means not started yet.

{{code: DP-05/distinct.hpp region=mask}}

The line `if (!blank && (mask >> d & 1)) continue;` rejects a repeat. A blank zero is never a repeat, so `007` is accepted as 7. A written zero after a digit sets bit 0 and can only happen once.

For N = 1000 the program prints 739. That agrees with a direct listing in the tests. The work is 4 positions × 1024 masks × 10 digits.

### Example problem E1 · Badge numbers

A company gives badges numbered 1 to N, with N up to 10^18. A badge is **lopsided** when it writes more zeros than ones. Count the lopsided badges.

**Read the clue.** The limit is huge and the rule is about written digits. Zeros in front of a short badge are not written, so the flag is needed.

**First attempt.** Count zeros and ones over all badges and compare the totals. That answers a different question. The rule compares the two counts inside each single badge.

**State.** The exact numbers of zeros and ones are more than we need. Only their difference decides the test, and it lies between −18 and 19. So keep `diff = zeros − ones`.

**Transition.** A written zero adds 1 to `diff`, and a 1 subtracts 1. Other digits leave it alone. A blank zero changes nothing. A written 1 always starts the number, so it needs no special case.

**End.** Count the path if the number has started and `diff > 0`. The test on `started` also removes the number 0, which is not a badge.

{{code: DP-05/lopsided.hpp region=lopsided}}

**Worked values.** For N = 20 only badge 20 qualifies, so the answer is 1. Badge 10 has one of each. For N = 100 the badges are 20, 30 up to 90 and then 100, which makes 9. The program was compared with a plain loop on 1,000 random limits.

**The lesson.** Ask what the final test reads. Here it reads one difference, so one small number replaces two counts. The practice set has a version with even and odd digits.

### What it costs

Zeros: L positions, two flags, ten digits: fewer than a thousand steps. Distinct digits: L × 1024 × 10, about 200,000 for L = 19. Both are far inside any limit.

Check the range of each number too. For N = 10^18 about 1.8 × 10^18 zeros are written, which fits in `long long`. A tally of **all** digits written would be about 1.7 × 10^19, which does not. Bound N or use `__int128` for such requests.

### When you do not need the flag

Some rules ignore leading zeros by themselves. Counting numbers with exactly k sevens does, because a blank is a zero and zeros never count. A digit sum does too, since adding zero changes nothing. Ask one question: **would writing an extra zero in front change the answer for that number?** If yes, keep the flag.

| Rule | Does `007` mean the same as `7`? | Flag? |
|---|---|---|
| exactly k sevens | yes | no |
| digit sum | yes | no |
| number of zeros | no | yes |
| all digits different | no | yes |
| no equal neighbours | no | yes |
| even count of digits | no | yes |

### Lengths instead of a flag

A second method counts each length separately. Count numbers of 1 digit, then 2 digits, up to L − 1 digits with no limit, and finally the L-digit numbers below N. The first digit of each group is 1 to 9, so no padding appears. It is correct, and [[DP-05.05]] uses it when searching for a k-th number. The flag version is usually shorter.

Decide which of the two you use before you write the first line of code, and keep to it.

### Where the picture breaks

The cheque's stars are visible. In the program, blank zeros look exactly like real ones; only the flag tells them apart. Also, some problems treat leading zeros as real, for example a lock code of exactly 4 digits where `0042` is different from `42`. Then every position is real and no flag is needed. Read the statement for the word "code" or "string".

### Mistakes and misconceptions

> [!watch] Counting padding zeros as written
> For N = 10, padded counting gives 12 zeros instead of 2. Count zeros only after `started` is true.

> [!watch] Padding treated as repeated digits
> Without the flag, the distinct count for N = 10 is 10 instead of 11, because `07` looks like it repeats 0.

> [!watch] Forgetting the number 0
> From 0 to 10 the zero is written twice. The path "all places empty" stands for the number 0 and writes one zero, but the recursion counts none. Add 1 at the end, if 0 belongs to the range.

> [!watch] Letting numbers begin only in front
> With the limit 345, 7 is the path `0 0 7`. If the flag is set only at the first digit, 7 is taken as `007`, with two zeros too many. At every place: `started || d != 0`.

> [!watch] Mixing started and not started
> Two digits are left, no digit used so far. Before the start, a 0 is only an empty place; after it, it counts as used. If both states share one entry, `0 5` and `5 0` are treated alike. Put the flag into the key.

> [!watch] Using the flag for codes
> A lock has four digits, and `0042` is a real code with two zeros. With the flag you treat them as empty and count the code like 42. Ask first: is it a number or a text of fixed length? For codes leave the flag out.

> [!watch] Not asking whether 0 belongs to the range
> From 0 to 10 the digit 0 is written twice, in 0 and in 10. From 1 to 10 it is written once. The program counts from 0, so the answer is one too large if the statement begins at 1. Subtract the contribution of 0, or use `f(b) - f(0)`.

### Check yourself

**1. Predict.** What does the zeros program print for N = 9?

<details class="answer">
<summary>Only zero</summary>

1. Only the number 0 writes a zero.

</details>

**2. Compute.** How many zeros are written in 1 to 100?

<details class="answer">
<summary>Remove zero</summary>

The bill for 0..100 is 12, so for 1..100 it is 11.

</details>

**3. Explain it back.** Why does the mask not need a separate flag?

<details class="answer">
<summary>Empty mask</summary>

A blank zero leaves the mask empty. Any real digit sets a bit. So the mask is empty exactly when nothing has been written.

</details>

**4. Find the bug.** `next = mask | (1 << d)` is run even for blank zeros. What happens to number 7 in three boxes?

<details class="answer">
<summary>Fake repeat</summary>

The first blank sets bit 0. The second blank finds bit 0 set and is rejected, so 7 is never counted.

</details>

**5. Choose.** A rule says "the number of digits is even". Do you need the flag?

<details class="answer">
<summary>Length matters</summary>

Yes. The written length is the positions after the first real digit, which padding hides.

</details>

**6. True or false.** "Exactly k sevens needs a started flag."

<details class="answer">
<summary>Zeros ignored</summary>

False. A blank zero is never a seven, so padding changes nothing.

</details>

**7. Design.** For "no digit 0 anywhere", what happens to the padding?

<details class="answer">
<summary>Flag again</summary>

Padding zeros must be allowed while unstarted, and written zeros banned after. So the flag is needed.

</details>

**Change one thing.** In the zeros code, delete `&& started` from `is_written_zero`. The program then prints 13 for n = 10 instead of 2. Explain every extra zero using the padded strings 00 to 10. Then restore it.
