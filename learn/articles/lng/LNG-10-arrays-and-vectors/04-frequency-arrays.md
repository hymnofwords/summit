---
id: LNG-10.04
title: Frequency arrays: a tally sheet with one box per value
level: L1
hard: false
prereqs: [LNG-10.03]
cues: ["how many times does each value appear", "values up to 10^6", "most frequent value", "number of distinct values", "smallest missing value (mex)", "count letters", "counting sort"]
---
> [!story]
> You roll a die 12 times and want to know how often each face came up. One way: six counters, `ones`, `twos`, up to `sixes`, and six `if` statements, one per face. It works, and it is already tedious.
>
> Now the values are not dice faces but tickets numbered from 0 to 1,000,000, and you want to know which ticket number was scanned most often. Nobody writes a million counters, or a million `if` statements.
>
> Look at what the six counters really are: six numbers, one per possible value, and you pick the right one by the value itself. That is an array whose index is the value. It is called a **frequency array** (or count array), and it turns "how many times did v appear?" into a single look-up.

### The picture: a tally sheet

> [!picture] A tally sheet with one box per value
> At a school election, a helper prints a tally sheet before counting starts. It has one box for every candidate number, in order. Each ballot is read once, and the helper makes one stroke in the box with that candidate's number. Nobody searches the sheet: the number on the ballot says exactly which box to mark. At the end, each box holds that candidate's total, and adding all the boxes gives the number of ballots.
>
> | At the election | In the code |
> |---|---|
> | The tally sheet, printed before counting | The array `cnt`, created before reading, all zeros |
> | One box per candidate number | One element per possible value: `cnt[0]` to `cnt[MAX_VALUE]` |
> | Reading a ballot with number v | Reading a value v from the input |
> | One stroke in box v | `cnt[v]++` |
> | Looking at box v at the end | `cnt[v]`: how many times v appeared |
> | All boxes added together equal the number of ballots | The counts add up to n |
> | The sheet needs a box for every possible candidate, even ones nobody votes for | The array size depends on the largest possible value, not on n |
>
> Where the picture breaks is listed near the end of this section.

This picture extends the lockers of [[LNG-10.01]]: the tally sheet is a row of lockers whose numbers are the values themselves, and each locker holds a counter.

### The idea in plain words

Use the value as the index. Make an array with one box for each value that can appear, all starting at 0. For every input value v, add 1 to box v. Afterwards, box v tells you how many times v appeared. Many questions about repeats, missing values or sorted order become one walk over the boxes.

### A tiny example by hand

Twelve dice rolls: 3, 6, 2, 6, 6, 1, 4, 3, 6, 5, 2, 6. The counts live in `cnt[1]` to `cnt[6]`. The table was printed by a program after each roll; the box that changed is in bold.

{{trace: LNG-10/freq.trace.md}}

Each roll touches exactly one box. After all 12 rolls, the boxes read 1, 2, 2, 1, 1, 5. They add up to 12, the number of rolls, as they must.

Now the questions answer themselves by walking the six boxes:
- **How many different faces appeared?** Count the boxes that are not 0: all six.
- **Which face was most common?** The biggest box: face 6, five times.
- **How many pairs of equal rolls can you make?** Each box gives `cnt[v] / 2` pairs, rounding down: 0 + 1 + 1 + 0 + 0 + 2 = 4 pairs.
- **The rolls in sorted order?** Write each face as many times as its box says: 1, 2, 2, 3, 3, 4, 5, 6, 6, 6, 6, 6.

The full program, run on these rolls, prints exactly these answers.

> [!pause] Quick check
> A 13th roll comes up 4. Which box changes, and does the most common face change?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Only `cnt[4]` changes, from 1 to 2. Face 6 is still the most common, with 5. The boxes now add up to 13.
>
> </details>

![Twelve dice rolls and the six counts they produce](img/tally.svg)

### The precise version

**Setting up.** Read the limits in the statement. Say every value v lies between 0 and MAX_VALUE: 0 ≤ v ≤ MAX_VALUE.
1. Declare `int cnt[MAX_VALUE + 1];` as a global array, so it starts at all zeros. The `+ 1` is essential: values run from 0 to MAX_VALUE inclusive, which is MAX_VALUE + 1 different values.
2. For each input value v: `cnt[v]++`.

**Questions you can now answer by one walk over the boxes** (v from 0 to MAX_VALUE):

