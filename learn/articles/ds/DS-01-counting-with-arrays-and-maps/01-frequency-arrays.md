---
id: DS-01.01
title: "Frequency arrays"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["frequency array", "count array", "cnt[x]++", "histogram", "mode of a list", "most common value", "smallest missing value", "mex", "count of counts", "anagram check", "letter tiles", "counting letters", "counting digits", "offset for negative values", "reset between test cases", "values up to 10^6", "values up to 10^5", "direct addressing table", "bucket counting"]
---

### One counter for every possible value

A teacher has the marks of 200,000 pupils, each between 0 and 100. She wants to know which mark is the most common, which marks nobody got, and how many pupils scored at most 60. A first idea is to compare marks pair by pair, and that takes billions of steps. A much better idea is to keep **one counter for every possible mark**. Walk through the list once, and for each mark add one to its counter. At the end, every question is answered by looking at 101 counters instead of 200,000 pupils.

That is a **frequency array**. The index is the value, and the number stored at that index is how many times the value appeared. It is the simplest data structure in this book, and it is the one that wins the most problems. [[LNG-10.04]] introduced it with a tally sheet. This section goes further: how to read answers off the counters, how to compare two lists by their counters, how to count the counts, how to handle negative values, and how to reuse one big array over many test cases without paying to clear it each time.

The idea has one hard limit: the array needs a slot for every **possible** value, not only for the values that appear. If the values are small (up to a few million), that is fine. If they reach 10⁹ or 10¹⁸, you need the tools of [[DS-01.02]].

> [!picture]
> **Everyday picture: a row of jars, one for each bead colour.** A sorting machine has a belt of beads. Each bead carries a number. Below the belt stands a row of jars with numbers on their lids. Each bead drops into the jar with its own number. When the belt is empty, the amount of beads in each jar tells you how often that number came. You never need to look at the belt again.
>
> | In the machine | In the program |
> |---|---|
> | the belt, bead by bead | the input list, element by element |
> | the number on a bead | the value `x` |
> | the jar with that number | the slot `cnt[x]` |
> | dropping a bead in | `++cnt[x]` |
> | beads in a jar | how many times `x` appeared |
> | an empty jar | a value that never appeared |
> | the tallest jar | the mode |

![Ten beads with the values 3, 7, 3, 0, 7, 3, 1, 5, 7 and 2 on a belt, above ten jars numbered 0 to 9. The jars hold 1, 1, 1, 3, 0, 1, 0, 3, 0 and 0 beads. The jars for 3 and 7 are the tallest.](img/jars.svg)

### The idea in plain words

**Build the counters.** If values lie in `0 … maxValue`, make `cnt` of size `maxValue + 1`, all zero. For each element `x`, do `++cnt[x]`. This costs one step per element, and `maxValue + 1` steps to create the array.

**Read the answers.** Most questions are one pass over the jars:

- *How many times does `v` appear?* `cnt[v]`.
- *Which value is the most common?* The index of the largest counter. For ties, scan from small to large and use a strict `>`, so the smallest value wins.
- *Which value is the smallest one missing?* The first index with `cnt[v] == 0`. This is called the **mex** of the list (short for "minimum excluded value"). If every value from 0 to the maximum is present, the mex is one more than the maximum.
- *How many values appear exactly once?* Count the indices with `cnt[v] == 1`.
- *How many elements are at most `x`?* Add up `cnt[0] + … + cnt[x]`. A running total of the counters (a prefix sum) answers this for every `x` at once.

**Compare two lists.** Two lists hold the same multiset of values exactly when their counter arrays are equal. For two words, 26 counters are enough. A word can be spelled from a bag of letter tiles when, for every letter, the word needs no more than the bag holds.

**Count the counts.** After building `cnt`, you can build a second array `byCount`, where `byCount[k]` is the number of values that appear exactly `k` times. The array `byCount` has at most `n + 1` slots, because no value appears more than `n` times.

**Negative values.** An index cannot be negative. If values lie in `low … high`, store the value `v` at index `v − low`. When you print, add `low` back.

**Many test cases.** A problem may give 10⁴ test cases of 20 values each, all below 10⁶. Clearing a 10⁶-sized array for each case costs 10¹⁰ steps. Instead, remember which slots you touched, and reset only those.

