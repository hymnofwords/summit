---
id: DP-05.01
title: "State (position, tight flag, started flag, extra data)"
level: L5
hard: false
prereqs: [GR-03]
cues: ["digit dp", "count numbers up to n with a property", "n up to 10^18 and a rule about digits", "tight flag", "count integers whose digits satisfy", "how many numbers contain exactly k copies of a digit"]
---

> [!story] The raffle with a huge ticket roll
> A raffle prints tickets numbered 0 up to N. A ticket wins a prize if its number contains exactly k sevens. The organiser asks how many prizes to order.
>
> For N = 275 you can read all 276 numbers. The real roll has N = 10^18. Reading a billion numbers a second, a loop would need about 30 years. The answer must arrive in under a second.

The loop is slow because it looks at every number on its own. But numbers share their beginnings. Every number that starts with `1` and then has two more digits behaves the same way, whatever the start was. The method here counts such groups once. It is called **digit dynamic programming**: dynamic programming that builds a number one digit at a time.

You met the idea of a state for a digit rule in [[DP-01.06]], with numbers of a fixed length. Now the number must also stay at or below a given limit N.

### The picture: a combination lock with a ceiling

> [!picture] Turning the wheels from the left
> Imagine a lock with one wheel per digit. You set the wheels from left to right. The number showing must not pass N, which is engraved above the wheels.
>
> While every wheel so far matches the engraving, a red lamp is lit. The next wheel may only go up to the engraved digit. The moment you set a wheel lower than the engraving, the lamp goes out. From then on, every later wheel may take any digit.
>
> | At the lock | In the program |
> |---|---|
> | the wheel you are about to turn | `pos`, the next position |
> | the red lamp | `tight`, the prefix equals N's prefix |
> | the engraved number | `limit`, the digits of N |
> | a sticker counting sevens so far | `used`, the extra data |
> | wheels not yet turned | the positions still free |

**Where the picture breaks.** A real lock lets you turn any wheel at any time. The method only works left to right, because whether you are still on the ceiling depends on everything before.

### The idea in plain words

Write the number one digit at a time, from the most important digit. Remember only what could change the future. That means how far you are, what the rule needs to know about the digits so far, and whether you are still pressed against the limit. Two beginnings that agree on those facts have the same number of ways to finish. So count the finishes once and reuse them.

### A tiny example by hand

Take N = 275 and ask for exactly one 7. Predict before reading on: how many numbers below 200 contain exactly one 7?

The hundreds digit can be 0 or 1. Both leave the lamp off, and both have no 7. The last two digits are then free, and exactly one of them must be 7. That gives 7 in the tens place with 9 other units, or 7 in the units with 9 other tens: 18 numbers. Two choices of hundreds give 36.

The rest of the walk stays on the ceiling a little longer. Each row below places one digit of 275 and counts every number that drops below the limit at that position.

{{trace: DP-05/01.trace.md}}

The first table lists three drops and then the number 275 itself. The second table is the reusable part. It says how many ways there are to finish, given the positions left and the sevens used. It does not mention N at all.

![The limit 275 is followed downwards. At each step, smaller digits leave the road into a free block.](img/01.svg)

> [!pause] Recap: tight walks follow N's digits one at a time, and everything else is a free block
> Which free block does the prefix `2`, then `7`, then a smaller digit lead to?

<details class="answer">
<summary>Answer</summary>

No positions remain after the third digit. So each of 270 to 274 is one finished number. It counts if the sevens used so far equals k.

</details>

### The precise version

Write the digits of N as $d_0 d_1 \ldots d_{L-1}$. A **state** is a triple (`pos`, `used`, `tight`). The value of a state is the number of ways to choose the digits from `pos` to the end so that the total number of sevens is k.

In general a digit DP state has four parts. Each is included only when the rule needs it.

| Part | What it records | When you need it |
|---|---|---|
| position | how many digits are already chosen | always |
| tight flag | whether the chosen prefix equals the prefix of N | when there is an upper limit |
| started flag | whether a non-zero digit has appeared | when leading zeros must not count ([[DP-05.03]]) |
| extra data | what the rule needs about the prefix | depends on the rule |

