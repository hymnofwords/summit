---
id: STR-06.02
title: "Aho–Corasick with DP, and the eertree"
level: L8
hard: true
prereqs: [STR-06.01]
cues: ["Aho-Corasick DP", "count strings avoiding patterns", "eertree", "palindromic tree", "forbidden substrings", "count distinct palindromes"]
---

> [!story] The password rules
> A bank forbids certain fragments in passwords and wants to know how many passwords of length twenty remain. Listing them all is absurd. A guard who remembers only how much of a forbidden fragment has just been typed is enough: two passwords that leave the guard in the same posture have exactly the same futures.
>
> Next door, a collector of palindromes files every new mirrored word the moment its last letter arrives, each time building on a shorter one already in the file.

**Aho–Corasick** turns a set of patterns into a finite machine, and dynamic programming over its states counts or optimises over all strings. The **eertree** is the matching machine for palindromes: one node per distinct palindromic substring.

### The picture: a guard with a short memory

> [!picture] Fall back, do not restart
> When the next letter does not fit, keep the longest ending that still could start a pattern.
>
> | At the bank | In the program |
> |---|---|
> | a forbidden fragment | a pattern |
> | how much has been typed | a trie state |
> | the longest useful ending | the failure link |
> | an alarm | a bad state |
> | a filed mirrored word | an eertree node |
> | wrapping one letter round it | an eertree edge |

![The state is all that matters about the past.](img/aho.svg)

### The idea in plain words

Build a trie of the patterns and give every node a move for every letter, borrowing from its failure link where the trie has none. A node is bad if it, or any node on its failure chain, ends a pattern. Then count walks of length `n` that never enter a bad node.

For palindromes, the only way to make a new one at position `i` is to wrap the letter `s[i]` around a palindrome ending at `i - 1`. So each letter creates at most one new node.

### A tiny example by hand

Binary strings that avoid `aa`. The states are "nothing useful" and "just typed a":

> [!pause] Before the table: predict
> How many strings of length 4 avoid `aa`?

> [!pause] Predict first
> How many distinct palindromes can a string of length `n` contain at most?

<details class="answer">
<summary>Then check</summary>

`n`. Each new letter adds at most one: the longest palindrome that ends there. All shorter ones appear earlier, as its mirror image.

</details>

{{trace: STR-06/aho.trace.md}}

The counts run 1, 2, 3, 5, so the next is 8: the Fibonacci pattern.

### The precise version

`go[v][c]` is the trie child if present, else `go[fail[v]][c]`. Processing states breadth first guarantees the failure state is finished. `dp[i+1][go[v][c]] += dp[i][v]` over good targets. In the eertree, node lengths include a root of length `-1` and one of length `0`; extending from `v` requires `s[i - len[v] - 1] = s[i]`.

{{code: STR-06/aho.teach.cpp region=solve}}

Rules to remember:

1. **Propagate badness along failure links** during the breadth-first pass.
2. **Complete the transitions** so the DP never walks links.
3. **Two eertree roots:** length -1 and length 0.
4. **Total palindromes** is the sum over positions of the suffix-chain depth.

### Why it works

**In one breath.** Both machines keep only the longest ending of the text that can still matter, and every shorter one is reachable through links.

**In more detail.** **Aho–Corasick.** After reading a string, the state is the longest suffix of it that is a prefix of some pattern. Any occurrence that ends later must begin inside that suffix, so nothing before it is needed. A pattern ends here exactly when it is a suffix of the state, which means it lies on the failure chain, and the bad flag records that.

**Eertree.** Suppose two new palindromes ended at position `i`. The shorter is a suffix of the longer, so by mirroring it also occurs as a prefix of the longer, ending earlier than `i`. Then it was not new. So only the longest palindromic suffix can be new, and it is found by walking the suffix links of the previous longest one until the letter before it equals `s[i]`.

**Check on the tiny example.** With one pattern `aa`, the third state is bad and is never entered, and the two good states give 1, 2, 3, 5. ✓

### What it costs

Building the machine costs the total pattern length times the alphabet. The DP costs `O(n · states · K)`. For very large `n` with few states, raise the transition matrix to the `n`-th power in `O(states³ log n)`. The eertree is `O(n)` amortised with `n + 2` nodes.

| states | `n` | method |
|:---|:---|:---|
| 100 | 1000 | plain DP |
| 20 | 10^18 | matrix power |

### Example problem E1: counting allowed words