### The precise version

Building the counters is three lines:

{{code: DS-01/freq.cpp region=count-values}}

The mode, the mex and the "exactly once" count in one pass:

{{code: DS-01/freq.cpp region=mode-and-mex}}

The strict `>` keeps the first (smallest) value among those with the same highest count. The mex is the first index whose counter is zero, or one past the array when no counter is zero.

Letter counting needs only 26 counters and two comparisons:

{{code: DS-01/freq.cpp region=letter-tiles}}

`canSpell` asks "does the bag hold enough of each letter?". `sameLetters` increments for one word and decrements for the other, and the words are anagrams when every counter ends at zero.

Values that do not start at zero:

{{code: DS-01/freq.cpp region=shifted-values}}

Counts of counts and a running total:

{{code: DS-01/freq.cpp region=frequency-of-frequencies}}

And the reset trick for many test cases:

{{code: DS-01/freq.cpp region=reset-touched}}

The `Counter` records a value in `touched` the first time its counter leaves zero. `reset` walks only that list.

{{trace: DS-01/freq.trace.md}}

The first table shows the jars of the picture: the value 3 and the value 7 both appear three times, so the mode is 3, the smaller one. The smallest absent value is 4. Four values (0, 1, 2 and 5) appear exactly once. The letter table gives `stone` and `notes` as anagrams, and shows that `book` cannot be built from the tiles `bokab`, because it needs two `o`. The temperature table shifts −5 … 5 to indices 0 … 10. The count-of-counts table shows that four values are absent, four appear once, none appear twice and two appear three times. The last line compares the work of the two reset methods: 20,000 steps against more than a billion.

### Example 1 · The most common mark

A class of ten pupils scored 3, 7, 3, 0, 7, 3, 1, 5, 7 and 2 out of 9. Which mark is the most common?

Build the counters: the marks 0, 1, 2 and 5 have one pupil each, the marks 3 and 7 have three, and the others have none. The largest counter is 3, and it belongs to both 3 and 7. A scan from 0 upwards with a strict `>` reaches 3 first and does not replace it on meeting 7. So the answer is mark 3, with three pupils.

Why does the order of the scan matter? A non-strict `>=` would replace the answer at 7 and report 7. The rule "smallest value on a tie" must be written into the comparison. The same trap exists with sorting: after sorting, equal values sit side by side, and your loop must keep the first group of the longest run, not the last.

A check against a different method catches such slips. The program sorts a copy of the list, finds the longest run, and compares it with the counter answer on 500 random lists ([[CON-03.07]]).

What if the marks went up to 10⁶ and `n` was only 10? A million counters for ten pupils is wasteful but still fast: the scan takes a million steps. It becomes a problem only with many test cases, which brings us to the reset trick below.

### Example 2 · Can the word be built from these tiles?

You have a bag of letter tiles `abcc`, and you want to spell `cab`. Count the letters of the bag: `a` once, `b` once, `c` twice. Count the letters of the word: `a`, `b`, `c` once each. For every letter the bag has at least as many as the word needs, so you can.

Now try `book` with the tiles `bokab`. The word needs two `o`, and the bag holds one. The check fails on the letter `o`, and one failing letter is enough to say no.

Anagrams use the same arrays with a stricter test: the two counts must be **equal** for every letter. `stone` and `notes` have the same counters, so they are anagrams. The test costs `O(|x| + |y| + 26)`, and it does not need to sort either word.

The same method handles digits (10 counters), DNA letters (4), days of the week (7), or the 52 letters of mixed case. The book calls this a **direct addressing table**: the key is the index, so there is no hashing and no collision. When the set of possible keys is small and known, nothing is simpler or faster.

### Example 3 · Counting counts, and at most x

Using the same ten marks, how many marks appear exactly twice? Build `byCount` from the counters. Four marks appear zero times (4, 6, 8, 9), four appear once (0, 1, 2, 5), none twice, and two (3 and 7) three times. So the answer is 0.

This "count of counts" idea shows up when a statement asks for "the number of values that appear exactly `k` times", or when you want the **most common frequency** rather than the most common value. A cheap check: the sum of all `k · byCount[k]` equals `n`, which is a cheap sanity check.

