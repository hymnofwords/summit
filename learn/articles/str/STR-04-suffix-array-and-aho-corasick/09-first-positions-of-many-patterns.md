---
id: STR-04.09
title: "First positions of many patterns"
level: L6
hard: false
prereqs: [STR-04.08]
cues: ["first occurrence of each pattern", "earliest position", "minimum over link subtree", "many patterns first position", "stream matching"]
---

> [!story] The museum guard's notebook
> A guard notes for each room the time at which the first visitor of the day arrives. He looks only at the door he is standing at. In the evening he remembers: whoever was in the small cabinet had to pass the big hall at the same moment. So the hall gets the earlier of the two times.
>
> It is the same evening work as in [[STR-04.08]], only with "the earlier one" in place of "plus". This section shows how far this idea carries.

### The picture: passing on with another operation

> [!picture] What is passed on?
> The paths of the exits stay the same. Only the operation changes.
>
> | In the museum | In the program |
> |---|---|
> | the time of the first visitor | `firstEnd[v]`, the first place at which the machine is at `v` |
> | nobody came | `INT_MAX` |
> | "the earlier one counts" | `min` |
> | from the cabinet to the hall | along `link` |
> | the visitor's arrival at the entrance | the start of the pattern: end − length + 1 |

![Any commutative combine can be pushed the same way.](img/first.svg)

### The idea in plain words

While reading, note for each node when it is reached for the first time. Then push these times along the exits and keep the smaller one each time. A pattern's node then contains the end of its first occurrence. The start follows from the length.

### A tiny example by hand

The text `ushers`, with places from 1:

{{trace: STR-04/first.trace.md}}

`he` was never visited directly. Its 4 comes from `she`.

> [!pause] Predict first
> Why does one note the **end** of an occurrence and not its start?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The machine learns at the last letter that the pattern has occurred. And from one node, patterns of different lengths begin at different places, but they all end at the same one.
>
> </details>

### The precise version

1. Build the machine and note the end nodes.
2. For each place `i` with the node `v`: `firstEnd[v] = min(firstEnd[v], i)`.
3. In reverse breadth-first order: `firstEnd[link[v]] = min(firstEnd[link[v]], firstEnd[v])`.
4. For the pattern `j` with the length `m`: if the value is still infinite, −1. Otherwise the start is `end − m + 1`, counted from the same number as the end.

{{code: STR-04/first.teach.cpp region=solve}}

The code counts the places from 0 and prints from 1. So it says `− m + 2`.

### Why it works

**The set of the ends.** In [[STR-04.08]] we saw: `p` ends at the place `i` exactly when the node of `i` lies in the subtree of `p` in the tree of exits. So the first end is the minimum over this subtree.

**The minimum can be passed on,** since `min(min(a, b), c) = min(a, b, c)`, in any order. The same is true for the sum and the maximum. That is all the method needs.

**The first end is the first start,** since all occurrences of one pattern have the same length.

**In one breath.** Each pattern asks its subtree for the smallest time.

**Check on the tiny example.** `hers` ends at 6 and has 4 letters: start 3 ✓.

### What it costs

`O(n + M·A)`, as for counting.

`n` is the length of the text, `M` the total length of the patterns, and `A` the size of the alphabet. The text is read once, and the tree is walked once from the deepest nodes up. A pattern that occurs a million times costs no more than one that occurs once.

### Example problem E1: the first place

> **Problem.** For each pattern, print the 1-based start of its first occurrence, or −1.
>
> Limits in the local tests: `n ≤ 20`, `m ≤ 7`.
>
> Example: a pattern that is longer than the text gives −1.

**From first reading to a plan.** "For each pattern" plus a quantity that can be combined from its occurrences: the first, the last, the most valuable.

**Testing.** `find` for each pattern.

{{code: STR-04/first.contest.cpp region=snippet}}

### A list of quantities

| Question for each pattern | At the node of the place `i` | Combine |
|---|---|---|
| how often | 1 | plus |
| first occurrence | `i` | minimum |
| last occurrence | `i` | maximum |
| does it occur at all | 1 | or |
| largest weight of an end place | `w[i]` | maximum |
| sum of the weights | `w[i]` | plus |
| number of occurrences at even places | 1 if `i` is even | plus |
| in how many of 60 texts | bit of the text | or, then count the bits |
| the two first occurrences | pair | merge, keep the two smallest |

