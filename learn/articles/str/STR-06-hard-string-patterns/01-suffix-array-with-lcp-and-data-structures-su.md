---
id: STR-06.01
title: "Suffix array with LCP and data structures, and the suffix automaton"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["suffix array with range minimum", "lcp of two suffixes", "suffix automaton", "distinct substrings online", "endpos classes", "longest common substring"]
---

> [!story] The newspaper archive
> An archivist keeps one enormous column of text and receives questions all day. How far do the passages starting at line 40 and line 9,000 agree? How many different phrases has the paper printed so far, counting again after each new letter?
>
> Reading the column for every question is hopeless. The archivist builds two indexes: a card drawer of all endings in alphabetical order, and a small map with one station for each group of phrases that always appear together.

Two indexes solve most hard substring problems. The **suffix array with LCP** plus a range-minimum table answers "how far do two places agree?" in constant time. The **suffix automaton** is a graph of at most `2n` states that accepts exactly the substrings, and it grows one letter at a time.

### The picture: a sorted drawer of endings

> [!picture] Neighbours share the most
> Sort all endings. The agreement of any two is the weakest link on the path between their cards.
>
> | In the archive | In the program |
> |---|---|
> | one ending | a suffix, named by its start |
> | the drawer order | the suffix array |
> | two adjacent cards agree this far | the LCP array |
> | weakest link between two cards | range minimum |
> | a station on the map | an automaton state |
> | the fallback station | the suffix link |

![The drawer is static. The map grows with the text.](img/sa.svg)

### The idea in plain words

For the first index: the common prefix of two suffixes equals the smallest neighbour overlap between their positions in sorted order. So precompute minima over every block whose length is a power of two, and cover any range with two such blocks.

For the second: substrings that end at exactly the same set of positions behave identically when more letters are added, so they share one state. A state holds a contiguous range of lengths, and its suffix link points to the state of the next shorter suffix that ends in more places.

### A tiny example by hand

The string is `banana`. The drawer, in order, with the overlap of each card with the one below it:

> [!pause] Before the table: predict
> What is the common prefix of the suffixes starting at 1 and at 5?

> [!pause] Predict first
> Adding one letter to a text of length `n`, how many new states can the automaton need at most?

<details class="answer">
<summary>Then check</summary>

Two: one for the new whole text and possibly one clone.

</details>

{{trace: STR-06/sa.trace.md}}

Starts 5, 3 and 1 sit at ranks 0, 1 and 2. The overlaps between them are 1 and 3, and the smaller is 1. So `a` and `anana` share one letter.

### The precise version

`rk[i]` is the sorted rank of the suffix at `i`, and `lcp[r]` is the overlap of ranks `r` and `r + 1`. For `i ≠ j` with ranks `a < b`, the answer is `min(lcp[a..b-1])`. In the automaton, state `v` represents strings of lengths `len[link[v]] + 1` to `len[v]`, so the number of distinct substrings is the sum of `len[v] - len[link[v]]`.

{{code: STR-06/sa.teach.cpp region=solve}}

Rules to remember:

1. **Handle** `i = j` **separately:** the answer is the whole suffix length.
2. **Ranks first:** order the two ranks before taking the minimum.
3. **A clone copies edges and link,** but takes the shorter length.
4. **Count new substrings at the current state only;** a clone adds none.

### Why it works

**In one breath.** Sorting turns a two-suffix question into a range minimum, and grouping substrings by where they end turns the set of all substrings into a small graph.

**In more detail.** **Range minimum.** Let the two suffixes share `h` letters. Every suffix sorted between them starts with those same `h` letters, so every neighbour overlap on the way is at least `h`. If all of them were at least `h + 1`, then the two ends would share `h + 1` letters by chaining the agreements. So the minimum is exactly `h`.

**Automaton size.** End-position sets of substrings are either nested or disjoint: if two substrings share one end position, the shorter is a suffix of the longer and ends everywhere the longer does. A family of nested or disjoint sets forms a tree, which is the suffix link tree, and its size is linear.

**Extension.** When letter `c` is appended, walk the suffixes of the old text that have no `c` edge and give them one. The first that already has one leads to a state `q`. If the maximum length of `q` is one more than that suffix, `q` is exactly right as a link. Otherwise `q` mixes strings that now end at the new position with strings that do not, so it is split: the clone takes the shorter ones.

**Check on the tiny example.** Ranks 0 to 2 in the trace have overlaps 1 and 3, and the minimum 1 matches a direct comparison of `a` with `anana`. ✓

### What it costs

The doubling sort is `O(n log² n)`, Kasai is `O(n)`, the sparse table is `O(n log n)` time and memory, and each query is `O(1)`. The automaton is `O(n log K)` with ordered maps over alphabet size `K`, with at most `2n - 1` states and `3n - 4` edges.

