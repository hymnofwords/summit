## The 60-second version

**Six families of hard string tools.** Each turns a question about very many substrings into a question about a small structure.

- **Agreement and substring sets:** suffix array with range minimum, and the suffix automaton ([[STR-06.01]]).
- **Many patterns and palindromes:** Aho–Corasick with DP, and the eertree ([[STR-06.02]]).
- **Comparing and mirroring:** hashing with binary search, prefix and Z functions ([[STR-06.03]]).
- **Building strings:** Lyndon words, Duval and de Bruijn sequences ([[STR-06.04]]).
- **Wildcards and periods:** convolution and the periodicity lemma ([[STR-06.05]]).
- **All repetitions:** runs ([[STR-06.06]]).

## Use this when

**The problem is rated far above basic matching,** with a text near `10^5` to `10^6` and many questions about substrings.

**Matching has wildcards, forbidden words or palindromes,** where one pass with the prefix function is not enough.

**A string with a property must be built,** or every repetition must be counted.

**Not this article:**
- One exact pattern: the prefix function.
- Suffix array construction and Aho–Corasick basics: [[STR-04]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **What is fixed,** the text, the patterns, or neither?
2. **Is the question about two positions** of one text? Think of agreement length.
3. **Is it about the set of substrings?** Think of the automaton.
4. **Is there a length to count or optimise over all words?** Put a DP on a pattern machine.
5. **Does the question mirror the text?** Join it to its reverse, or use the palindromic tree.
6. **Are there wildcards or a score per shift?** Convolution.
7. **Is the question about repetition?** Periods first, then runs.

## Cheat card

| You want | You use | Cost |
|---|---|---|
| common prefix of two suffixes | suffix array and sparse table | `O(1)` per query |
| distinct substrings online | suffix automaton | `O(n log K)` |
| count words avoiding patterns | pattern machine DP | `O(n · states · K)` |
| distinct palindromes | eertree | `O(n)` |
| compare substrings quickly | hashing and search | `O(log n)` |
| smallest rotation | Duval | `O(n)` |
| wildcard matching | three convolutions | `O(n log n)` |
| all repetitions | runs | fewer than `n` results |

**Numbers to remember.** An automaton has fewer than `2n` states. A string has at most `n` distinct palindromes and fewer than `n` runs. Periods `p` and `q` force their common divisor once the length reaches `p + q - gcd(p, q)`.

**Before you submit.** Test a single letter, all letters equal, a two-letter alphabet with a long string, and a pattern longer than the text. Check that separators are outside the alphabet and that counts which can reach `n²` use 64 bits.

**The three most common bugs.** A range minimum taken one position too far. A badness flag that does not travel along failure links. A repetition found in only one direction or only one alphabet order.

**Testing strings.** Use alphabets of one to three letters and lengths of a few dozen, where coincidences are frequent. Write the direct version from the definition first: every substring into a set, every word checked for patterns, every range checked for its period. Then compare thousands of random inputs. A failing case is usually shorter than ten letters and easy to trace by hand.

**Choosing between tools.** Many problems can be solved by two or three of these. Prefer the one whose code you can write without looking: hashing and the prefix function before the suffix array, the suffix array before the automaton, unless the question is online. Memory also decides: a transition table for a million states may not fit.

**Where hard problems combine them.** A suffix structure turns the string into a tree or an array, and then an ordinary data structure does the counting: a merge of sets up the suffix links, a sweep over sorted suffixes with a Fenwick tree, or a stack over overlap values. Recognising the second half is usually the difficult step.

**Reading a hard statement.** Strip away the story and write down the one string or set of strings involved, what is asked about it, and how many times. A question asked once allows any linear or near-linear pass. A question asked a hundred thousand times needs an index built in advance. A text that grows letter by letter rules out anything that must be rebuilt. These three facts usually leave only one or two candidates from the list above, and the stated limits on length, alphabet and memory then decide between them. Before writing any code, solve one tiny instance by hand on paper and check that the structure you chose really stores the number the answer needs.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/STR-06/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · How far they agree

For each query print the length of the common prefix of the suffixes starting at `i` and `j` (0-based).

The string, then `q`, then `q` pairs.

**Sample input**

```input
banana
3
1 3
2 4
0 5

```

**Sample output**

```output
3
2
0
```

<details class="spoiler">
<summary>Hint for 01</summary>

Range minimum over neighbour overlaps.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
aaaaaa
3
0 1
5 0
2 2

```

```output
5
1
4
```

**Test 2** — An edge case

```input
abcabcabd
3
0 3
3 6
0 6

```

```output
5
2
2
```

**Test 3** — A longer case

```input
aaaa
6
0 1
1 1
0 0
1 1
3 3
1 0

```

```output
3
3
4
3
1
3
```

**Test 4** — A larger case

```input
mississippi
4
1 4
2 5
0 10
8 8

```

```output
4
3
0
3
```

**Test 5** — Another large case

```input
baabbba
3
1 5
1 3
4 5

```

```output
0
0
1
```

</details>

<details class="spoiler">
<summary>Task 02 · New phrases</summary>

#### 02 · New phrases

After each letter of the string print how many distinct non-empty substrings exist so far.

One line holds the string.

**Sample input**

```input
abab

```

**Sample output**

```output
1 3 5 7
```

<details class="spoiler">
<summary>Hint for 02</summary>

Each new state adds a gap of lengths.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
aaaa

```

```output
1 2 3 4
```

**Test 2** — An edge case

```input
abcbc

```

```output
1 3 6 9 12
```

**Test 3** — A longer case

```input
abbbbbbaab

```

```output
1 3 5 7 9 11 13 20 28 36
```

**Test 4** — A larger case

```input
aabaabaab

```

```output
1 2 5 8 11 14 17 20 23
```

**Test 5** — Another large case

```input
aabaaabaabaabbabababb

```

```output
1 2 5 8 11 15 19 23 27 34 41 48 55 68 81 95 109 124 139 154 172
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Forbidden words</summary>

#### 03 · Forbidden words

Count strings of length `n` over the first `k` letters that contain none of the patterns, modulo `10^9+7`.

Integers `n k m`, then `m` patterns.

**Sample input**

```input
3 2 1
aa

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

A pattern machine with a DP over its states.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
4 2 2
ab
ba

```

```output
2
```

**Test 2** — An edge case

```input
5 3 3
abc
bc
c

```

```output
32
```

**Test 3** — A longer case

```input
8 2 2
aab
a

```

```output
1
```

**Test 4** — A larger case

```input
4 2 2
b
abab

```

```output
1
```

**Test 5** — Another large case

```input
7 3 3
aba
cc
bab

```

```output
794
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Mirror collection</summary>

#### 04 · Mirror collection

Print the number of distinct palindromic substrings and the number of palindromic substrings counted with repetition.

One line holds the string.

**Sample input**

```input
abacaba

```

**Sample output**

```output
7 12
```

<details class="spoiler">
<summary>Hint for 04</summary>

At most one new palindrome per letter.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
aaaaa

```

```output
5 15
```

**Test 2** — An edge case

```input
aabbaa

```

```output
6 11
```

**Test 3** — A longer case

```input
abcabc

```

```output
3 6
```

**Test 4** — A larger case

```input
abbaabba

```

```output
8 16
```

**Test 5** — Another large case

```input
cbbccbacabacc

```

```output
11 22
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The necklace</summary>

#### 05 · The necklace

Print the Lyndon factors of the string separated by spaces, then its smallest rotation.

One line holds the string.

**Sample input**

```input
bbab

```

**Sample output**

```output
b b ab 
abbb
```

<details class="spoiler">
<summary>Hint for 05</summary>

Duval, then Duval on the doubled string.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
ababab

```

```output
ab ab ab 
ababab
```

**Test 2** — An edge case

```input
cbacba

```

```output
c b acb a 
acbacb
```

**Test 3** — A longer case

```input
abaabaab

```

```output
ab aab aab 
aabaabab
```

**Test 4** — A larger case

```input
aaaa

```

```output
a a a a 
aaaa
```

**Test 5** — Another large case

```input
aaababbbaabab

```

```output
aaababbbaabab 
aaababbbaabab
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The wallpaper</summary>

#### 06 · The wallpaper

Print the number of runs, then each as first index, last index and smallest period, sorted.

One line holds the string.

**Sample input**

```input
aabaabaa

```

**Sample output**

```output
4
0 1 1
0 7 3
3 4 1
6 7 1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Lyndon roots in both alphabet orders.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
aaaa

```

```output
1
0 3 1
```

**Test 2** — An edge case

```input
mississippi

```

```output
4
1 7 3
2 3 1
5 6 1
8 9 1
```

**Test 3** — A longer case

```input
abababbabab

```

```output
5
0 5 2
1 10 5
3 8 3
5 6 1
6 10 2
```

**Test 4** — A larger case

```input
abaababaabaab

```

```output
7
0 5 3
0 10 5
2 3 1
3 7 2
5 12 3
7 8 1
10 11 1
```

**Test 5** — Another large case

```input
aabaaaabaababbbbaaba

```

```output
8
0 1 1
0 9 5
3 6 1
5 11 3
8 9 1
9 12 2
12 15 1
16 17 1
```

</details>

</details>

### Where to return if you get stuck

- Tasks 01 and 02: [[STR-06.01]].
- Tasks 03 and 04: [[STR-06.02]].
- Task 05: [[STR-06.04]].
- Task 06: [[STR-06.06]].
