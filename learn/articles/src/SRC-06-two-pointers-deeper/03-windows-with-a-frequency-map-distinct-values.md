---
id: SRC-06.03
title: "Windows with a frequency map (distinct values)"
level: L3
hard: false
prereqs: [SRC-06.02]
cues: ["window with a frequency map", "count table for a window", "number of different values in the window", "distinct values in a window", "counter of kinds present", "contains every value", "shortest window containing all", "anagram window", "fixed length sliding window with counts", "tally array for the window", "add and drop in constant time", "coordinate compression for the table", "present counter", "mismatch counter", "window state is a table"]
---

> [!story] The sweet factory
> Pablo works at a sweet factory. A belt carries sweets of three flavours, numbered 1, 2 and 3, in this order: 1, 2, 1, 3, 2, 1, 3. A gift box must hold **one of every flavour**, so Pablo has to scoop up a stretch of neighbouring sweets from the belt that contains all three flavours. He wants the stretch to be as **short** as possible, because the belt keeps moving and he is slow. How short can it be?

For the sum and product windows of the first two articles the state was a single number. Here one number is not enough. To know whether the stretch holds every flavour, Pablo has to know **how many of each flavour** it holds. This article is about windows whose state is a **table of counts**, and about the one extra number that keeps the table fast.

### The picture: an inspector with a tally board

> [!picture] A conveyor belt and a tally board
> The belt carries the sweets past an inspector. The inspector looks at a stretch of the belt, the window. Beside the belt hangs a **tally board**: one row for each flavour, showing how many sweets of that flavour are in the window. Above the board is a lamp, labelled **present**, that shows how many flavours have at least one sweet in the window. When a sweet joins the window, its tally goes up by one. When a sweet leaves, its tally goes down by one. The inspector never counts the whole window again; he only updates one row.
>
> | At the factory | In a program |
> |---|---|
> | the stretch of belt in view | the window `[l, r]` |
> | the tally board | an array `count[v]`, how many times `v` is in the window |
> | a new sweet joining on the right | `add(r)`: `count[a[r]]++` |
> | a sweet leaving on the left | `drop(l)`: `count[a[l]]--` |
> | the **present** lamp | a counter `present`: how many values have `count > 0` |
> | "every flavour is there" | `present == c`, the number of flavours |
> | looking at the whole board to decide | a loop over `c` rows, which is slow |
> | looking at the lamp | one comparison, which is fast |

![A belt with seven sweets of flavours 1, 2, 1, 3, 2, 1, 3. The first four are in the window. A tally board shows flavour 1 twice, flavour 2 once and flavour 3 once. A lamp reads present equals 3 of 3 flavours.](img/tally.svg)

Here is the table at every step, as the head of the window moves along the belt.

{{trace: SRC-06/cover.trace.md}}

Read the third column: it is the tally **after** the new sweet joined and **before** the tail moved. At `r = 3` the board reads `(2, 1, 1)` and the lamp shows 3, so the window has everything. The loop records its length (4), drops a 1 from the left, and sees the lamp still on, so it records 3, and drops the 2, and the lamp goes off.

### The idea in plain words

**A table is the state.** The window's state is `count[v]` for every value `v`. Adding or dropping an element changes **one** entry, so each update takes `O(1)`. We have used the same idea for sums: the state changes a little each time and we never recompute it from scratch.

**The question must also be fast.** The rule might be "the window holds every one of the `c` values". If we answer it by looking at all `c` rows of the table, each question costs `O(c)` and the whole sweep costs `O(n · c)`. When `c` is as big as `n` that is quadratic again. So we keep a **second, tiny state** that answers the question instantly: `present`, the number of values with a tally above zero. Then the rule is `present == c`, one comparison.

**Keeping** `present` **up to date.** Only two things can change it:

- When `count[x]` goes from 0 to 1 (adding `x`), `present` goes up by one.
- When `count[x]` goes from 1 to 0 (dropping `x`), `present` goes down by one.

Every other change to a tally leaves `present` alone. This is the trick of this article, a **counter of counters**: a summary of the table that is updated in the same `O(1)` step as the table itself.

**The loop.** Since "contains every value" is closed under growing, we need the shortest loop of [[SRC-06.02]]: add `a[r]`, and while the window is good, record its length and drop from the left.

**Values that are not small.** If the values can be up to `10^9`, the table `count[v]` is too big. Replace the array by a `std::unordered_map` or `std::map` ([[LNG-17]]), or **compress** the values first: sort a copy, remove duplicates, and replace each value by its position in the sorted list. Compression costs `O(n log n)` once; after that the table is a plain array of size at most `n`.

### A tiny example by hand

The belt `1 2 1 3 2 1 3` with `c = 3`, following the trace:

