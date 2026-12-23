## The 60-second version

**Five string tools for the hard end of the syllabus.** Each turns a quadratic family of substrings or choices into a linear or near linear structure.

- **Suffix automaton:** the smallest machine for all suffixes, built letter by letter ([[STR-05.01]]).
- **Palindromic tree:** one node per different palindrome ([[STR-05.02]]).
- **Lyndon words:** a unique non-increasing split, and the smallest rotation ([[STR-05.03]]).
- **Suffix tree:** the squeezed trie of all suffixes, seen through the sorted order ([[STR-05.04]]).
- **Automata:** keep every possibility as a state, and count strings by walking states ([[STR-05.05]]).

## Use this when

**The text grows** and substring answers are needed after every letter.

**The question is about different substrings,** different palindromes or their occurrence counts.

**Rotations** must be compared or given a canonical form.

**A template or a forbidden word** drives matching or counting.

**Not this article:**
- One fixed pattern in one text: the prefix function or Z function.
- Many fixed patterns: the Aho–Corasick automaton of [[STR-04]].
- Order statistics over suffixes with range queries: the suffix array.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Is the object a substring?** Then it is a path in a suffix automaton or a prefix of a suffix.
2. **Is it a palindrome?** A new letter adds at most one new one.
3. **Is it a ring of letters?** Take the smallest rotation.
4. **Is the quantity about end positions?** Look at the suffix link tree and add up subtrees.
5. **Is there a template with wildcards?** Keep a set of live positions.
6. **Are you counting strings with a condition on substrings?** Dynamic programming over automaton states.
7. **Is the length astronomically large?** Raise the transition matrix to a power.

## Cheat card

**Pick the tool.**

| You want | You use |
|---|---|
| Number of distinct substrings | automaton, sum of length minus link length |
| Occurrences of a phrase | automaton, counts pushed up links |
| Longest common substring | walk the second string through the automaton |
| Distinct palindromes | palindromic tree |
| Smallest rotation | two candidates with skips |
| Canonical factorisation | Duval |
| Longest repeat | deepest branching node of the suffix tree |
| Wildcard match | set of positions |

**Numbers to remember.** A suffix automaton has fewer than `2n` states and at most about `3n` edges. A palindromic tree has at most `n + 2` nodes. Duval uses about `4n` comparisons. A suffix tree has at most about `2n` nodes.

**Before you submit.** Use 64 bits for substring totals. Copy a state before pushing its clone. Give the palindromic tree both roots. Test with strings over one and two letters, where clones, long link chains and periodicity all appear.

**The three most common bugs.** A clone that receives an occurrence count. A palindromic search that reads before the start of the string. A wildcard closure that is applied only after the first letter.

**When two tools both work.** Prefer the one whose correctness you can check fastest. A method that is a little slower but has ten lines and an obvious oracle is often the better contest choice than a clever structure typed from memory, provided the limits allow it. Keep the heavier structures for the cases that need them: a growing text, many different palindromes, or a walk of a second string.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/STR-05/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Different phrases

Print the number of different non-empty substrings of a string of lower-case letters.

One line holds the string.

**Sample input**

```input
abb

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 01</summary>

Each state of the suffix automaton stands for a run of lengths.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
a

```

```output
1
```

**Test 2** — An edge case

```input
aaaaaaaa

```

```output
8
```

**Test 3** — A small random case

```input
aabbbababbbbabbaaaaab

```

```output
179
```

**Test 4** — A larger case

```input
abcbcabc

```

```output
27
```

**Test 5** — Another large case

```input
abaaccb

```

```output
24
```

</details>

<details class="spoiler">
<summary>Task 02 · How often</summary>

#### 02 · How often

Given a text and `m` patterns, print how often each pattern occurs, overlaps included.

The text, then `m`, then the patterns.

**Sample input**

```input
abab
3
ab
b
bb

```

**Sample output**

```output
2
2
0
```

<details class="spoiler">
<summary>Hint for 02</summary>

Mark prefix states and push counts up the suffix links.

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
3
a
aa
aaaa

```

```output
4
3
1
```

**Test 3** — A small random case

```input
babaaabaaabababbabbbbaaaaa
5
bbab
bb
bbab
bbaa
bb