The extra data here is the number of sevens. For a digit sum it is the sum, or its remainder. For a neighbour rule it is the last digit.

The transitions are short.

```pseudo
go(pos, used, tight):
    if pos = L: return 1 if used = k else 0
    top = d[pos] if tight else 9
    total = 0
    for digit from 0 to top:
        total += go(pos + 1, used + [digit = 7], tight and digit = top)
    return total
```

The answer is `go(0, 0, true)`. The expression `[digit = 7]` is 1 when the condition holds and 0 otherwise.

{{code: DP-05/sevens.hpp region=state}}

Read the loop line by line. `top` shrinks the choices while the lamp is lit. The lamp stays lit only when the chosen digit equals the limit digit. The recursion ends when no position is left, and at that point there is exactly one number, which passes or fails.

The memo stores only states where `tight` is false. A tight state is visited once, because only one prefix can be tight at each position. Storing it would save nothing, and storing it in the same slot as the free state would be wrong.

### Why it works

> [!why] One number, one path
> Every number from 0 to N, padded to L digits, is one path through the choices. Every path is one such number. The sum over choices therefore counts each number exactly once.

**What is being proved.** `go(pos, used, tight)` equals the number of suffixes that keep the whole number at most N and end with exactly k sevens in total.

**Base.** When `pos = L` there is one suffix, the empty one. It counts if `used = k`.

**Step.** Suppose the claim holds at `pos + 1`. Every suffix starts with one digit. If the prefix is tight, a digit above $d_{pos}$ would make the number exceed N, whatever follows. So only digits up to $d_{pos}$ appear. A digit below $d_{pos}$ makes the number smaller than N, so later digits are free. The digit $d_{pos}$ itself keeps the prefix equal. If the prefix is already free, all ten digits are allowed and it stays free. The groups for different first digits do not overlap, so their counts add.

**Why memo is safe.** A free state's value depends on `pos`, `used` and k only. The limit no longer appears. Two free prefixes with the same `pos` and `used` therefore have the same value.

**Check on the example.** The rows of the trace add 36, 7 and 5, then 1 for 275. That gives 49. The contest code below agrees.

### A second way to read the same count

The walk in the trace suggests a different program with no recursion. First build a table of free blocks: `way[r][j]` is the number of strings of r digits with j sevens. Then walk N once. At each position, add the block for every digit below the limit digit.

{{code: DP-05/sevens.hpp region=contest}}

The line `way[r][j] = 9 * way[r - 1][j] + way[r - 1][j - 1]` says the next digit is either one of nine non-sevens or the single seven. It is Pascal's rule with a weight of 9.

Both programs do the same sum. The first is easier to adapt, because you write the rule in one place. The second is faster and shows the structure. In a contest, start with the recursive form.

### What it costs

There are L positions, at most L + 1 values of `used`, and two values of `tight`. Each state tries ten digits. For N = 10^18, L = 19, so the work is about 19 × 20 × 10 = 3,800 digit tries. That is far inside any time limit.

Memory is a few hundred 64-bit numbers. The counts themselves are at most N + 1, which fits `long long` when N ≤ 10^18.

The cost grows with the extra data, not with N. If the extra data takes E values, the work is about 10 · L · E. A sum of digits of an 18-digit number is at most 162, so E can be 163 with no trouble.

### Example problem E1 · The lucky raffle rows

A cinema has seats numbered 0 to N. A seat number is **calm** if it has no digit 3. Count the calm seats. N is at most 10^18.

**Read the clue.** The limit is huge and the rule talks about digits. That is the signature of a digit DP.

**First attempt.** A loop over all seats is too slow. A formula such as 9^L counts only full blocks and misses the ragged end near N.

**State.** The rule depends on one digit at a time and nothing from the past. So the extra data is empty. Position and tight flag are enough.

**Transition.** Try digits 0 to `top`, skipping 3. A free state with r positions left has 9^r completions, which gives a quick check.

**Worked values.** For N = 45, the tens digit 0, 1 or 2 opens a free block of 9 units each: 27 numbers. Tens digit 3 is banned. Tens digit 4 is tight, and units 0 to 5 except 3 give 5 numbers. The total is 32.