**What can not be done like this?** "The largest distance between neighbouring occurrences", for instance. It needs all places in order. A set per node, combined with small-to-large merging ([[TR-06]]), makes it possible: `O(n log² n)`.

**"The average"** cannot be combined directly either, but sum and number can.

> [!pause] Quick check
> How do you find the first occurrence that begins at or after the place `x`, for one `x` for all patterns?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Read the text from `x` on. Then everything before does not exist.
>
> </details>

### The same with a suffix array

If the patterns come one by one, the block `[lo, hi)` from [[STR-04.04]] contains all start places in `sa`. The first one is the minimum in this range: `O(1)` with a sparse table. The last one is the maximum. So the question "first occurrence of a pattern" costs `O(m log n)` online.

**The same with a suffix automaton:** while building, store for each state the first end. New states get the present place, and copies take over the value of the original ([[STR-05.01]]). Then no passing on is needed at all.

**Which one to choose?** Patterns known in advance and short in total: Aho–Corasick, because it needs memory only for the patterns, not for the text. The text can even be read from a stream. Text known, patterns unknown: suffix structures.

### Patterns with jokers

Search `ab?a` in the text `abcabdaabd`, where `?` stands for any letter. Cut the pattern into pieces: `ab` with the offset 0, and `a` with the offset 3. Give both to the machine. For each occurrence of a piece at the place `x`, add 1 to the counter at `x − offset`, if this is a valid start.

- `ab` occurs at 0, 3, 7: +1 for the starts 0, 3, 7.
- `a` occurs at 0, 3, 6, 7: +1 for the starts −3, 0, 3, 4. The first one is invalid.

The starts 0 and 3 have the value 2, the number of pieces. There the pattern occurs: `abca` and `abda` ✓. The start 7 has only 1: the text ends too early.

The cost is the number of all occurrences of pieces. With few pieces that is `O(n·pieces)`. With many short pieces, bitsets ([[DP-10.07]]) or an FFT ([[STR-06.05]]) are better.

**In two dimensions.** Look for a small picture in a large one: give each row of the small picture to the machine as a pattern. Then write, for each cell of the large picture, which row-pattern ends there. Now a column of the large picture is a text of numbers, and one looks for the sequence of the rows in it with the prefix function. The total cost is linear in the size of both pictures. For the small picture `ab / ba` in the large one `abab / baba / abab`, the row patterns ending in the first row are `ab` at the columns 2 and 4, and `ba` at 3. In the second row it is the opposite. Reading downwards, the sequence `ab`, `ba` is found three times: with the upper left corner at (1, 1), (1, 3) and (2, 2) ✓. Equal rows of the small picture must get the same number; otherwise the comparison of the columns fails.

### Cutting a text into words

A frequent use of the exit chain is a DP over the text: "In how many ways can the text be put together from the given words?" Let `f[i]` be the number for the first `i` letters. After the letter `i`, go along the chain of the words ending here: `f[i] = Σ f[i − length]`.

Each step costs one word, and at one place there are at most `√(2M)` different lengths. So `O(n·√M)` in the worst case, and much less in practice. For the smallest number of words, take the minimum plus 1 in place of the sum.

**Example.** The words a, ab, ba, b and the text `aba`: `f[0] = 1`, `f[1] = f[0] = 1` (a), `f[2] = f[1] + f[0] = 2` (b; ab), `f[3] = f[2] + f[1] = 3` (a; ba). The three ways: a·b·a, ab·a, a·ba ✓.

**A larger example.** The words a, ab, ba, b, aba and the text `abaab`. The numbers of ways: `f[0] = 1`, `f[1] = 1`, `f[2] = 2`. At the place 3 end `a`, `ba` and `aba`: `f[3] = f[2] + f[1] + f[0] = 4`. At the place 4 ends only `a`: `f[4] = f[3] = 4`. At the place 5 end `b` and `ab`: `f[5] = f[4] + f[3] = 8`. At each place, the exit chain delivers exactly the words to be added, from the longest to the shortest.

### Where the picture breaks