> **Problem.** Count strings of length `n` over `k` letters that contain none of `m` patterns, modulo `10^9+7`.
>
> Limits: `n ≤ 8`, `k ≤ 3`, `m ≤ 4` in the tests.
>
> Example: for `n = 3`, two letters and pattern `aa` the answer is 5.

**Plan.** Build the machine, mark bad states, run the DP.

**Testing.** Compared with listing every string and searching each pattern directly.

**Contest version.**

{{code: STR-06/aho.contest.cpp region=snippet}}

### Variations of the DP

**At least one occurrence.** Subtract the avoiding count from `k^n`.

**Count of occurrences, not presence.** Store in each state the number of patterns ending there, including those on its failure chain, and add it along the walk. Maximising that sum over strings of length `n` is the same DP with `max` in place of `+`.

**Which patterns have appeared.** With up to about fifteen patterns, add a bitmask to the DP state: `dp[i][v][mask]`. The shortest string containing all patterns is then a breadth-first search over pairs of state and mask.

**Probability.** If letters are random, replace counts by probabilities and divide by the alphabet.

**Huge lengths.** The DP is a walk in a graph, so the count of walks of length `n` is a matrix power. Only good states need rows and columns.

### The palindromic tree

The second program keeps one node for each distinct palindrome and, for each node, the number of palindromes that are suffixes of it.

{{code: STR-06/eertree.teach.cpp region=solve}}

**Occurrences of each palindrome.** Add one to the node reached after each letter, then push counts to suffix links from the newest node to the oldest. A node created later never has to receive from an earlier one, so reverse creation order is correct.

**Palindromic factorisation.** The minimum number of palindromes that concatenate to the string is a DP over suffix chains. Walking the whole chain is quadratic in the worst case, such as a string of one letter, and "series links", which group chain members with equal length differences, bring it to `O(n log n)`.

**Against Manacher.** Manacher gives the longest palindrome at every centre, which answers "is this substring a palindrome?". The eertree answers questions about the **distinct** palindromes. Use whichever matches the question.

### Spotting these problems

"Does not contain any of these words", "avoid forbidden fragments", "shortest string containing all" point to the pattern machine with a DP. "Different palindromes", "how often does each palindrome occur", "split into palindromes" point to the palindromic tree. In both, the statement usually gives a total length of patterns or a single long string near `10^5` or `10^6`.

### Worked example: three letters, two forbidden pairs

Count words over `a, b, c` without `aa` and without `bb`. The machine has three safe states: "nothing useful" (after `c` or at the start), "just `a`", "just `b`".

| length | nothing | just `a` | just `b` | total |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 1 | 1 | 3 |
| 2 | 3 | 2 | 2 | 7 |
| 3 | 7 | 5 | 5 | 17 |
| 4 | 17 | 12 | 12 | 41 |

The first column is the total of the previous row, because `c` is always allowed. "Just `a`" comes from the other two states. Listing all words confirms the four totals.

Now look at the totals: `41 = 2 · 17 + 7` and `17 = 2 · 7 + 3`. A machine with few states always gives such a recurrence, so for huge lengths the matrix power or Kitamasa's method is enough.

### Where the picture breaks

> [!picture] Where the guard differs
> The guard forgets almost everything.
>
> | The picture says | What to remember |
> |---|---|
> | the guard remembers the password | only the state |
> | one forbidden fragment at a time | all are watched at once |
> | falling back costs time | precomputed moves cost nothing |
> | palindromes are filed whole | a node stores only its length and links |

### Mistakes and misconceptions

> [!watch] Marking only the ends of patterns
> With the patterns `abc` and `b`, the walk stands on the node `ab`. No pattern ends there in the trie, but `b` has just been read. If the node counts as good, forbidden strings are counted. A node is bad if it **or** its failure node is bad.

> [!watch] Setting the links in depth-first order
> The link of a node uses the finished row of a shorter node. In depth-first order you may be five letters deep in one branch while the branch with the shorter node is still untouched. Its moves are empty, and the link falls back to the root. Go level by level with a queue.

> [!watch] Sending missing children to the root
> Search `aab` in `aaab`. After `aa` comes another `a`, and the trie has no such child. From the root you start again and miss the match at the end. The failure link knows that `aa` is still a good beginning: borrow **its** move.

> [!watch] Forgetting the remainder in the final sum
> Every state holds a count below 10^9 + 7. The sum of 200 states can be 200 times as large. Printed as it is, it is a wrong number, and in `int` it overflows already with three states. Reduce after each addition.

