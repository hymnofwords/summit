---
id: STR-01.02
title: "Anagrams"
level: L2
hard: false
prereqs: [STR-01.01]
cues: ["anagram", "anagrams", "same letters different order", "sorted key", "group anagrams", "letter counts equal", "deletions to make anagrams", "anagram windows", "sliding window counts", "find anagrams in text", "permutation of a string", "multiset of letters", "compare two count arrays", "rearrange letters"]
---

### The same tiles in a different order

Two words are **anagrams** if one can be made from the other by rearranging its letters. `listen` and `silent` are anagrams. `cabbage` and `baggage` look alike, but they are not: one has two `b`s and the other has three `g`s. The test is always the same question: *does every letter occur equally often in both words?*

That question has two standard answers. You can **sort** the letters of both words and compare the results. Or you can **count** the letters of both and compare the tables, using the array of 26 from [[STR-01.01]]. Counting is faster, and it also leads to a bigger idea: if the counts are kept up to date as you move along a text, you can find anagrams of a pattern *inside* a long text without rebuilding anything.

This section covers the check, grouping words that are anagrams of each other, the fewest deletions that make two words anagrams, and the sliding window that counts anagram windows in a text.

> [!picture]
> **Everyday picture: letter tiles from a word game.** You are given two racks of tiles. To decide whether both racks can spell the same word, you do not try arrangements. You count: how many `e` tiles are on each rack, how many `i` tiles, and so on. If every letter has the same number of tiles on both racks, the two racks hold the same tiles, so the words are anagrams. The order of the tiles on the rack does not matter at all.
>
> | At the game table | In the program |
> |---|---|
> | a rack of tiles | a string |
> | counting the tiles of one letter | one cell of `count` |
> | the same number of every letter on both racks | the two count arrays are equal |
> | putting the tiles in alphabetical order | sorting the string |
> | the alphabetical rack as a label | the **sorted key** |
> | a rack with a different number of tiles | strings of different lengths |

![The words listen and silent shown as two rows of letter tiles with the same six letters in different orders. Under them a row of counts shows each of e, i, l, n, s and t appearing once in both words. A note says equal counts for all 26 letters means anagrams.](img/tiles.svg)

### The idea in plain words

Order does not matter for an anagram. What matters is the **multiset** of letters: the collection of letters with their repeat counts. Two strings are anagrams exactly when their multisets are equal.

Two representations of the multiset are useful:

- **The count table.** 26 numbers, one per letter. Two strings are anagrams when the tables are equal cell by cell. Building a table is `n` steps and comparing is 26.
- **The sorted string.** Sort the letters, and the result is a fixed *canonical form*: every anagram of a word has the same sorted string. Building it is `n log n`. Its advantage is that it is a **single value** you can use as a key in a `map` or `set`.

The same two representations give you the rest of the section:

- To **group** a list of words into anagram classes, use the sorted string as the key of a `map`.
- To count the **deletions** that make two words anagrams, compare the tables cell by cell and add up the differences.
- To find anagrams of a pattern in a long text, keep a table for the *current window*, and update it as the window slides.

### The precise version

The check compares two tables. It makes one table of differences: add one for each letter of `a`, subtract one for each letter of `b`. If every cell ends at 0, the words are anagrams.

{{code: STR-01/anagram.cpp region=same-counts}}

The length test comes first. Strings of different length cannot be anagrams, and the early return also keeps the table honest. The final line checks that all 26 cells are zero.

To **group** words, use the sorted word as the key:

{{code: STR-01/anagram.cpp region=group-key}}

The `map` keeps keys in alphabetical order, and each value is the list of words that share the key. Sorting costs `k log k` for a word of length `k`, which is small for words and reasonable for strings of a few hundred letters.

For the **fewest deletions**, notice that a letter that occurs more often in one string than the other must lose the difference. The other letters need no change.

{{code: STR-01/anagram.cpp region=deletions}}

The difference table is the same as before. The answer is the sum of the **absolute values** of its cells: each unit of surplus, on either side, is one deletion.

The last helper counts the **windows** of a text that are anagrams of a pattern.

{{code: STR-01/anagram.cpp region=window-anagrams}}

The array `need` is the pattern's table, which never changes. The array `have` is the table of the current window. Each step adds the new right letter. Once the window is longer than the pattern, it also removes the left letter that slid out, so `have` always describes exactly the last `m` letters. When the window has full length and `have == need`, one more anagram window is found. Comparing two arrays of 26 is 26 steps.

Here are the checks on word pairs, the grouping, and the windows of a small text:

{{trace: STR-01/anagram.trace.md}}

