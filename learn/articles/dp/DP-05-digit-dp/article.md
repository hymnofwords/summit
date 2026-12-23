## The 60-second version

**Digit DP** counts numbers with a property when the limit is far too large to loop over. It builds a number one digit at a time, from the left. It remembers only what could change the future: the position, whether the number is still pressed against the limit, whether a real digit has appeared, and whatever the rule needs about the earlier digits.

Three facts make it work.

1. A prefix that has dropped below the limit can finish in any way. Its count depends only on the state, so it is stored once and reused.
2. A range [a, b] is two prefix counts: f(b) − f(a − 1), with f(−1) = 0.
3. Leading zeros are only padding. A `started` flag says when zeros become real.

For a number up to 10^18 there are 19 positions and ten digits. With a small extra value, the whole method is a few thousand steps. You write one recursive function: try each digit up to the top, pass on the new state, add the results.

The extra data is where you think. Count of a digit: keep the count. Digit sum rule: keep the sum or its remainder. Divisibility of the number: keep the value remainder. Neighbour rule: keep the last digit. No repeats: keep a ten-bit set. Totals rather than counts: return a pair (how many, total) from every state.

The same table of completions also finds the **k-th** valid number: skip whole blocks until the block holding k is found, then descend.

### One-minute example

Count the numbers from 0 to 45 with no digit 3. The tens digit can be 0, 1 or 2, and each leaves all nine allowed units: 27 numbers. Tens digit 3 is forbidden. Tens digit 4 is the limit, so units run from 0 to 5 without 3: five numbers. The total is 32. Every digit DP is this walk, with the free blocks remembered so they are not recounted.

## Use this when

- The statement says **count the integers** in [a, b] (or up to N) with some property **of their digits**.
- The bounds are huge: 10^9 is still loopable, 10^12 to 10^18 is not, and a thousand-digit string is a clear signal.
- The property can be checked as you read the digits, using a small memory: a remainder, a count, a previous digit, a small set.
- You need a sum or a total over the good numbers, not only their number.
- You need the k-th number with such a property.

Choose something else when the property needs the whole number at once, such as primality, or when a formula is shorter. Counting multiples of m in [a, b] is b / m − (a − 1) / m, with no DP.

### Recognition clues

| Statement says | State you add | Lesson |
|---|---|---|
| "contains exactly k sevens" | count of sevens | [[DP-05.01]] |
| "in the range l to r" | nothing, subtract two prefixes | [[DP-05.02]] |
| "zeros written", "all digits different" | `started`, mask | [[DP-05.03]] |
| "digit sum divisible by D" | remainder | [[DP-05.04]] |
| "no two adjacent digits equal" | last digit | [[DP-05.05]] |
| "the k-th such number" | completion counts | [[DP-05.05]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DP-05.01]] | State, tight flag, memo of free states, a table walk |
| [[DP-05.02]] | Ranges as differences, totals of digits |
| [[DP-05.03]] | Leading zeros, `started`, digit masks |
| [[DP-05.04]] | Remainders, sums of values, huge bounds as strings |
| [[DP-05.05]] | Last-digit state, skipping blocks to the k-th number |

Read them in order. If you already write digit DP, go to the lesson for your rule.

## When you're stuck on a problem like this

1. **Write the limit as digits.** Say aloud what "below the limit" means at position 0.
2. **Name the question a finished number must pass.** Then ask what you must remember so you can answer it at the end.
3. **Is there a lower bound?** Solve from 0 and subtract.
4. **Would an extra 0 in front change the answer?** If yes, add `started`.
5. **Multiply the sizes.** Positions × extra values × 10. Over about 10^8 means your state is too rich.
6. **Do you need more than a count?** Return a pair and add the digit's weight once per completion.
7. **Are you memoising tight states?** Only store free ones, and clear the memo when the rule changes.
8. **Test against a loop.** Run every N up to 2,000 and compare. Digit DP bugs show at small limits: N = 0, 9, 10, 99, 100.

To rebuild the method from memory, write this skeleton. A function with position, extra state and tight. At the end return 1 or 0 by the final test. Otherwise loop over digits up to `top`, skip forbidden ones, and call with `tight && d == top`. Cache when not tight. Then add `started` only if the rule needs it.

### Practice assignment

Five original tasks cover the five lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder.