| `n` | sparse table entries |
|:---|:---|
| 10^5 | 1.7·10^6 |
| 10^6 | 2·10^7 |

The number of distinct substrings is up to about `n²/2`, so keep it in 64 bits.

### Example problem E1: agreement queries

> **Problem.** Given a string and `q` pairs of start positions, print the length of the common prefix of the two suffixes.
>
> Limits: `n ≤ 24`, `q ≤ 8` in the tests; `2·10^5` in real problems.
>
> Example: for `banana` and the pair `1 3` the answer is 3.

**Plan.** Suffix array, Kasai, sparse table.

**Testing.** Compared with letter-by-letter comparison on many short strings over up to three letters, including equal starts.

**Contest version.**

{{code: STR-06/sa.contest.cpp region=snippet}}

### What the range minimum buys

With constant-time agreement of any two positions, many hard problems become routine.

**Comparing substrings.** To compare `s[a..a+la)` with `s[b..b+lb)`, take `h = query(a, b)`. If `h` reaches the shorter length, the shorter string is smaller. Otherwise the letters at `a + h` and `b + h` decide. Sorting a million substrings costs one comparison of this kind each time.

**Occurrences of a substring.** The suffixes beginning with `s[a..a+len)` form one block around `rk[a]`. Its ends are the first ranks, left and right, where the overlap drops below `len`. Binary search on the sparse table finds both, so counting occurrences of any substring of the text takes `O(log n)`.

**Sum over pairs.** The sum of common prefixes over all pairs of suffixes is the sum of minima over all ranges of the overlap array. A monotonic stack computes it in linear time, by counting for each overlap value the ranges in which it is the minimum.

**Two strings.** For the longest common substring, join them with a separator that occurs nowhere else and take the largest overlap between neighbours that come from different strings.

### The automaton in the same role

The second program builds the automaton and reports the number of distinct substrings after each letter, a question the static drawer cannot answer cheaply.

{{code: STR-06/sam.teach.cpp region=solve}}

**Matching another text.** Walk the automaton with the letters of a second string. When there is no edge, follow suffix links and set the current length to the length of the state reached. The largest current length is the longest common substring, found in linear time.

**Occurrence counts.** Give each non-clone state the value one, then add values up the suffix links in order of decreasing length. A state then holds the number of end positions of its strings.

**Lexicographic questions.** The number of paths starting at a state is one plus the sum over its edges. Walking the edges in letter order and skipping whole counts finds the k-th smallest substring.

### Which to use

Choose the array when the question compares **positions** of one fixed text: agreement, order, blocks of occurrences. Choose the automaton when the text **grows**, when another string is **streamed** against it, or when the question is about the set of substrings as a whole. Both handle counting distinct substrings, and writing that both ways is a good test of each.

### A word on construction speed

The doubling loop here sorts with a comparison sort each round. Replacing it with a radix sort removes one logarithm, and linear-time constructions exist. For `n` up to `2·10^5` the simple form is comfortably fast and much harder to get wrong.

### Where the picture breaks

> [!picture] Where the drawer differs
> The cards hold positions, not copies.
>
> | The picture says | What to remember |
> |---|---|
> | each card carries its text | it carries only a start index |
> | new letters can be added to the drawer | the array must be rebuilt |
> | a station is one phrase | a state is a whole range of lengths |
> | the map only grows | cloning also redirects old edges |

### Mistakes and misconceptions

> [!watch] The minimum over one place too many
> For the suffixes at the ranks 2 and 5, the common prefix is the minimum of `lcp[2]`, `lcp[3]` and `lcp[4]`. If you include `lcp[5]`, it belongs to the pair 5 and 6, and the answer is too small. Stop one place before the higher rank.

> [!watch] Forgetting the same-start case
> For `lcp(3, 3)` both cards are the same, and the range between them is empty. The table then compares positions `r + 1` and `r`, computes the logarithm of 0, and reads somewhere else. Return `n - 3` before you touch the table: a suffix agrees with itself completely.

> [!watch] Asking the last card for its neighbour
> The overlaps are filled for each suffix with "the next one in order". In `banana` the last card is `nana`, and `sa[rank + 1]` lies outside the array. Skip this suffix. There `h` is 0 anyway: if anything were left of it, a larger suffix would exist.

> [!watch] A separator that occurs in the text
> Join `ab` and `ba` with the letter `a`, and you get `ababa`. The suffixes `baba` and `ba` share two letters, so the program reports a common substring of length 2. The truth is 1. Use a character that neither text contains, such as `#`.

