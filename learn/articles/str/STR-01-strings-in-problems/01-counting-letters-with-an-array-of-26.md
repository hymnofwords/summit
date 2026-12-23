---
id: STR-01.01
title: "Counting letters with an array of 26"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["count letters", "frequency array", "array of 26", "c - 'a'", "letter index", "histogram of letters", "most frequent letter", "first unique letter", "tally", "counting characters", "direct addressing", "unsigned char", "array of 256", "count array instead of map"]
---

### One slot for every letter

A great many string problems ask a question about **how often** letters appear. Which letter is the most common? Does a letter appear exactly once? Do two words use the same letters? The answers all start from one table: for each letter, how many times it occurs.

There is a simple way to build that table. A lowercase text uses only 26 letters, so keep **26 counters**, one per letter. Read the text once. For each character, find its counter and add one. When the text ends, the table holds the answer to every counting question, and each question afterwards takes 26 steps, not `n`.

This section shows the table, the one line of arithmetic that finds a letter's slot (`c - 'a'`), and three standard uses: the most common letter, the first letter that appears only once, and a table for text that holds more than lowercase letters. The idea is small, and a large share of later string work stands on it.

> [!picture]
> **Everyday picture: a tray with one slot per letter.** You are given a long word and a tray with a slot for each letter of the alphabet. You read the word letter by letter. For each letter you drop a bead into its slot. After the last letter, you look at the tray: the slot with the most beads belongs to the most common letter, and an empty slot means the letter never appeared. You never need to look at the word again.
>
> | At the tray | In the program |
> |---|---|
> | the word you read | the string `s` |
> | one slot per letter | `array<int, 26> count` |
> | the slot for the letter `p` | `count['p' - 'a']`, which is `count[15]` |
> | dropping a bead | `++count[c - 'a']` |
> | an empty slot | a count of 0 |
> | looking at the tray afterwards | a loop over the 26 cells |

![A row of the letters of mississippi. Dotted arrows lead each letter to a slot below. The slot for i holds four beads, the slot for m holds one, the slot for p holds two and the slot for s holds four. A note says the slot number is c minus a.](img/tray.svg)

### The idea in plain words

Computers store a `char` as a small whole number: its **character code**. In the usual ASCII table, `'a'` is 97, `'b'` is 98, and so on up to `'z'`, which is 122. The 26 lowercase letters have 26 **consecutive** codes. Subtract the code of `'a'` and you get a position from 0 to 25: `'a' - 'a'` is 0, `'b' - 'a'` is 1, `'z' - 'a'` is 25. That position is the letter's slot ([[LNG-11.03]]).

So the whole method is:

1. Make an array of 26 integers, all zero.
2. For each character `c` of the string, add one to `count[c - 'a']`.
3. Use the array.

Each character is read once, so the build costs `n` steps. The array has a fixed size of 26, so the memory does not grow with the text. Compare this with sorting the letters (`n log n`) or with a `map<char,int>` (`n log 26`, with a heavier constant). The array is simpler, faster, and has a natural order: slot 0 is `'a'`, so a scan from 0 to 25 visits letters in alphabetical order. That last point removes a whole class of tie-breaking work, as we will see.

### The precise version

The first helper builds the table. It returns the array by value, which is cheap because it holds only 26 integers.

{{code: STR-01/counting.cpp region=count-letters}}

The declaration `array<int, 26> count{}` fills every cell with zero. The `if` ignores any character that is not a lowercase letter, so a space or a capital letter does not index outside the array. If the statement promises that the text has only lowercase letters, you can drop the test. If you are not sure, keep it: writing outside an array is undefined behaviour and may not crash at once.

The second helper finds the **most common letter**.

{{code: STR-01/counting.cpp region=most-common}}

The loop starts at 1 and keeps `best`, the index of the largest count so far. It replaces `best` only when it sees a **strictly larger** count. So when two letters tie, the earlier one, which is the alphabetically smaller, stays. If the statement asks for the smallest letter among the most common, this is exactly right. If it asks for the largest, use `>=`.

The third helper finds the first letter in the text that occurs exactly once.

{{code: STR-01/counting.cpp region=first-unique}}

This takes two passes: one to count, one to look. The second pass goes through the **text**, not the table, because "first" means first in the text. Looking through the table would give the alphabetically first letter instead.

Here is the table for the word `mississippi`, and the helpers on four more words:

{{trace: STR-01/counting.trace.md}}

The first table lists the four letters that occur, with their slot numbers (`i` is slot 8, `m` is 12, `p` is 15, `s` is 18) and their counts. The letters `i` and `s` both occur four times, and the answer is `i`, the alphabetically earlier one. The program also checked every count against `std::map` on 500 random strings. The last table shows the most common letter and the position of the first unique letter for `banana`, `swiss`, `aabb` and `level`. In `swiss` the letter `w` is the only one that occurs once, at position 1. In `aabb` no letter is unique, so the answer is `-1`.

### Example 1 · The most common letter of a text

A statement gives a string of lowercase letters and asks for its most common letter, taking the alphabetically smallest if several tie.