| Question | How |
|---|---|
| How many times does v appear? | `cnt[v]`, one look-up, no walk needed |
| Does v appear at all? | `cnt[v] > 0` |
| How many different values? | Count the boxes with `cnt[v] > 0` |
| The most frequent value | The v with the largest `cnt[v]`; use `>` so the smallest v wins a tie |
| Any value that appears at least k times? | A box with `cnt[v] >= k` |
| Pairs of equal values | Add up `cnt[v] / 2` |
| Pairs (i, j) with i < j and a[i] = a[j] | Add up `cnt[v] × (cnt[v] − 1) / 2` (each of the cnt[v] copies pairs with each other copy) |
| The mex: smallest value ≥ 0 that is missing | The first v with `cnt[v] == 0` |
| All values in sorted order | For v from 0 up, write v `cnt[v]` times |

The last row is a sorting method called **counting sort**. It never compares two values with each other. It reads the order straight off the index.

**Values that are not plain small numbers.** The trick needs each value to map to a box number from 0 up to some limit. Three common cases:
- **Negative values.** If −LIM ≤ v ≤ LIM, shift every value by LIM: use box `v + LIM`. The smallest value, −LIM, lands in box 0 and the largest, LIM, in box 2·LIM. The array needs 2·LIM + 1 boxes.
- **Letters.** For lowercase letters, use box `c - 'a'`. The letter 'a' lands in box 0 and 'z' in box 25, so 26 boxes are enough. (Characters are small numbers inside the computer. The strings article, LNG-11, explains why the subtraction works.)
- **Only presence matters.** If you only need "seen or not", a `bool seen[MAX_VALUE + 1]` does the job with less memory.

**Pseudocode.**

```pseudo
cnt[0 .. MAX_VALUE] ← all 0
for each input value v
    cnt[v] ← cnt[v] + 1
distinct ← number of v with cnt[v] > 0
mode ← 0
for v from 1 to MAX_VALUE
    if cnt[v] > cnt[mode] then mode ← v
mex ← 0
while cnt[mex] > 0
    mex ← mex + 1
```

The mex loop must have a place to stop. If every value from 0 to MAX_VALUE appears, the mex is MAX_VALUE + 1, so the array needs one spare box at the end. The teaching code adds it.

### Why it works

**The reason in one breath:** each value adds 1 to exactly one box, the box with its own number, so box v ends up holding exactly the number of values equal to v.

**The full argument.** Claim: after reading the first i values, `cnt[v]` equals the number of those i values that are equal to v, for every v at once.
1. **Start (i = 0).** No values read, every box is 0. Correct: no value equals anything yet.
2. **Step.** Suppose the claim holds after i values, and value number i + 1 is w. The code adds 1 to `cnt[w]` and to no other box.
   - For v = w, the count of values equal to v went up by one, and so did `cnt[v]`.
   - For every other v, the count of values equal to v did not change, and neither did `cnt[v]`.
   So the claim holds after i + 1 values.
3. **End.** After all n values, `cnt[v]` is the number of input values equal to v.

**Consequences.**
- Every value is counted in exactly one box, so the boxes add up to n.
- Counting sort is correct: it writes values in increasing order of v, so the output is sorted. It writes v exactly `cnt[v]` times, so it writes exactly the input values, each as many times as it appeared.
- The pairs formula is correct: each box's copies can only pair with each other, and k copies make k / 2 pairs, rounding down.

**Check on the dice.** The boxes add to 1 + 2 + 2 + 1 + 1 + 5 = 12. The sorted output has twelve numbers. The pairs are 4: the two 2s, the two 3s, and two pairs from the five 6s, with one 6 left over.

### What it costs

Let n be the number of values and V the number of boxes (MAX_VALUE + 1).

Imagine two rolls, 1 and 6, with a fresh table of seven counters. There are two increments but seven counters to initialise. If you instead index by an ID up to a billion, the same two increments require a billion and one counters. Include the cost of creating the table when deciding whether the range is small enough.

| Step | Time |
|---|---|
| Filling the boxes | O(n) |
| Answering one "how many times does v appear?" | O(1) |
| One walk over all boxes (distinct, mode, pairs, mex) | O(V) |
| Counting sort | O(n + V) |

Memory is V × 4 bytes for `int` counts. This is the catch: memory depends on the **range** of values, not on how many there are.

| Range of values | Boxes | Memory as `int` |
|---|---|---|
| 0 to 100 | 101 | 404 bytes |
| 0 to 10^6 | about 10^6 | 4 MB |
| −10^6 to 10^6 | about 2·10^6 | 8 MB |
| 0 to 10^7 | about 10^7 | 40 MB |
| 0 to 10^9 | about 10^9 | 4 GB: impossible |

Up to about 10^7 boxes a frequency array is the fastest tool there is. Beyond that, sort the values or use a `map`. The article on counting with arrays and maps (DS-01) covers that case.

