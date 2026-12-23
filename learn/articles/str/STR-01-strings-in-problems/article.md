## The 60-second version

Two strings can have identical letter counts and very different orders. **Decide what information the question needs.** For anagrams over lowercase English letters, 26 counters suffice. For a palindrome, compare mirrored positions. For dictionary order, the first unequal character decides. If one string runs out before any difference, the shorter string comes first, as in “car” before “card”.

- **Count letters** ([[STR-01.01]]). `count[c - 'a']` is the slot of a lowercase letter. One pass builds the table (`n`), a scan of 26 cells reads it. Scanning from `a` upwards gives the alphabetical tie-break for free. For other characters, use 256 cells and cast to `unsigned char`.
- **Anagrams** ([[STR-01.02]]). Two strings are anagrams when every letter occurs equally often. Compare two tables, or the sorted strings. Group anagrams by sorted key. To find anagram windows in a text, keep the table of the current window and change two cells per step.
- **Palindromes** ([[STR-01.03]]). Compare `s[i]` with `s[n - 1 - i]` for the first half. The fewest changes is the number of mismatched pairs. For the smallest result, copy the smaller letter of each pair. To extend by appending, add the reverse of what lies before the longest palindromic suffix.
- **Substring or subsequence** ([[STR-01.04]]). A substring is contiguous. There are `n(n + 1)/2` nonempty intervals. A subsequence may skip positions. There are `2ⁿ` ways to choose positions, including the empty choice. Different choices can spell the same text.
- **Two indexes** ([[STR-01.05]]). Each index moves forward only, so the scan is about `2n`. A sliding window grows on the right and shrinks on the left while a monotone rule is broken. Window length is `right - left + 1`.
- **Dictionary order** ([[STR-01.06]]). The first differing character decides. If one string is a proper prefix of the other, the shorter comes first. To join pieces into the smallest string, compare `x + y` with `y + x`.

## Use this when

**You are on Ladder days 114 to 120.** These days are the strings block. Day 118 is a contest day and day 119 is a review day. Use the four tasks below on day 120, and for each string task write down first what the answer depends on: counts, positions, or order.

**A statement mentions letters, words or "rearrange".** Think counts first ([[STR-01.01]], [[STR-01.02]]).

**A statement mentions mirror images or "the same backwards".** Think pairs `(i, n - 1 - i)` ([[STR-01.03]]).

**A statement asks for the "smallest" or "first" string.** Think dictionary order and what a comparator must say ([[STR-01.06]]).