- `r = 0, 1, 2`: the window grows to `[1 2 1]`. The tallies reach `(2, 1, 0)` and `present` is 2. Not all flavours yet.
- `r = 3`: the sweet 3 joins. Tallies `(2, 1, 1)`, `present = 3`. Record length 4. Drop the 1 at position 0: tallies `(1, 1, 1)`, still 3 present. Record length 3. Drop the 2: tallies `(1, 0, 1)`, `present = 2`. Stop.
- `r = 4`: the sweet 2 joins: `(1, 1, 1)`, present 3. Record length 3. Drop the 1: `(0, 1, 1)`, present 2. Stop.
- `r = 5`: a 1 joins: present 3 again. Record 3. Drop the 3: present 2. Stop.
- `r = 6`: a 3 joins: present 3. Record 3. Drop the 2. Stop.

The shortest length is 3, and it appears several times.

### The precise version

For values `1, ..., c`, the whole program is:

{{code: SRC-06/cover.teach.cpp region=solve}}

Look at the two lines that update `present`:

- `if (count[a[r]]++ == 0) ++present;` reads the **old** tally, adds one, and counts a new flavour if the old tally was 0.
- `if (--count[a[l]] == 0) --present;` subtracts one and compares the **new** tally with 0.

The two comparisons use the old tally on the way in and the new tally on the way out, and both mean the same thing: "the tally crossed between 0 and 1".

An equivalent way to write it keeps the number of flavours still **missing** instead of the number present. It is the same counter seen from the other side, and some people find it easier to read, because the window is good when `missing == 0`.

{{code: SRC-06/cover.contest.cpp region=snippet}}

### Why it works

**In one breath.** The table always matches the window, `present` always matches the table, and the shortest loop is correct for any rule that is closed under growing.

**The full argument.** We keep two facts true at the end of every update.

*Fact 1: `count[v]` is the number of times `v` occurs in `a[l..r]`.* It holds at the start (empty window, all zeros). Adding `a[r]` makes `a[r]` one of the window's elements, and we add 1 to its tally. Dropping `a[l]` removes it, and we subtract 1.

*Fact 2: `present` equals the number of values `v` with `count[v] > 0`.* It holds at the start (0). A change of one entry `count[x]` changes the number of positive entries by +1 if it went from 0 to 1, by -1 if it went from 1 to 0, and by 0 otherwise. We make exactly that change to `present`.

The window holds every value from 1 to `c` if and only if `present == c`, since the values are in `1..c`. The rule is closed under growing (a bigger window holds everything a smaller one holds). The proof of the shortest loop in [[SRC-06.02]] then applies without change.

**Check on the tiny example.** In round `r = 3` the tallies are `(2, 1, 1)` and `present = 3`. Fact 2: the positive entries are all three, so `present = 3`. After dropping the 1 at position 0, `count[1]` goes from 2 to 1: not 0, so `present` stays 3. After dropping the 2, `count[2]` goes from 1 to 0, and `present` becomes 2. This matches the trace.

### What it costs

Each update is `O(1)` and each pointer moves at most `n` times, so the sweep is `O(n)`. The table needs `O(c)` memory. If you have to compress values first, add `O(n log n)` for the sort; with a hash map, expect `O(n)` on average; with `std::map`, `O(n log n)`. The saving over scanning the table in every round is the factor `c`: for `n = c = 2 · 10^5`, about `4 · 10^10` steps against `4 · 10^5`.

### Example problem E1: every flavour

> **Problem.** A belt carries `n` sweets. Sweet `i` has a flavour `a_i`, a number between 1 and `c`. Print the length of the shortest stretch of neighbouring sweets that contains **all** `c` **flavours**, or `-1` if no stretch does.
>
> Limits: `1 <= n <= 2 · 10^5`, `1 <= c <= 2 · 10^5`, `1 <= a_i <= c`.
>
> Sample input: `7 3` and `1 2 1 3 2 1 3`. Sample output: `3`.

**Plan.**
1. **Closed which way?** A stretch that has all the flavours still has them when it grows. Closed under growing: shortest loop.
2. **State.** A tally `count[1..c]` and the counter `present`.
3. **Loop.** Add `a[r]`. While `present == c`: record the length, then drop `a[l]`.
4. **No answer.** If `best` is still `n + 1`, print `-1`. That happens when some flavour never appears (and always when `c > n`).

{{code: SRC-06/cover.teach.cpp region=solve}}

On the sample the answer is 3, as in the trace.

