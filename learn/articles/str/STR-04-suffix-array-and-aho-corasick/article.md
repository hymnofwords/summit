## The 60-second version

Two machines for questions about many substrings.

**The suffix array** sorts all places of **one text** by what follows them. Together with the LCP array (how much do neighbours share?), it answers questions about substrings of this text:

- build it: [[STR-04.01]], and the neighbours' common letters: [[STR-04.02]];
- how many different substrings: [[STR-04.03]];
- where does a pattern stand, and how often: [[STR-04.04]];
- what is repeated, what do several texts share: [[STR-04.05]];
- which one is the k-th: [[STR-04.06]].

**The Aho–Corasick machine** prepares **many patterns** and then reads any text once:

- build it: [[STR-04.07]];
- how often does each pattern occur: [[STR-04.08]];
- where first, where last, and other quantities: [[STR-04.09]].

Finally, the ready-made functions of the AtCoder Library: [[STR-04.10]].

Both rest on the same thought: **sort or arrange first, then every question becomes one about neighbours or about a tree.**

## Use this when

- **All substrings** are concerned: number, order, repetition.
- **Many patterns** are searched for in one text.
- **"The longest common …" as a connected piece**, with texts of 10^5 letters.
- **Words must not contain** any of several pieces.

**Not this article:**

- One pattern, periods, hashing: [[STR-02]].
- Tries, palindromes: [[STR-03]].
- Suffix automaton, palindromic tree: [[STR-05]].
- Connections with DP, FFT and data structures: [[STR-06]].

## When you're stuck on a problem like this

1. **Which side is fixed?** One text and many questions: suffix array. Many patterns and one text: Aho–Corasick. One of each: prefix function.
2. **Connected or not?** "Substring" is connected, "subsequence" is not. For subsequences, this topic does not help.
3. **Think of a substring as the beginning of a suffix.** Many sentences translate at once: "occurs twice" = two suffixes share it.
4. **Draw the sorted suffixes** of an example with 6 to 8 letters, with the LCP values beside them. Mark what is asked.
5. **Is the property monotonic in the length?** Then binary search on the length plus a pass over the groups with `lcp ≥ L`.
6. **Several texts?** Join them with different separators and give them colours.
7. **Is hashing enough?** For comparisons and binary search, it is shorter. For order and counting, the suffix array is better.

## Cheat card

| Question | Tool | Cost |
|---|---|---|
| sort all suffixes | doubling | `O(n log² n)` |
| common beginning of two suffixes | minimum over LCP | `O(1)` |
| number of different substrings | `n(n+1)/2 − Σ lcp` | `O(n)` |
| occurrences of a pattern | block in the suffix array | `O(m log n)` |
| longest repeated substring | maximum of LCP | `O(n)` |
| at least `k` times | window with `k − 1` values | `O(n)` |
| common substring of two texts | neighbours of different colours | `O(n)` |
| k-th substring | skip chapters | `O(n)` or `O(log n)` |
| occurrences of all patterns | Aho–Corasick, pass on | `O(n + M·A)` |

(The costs in the lines 2 to 8 are those after building.)

**Conventions in these lessons**

| Name | Meaning |
|---|---|
| `sa[r]` | start of the suffix with the rank `r` |
| `rank[i]` | rank of the suffix `i` |
| `lcp[r]` | common letters of `sa[r]` and `sa[r + 1]` |
| `link[v]` | longest proper ending that lies in the trie |
| `next[v][c]` | node after reading `c` |

**The mistakes that cost the most time**

1. `lcp[r]` taken for the predecessor in place of the successor.
2. No separator, or the same one several times.
3. The exit chain walked along for each letter.
4. Overlapping occurrences not considered.
5. `n(n + 1)/2` in 32 bits.

**Both machines together.** Some problems need both views. "For each of 10^5 pieces of the text: how often does it occur?" Here the pieces are patterns, but they are given by places, and together they can have 10^10 letters. A machine from the patterns is impossible. The suffix array with the LCP values answers each question in `O(log n)`, because no letter has to be read.

**In which order to learn it.** Begin with [[STR-04.01]] and [[STR-04.02]], and write both functions until they work without looking. Then [[STR-04.03]] to [[STR-04.06]] are small programs with one new thought each. The second machine is independent of the first. If you know the prefix function well, you can begin with [[STR-04.07]].

**Tests that find mistakes:** `aaaa` (long agreements), `abab` (periods), all letters different, a single letter, and random texts over two letters with up to 8 places, compared with a set of all substrings. Random texts over 26 letters are poor tests: they contain hardly any repetitions.

**An example of the whole process.** "Given is a text of 2·10^5 letters. Find a substring for which (length) × (number of occurrences) is as large as possible." Step 3: a substring with `c` occurrences is the common beginning of a block of `c` suffixes. Step 4: in the block, the largest possible length is the minimum of the LCP values. So look for a range of `lcp` for which (minimum) × (width + 1) is largest. That is the largest rectangle in a histogram ([[DS-12.02]]), with a stack in `O(n)`. In addition the case of a single occurrence: the whole text with the value `n`. The strings are gone, and a well-known problem about numbers is left.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/STR-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Order of endings

Print the starting positions (0-based) of all suffixes of a string in alphabetical order (`n ≤ 2·10^5`, lower-case letters).

One line holds the string.

**Sample input**

```input
banana

```

**Sample output**

```output
5 3 1 0 4 2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sort by 1, 2, 4, ... letters using pairs of ranks.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
a

```