**Many test cases.** When the input holds t test cases, the boxes must be cleared between tests. Clearing all V boxes each time costs O(t × V). With t = 10^4 and V = 10^6, that is 10^10 steps, far too slow. Clear only the boxes you used: walk the test's own values a second time and set `cnt[v] = 0` for each. That costs O(n) per test.

### The code

**Teaching version.** Values from 0 to 10^6. First the boxes are filled:

{{code: LNG-10/freq.teach.cpp region=build}}

The array `cnt` is declared globally with `MAX_VALUE + 2` boxes: one for each value from 0 to 10^6, and the spare box the mex search needs. Global means it starts at zero, and it does not use the small memory area of `main`.

Then one walk over the boxes answers four questions:

{{code: LNG-10/freq.teach.cpp region=questions}}

- `distinct` counts the boxes that are not empty.
- `modeValue` starts at 0 and only moves to a value whose count is **strictly** bigger. On a tie the smaller value stays, because it was found first.
- `pairs` adds `cnt[v] / 2` for each box. Integer division rounds down, which is right: 5 socks make 2 pairs.
- The mex loop walks up from 0 until it finds an empty box.

Finally, counting sort writes the values back in order:

{{code: LNG-10/freq.teach.cpp region=sorted}}

The inner loop runs `cnt[v]` times for box v, so over the whole walk it runs n times in total. The outer loop runs once per box. Together that is O(n + V).

**Contest version.** In contests, values are often allowed to be negative. The snippet shifts every value by `LIM` and hides the shift inside a small helper function:

{{code: LNG-10/freq.contest.cpp region=snippet}}

- `cnt` has 2·LIM + 2 boxes: one per value from −LIM to LIM, plus a spare.
- `at(v)` returns the box for v itself, written `int&`. The `&` means the function hands back the box, not a copy of its number, so `at(x)++` changes the real count. Functions that return references are explained in the functions article (LNG-09).
- `inline` asks the compiler to paste the function body where it is used, so the helper costs nothing.

The teaching version was checked against a slow program that sorts and compares, on 1,000 random inputs and 7 edge cases. The contest version passed the same tests, plus 1,000 inputs with negative values down to −10^6 and up to 10^6.

### A bigger example: the sock drawer and the free locker

**The task.** A school stores lost-property socks by colour code, a number from 0 to 10^6. It also uses colour codes as locker numbers for a new cupboard. Given the codes of n socks:
1. How many complete pairs (two socks of the same code) can be made?
2. A new colour must get the smallest code from 0 upward that no sock has yet. What is it?

**First reading.** Question 1 is about repeats, so counts per value are needed. Question 2 is the mex. Both are about the values, not about the order of the socks. A frequency array fits: n is up to 2·10^5 and the codes go up to 10^6, so the array needs about 10^6 boxes, 4 MB.

**A first attempt that is too slow.** For each sock, count how many socks share its code by comparing with every other sock. That is n² comparisons: 4·10^10 for n = 2·10^5. And it still leaves the problem of not counting a pair twice.

**With the tally sheet.** Fill the boxes in O(n). Then pairs = the sum of `cnt[v] / 2`, and the mex is the first empty box. Two walks over 10^6 boxes: about 2·10^6 steps.

**Trace on a small drawer.** Codes: 4, 0, 7, 1, 1, 3, 0, 9, 4.
- The non-empty boxes are `cnt[0] = 2`, `cnt[1] = 2`, `cnt[3] = 1`, `cnt[4] = 2`, `cnt[7] = 1`, `cnt[9] = 1`.
- Pairs: 1 + 1 + 0 + 1 + 0 + 0 = 3.
- The mex: box 0 is used, box 1 is used, box 2 is empty. The new colour gets code 2.
- Bonus answers from the same walk: 6 different codes; the most common code is 0 (three codes tie with 2 socks each, and 0 is the smallest); sorted, the codes are 0 0 1 1 3 4 4 7 9.

The teaching program prints exactly these answers for this input: 6, then "0 2", then 2, then 3, then the sorted list.

### Where the picture breaks

- **The sheet is printed before counting, for every possible value.** In the code this is the memory cost: 10^6 boxes even if only 5 values appear. A helper at a real election would never print a million boxes. When the range is huge and n is small, a different tool is needed (sorting, or a `map`).
- **A tally sheet forgets the order of the ballots.** So does a frequency array. After counting, you know there were five 6s but not when they were rolled. Questions about positions ("where did the first repeat happen?") need the original array as well.
- **Ballot numbers are always valid candidates.** Input values can fall outside the sheet. A value of −1 or of MAX_VALUE + 1 writes outside the array, with no warning. Always size the array from the statement's limits.