Now a running total. Define `P[x + 1] = cnt[0] + … + cnt[x]`. Then `P[x + 1]` is the number of elements with value at most `x`. In the trace, `P[4] = 6`: six pupils scored 3 or less (marks 0, 1, 2, 3, 3, 3). The number of elements in a range of values `lo … hi` is `P[hi + 1] − P[lo]`, two lookups after one pass. This is the idea behind counting sort ([[SRT-01.05]]) and prefix sums ([[DS-02]]).

> [!why]
> **Why one counter per value is enough.** A list is an ordered sequence, but many questions do not depend on the order: they depend only on how many times each value occurs. The counter array throws away the order and keeps exactly that. Everything the counters cannot answer, you must answer from the original list: positions, neighbours, first and last occurrence. Once you see that a question ignores the order, you can replace an `O(n²)` comparison of pairs by one pass of counting plus one pass over the counters.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| build counters for `n` values in `0 … V` | `n + V` | `V + 1` slots |
| read the mode, mex, once-only count | `V` | none |
| compare two words by letters | `n + 26` | 26 slots |
| running totals of the counters | `V` | `V + 1` slots |
| reset by clearing the whole array | `V` per test | none |
| reset by undoing touched slots | number of values added | the `touched` list |

The memory of an `int` array of `V + 1` slots is `4(V + 1)` bytes. For `V = 10⁶` that is 4 MB, and for `V = 10⁷` it is 40 MB. Most limits are 256 MB, so values up to about 10⁷ are usually safe, and the next section covers what to do beyond that.

A counter can overflow, too. With `n` up to 2 · 10⁵, a counter fits in `int`, but a **sum** of counters times values (for example the sum of all marks) may need `long long`.

### Where the picture breaks

- **Jars exist before the beads come.** The array needs one slot for every possible value, even if only five values ever appear. With values up to 10¹⁸ the jar shelf is impossible to build.
- **Jars forget the order of the beads.** The counters cannot say which value came first, or where a value sits. Keep the original list for questions about positions.
- **A bead always has a jar.** A value outside `0 … maxValue` has no jar, and writing there damages other memory without any message. Size the array from the statement's limits, and add one for a mex.
- **A jar can hold as many beads as you like.** A counter has a finite range. On the contest platform a signed 32-bit `int` holds at most `2,147,483,647`. An 8-bit `char` holds at most 127 or 255 depending on signedness. Choose a type that can represent the largest possible count before you start incrementing.
- **The jars are all emptied at the start.** A global array begins at zero, but a local `int cnt[N]` holds garbage. A vector is safe, because it fills with zeros.

### Common mistakes

> [!watch]
> **An array one slot too short.** Symptom: wrong answers or a crash for the largest value. Cause: `cnt[MAXV]` has indices `0 … MAXV − 1`. Fix: use `MAXV + 1` slots, and one more if you search for a mex.

> [!watch] Negative values as indices
> `cnt[-3]++` changes memory in front of the array, perhaps another variable. A crash is not guaranteed, only a wrong result. If the smallest value is −50, count in `cnt[v + 50]`, and subtract 50 when printing.

> [!watch]
> **Reporting the wrong value on a tie.** Symptom: the answer 7 where the statement wants 3. Cause: `>=` instead of `>` in a scan from small to large. Fix: decide the tie rule first, then write the comparison.

> [!watch]
> **Clearing a huge array for every test case.** Symptom: time limit exceeded on many small tests. Cause: `V` steps per test, times the number of tests. Fix: undo only the touched slots, or use a map ([[DS-01.02]]).

> [!watch]
> **Counting letters with** `c - 'a'` **on capital letters.** Symptom: negative indices. Cause: `'A' - 'a'` is −32. Fix: use `c - 'A'` for capitals, or an array of 128 or 256 slots indexed by the character itself.

> [!watch]
> **Forgetting that counters hold counts, not positions.** Symptom: an answer about "first occurrence" that is wrong. Cause: the counters kept no order. Fix: also store `firstSeen[x]` when the first position matters.