```output
0
```

**Test 2** — An edge case

```input
aaaaaaaa

```

```output
7 6 5 4 3 2 1 0
```

**Test 3** — A small random case

```input
bbbaccccbaaabcbbcb

```

```output
9 10 11 3 17 8 2 1 0 14 15 12 16 7 13 6 5 4
```

**Test 4** — A larger case

```input
abababab

```

```output
6 4 2 0 7 5 3 1
```

**Test 5** — Another large case

```input
cbacaaaaccccabcaccabbacbcc

```

```output
4 5 6 18 12 2 21 15 7 1 20 19 13 23 25 3 17 11 14 0 22 24 16 10 9 8
```

</details>

<details class="spoiler">
<summary>Task 02 · Find the phrase</summary>

#### 02 · Find the phrase

Given a text and `q` patterns, print the number of occurrences of each, overlaps included.

The text, then `q`, then the patterns.

**Sample input**

```input
banana
3
ana
nab
banana

```

**Sample output**

```output
2
0
1
```

<details class="spoiler">
<summary>Hint for 02</summary>

The matching suffixes form one block.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
a
1
aa

```

```output
0
```

**Test 2** — An edge case

```input
aaaa
2
aa
aaaaa

```

```output
3
0
```

**Test 3** — A small random case

```input
aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa
7
aaa
aaa
aaaa
a
a
aaaa
aaa

```

```output
28
28
27
30
30
27
28
```

**Test 4** — A larger case

```input
abcabc
3
bc
c
abcabc

```

```output
2
2
1
```

**Test 5** — Another large case

```input
aaaaaaaaaaaaaa
6
aaa
aaaa
aaaa
aaaa
aaaa
aaa

```

```output
12
11
11
11
11
12
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Different pieces</summary>

#### 03 · Different pieces

Print the number of distinct non-empty substrings.

One line holds the string.

**Sample input**

```input
banana

```

**Sample output**

```output
15
```

<details class="spoiler">
<summary>Hint for 03</summary>

All prefixes of all suffixes, minus the neighbour overlaps.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
a

```

```output
1
```

**Test 2** — An edge case

```input
aaaaaaa

```

```output
7
```

**Test 3** — A small random case

```input
bbaaaaabbbabbabbaa

```

```output
125
```

**Test 4** — A larger case

```input
abcde

```

```output
15
```

**Test 5** — Another large case

```input
baabaaaabbaaaba

```

```output
87
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The k-th piece</summary>

#### 04 · The k-th piece

Print the `k`-th smallest distinct substring, or `-` if there are fewer.

One line holds the string and `k`.

**Sample input**

```input
banana 5

```

**Sample output**

```output
anana
```

<details class="spoiler">
<summary>Hint for 04</summary>

Skip whole runs of new substrings.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
a 2

```

```output
-
```

**Test 2** — An edge case

```input
abc 6

```

```output
c
```

**Test 3** — A small random case

```input
abaaabbbbb 26

```

```output
abbbbb
```

**Test 4** — A larger case

```input
aaaa 3

```

```output
aaa
```

**Test 5** — Another large case

```input
baabbbabaabb 29

```

```output
baabb
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Forbidden words</summary>

#### 05 · Forbidden words

Given a text and `m` patterns, print how often each pattern occurs.

The text, then `m`, then the patterns.

**Sample input**

```input
ushers
4
he
she
his
hers

```

**Sample output**

```output
1
1
0
1
```

<details class="spoiler">
<summary>Hint for 05</summary>

Count visits to states, then push them down the links.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
a
1
a

```

```output
1
```

**Test 2** — An edge case

```input
aaaa
3
a
aa
a

```

```output
4
3
4
```

**Test 3** — A small random case

```input
aaaaaaaaaaaaaaaaaaaa
4
aaaa
aa
aaaa
aaa

```

```output
17
19
17
18
```

**Test 4** — A larger case

```input
abababab
3
ab
ba
aba

```

```output
4
3
3
```

**Test 5** — Another large case

```input
babacbaaababbbbaacbbbbccca
2
accb
aa

```

```output
0
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · First heard</summary>

#### 06 · First heard

For each of `m` patterns print the 1-based start of its first occurrence in the text, or `-1`.

The text, then `m`, then the patterns.

**Sample input**

```input
ushers
4
she
he
hers
his

```

**Sample output**

```output
2
3
3
-1
```

<details class="spoiler">
<summary>Hint for 06</summary>

Push the earliest visit times down the links.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
a
1
aa

```

```output
-1
```

**Test 2** — An edge case

```input
aaaa
2
aa
a

```

```output
1
1
```

**Test 3** — A small random case

```input
bbabbcabaaccabccbb
4
cbcb
abaa
bc
ac

```

```output
-1
7
5
10
```

**Test 4** — A larger case

```input
banana
4
ana
nan
na
banana

```

```output
2
3
3
1
```

**Test 5** — Another large case

```input
ababbaaabbabbbbabba
2
ba
abba

```

```output
2
3
```

</details>

</details>

### Where to return if you get stuck

- Task 01: doubling in [[STR-04.01]].
- Task 02: the block in [[STR-04.04]].
- Task 03: overlaps in [[STR-04.02]] and [[STR-04.03]].
- Task 04: runs in [[STR-04.06]].
- Task 05: propagation in [[STR-04.08]].
- Task 06: minima in [[STR-04.09]].