For `mississippi` the table is `i: 4, m: 1, p: 2, s: 4`. The largest count is 4, held by `i` and `s`. The scan from slot 0 reaches `i` (slot 8) first, with count 4. When it reaches `s` (slot 18), the count 4 is not **strictly** larger, so `best` stays at `i`. The answer is `i` with 4.

Walk through the failure of a tempting alternative. Sorting the string gives `iiiimppssss`, and the longest run of equal letters is `iiii` and `ssss`, again a tie. You would need extra code to choose. The table needs none, because its order is the tie-break.

Two checks when you write this. First, the table has `26` cells, so a string with a capital letter or a digit would index out of range without the `if`. Second, the answer needs two numbers, the letter and the count, so return a pair or print both together.

### Example 2 · The first letter that appears only once

Given `swiss`, find the position of the first letter that occurs once. The table is `s: 3, w: 1, i: 1`. Read the text from the left: `s` has count 3, no; `w` has count 1, yes. The answer is position 1.

The reason for two passes is that the table forgets the order in which letters appeared. The first pass builds the table, and the second pass walks the text again and asks the table. The total is `n + n`, still linear.

For `aabb` every letter occurs twice, so the second pass never finds a count of 1, and the function returns `-1`. For the empty string the loops do nothing and it also returns `-1`. Decide in the statement what to print in that case, and test it.

A sibling question is "does any letter occur exactly `k` times?" The table answers it with one scan of 26 cells. A different sibling, "which letters occur in the text at all?", is a scan for counts above 0. When many questions ask about the same text, build the table **once** and reuse it.

### Example 3 · Capitals, digits and every other character

A text may hold capitals, digits, spaces and punctuation. There are two common ways to handle that.

**Fold the case.** If capital and lowercase letters are the same letter for the question, map both to one slot:

{{code: STR-01/snippets.cpp region=char-index}}

The call `tolower` turns `'Q'` into `'q'`, and subtracting `'a'` gives 16. The functions in `<cctype>` require either `EOF` or a value representable as `unsigned char`. When passing a byte stored in a possibly signed `char`, convert it to `unsigned char` first. On this platform that gives a value from 0 through 255 ([[LNG-11.04]]).

**One slot per possible byte.** If any character may appear and you need its own count, use an array of 256:

{{code: STR-01/snippets.cpp region=frequency-256}}

The cast `(unsigned char)c` is essential. On many compilers a plain `char` is signed, so a byte above 127 (such as the two bytes of an accented letter in UTF-8 text) would turn into a negative number, and `count[-61]` is out of range. With the cast, the byte `0xC3` becomes 195, a valid slot. For ordinary contest input, which is ASCII, this does not arise, but the cast costs nothing and the habit protects you.

Choosing between the two: if the problem is only about letters, use 26 cells and the `if`. If digits, spaces or symbols matter, use 256 cells, or 128 if you are sure the text is ASCII.

> [!why]
> **Why an array beats sorting or a map for this job.** A letter is a small number, and a small number can be used directly as an **address**. No comparisons are needed to find its counter: the arithmetic `c - 'a'` is the lookup. That is why the build costs one step per character, and why this technique is called *direct addressing*. It works whenever the keys are small whole numbers, including letters, digits, and small values from a statement ([[LNG-10.04]]). It fails when the keys are huge (such as numbers up to `10⁹`), and then a sort or a `map` takes over.

### What it costs

| Task | Time | Memory |
|---|---|---|
| build the table | `n` | 26 integers |
| most common letter | `n + 26` | the same table |
| first unique letter | `2n` | the same table |
| the 256-cell version | `n + 256` | 256 integers |

For `n = 10⁶` the build takes a few milliseconds. The table's own scan is 26 steps and does not depend on `n`.

Use `int` for counts when `n` is up to about `2 · 10⁹`. If the text is longer than that, or if you add many counts together, use `long long` ([[LNG-04.03]]). A statement that gives `n ≤ 2 · 10⁵` makes `int` safe.

Reading the string is part of the cost. Use `cin >> s` for one word, and `getline(cin, s)` for a line with spaces ([[LNG-11.02]]). Call `ios::sync_with_stdio(false)` for very long input ([[LNG-03.06]]).

### Where the picture breaks

- **A tray has no order of arrival.** The table forgets *where* each letter was. For questions about position (first, last, between) you need a second pass, as in Example 2.
- **Slots are fixed in number.** A tray for 26 letters cannot take a letter outside the alphabet. The `if` in `countLetters` is the guard. For other characters, you need the 256 version.
- **A letter is not always a small number.** The method needs the **keys** to be small. If the items are words or large numbers, the table must be a `map` or a sorted list.
- **The picture suggests that counts tell everything.** Counts lose the order of letters. Two words with equal tables can be different words, and a palindrome check needs positions, not counts ([[STR-01.03]]).
- **Beads do not overflow.** A counter in `int` can overflow if the text is enormous, and the cell type matters.

### Common mistakes

> [!watch]
> **Forgetting** `- 'a'`. Symptom: a crash or garbage output. Cause: `count[c]` uses the code 97 to 122 as the index of a 26-cell array. Fix: always subtract `'a'`.