**Not this article:**
- Fast matching of a pattern in a long text (prefix function, hashing, Z-function): later string articles.
- Reading words and lines, `substr`, `reverse`, `stoi`: [[LNG-11]].
- Rearranging a string into a target shape or avoiding equal neighbours: later greedy and constructive articles.

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Does the answer depend on counts only?** Then a table of 26 (or 256) cells is enough ([[STR-01.01]]).
2. **Does it depend on positions?** Then counts lose information; use indexes ([[STR-01.03]], [[STR-01.05]]).
3. **Substring or subsequence?** Reread the statement for "contiguous" or "not necessarily adjacent" ([[STR-01.04]]).
4. **Is the table indexed correctly?** `c - 'a'`, a guard for other characters, and `unsigned char` for 256 cells.
5. **Are ties decided?** Strictly larger count for the earliest letter, `min` for the smallest letter ([[STR-01.03]]).
6. **Is each window update complete?** Add the right letter, remove the left letter, test only when the window is full ([[STR-01.02]]).
7. **Does the comparator use the joined result?** Plain sorting is wrong for pieces that are prefixes of each other ([[STR-01.06]]).
8. **Do counts need** `long long`**?** A count of subsequences or of changes in a long string can pass `2 · 10⁹` ([[LNG-04.03]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| count lowercase letters | `array<int, 26> count{}; for (char c : s) ++count[c - 'a'];` |
| any byte | `array<int, 256> count{}; ++count[(unsigned char)c];` |
| most common, smallest letter on ties | scan `i = 1..25`, replace only if `count[i] > count[best]` |
| anagram test | add for `a`, subtract for `b`, all cells zero |
| window of length `m` | `++have[s[i]]; if (i >= m) --have[s[i - m]]; if (i >= m - 1 && have == need)` |
| palindrome | `for (i = 0, j = n - 1; i < j; ++i, --j)` compare `s[i]` and `s[j]` |
| changes to palindrome | number of mismatched pairs |
| subsequence test | `if (k < t.size() && c == t[k]) ++k;` then `k == t.size()` |
| sliding window | `while (rule broken) remove s[left++];` then `right - left + 1` |
| smallest join | `sort(v.begin(), v.end(), [](auto& x, auto& y) { return x + y < y + x; });` |

**Sizes to remember.** Substrings: `n(n + 1)/2`. Subsequences: `2ⁿ`. Window scan: about `2n` steps. Table scan: 26 steps.

**The three most common mistakes.** Forgetting `- 'a'` or the guard for other characters. Using `<=` or plain sorting where a comparator must follow the joined result. Counting pairs of a palindrome twice, or touching the middle letter.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a letter table with a tie rule (01), a sliding window of counts (02), pairs from both ends of a string (03), and a comparator on joined strings (04). Plan about an hour and a half for all four. For each, say in a comment what the answer depends on before you write code.

**Run your code locally.** Open `learn/work/STR-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Most common letter

Read a string `s` of lowercase letters (`1 ≤ |s| ≤ 2 · 10^5`). Print the letter that occurs most often and its number of occurrences, separated by a space. If several letters tie, print the alphabetically smallest.

**Sample input**

```input
mississippi
```

**Sample output**

```output
i 4
```

<details class="spoiler">
<summary>Hint for 01</summary>

A table of 26 counters is enough ([[STR-01.01]]). Scan it from `a` to `z`, and replace the best letter only when a count is **strictly** larger, so that ties keep the earlier letter. A letter can occur more than 255 times, so do not store counts in a byte. In the sample, `i` and `s` both occur 4 times, and `i` comes first.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A tie

```input
zzaa
```

```output
a 2
```

**Test 2** — One letter

```input
z
```

```output
z 1
```

**Test 3** — Every letter once

```input
abcdefghijklmnopqrstuvwxyz
```

```output
a 1
```

**Test 4** — The last letter of the alphabet

```input
zzzza
```

```output
z 4
```

</details>

#### 02 · Anagram windows

Read two lines: a text `s` and a pattern `p`, both lowercase (`1 ≤ |p|, |s| ≤ 2 · 10^5`). Count the substrings of `s` of length `|p|` that are anagrams of `p`. If `p` is longer than `s`, the answer is 0.

**Sample input**

```input
cbaebabacd
abc
```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Do not sort every window: with a long pattern that is far too slow. Keep a table for the pattern and a table for the current window. When the window moves one step, add the new right letter and remove the letter that slid out on the left ([[STR-01.02]]). Compare the tables only once the window has `|p|` letters, that is when `i >= |p| - 1`. In the sample, the windows `cba` and `bac` are the two anagrams of `abc`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The pattern is as long as the text

```input
a
a
```

```output
1
```

**Test 2** — The pattern is longer than the text

```input
ab
abc
```

```output
0
```

**Test 3** — Overlapping windows

```input
aaaa
aa
```

```output
3
```

**Test 4** — Repeated windows

```input
abab
ba
```

```output
3
```

</details>

#### 03 · Palindrome repair

Read a string `s` of lowercase letters (`1 ≤ |s| ≤ 2 · 10^5`). One change replaces one letter by any other letter. On the first line print the fewest changes that make `s` a palindrome. On the second line print the lexicographically smallest palindrome that can be reached with that many changes.

**Sample input**

```input
abcda
```

**Sample output**

```output
1
abcba
```

<details class="spoiler">
<summary>Hint for 03</summary>

Pair position `i` with position `n - 1 - i` for `i < n / 2` ([[STR-01.03]]). Each mismatched pair needs exactly one change, and pairs share no positions, so the answer is the number of mismatched pairs. To make the result smallest, write the smaller letter of the pair into both positions. Leave the middle letter of an odd string alone. For `abcda` the pair `(b, d)` becomes `(b, b)`, giving `abcba`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One letter

```input
a
```

```output
0
a
```

**Test 2** — Reversed letters

```input
dcba
```

```output
2
abba
```

**Test 3** — Already a palindrome

```input
abcba
```

```output
0
abcba
```

**Test 4** — Even length

```input
zy
```

```output
1
yy
```

</details>

#### 04 · Smallest join

Read `n` (`1 ≤ n ≤ 10^4`), then `n` strings of lowercase letters on one line, separated by spaces. Each string has length between 1 and 20. Join all of them, each used once, in an order that makes the resulting string lexicographically smallest, and print it.

**Sample input**

```input
4
b ba a ab
```

**Sample output**

```output
aabbab
```

<details class="spoiler">
<summary>Hint for 04</summary>

Plain sorting is not enough when one piece is a prefix of another: `b` sorts before `ba`, yet `ba` then `b` gives the smaller join. Sort with a comparator that looks at the two possible joins, `x + y < y + x` ([[STR-01.06]]). The reason is a swap argument on neighbours, as in [[GRD-01.06]]. Then print the pieces joined in that order. In the sample, `b ba a ab` becomes `a ab ba b`, which joins as `aabbab`.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One string

```input
1
z
```

```output
z
```

**Test 2** — A prefix and its extension

```input
2
ba b
```

```output
bab
```

**Test 3** — Repeated letters

```input
3
zz z zzz
```

```output
zzzzzz
```

**Test 4** — A mix of prefixes

```input
3
ab a aba
```

```output
aabaab
```

</details>