> [!picture] Where the museum differs
> The guard writes down times. For another question, he would have to write something else.
>
> | The picture suggests | What is true |
> |---|---|
> | one notebook answers everything | each quantity needs its own pass, or several arrays at once |
> | the time belongs to the entry | it belongs to the **end** of the pattern |
> | a hall without direct visitors was empty | direct visits say little; only after passing on are the values right |
> | any quantity can be passed on | only those that can be put together from parts |

### Mistakes and misconceptions

> [!watch] Start and end confused
> For different lengths, the minimum over **starts** would be wrong: at `she` and `he`, the same end belongs to the starts 2 and 3.

> [!watch] Computing with "never found"
> If a pattern does not occur, its first end is still `INT_MAX`. The start `end - m + 1` then gives a number near two billion, and for `m = 0` or with `+ 2` it overflows. Test for the marker first, and print what the statement wants.

> [!watch] Off by one between end and start
> In `ushers`, counted from 1, `he` ends at 4 and has two letters, so it starts at `4 - 2 + 1 = 3`. Without the `+ 1` you print 2. Test with a one-letter pattern at the first place: the result must be 1.

> [!watch] Overwriting the first visit
> `firstEnd[v] = i` stores the **last** visit, because later letters overwrite earlier ones. For `a` in `abaa` you get 4 instead of 1. Use `min`, or write only if the node still has its marker. For "last occurrence" the overwriting is right, with `max` when pushing along the exits.

> [!watch] Including the root
> An empty pattern ends in the root. The root is "visited" before the first letter, so the program would have to report place 0, and with ends counted from the first letter even −1. The root stands for "nothing matched", not for a find. Treat empty patterns separately, if the statement allows them at all.

> [!watch] Looking for each pattern with `find`
> For 10^5 patterns and a text of 10^5 letters, up to 10^10 steps are possible.

> [!watch] Stopping at the first match in the text
> For one pattern that is right. For all patterns, one has to read until each has been found, that is, usually to the end.

### Check yourself

**1. Compute by hand.** The text `abaabcaa`, the patterns a, ab, bc, caa: the first places (from 1)?

<details class="answer">
<summary>Answer</summary>

1, 1, 5, 6. Both `a` and `ab` start at the first letter; `bc` starts at 5, and `caa` at 6.

</details>

**2. Compute by hand.** The last places?

<details class="answer">
<summary>Answer</summary>

`a`: 8, `ab`: 4, `bc`: 5, `caa`: 6. These are the starts of the last occurrences.

</details>

**3. Predict.** What does the program print for two equal patterns?

<details class="answer">
<summary>Answer</summary>

The same number twice. Both patterns end in the same node of the trie.

</details>

**4. True or false.** If `p` is an ending of `q`, the first end of `p` is at most that of `q`.

<details class="answer">
<summary>Answer</summary>

True. Wherever `q` ends, its ending `p` ends too. So `p` cannot appear later for the first time.

</details>

**5. Find the bug.** The passing on runs in the order of node numbers from large to small.

<details class="answer">
<summary>Answer</summary>

Node numbers are given in the order of insertion. A deep node can have a smaller number than a shallow one, and passes on too late.

</details>

**6. What changes if.** the first occurrence of **any** pattern is wanted?

<details class="answer">
<summary>Answer</summary>

The first place with `total[v] > 0`. Among the patterns ending there, the longest one begins first. But a longer pattern that ends later could begin even earlier: decide what "first" means.

</details>

**7. Explain it back.** Which property must an operation have for this method?

<details class="answer">
<summary>Answer</summary>

It must be possible to combine partial results in any order without counting something twice in a harmful way. Each place lies in exactly one node, so even the sum is right.

</details>

### Change one thing

For each pattern you want the number of **different documents** among `d = 10^5` in which it occurs. Predict the difficulty and the solution.

The bits of 10^5 documents are too many per node. But for each document alone: mark the visited nodes, sort them by Euler number, and add +1 at each node and −1 at the lowest common ancestor of neighbours ([[TR-04.05]]). Then the subtree sums count each document once.

### Quick recap

- Note the first visit per node, then pass on the minimum.
- Start = end − length + 1.
- Any quantity that can be combined works in the same way.
- Online: minimum in a block of the suffix array.
- Exit chains also drive DPs over the text.