> [!watch]
> **Indexing with a capital letter or a digit.** Symptom: wrong counts or a crash on some tests. Cause: `'A' - 'a'` is negative, and `'5' - 'a'` is far below 0. Fix: guard with `if ('a' <= c && c <= 'z')`, or fold the case first.

> [!watch]
> **Not clearing the array between test cases.** Symptom: counts from a previous case leak into the next. Cause: a global array that is filled once. Fix: declare the array inside the function, or reset it with `fill` per case ([[LNG-03.03]]).

> [!watch]
> **Using** `>=` **when scanning for the most common letter.** Symptom: the wrong letter on ties. Cause: the later letter replaces the earlier one. Fix: replace only on a strictly larger count if the smaller letter must win.

> [!watch]
> **Scanning the table for "first" in the text.** Symptom: the alphabetically first unique letter instead of the textually first. Cause: the second pass walks the table. Fix: walk the string and look each letter up.

> [!watch]
> **Indexing a plain** `char` **in a 256-cell array.** Symptom: a crash on non-ASCII input. Cause: a negative index. Fix: cast to `unsigned char`.

> [!watch] **Comparing counts of texts with different lengths of tables.** Symptom: digits or spaces are counted as letters. Cause: `count[c - 'a']` for a space gives `32 − 97 = −65`, and the program writes in front of the table. Fix: test `if (c >= 'a' && c <= 'z')` before counting, or use a table for all 256 characters.


### Check yourself

1. **Q1:** What is the slot number of `'k'` in the 26-cell table?

<details class="answer">
<summary>Show answer</summary>

The slot is 10. In ASCII, `'k' - 'a' = 107 − 97 = 10`. The index starts at zero, so the eleventh letter fits slot 10. Check that the input is a lowercase letter before indexing the 26 counters.

</details>

2. **Q2:** What does `mostCommon` return for `zzaa`, and why?

<details class="answer">
<summary>Show answer</summary>

`a` with count 2. Both letters occur twice. The scan starts at `a` (slot 0), and `z` (slot 25) is not strictly larger, so `a` stays.

</details>

3. **Q3:** For the string `abcab`, what position does `firstUnique` give?

<details class="answer">
<summary>Show answer</summary>

Position 2. The counts are `a: 2, b: 2, c: 1`. The first letter in the text with count 1 is `c`, at index 2.

</details>

4. **Q4:** Why do we cast to `unsigned char` before indexing a 256-cell array?

<details class="answer">
<summary>Show answer</summary>

A plain `char` may be signed, so bytes above 127 become negative numbers, and a negative index is outside the array. The cast makes the value 0 to 255.

</details>

5. **Q5:** A text has `n = 10⁶` characters. How many steps does the table method take, compared with sorting the text?

<details class="answer">
<summary>Show answer</summary>

About `10⁶` steps for the table, plus 26 for the scan. Sorting takes about `n log₂ n`, roughly `2 · 10⁷` comparisons. The table is about twenty times fewer steps here, and also uses less memory traffic.

</details>

6. **Q6:** The counts of a word are `a: 2`, `n: 2`, `b: 1`. Can its letters be arranged to a palindrome?

<details class="answer">
<summary>Answer</summary>

Yes, for example `naban`. At most one letter may have an odd count, and it stands in the middle. Here only `b` is odd.

</details>

### Variants and extensions

- **Letters that appear at least** `k` **times.** One scan of the 26 cells.
- **Uppercase and lowercase counted apart.** Use 52 cells, or 128 for ASCII, with the character code as the index.
- **Counting digits.** The same idea with `c - '0'` and 10 cells.
- **Counting pairs of letters.** A table of `26 × 26` cells, indexed by `(first - 'a') * 26 + (second - 'a')`.
- **Counting inside a range of the string.** Build prefix counts, one 26-cell table per position, then subtract two tables to count in any substring ([[LNG-10.04]] has the idea for numbers).
- **Sorting a string by counting.** Write out each letter as many times as its count. It is counting sort for letters ([[SRT-01.05]]).

### What to practise next

- **Drill 1:** by hand, build the table for `banana` and give the most common letter, the first unique letter and the number of distinct letters.
- **Drill 2:** write a program that reads a line with spaces and capitals and prints the counts of the letters that occur, in alphabetical order, ignoring case.
- **Drill 3:** change `mostCommon` so that ties go to the **largest** letter. Then write a test that fails on the old version and passes on the new one ([[CON-03.06]]).

### Quick recap

- A lowercase letter's slot is `c - 'a'`, a number from 0 to 25. One array of 26 counters holds the counts of a whole text.
- Building the table costs `n`; scanning it costs 26. The array's order gives the alphabetical tie-break for free.
- For "first in the text" questions, build the table first, then walk the text again.
- Guard against characters outside `a` to `z`, or fold the case, or use 256 cells with an `unsigned char` cast.
- Direct addressing works when keys are small whole numbers. For huge keys use a sort or a `map`.
- Counts lose order, so they cannot answer questions about positions.