```

```output
1
4
1
1
4
```

**Test 4** — A larger case

```input
abcbc
4
bc
cb
d
ab

```

```output
2
1
0
1
```

**Test 5** — Another large case

```input
aaaaaaa
5
a
aa
aaaa
aaaa
a

```

```output
7
6
4
4
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Shared passage</summary>

#### 03 · Shared passage

Print the length of the longest string that is a substring of both given strings, or 0.

One line holds the two strings.

**Sample input**

```input
abab babb

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Read the second string through the automaton of the first.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
a b

```

```output
0
```

**Test 2** — An edge case

```input
aaaa aaaaaaa

```

```output
4
```

**Test 3** — A small random case

```input
bcbaabcaaa cbcabcbccccbc

```

```output
3
```

**Test 4** — A larger case

```input
xabcy zzabczz

```

```output
3
```

**Test 5** — Another large case

```input
cbbaaaabaccabcbcbcbb abbcaccccbbcaba

```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Mirrored pieces</summary>

#### 04 · Mirrored pieces

Print the number of different palindromic substrings and the number of palindromic substrings counted with repetitions.

One line holds the string.

**Sample input**

```input
abba

```

**Sample output**

```output
4 6
```

<details class="spoiler">
<summary>Hint for 04</summary>

Build the palindromic tree and push counts along its links.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
a

```

```output
1 1
```

**Test 2** — An edge case

```input
aaaaaaa

```

```output
7 28
```

**Test 3** — A small random case

```input
bbbabbbaabaaabaaab

```

```output
18 46
```

**Test 4** — A larger case

```input
abacaba

```

```output
7 12
```

**Test 5** — Another large case

```input
aaaaaaaaa

```

```output
9 45
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Bead necklace</summary>

#### 05 · Bead necklace

Print the smallest 0-based start index of the lexicographically smallest rotation of a string.

One line holds the string.

**Sample input**

```input
banana

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 05</summary>

Let two candidate starts race and skip the loser ahead.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
a

```

```output
0
```

**Test 2** — An edge case

```input
abababab

```

```output
0
```

**Test 3** — A small random case

```input
acbbcbca

```

```output
7
```

**Test 4** — A larger case

```input
bbaab

```

```output
2
```

**Test 5** — Another large case

```input
cababbc

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The label inspector</summary>

#### 06 · The label inspector

A pattern may contain `?` for one letter and `*` for any run. Print `YES` if the whole text matches, otherwise `NO` (pattern length at most 62).

One line holds the pattern and the text.

**Sample input**

```input
a*b acab

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 06</summary>

Keep the set of live pattern positions in one machine word.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
* a

```

```output
YES
```

**Test 2** — An edge case

```input
*a a

```

```output
YES
```

**Test 3** — A small random case

```input
aaa*a*aa aaaaaaaa

```

```output
YES
```

**Test 4** — A larger case

```input
a?c abcd

```

```output
NO
```

**Test 5** — Another large case

```input
?* aaaaaaa

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

- Task 01: states and links in [[STR-05.01]].
- Task 02: counts in [[STR-05.01]].
- Task 03: the matching walk in [[STR-05.01]].
- Task 04: the two roots in [[STR-05.02]].
- Task 05: the race in [[STR-05.03]].
- Task 06: the closure in [[STR-05.05]].

**How to study these.** The five sections are largely independent. Read the automaton first, because its suffix links reappear in the palindromic tree and in the suffix tree. For each structure draw it by hand for one string of five or six letters before running any code, then write the direct method as an oracle and compare on thousands of tiny random strings. The fast structures fail quietly: a wrong link gives a plausible number, not a crash, and only a comparison reveals it.

**Memory is the usual limit.** With a million letters, an array of 26 edges for every state is over two hundred megabytes. Read the memory limit before choosing between arrays and maps, and count the nodes rather than guessing. When the alphabet is small, as with genetic text, shrink the arrays to its size.

**After the pack.** Take a problem you solved with a suffix array and solve it again with the automaton, then compare the two programs for length, speed and ease of checking. Knowing which to reach for is worth more than knowing either one in every detail.