#### Task 01 · Corridor without thirteen

Rooms are numbered, and no room may show "13". Count the integers x with a ≤ x ≤ b whose decimal form does not contain the digits 1 and 3 side by side. Input a b, with 0 ≤ a ≤ b ≤ 10^18.

```input
1 200
```

```output
188
```

From 1 to 200, the numbers containing "13" are 13, 113 and 130 to 139: twelve of them, so 188 remain.

<details class="answer">
<summary>Hint</summary>

Remember one fact: was the last digit a 1? Then forbid 3. Subtract two prefixes. See [[DP-05.01]] and [[DP-05.02]].

</details>

<details>
<summary>Task 02 · Page stamps</summary>

A printer numbers pages a to b. Count how often the digit d is written. Input a b d, with 1 ≤ a ≤ b ≤ 10^15.

```input
1 100 0
```

```output
11
```

Pages 1 to 100 write the digit 0 eleven times: once each in 10, 20, …, 90 and twice in 100.

Hint: return (how many numbers, how many d). A leading zero is not written. Return to [[DP-05.03]].

</details>

<details>
<summary>Task 03 · Balanced tickets</summary>

A ticket is balanced when it writes as many even digits as odd digits. Count the balanced numbers in [a, b], 0 ≤ a ≤ b ≤ 10^18. Zero is not balanced.

```input
1 100
```

```output
45
```

Only two-digit numbers can be balanced in [1, 100]: one even and one odd digit.

Hint: the extra value is even minus odd, and padding zeros must not count. Return to [[DP-05.03]].

</details>

<details>
<summary>Task 04 · Double lock</summary>

Count x in [0, n] with x divisible by m and digit sum leaving remainder r mod D. Input n m D r, with n up to 10^18 and m, D up to 100.

```input
100 4 3 0
```

```output
9
```

The multiples of 4 up to 100 are 0, 4, …, 100. Nine of them have a digit sum divisible by 3, namely 0, 12, 24, 36, 48, 60, 72, 84 and 96.

Hint: keep two remainders. A memo of size 19 × 100 × 100 is small. Return to [[DP-05.04]].

</details>

<details>
<summary>Task 05 · Spaced codes</summary>

A code is a positive integer whose neighbouring digits differ by at least 2. Print the k-th smallest code, k ≤ 10^15.

```input
10
```

```output
13
```

The codes 1 to 9 come first. The tenth is 13, because 10, 11 and 12 are not codes.

Hint: count completions for each length and last digit, then skip blocks. Return to [[DP-05.05]].

</details>

### Where to return if you get stuck

| Symptom | Go to |
|---|---|
| answer off by one at the ends | [[DP-05.02]] |
| numbers with fewer digits missing or wrong | [[DP-05.03]] |
| wrong only for large limits | overflow, or a tight value cached; [[DP-05.01]] |
| total wrong but count right | the digit weight per completion, [[DP-05.04]] |
| k-th number off | block sizes and `>` versus `>=`, [[DP-05.05]] |

## Cheat card

| Piece | Rule |
|---|---|
| State | position, extra data, tight, started |
| Top digit | limit digit if tight, else 9 |
| New tight | tight and d = top |
| New started | started or d ≠ 0 |
| Memo | only when not tight (and started, if it matters) |
| Range | f(b) − f(a − 1), with f(−1) = 0 |
| Totals | return (count, total); add d · 10^place · count |
| k-th | `if k > block: k -= block; else descend` |
| Cost | positions × extra × 10 |

**Three common bugs:** memoising tight states; counting padding zeros; forgetting the number 0 (or counting it when the range starts at 1).

**Code to copy:** `go(pos, state, tight)` in [[DP-05.01]]; the pair version in [[DP-05.04]]; the block walk in [[DP-05.05]].

### Book shelf

- [[book:PAPS:171|PAPS, "Digit DP" (pp. 159–162 printed)]]: the palindrome-free problem, from the all-nines limit to a general one.
- [[book:CP4-2:67|CP4-2 (p. 331 printed)]]: the hill-numbers state, with a previous digit and a falling flag.

### Related and next

Digit DP extends the state idea of [[DP-01.06]]. The mask of used digits in [[DP-05.03]] is the bitmask idea on ten items. The next step in the roadmap is expected-value and counting DP.