The program was compared with a brute-force program that looks at every stretch, collects its flavours in a `std::set` and checks whether the set has `c` members. The 1,000 random inputs have 1 to 14 sweets, with 1 or 2 flavours, up to 4, or up to 6, and sometimes more flavours than sweets (answer `-1`). The hand-made inputs include one sweet and one flavour, three sweets of one flavour with two flavours promised (answer `-1`), a belt where every flavour appears once in a row (the answer is the whole belt), a shortest stretch in the middle, a belt with the rare flavours at both ends, and a long run of one flavour followed by a single other one.

**Cost.** `O(n + c)` time and `O(c)` memory.

**Contest version.** The `missing` form from the "precise version" part. It passed the same tests.

### Example problem E2: windows that are anagrams

> **Problem.** You are given a text `T` and a pattern `P` made of lowercase letters. Count the windows of `T` of length `|P|` whose letters are exactly the letters of `P`, in any order.
>
> Limits: `1 <= |P|, |T| <= 2 · 10^5`.
>
> Sample input: `cbaebabacd` and `abc`. Sample output: `2`.

The window has a **fixed length** `m = |P|`, so there is no left pointer to push: the tail moves exactly when the head does. Each round adds `T[r]` and, once the window is full, removes `T[r - m]`.

The state is the table of letter counts, as before, but now the question is "do the counts of the window **equal** the counts of the pattern?". Comparing two arrays of 26 numbers costs 26 steps, which is fine for 26 letters but would not be for many values. So we apply the counter-of-counters idea again. Keep `diff[x]`, the window's count of the letter `x` minus the pattern's count, and a counter `wrong`, the number of letters with `diff != 0`. The window is an anagram exactly when `wrong == 0`.

{{trace: SRC-06/anagram.trace.md}}

{{code: SRC-06/anagram.teach.cpp region=solve}}

The helper `change` first takes the letter out of the `wrong` count if its difference is non-zero, applies the change, and puts it back if the new difference is non-zero. In that way `wrong` is always right, whatever the change was.

A simpler version for 26 letters compares the two arrays directly in each round:

{{code: SRC-06/anagram.contest.cpp region=snippet}}

Both versions passed the same tests: 1,000 random inputs, using an alphabet of 2, 3 or 26 letters, a text of up to 20 letters, a pattern of up to 5, and half of the patterns taken from the text and shuffled; plus 8 hand-made cases (a single letter that matches, a single letter that does not, a pattern longer than the text, a text of one repeated letter, an overlapping pair of matches, and the sample).

### Where the picture breaks

- **An inspector can glance at a board with three rows.** A program has to deal with `c` rows, which can be 200,000. The lamp (`present`) is what keeps the cost small. If you forget it, the picture still looks right and the program is slow.
- **A tally board starts blank each day.** In a program the table must be cleared for every test case, and it must be sized for the values. A table that is too small is an out-of-range error; one that is too big and cleared every time can be slow if there are many small tests.
- **Sweets have flavours 1, 2, 3.** Real values may be huge, negative or strings. The factory has no board for them. Compress them, or use a map.
- **The picture shows "all flavours".** Other rules need a different second counter: "no flavour appears more than once" needs the number of flavours with a tally above one, and so on. The lamp is a design choice for each rule.

### Mistakes and misconceptions

> [!watch] Counting elements instead of kinds
> `present` is the number of **different** values in the window, not its length. If you write `++present` on every add, then on `1 1` with `c = 2` the program thinks the window holds both flavours. Raise `present` only when the tally goes from 0 to 1.

> [!watch] Lowering `present` on every drop
> The mirror mistake: dropping one copy of a flavour that has more copies still in the window must not change `present`. Lower it only when the tally reaches 0. In the trace at `r = 3`, dropping the first 1 leaves `present` at 3.

> [!watch] Scanning the table in each round
> A loop over all `c` rows in the `while` condition makes the sweep `O(n · c)`. It passes small tests and fails large ones. If your state is a table, ask what small number summarises the rule.

> [!watch] A table that is too small
> If values reach `10^9`, `count[a[r]]` writes far outside a small array. Check the range of the values before you pick the table; compress or use a map.

> [!watch] Forgetting to start the table at zero
> A global array starts at zero, a local one does not. A `vector<int> count(c + 1, 0)` is safe. In a problem with many test cases, clear only the entries you touched, or build a new table.

> [!watch] A pattern longer than the text
> If `m > n` there is no window at all, and `T[r - m]` would be read at a negative position in some versions. Return 0 before the loop starts. The teaching code does this on its first line.

> [!watch] Removing the old letter too early or too late
> For a fixed window of length `m`, the letter that leaves in round `r` is `T[r - m]`. Using `T[r - m + 1]` removes a letter that is still inside the window and gives a window one letter too short.

### Check yourself

**1. Predict.**
In the sweet trace, what are the tallies and `present` right after the loop in round `r = 3` has finished?

<details class="answer">
<summary>Show answer</summary>