The first table covers four pairs. `listen`/`silent` are anagrams. `cabbage`/`baggage` are **not**: `cabbage` has `c, a, b, b, a, g, e` and `baggage` has `b, a, g, g, a, g, e`, so after removing the shared `a, a, b, g, e` the leftovers are `c, b` in the first and `g, g` in the second, four letters in all, matching the 4 in the table. The pair `abc`/`xyz` shares nothing, so 6 deletions. The pair `aab`/`abb` needs 2. The second table groups six words by sorted key into three groups. The third table lists the windows of length 3 in `cbaebabacd` and marks the two that are anagrams of `abc`. The last table compares the cost of rebuilding each window against sliding: for `n = 100000` and `m = 1000`, about 101 million steps against 2.8 million.

### Example 1 · Are two words anagrams?

Take `listen` and `silent`. Add one for each letter of the first word: `l, i, s, t, e, n` all become 1. Subtract one for each letter of the second: they all return to 0. Every cell is zero, so the answer is yes.

Take `rat` and `car`. After adding `r, a, t` and subtracting `c, a, r`, the cells for `t` and `c` are `+1` and `−1`. They are not zero, so the answer is no.

Take `ab` and `abc`. The lengths differ, so the answer is no without looking at letters.

One more point: **case**. If the statement treats `Listen` and `silent` as anagrams, fold the case first, with `tolower`, as in [[STR-01.01]]. If it does not, keep 52 or 128 cells. Read the statement.

Sorting is also correct and short: `sort` both strings and compare them. It costs `n log n`, which is fine for short words. For one pair of two million-letter strings the table is much faster.

### Example 2 · Grouping a list of words

A dictionary has the words `tea ate tan eat nat bat`. Sort the letters of each word to get its key:

| word | sorted key |
|---|---|
| tea | aet |
| ate | aet |
| tan | ant |
| eat | aet |
| nat | ant |
| bat | abt |

The `map` collects the words under each key. The result is three groups: `{tea, ate, eat}`, `{tan, nat}` and `{bat}`. Two words are anagrams exactly when they land in the same group.

This works because the sorted string is a **canonical form**: a single representative for the whole class. Any rule that gives equal outputs for anagrams, and different outputs for non-anagrams, would work too. A table of counts written as text, such as `a1e1t1`, is another canonical form. Pick the one that is quickest to write. For short words, sorting is the quickest.

A common slip is to use the **original** word as the key. Then every word is its own group.

### Example 3 · Anagram windows in a text

Count the windows of `cbaebabacd` that are anagrams of `abc`. The pattern has length 3, so every window has three letters. The eight windows are `cba, bae, aeb, eba, bab, aba, bac, acd`. Two of them, `cba` and `bac`, have the letters `a, b, c`, one each. The answer is 2.

Checking every window from scratch costs `m + 26` per window, which is fine for these small numbers but heavy for a text of a million letters and a pattern of a thousand. The sliding version does not rebuild. When the window moves one step to the right, one letter enters and one leaves, so two cells of `have` change:

- from `cba` to `bae`: `c` leaves, `e` enters;
- from `bae` to `aeb`: `b` leaves, `b` enters (the table is unchanged);

and so on. Each step costs two updates and one comparison of 26 cells, about 28 steps, **independent of the pattern length**. In the table of costs, the sliding version stays around 28 steps per window while the rebuilding version grows with the pattern.

There is a further trick: keep a counter of how many cells differ from the pattern, and update it when a cell changes. Then the test per step is one comparison with zero, so the whole scan is `n` steps with no factor 26. The practice problem works with either version.

> [!why]
> **Why counting works for anagrams.** An anagram is made by moving letters around, never by adding or removing any. Moving a letter changes its *position* but not its *count*. So the count table is unchanged by any rearrangement. Conversely, two strings with equal tables can be turned into each other: line up the letters of both in alphabetical order, and the two sorted strings are equal, so the rearrangement exists. Counting and sorting are two ways of looking at the same fact: *the multiset is all that matters*.

### What it costs

| Task | Time | Memory |
|---|---|---|
| anagram check with tables | `n + 26` | 26 integers |
| anagram check by sorting | `n log n` | a copy of each string |
| group `w` words of length `k` | `w · k log k` and the map's `log w` | the map |
| deletions to make two strings anagrams | `n + m + 26` | 26 integers |
| anagram windows, sliding | `n · 26` | 52 integers |
| anagram windows with a mismatch counter | `n` | 52 integers |

Keys in a `map` of strings cost a comparison of up to `k` letters each time, so the real cost of grouping is `w log w · k`. For a few thousand words, this is nothing.

If the text is very long, make sure to read it with fast input ([[LNG-03.06]]).

### Where the picture breaks

- **Tiles are all different physical objects.** In a string, equal letters are interchangeable, so only counts matter. The tile picture suggests this correctly, but it hides that *positions* have no role in the anagram test.
- **A rack holds a few tiles.** Texts hold millions. The table does not grow, which is why counting is the right tool at scale.
- **Words in a game must be real words.** An anagram in a contest problem needs no dictionary: any rearrangement counts.
- **A rack is one set of tiles.** A window slides, so the tiles change. The sliding table is the way to keep the count of the *current* rack.
- **Two racks with equal tiles are anagrams, but equal tiles do not mean the same arrangement.** Counting cannot tell you *where* a letter was. If the question depends on order (a palindrome, a subsequence), counts are not enough ([[STR-01.03]], [[STR-01.04]]).