> [!watch] Cloning without copying the edges
> While adding the second `b` of `abb`, the state for `ab` is split, and `b` gets a clone. If the clone starts without edges, you can read `b` but not `bb`, although `bb` occurs. The clone stands for shorter words with the same continuations: copy all edges and the link.

> [!watch] Stopping the redirect too early
> In `aabab` the letter `b` occurs twice. If only the first state on the way is pointed to the clone, reading `b` from the start still leads to the old state, and the count is 1. Go up the links as long as the edge leads to the state that was split.

> [!watch] Adding up occurrences in creation order
> In `aaa` each state passes its count to the next shorter one. If `aa` gives its 1 to `a` before it has received the 1 of `aaa`, `a` ends with 2 instead of 3. Go through the states from the longest word to the shortest.

### Check yourself

**1. Predict.** Distinct substrings of `aaaa`.

<details class="answer">
<summary>One per length</summary>

4: `a`, `aa`, `aaa`, `aaaa`. For each length there is only one.

</details>

**2. True or false.** The automaton of a string has at most twice as many states as letters.

<details class="answer">
<summary>Linear</summary>

True, at most `2n - 1` for `n ≥ 2`. Each new letter creates one state and at most one clone.

</details>

**3. Find the bug.** The query returns `mn[k][a]` only.

<details class="answer">
<summary>Coverage</summary>

Two blocks of length `2^k` must cover the range: one beginning at `a` and one ending at `b`. Without the second, the values near `b` are not looked at.

</details>

**4. What changes if....** you need the common suffix of two prefixes?

<details class="answer">
<summary>Mirror</summary>

Build the same structure on the reversed string. A common suffix becomes a common prefix there, and the prefix that ends at `i` begins at `n − 1 − i`.

</details>

**5. Compute by hand.** Common prefix of starts 2 and 4 in `banana`.

<details class="answer">
<summary>Ranks 4 and 5</summary>

`nana` and `na` share 2.

</details>

**6. Explain it back.** Why does a clone add no substrings?

<details class="answer">
<summary>Split</summary>

It only divides the lengths of an existing state.

</details>

**7. Cost.** Memory of the table for `n = 2^20`?

<details class="answer">
<summary>Levels</summary>

About 21 rows of a million numbers, with 4 bytes each some 88 MB. If that is too much, use a segment tree with `2n` numbers.

</details>

### Worked example: one query, step by step

In `banana`, ask how far the suffixes at 3 and at 1 agree, that is `ana` and `anana`. Their ranks are 1 and 2. The lower rank is 1, the higher is 2, so the range of neighbour overlaps is just position 1, with value 3. The table has nothing to combine: the two covering blocks of length one are the same entry. The answer is 3, which is the whole of the shorter suffix.

Now ask about 0 and 4, `banana` and `na`, at ranks 3 and 4. The single overlap between them is 0, so they differ at the first letter.

### Building the automaton by hand

Add `a`: one new state of length 1, linked to the start. One new substring. Add `b`: a new state of length 2. The start had no `b` edge, so it gets one, and the new state links to the start. New substrings: `b` and `ab`, total 3. Add `b` again: the new state has length 3. The previous state gets a `b` edge to it. Its link, the start, already has a `b` edge to the state of length 2, but that state represents `ab` with length 2 while the start has length 0. Length 0 plus 1 is not 2, so the state is split: a clone with length 1 stands for `b` alone. The count of new substrings is `3 - 1 = 2`, namely `bb` and `abb`, total 5. Listing them confirms it: `a`, `b`, `ab`, `bb`, `abb`.

### A hard problem assembled from these parts

For each of many query strings, count how often it occurs inside a given slice of the list of all suffixes. The automaton finds the state of the query, the suffix link tree gathers its end positions in one subtree, and a merged segment tree over positions counts those in the slice. Each part is standard; the work is seeing that "occurrences" means "a subtree".

### Change one thing

Count the substrings that occur at least `k` times. Predict the method with each index. With the array, slide a window of `k` ranks and count new overlaps; with the automaton, add the lengths of states whose occurrence count reaches `k`.

### Variants and extensions

- **Many strings.** A generalised suffix automaton holds all substrings of all strings ([[STR-05.01]]).
- **Suffix tree,** obtained from the automaton of the reversed string.
- **Persistent segment tree** over ranks for k-th substring questions.
- **Linear building.** Induced sorting (SA-IS) sorts a few special suffixes first. All others follow from them in two passes. The AtCoder Library uses it ([[STR-04.10]]).

### What to practise next

- Sort the suffixes of a short word by hand.
- Draw the automaton of `abb`.
- Continue with dictionaries of patterns.

### Quick recap

- Agreement is a range minimum.
- States are end-position classes.
- Distinct count is a sum of length gaps.
- Static drawer, growing map.