Dropping the first 1 leaves another copy at position 2, so all three flavours are still present. Dropping the 2 removes its last copy. Now the window contains `[1, 3]` at positions 2 and 3, the tallies are `(1, 0, 1)` and `present = 2`. The loop stops at that loss of a flavour.

</details>

**2. Find the bug.**
A student writes `++count[a[r]]; ++present;` for adding a sweet. What does the program print for the belt `1 1 1` with `c = 2`, and what should it print?

<details class="answer">
<summary>Show answer</summary>

After two sweets `present` is 2, equal to `c`, so the program thinks the window `1 1` has both flavours and reports length 2. The belt has no flavour 2 at all, so the right answer is `-1`. The counter must count kinds, so it must go up only when a tally goes from 0 to 1.

</details>

**3. Find the other bug.**
Another student writes `--count[a[l]]; --present;` for dropping. On the window `1 1 2` with `c = 2`, what does `present` read after dropping the first 1, and what should it read?

<details class="answer">
<summary>Show answer</summary>

It reads 1, but the window `1 2` still has both flavours, so it should read 2. The tally of flavour 1 went from 2 to 1, not to 0, so `present` should not change. The program would stop recording and miss a good window.

</details>

**4. Big values.**
The flavours are numbers up to `10^9` and there are `n = 2 · 10^5` sweets. What do you change?

<details class="answer">
<summary>Show answer</summary>

A table of size `10^9` is too large. Compress the values: copy the array, sort it, remove duplicates, and replace each value by its index in the sorted list (use `lower_bound`). The new values are in `0..n-1`, so the table is small. The cost is `O(n log n)` for the sort and the lookups. The sweep stays `O(n)`. A `std::unordered_map` for `count` is the other option.

</details>

**5. Fixed length.**
In the anagram trace at `r = 3`, which letter enters, which leaves, and why is `wrong` equal to 2?

<details class="answer">
<summary>Show answer</summary>

The letter `e` enters and the letter `c` leaves (the window length is 3, so the letter leaving is `T[3 - 3] = T[0]`). The window is `bae`. Compared with the pattern `abc`, `e` has a surplus of one (`diff = +1`) and `c` is missing (`diff = -1`), while `a` and `b` match. Two letters differ, so `wrong = 2`.

</details>

**6. Why** `wrong == 0` **works.**
The window `abb` is compared with the pattern `abc`. What are the three `diff` values, and what is `wrong`?

<details class="answer">
<summary>Show answer</summary>

`diff[a] = 1 - 1 = 0`, `diff[b] = 2 - 1 = +1` and `diff[c] = 0 - 1 = -1`. Two letters differ, so `wrong = 2` and the window is not an anagram. When every `diff` is 0, the window has exactly the pattern's counts of every letter, and since both have length `m`, the letters are the same multiset.

</details>

### Variants and extensions

- **Other rules, other second counters.** "Some value appears at least `c` times": keep the number of values with a tally of at least `c`. "Every value appears an even number of times": keep the number of odd tallies. The table is the same; the small counter changes.
- **Different values in the window.** The count of different values is `present`. Any rule that can be phrased with it, such as "at least `k` different values", uses the same two lines.
- **Strings.** For lowercase letters the table has 26 entries, and comparing the table directly is fine. For long alphabets or words, use the counter.
- **Fixed-length windows.** No left pointer: the leaving element is `r - m`. This is the shape for "every window of length `m`" questions.
- **A map instead of an array.** When the value set is sparse, `std::unordered_map` or compression keeps the memory small.
- **Hash of the window.** For "does this window look like that pattern" with huge alphabets, a rolling hash replaces the table; that belongs to the string chapters.

### What to practise next

- **Drill 1:** change E1 so that the flavours are given as numbers up to `10^9` and the box needs the `c` flavours listed in a second line. Use compression.
- **Drill 2:** write a loop that records, for each `r`, how many different values the window `[l, r]` holds, for a window of fixed length `m`.
- **Drill 3:** for the anagram problem, change the pattern to uppercase and lowercase letters together (52 symbols). What changes in the table?

### Quick recap

- When the window's state is a **table of counts**, adding or dropping an element changes one entry in `O(1)`.
- Keep a second small number that answers the rule: `present` (values with a positive tally), `missing`, or `wrong` (letters whose counts differ from a target).
- Update the small number only when a tally crosses between 0 and 1 (or between equal and different).
- "Contains every value" is closed under growing, so the **shortest** loop applies; fixed-length windows move both ends together.
- Scanning the whole table in each round costs a factor `c`; the small counter removes it.
- Big or odd values need compression or a map.
- For a fixed-length window the leaving element is `T[r - m]`, and a pattern longer than the text has no windows at all.