### Common mistakes

> [!watch]
> **Comparing the strings directly.** Symptom: `listen` and `silent` are reported as different. Cause: the test uses `a == b` instead of the counts. Fix: compare tables, or sort both first.

> [!watch]
> **Skipping the length check.** Symptom: `ab` and `abc` give a table with a single `-1`, and a careless test misreads it. Cause: no early return. Fix: compare lengths first, or check that every cell is 0.

> [!watch]
> **Using the unsorted word as the map key.** Symptom: every word is alone in its group. Cause: the key is the word itself. Fix: sort a **copy** and use that as the key, keeping the original in the list.

> [!watch]
> **Forgetting to remove the letter that slid out.** Symptom: the window table grows and never matches. Cause: only the new letter is added. Fix: when `i >= m`, subtract the letter at `i - m`.

> [!watch]
> **Testing the window too early.** Symptom: a false match before the window is full. Cause: the comparison runs from `i = 0`. Fix: compare only when `i >= m - 1`.

> [!watch]
> **Subtracting a signed difference without** `abs`. Symptom: deletions come out as 0 or too small. Cause: positive and negative differences cancel when summed. Fix: add `abs(diff[i])`.

> [!watch] **Comparing sets of letters instead of counts.** Symptom: `aab` and `abb` pass as anagrams. Cause: both contain exactly the letters a and b, but how often is ignored. Fix: compare the counts for each letter, or the sorted words: `aab` and `abb` differ in the second place.


### Check yourself

**The same letters, a different answer** Would a set of letters distinguish AAB from ABB? Both strings have length three. Which single count already rules out a rearrangement?

<details class="answer">
<summary>Show the reasoning</summary>

Both sets contain A and B. The first string needs two copies of A and the second supplies one. Count letters in AAB, then spend one count per letter in ABB. The last B takes its count below zero. That is the first letter you cannot pay for.

</details>

1. **Q1:** Are `evil` and `vile` anagrams? Are `evil` and `veil`?

<details class="answer">
<summary>Show answer</summary>

Both pairs use the letters `e, i, l, v`, one each, so yes, yes.

</details>

2. **Q2:** What are the fewest deletions that make `abcd` and `cdxy` anagrams?

<details class="answer">
<summary>Show answer</summary>

The tables differ for `a, b` (surplus in the first), and `x, y` (surplus in the second). Each of the four letters contributes 1, so the answer is 4. The shared `c, d` stay.

</details>

3. **Q3:** For text `abab` and pattern `ab`, how many windows are anagrams?

<details class="answer">
<summary>Show answer</summary>

The windows are `ab`, `ba`, `ab`. All three have one `a` and one `b`, so the answer is 3.

</details>

4. **Q4:** Why does the sliding table need only two updates per step?

<details class="answer">
<summary>Show answer</summary>

Moving the window one place adds exactly one new letter on the right and removes exactly one old letter on the left. All other letters stay in the window, so their counts do not change.

</details>

5. **Q5:** Group the words `stop pots tops opts post spot`. How many groups?

<details class="answer">
<summary>Show answer</summary>

All six have the letters `o, p, s, t` once each, so they have the same sorted key `opst`. There is one group of six.

</details>

### Variants and extensions

- **Case-insensitive anagrams.** Fold with `tolower`, then count.
- **Anagrams that ignore spaces and punctuation.** Count only letters, so the extra characters never touch a table.
- **Permutation of numbers.** The same idea with a table over values, or with a sorted copy, tests whether two arrays are rearrangements of each other ([[SRT-01.07]]).
- **Smallest window of the text that holds all the letters of a pattern.** The same table, with a window that grows and shrinks ([[STR-01.05]]).
- **Counting distinct anagram classes.** Count the groups in the map.
- **Hashing the table.** For very many windows, a polynomial hash of the table can replace the 26-cell comparison. That belongs to later string topics.

### What to practise next

- **Drill 1:** by hand, decide whether `triangle` and `integral` are anagrams. Write the count table of each.
- **Drill 2:** write `groupAnagrams` and run it on 10 words you choose. Print the groups, largest first.
- **Drill 3:** for the text `abcabcabc` and pattern `cab`, count the anagram windows with the slow version (rebuild each window) and the sliding version. Then change the text to a million letters and time both ([[CON-03.07]]).

### Quick recap

- Two strings are anagrams exactly when every letter occurs equally often in both. Order does not matter.
- Check with two count tables (`n + 26`) or by sorting both strings (`n log n`).
- The sorted string is a canonical key: equal for all anagrams, so a `map` groups them.
- The deletions that make two strings anagrams are the sum of the absolute differences of their counts.
- To count anagram windows of a pattern in a text, keep the table of the current window and update two cells per step.
- Counts hide positions, so they cannot answer order questions.