**Code.** It is the `go` function above with `if (digit == 3) continue;` at the top of the loop, and no `used`. You can write it from the template before looking.

**Check.** Count 0 to 45 by hand: 46 numbers, minus the 14 containing a 3 (3, 13, 23, 30 to 39, 43), gives 32. The methods agree.

### Where the picture breaks

The lock suggests that every wheel only cares about the ceiling. Real rules look back at more than one wheel. A rule about two neighbours, a whole set of used digits or a remainder needs that memory in the state. The lamp is only one of the things you must remember. Also, the lock has a fixed width, while numbers have different lengths. [[DP-05.03]] deals with that.

### Mistakes and misconceptions

Each row below is a deliberately broken program, run on a small input that exposes it. Rows about ranges, zeros and sums belong to the later lessons.

{{trace: DP-05/slips.trace.md}}

> [!watch] Memoising tight states
> A tight state and a free state with the same `pos` and `used` have different values. Sharing a slot returns 2 instead of 1 for n = 10. Store only free states, or add `tight` to the key.

> [!watch] Stopping the loop below the limit digit
> The loop must include `d = top`. Writing `d < top` when tight loses the whole tight path, including N itself. For n = 7 it answers 0 instead of 1.

> [!watch] Never clearing the tight flag
> `tight && d == top` turns the flag off after a smaller digit. Passing `tight` unchanged keeps the limit on later digits and drops numbers.

> [!watch] Forgetting that 0 counts
> The range here starts at 0. The number 0 is written as a row of zeros and it is one of the answers. Decide whether your problem counts it.

> [!watch] Putting N's digits in the key
> A free state no longer depends on N. A tight state does, but it is visited once anyway. Keying on the limit wastes memory.

> [!watch] Using an int for the count
> The count can reach 10^18. An `int` overflows at about 2.1 × 10^9. Use `long long` everywhere in the chain of sums.

> [!watch] Keeping the memory for another rule
> The first question has `k = 3`, the second `k = 5`. The memory still holds "free" values for 3, and the second answer is wrong. If only the limit changes, the free values may stay. If the rule changes, clear them.

### Check yourself

**1. Predict.** For N = 99 and k = 1, what does the program print?

<details class="answer">
<summary>Two places</summary>

18. One 7 in the tens place with 9 other units, or one 7 in the units with 9 other tens. The table for [0, 99] in [[DP-05.02]] agrees.

</details>

**2. Explain it back.** Why can a free state be reused but not a tight one?

<details class="answer">
<summary>Depends on the future only</summary>

A free state's future choices are all ten digits, whatever prefix led there. A tight state's choices depend on N's digits, so its value is special to the one tight prefix.

</details>

**3. Find the bug.** A student writes `int top = tight ? limit[pos] : 10;` and loops `d <= top`. What goes wrong?

<details class="answer">
<summary>Eleven digits</summary>

The free loop runs from 0 to 10, so it invents an eleventh digit. The top must be 9.

</details>

**4. Work it out.** How many numbers from 0 to 30 contain no 3?

<details class="answer">
<summary>Blocks</summary>

Tens 0, 1, 2 each allow 9 units: 27. Tens 3 is banned. So 27.

</details>

**5. Design.** What extra data would you keep for "digits are non-decreasing from left to right"?

<details class="answer">
<summary>One digit</summary>

The last digit. The next digit must be at least that large. No other history matters.

</details>

**6. Compare.** What is the largest number of distinct free states for L = 19 and the sevens rule?

<details class="answer">
<summary>Product</summary>

19 positions times 20 values of `used`, so 380. In practice `used` never exceeds `pos`, so fewer are reached.

</details>

**Change one thing.** Change the test `digit == 7` to `digit == 0` and run n = 100 with k = 1. Predict first. The answer will look wrong, and [[DP-05.03]] explains why.

### In the books

[[book:PAPS:171|(p. 159 printed)]] names the pattern and solves a neighbour rule. It also calls its two cases "equal to the limit" and "already lower", which are the tight and free states here.

> [!booknote] A printing slip to watch
> The first calls in both algorithms on those pages pass one `true` more than the function accepts. Follow the function's own parameter list.