### Mistakes and misconceptions

> [!watch] One box too few
> `int cnt[1000000];` for values up to 10^6 has boxes 0 to 999,999. The value 10^6 itself writes past the end. Smallest breaking input: n = 1, value 1000000. Declare `MAX_VALUE + 1` boxes, plus one more if you search for the mex.

> [!watch] Negative values without a shift
> `cnt[v]++` with v = −1 writes before the start of the array. Smallest breaking input: n = 1, value −1. Shift every value by the lower limit: `cnt[v + LIM]++`.

> [!watch] A local count array
> `int cnt[1000001];` inside `main` starts with garbage, and it is also large enough to crash a program on systems with a small memory area for functions. Smallest breaking input: any input. Make it global, or use `vector<int> cnt(MAX_VALUE + 1)`, which starts at zero.

> [!watch] Using a letter directly as the index
> With `int cnt[26]`, `cnt[c]++` uses the character's code: 'a' is 97, far past box 25. Smallest breaking input: the string "a". Use `cnt[c - 'a']`.

> [!watch] Forgetting to clear between test cases
> Counts from test 1 leak into test 2. Smallest breaking input: two tests, each the single value 5. The second test reports 5 appearing twice. Clear the boxes you used after each test.

> [!watch] Clearing the whole array for every test case
> `memset` or a loop over all 10^6 boxes, done for each of 10^4 tests, costs 10^10 steps. Smallest breaking input: t = 10^4 tests with n = 1 each. Clear only the boxes the test touched.

> [!watch] Using a frequency array when the values are huge
> Values up to 10^9 would need 4 GB. The program fails to compile, or crashes, or exceeds the memory limit. Smallest breaking input: any statement with values up to 10^9. Sort the values and count runs of equal neighbours, or use a `map` (DS-01).

### Check yourself

**1. Predict the output.**
The teaching program reads `5` and then `2 2 0 2 0`. What are its first four output lines?

<details class="answer">
<summary>Answer</summary>

`2`, then `2 3`, then `1`, then `2`. The boxes are `cnt[0] = 2` and `cnt[2] = 3`: two different values. The most frequent is 2, three times. The mex is 1, because box 1 is empty. Pairs: 2/2 + 3/2 = 1 + 1 = 2.

</details>

**2. Find the bug.**
Values are between 1 and 100. `int cnt[100] = {}; for (...) cnt[v]++;`

<details class="answer">
<summary>Answer</summary>

The value 100 needs box 100, but the boxes are 0 to 99. Declare `int cnt[101]` (box 0 stays unused), or use `cnt[v - 1]`.

</details>

**3. True or false, with a reason.**
Counting sort is always faster than `std::sort`.

<details class="answer">
<summary>Answer</summary>

False. Counting sort costs O(n + V). When V is much bigger than n, for example 10 values between 0 and 10^7, walking 10^7 boxes is far slower than sorting 10 numbers. It wins when the range V is not much bigger than n, or both are small.

</details>

**4. Compute by hand.**
The letters of "banana" are counted with `cnt[c - 'a']++`. Which boxes are non-zero, and what is in them?

<details class="answer">
<summary>Answer</summary>

Box 0 ('a') holds 3, box 1 ('b') holds 1, and box 13 ('n') holds 2. The boxes add up to 6, the length of the word.

</details>

**5. What changes if …**
the values can be anywhere from −500 to 500?

<details class="answer">
<summary>Answer</summary>

Shift by 500: box `v + 500`. Values from −500 to 500 land in boxes 0 to 1000, so the array needs 1,001 boxes. When you walk the boxes to print the sorted values, print `box − 500`, the original value.

</details>

**6. Explain it back.**
In three sentences, explain why a frequency array can count values in O(n) but cannot handle values up to 10^9.

<details class="answer">
<summary>Answer</summary>

Each value goes straight to the box with its own number, so counting n values takes n steps with no searching. But there must be a box for every possible value, because a box cannot be added later. Values up to 10^9 would need 10^9 boxes, about 4 GB, far beyond any memory limit.

</details>

### Variants and next steps

- **Counting pairs with equal values** in O(n + V): add `cnt[v] × (cnt[v] − 1) / 2` over all boxes. Use `long long`: a single box of 2·10^5 equal values gives about 2·10^10 pairs.
- **Counting while you read, and answering "seen before?"** Before adding a value, look at its box. If it is already above 0, the value is a repeat. This finds the first repeated value in one pass.
- **Big values.** Sort, then count runs of equal neighbours, or use `map<long long, int>`: both are in DS-01.
- **Range counts** such as "how many values lie between 10 and 20?" become fast with prefix sums over the boxes (DS-02).