> [!watch] Only one root in the eertree
> A new palindrome arises by putting a letter on both sides of an old one. From the empty word you get `aa`, never the single `a`. The second root has the length -1, and `-1 + 2 = 1` gives the single letters.

> [!watch] Reading in front of the string
> At `i = 0` and suffix length 0, the test reads `s[i - 0 - 1] = s[-1]`. Sometimes a matching letter happens to lie there, and a palindrome that does not exist is created. Test `i - len - 1 >= 0` first, or put a special character in front.

> [!watch] Linking the first letter to itself
> For a palindrome of length 1 the search for a shorter suffix starts at the root with length -1 and finds the new node itself. Following the links then never ends. A single letter has only the empty word as a proper palindromic suffix: set the link to the root of length 0.

### Check yourself

**1. Predict.** Strings of length 2 over two letters avoiding `ab` and `ba`.

<details class="answer">
<summary>Constant ones</summary>

2: `aa` and `bb`. The other two strings are the forbidden ones.

</details>

**2. True or false.** A string of length 10 can have 12 distinct palindromes.

<details class="answer">
<summary>Bound</summary>

False. Each of the 10 letters creates at most one new palindrome, so 10 is the limit.

</details>

**3. Find the bug.** `bad[v] |= bad[fail[v]]` is omitted.

<details class="answer">
<summary>Suffix</summary>

A shorter pattern at the end of a longer beginning is missed, such as `b` inside `ab` on the way to `abc`.

</details>

**4. What changes if....** `n = 10^18` with 6 states?

<details class="answer">
<summary>Matrix</summary>

The step is the same each time, so raise the 6 by 6 transition matrix to the power `n`: about 60 squarings.

</details>

**5. Compute by hand.** Distinct palindromes of `aabaa`.

<details class="answer">
<summary>List</summary>

a, aa, b, aba, aabaa: 5.

</details>

**6. Explain it back.** Why does only one node appear per letter?

<details class="answer">
<summary>Mirror</summary>

A shorter new palindrome would already have occurred as a prefix.

</details>

**7. Cost.** DP with 200 states, `n = 1000`, 26 letters?

<details class="answer">
<summary>Product</summary>

`200 · 1000 · 26 = 5.2` million steps: for each position and each state, every letter is tried once.

</details>

### Worked example: building the machine

Patterns `ab` and `bb`. The trie has the start, `a`, `ab`, `b` and `bb`. The failure link of `a` and of `b` is the start. The state `ab` falls back to `b`, its longest ending that is a trie node; `bb` falls back to `b` as well. The bad states are `ab` and `bb`. The missing moves are borrowed: from `a`, the letter `a` leads wherever the start leads on `a`, which is `a` itself.

Counting length 3 over two letters: the allowed strings are those without `ab` or `bb`, namely `aaa` and `baa`. The DP reaches the same number, 2, by moving counts among only three good states.

### Worked example: filing palindromes of abaa

Letter `a`: the odd root wraps it, giving `a`. Letter `b`: `b` is new, from the odd root again. Letter `a`: the longest palindrome before it is `b`, and the letter before `b` is `a`, so `b` is wrapped into `aba`. Its link is `a`. Letter `a`: the longest palindrome before it is `aba`, but the letter before that does not exist, so follow the link to `a`; the letter before it is `b`, not `a`; follow to the empty root, where the letter before is the previous `a`. So `aa` is created. Four distinct palindromes, and the total count of palindromic substrings is 1 + 1 + 2 + 2 = 6.

### A combined exercise

Count strings of length `n` that contain a given set of words at least once and no palindrome longer than one letter from another list. Both conditions are forbidden or required words, so one machine holds everything, with a bitmask for the required ones. Designing the state is the whole problem; the loop is the same as above.

### Change one thing

The password must contain **at least two** forbidden fragments. Predict the change. Add a counter capped at two to the DP state.

### Variants and extensions

- **Which words occurred?** Add a mask of found words to the state. That works for up to about 10 words.
- **Very long strings.** Take powers of the transition matrix, `s³ log n` for `s` states ([[ALG-01.03]]).
- **Series links.** They group the palindromes at one end into `log n` steps, so cutting a string into palindromes takes `n log n`.
- **Letters at both ends.** Keep the longest palindrome at the front and at the back, and extend the one on the side of the new letter.

### What to practise next

- Draw the machine for `ab` and `bb`.
- File the palindromes of `abaca`.
- Continue with hashing and prefix functions.

### Quick recap

- State is the longest useful ending.
- Badness travels along links.
- One new palindrome per letter.
- DP walks the machine.