> [!watch] **Mixing up the index and the count when searching the mode.** Symptom: the program prints 3, and the most frequent value is 5. Cause: `best = max(best, cnt[v])` keeps **how often**, not **which**. Fix: keep the value itself: `if (cnt[v] > cnt[best]) best = v;`.


### Check yourself

1. **Q1:** The list is `2 2 5 0 5 5 2`. What are the counters for 0 to 5, the mode, and the mex?

<details class="answer">
<summary>Show answer</summary>

The counters are 1, 0, 3, 0, 0, 3 for the values 0 to 5. The values 2 and 5 both appear three times, so the mode is 2. The smallest absent value is 1, so the mex is 1.

</details>

2. **Q2:** Values lie between −50 and 50. What size must the array have, and where does the value −7 go?

<details class="answer">
<summary>Show answer</summary>

There are 101 possible values, so the array has 101 slots. The value −7 goes to index `−7 − (−50) = 43`.

</details>

3. **Q3:** Which of `listen`, `silent` and `tinsel` are anagrams of each other, and what does the check cost?

<details class="answer">
<summary>Show answer</summary>

All three have the same letter counts (`e`, `i`, `l`, `n`, `s`, `t` once each), so they are anagrams of each other. Each check costs the length of the two words plus 26 steps.

</details>

4. **Q4:** There are 5,000 test cases, each with 10 values below 10⁶. Compare clearing the whole array with undoing the touched slots.

<details class="answer">
<summary>Show answer</summary>

Clearing costs about `5,000 × 10⁶ = 5 · 10⁹` steps, which is far too slow. Undoing the touched slots costs about `5,000 × 10 = 50,000` steps.

</details>

5. **Q5:** You build `cnt` for a list of `n = 10⁵` values. What is the value of `Σ cnt[v]`, and what is the value of `Σ v · cnt[v]`?

<details class="answer">
<summary>Show answer</summary>

The first is `n = 10⁵`, because every element is counted once. The second is the sum of all the elements of the list. It may need `long long`.

</details>

6. **Q6:** `cnt` for the values 0 to 4 is `1 0 3 0 2`. Write down the sorted list. What does this method of sorting cost?

<details class="answer">
<summary>Answer</summary>

`0 2 2 2 4 4`. One pass over the numbers and one over the possible values: `O(n + V)`, where `V` is the number of possible values.

</details>

### Variants and extensions

- **Two arrays at once.** Counting `cnt1` for one list and `cnt2` for another lets you ask for common values, or for the values that appear in the first list but not in the second.
- **Difference of counters.** Add for one word and subtract for another, as `sameLetters` does. The difference array is zero exactly where the lists agree.
- **Counting by a computed key.** The index does not have to be the raw value. It can be `x % 10`, the last digit, the number of one-bits of `x`, or the length of a word.
- **Counting in a window.** Add the new element and subtract the old one. This is the engine behind sliding windows ([[SRC-02]]).
- **Bit-sized counters.** For yes-or-no questions ("has this value appeared?"), a `vector<bool>` or a `bitset` needs one bit per value instead of 32.
- **Replacing counters by a sort.** When the range is large, sort the list and read runs of equal values. It gives the same information for `O(n log n)`.

### What to practise next

- **Drill 1:** by hand, write the counters for `4 1 4 0 4 2 1` and give the mode, the mex and the number of values that appear exactly once.
- **Drill 2:** write `sameLetters` for words with capital letters and digits, using 128 counters, and test it against a sorted-letters comparison ([[CON-03.07]]).
- **Drill 3:** write a program that reads `t` test cases, each with a few values below 10⁶, and prints the mode of each, using the touched-slots reset. Time it against clearing the full array.

### Quick recap

- A frequency array has one counter per possible value. `++cnt[x]` costs one step.
- The mode is the index of the largest counter. Scan from small to large with a strict `>` to get the smallest value on a tie.
- The mex is the first index with a zero counter.
- Two words are anagrams when their 26 counters match.
- Negative values need an offset: store `v − low`.
- A count of counts and a running total of counters answer "exactly `k` times" and "at most `x`".
- Undo only the touched slots between test cases.
- Use this when values are small. For big values, see [[DS-01.02]].
