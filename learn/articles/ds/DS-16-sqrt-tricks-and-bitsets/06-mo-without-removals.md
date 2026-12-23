---
id: DS-16.06
title: "Mo's algorithm without removals: grow, answer, roll back"
level: L7
hard: false
prereqs: [DS-11.06, DS-14.02]
cues: ["Mo with rollback", "removal is hard", "maximum in the window state", "mode of a range offline", "longest run of consecutive values in a range", "DSU inside Mo"]
---

> [!story] The guest list with a record
> For many different periods of a hotel's history, you want to know the longest chain of consecutive room numbers that were occupied. You use Mo's window ([[DS-11.04]]): guests come in, guests leave, and you keep the length of the longest chain.
>
> Coming in is easy: a new room may join two chains, and the record may rise. Leaving is a disaster. If room 14 becomes empty, its chain breaks in two. Was it the longest one? Which one is the longest now? The record has forgotten who was second.

### The picture

> [!picture] A notebook with a bookmark
> You write into a notebook, line by line. For a short visit you put in a bookmark, write a few more lines, read off the result, and tear out everything behind the bookmark. You never erase a line in the middle.
>
> | In the notebook | In the program |
> |---|---|
> | lines that stay | elements that `right` has added |
> | the bookmark | `size` of the log and `oldBest` |
> | lines for a short visit | the elements left of the block's border |
> | tearing out pages | `undo` |
> | a new notebook | a fresh structure for each block of left ends |

![The right part only grows; the left part is added for each question and rolled back](img/rollback.svg)

### The idea in plain words

"Remove any element" and "undo the last addition" are two different things. The first needs a structure that understands what it has lost. The second only needs a list of the changed cells with their old contents. So we arrange Mo's work so that only undoing is needed.

Sort the questions as usual: by the block of the left end, then by the right end. Within one block of left ends, the right end only moves right. So the right part **only grows**. The left end jumps around inside the block, but it is never far from the block's border. So start again from the border for each question: add the few elements on the left, answer, and undo exactly those.

### A tiny example by hand

Values `3 1 2 7 6 4 5 8`, positions 0 to 7. The block of left ends covers the positions 0 to 3, so the border is 4. The questions, sorted by right end: [0, 2], [1, 4], [0, 5], [2, 7].

| question | permanent part | visit | values present | longest run |
|:---:|---|---|---|:---:|
| [0, 2] | none | 2, 1, 3 | 1 2 3 | 3 |
| [1, 4] | 6 | 7, 2, 1 | 1 2 6 7 | 2 |
| [0, 5] | 6 4 | 7, 2, 1, 3 | 1 2 3 4 6 7 | 4 |
| [2, 7] | 6 4 5 8 | 7, 2 | 2 4 5 6 7 8 | 5 |

The permanent part grows from row to row and is never reduced. After each question the visit disappears.

The first question ends before the border. Then the permanent part is empty, and the visit covers the entire question. No special case is needed.

> [!pause] Why must the questions within a block be sorted by rising right ends, without the zigzag of [[DS-11.05]]?
>
> <details class="answer">
> <summary>Answer</summary>
>
> With falling right ends the permanent part would have to shrink. That is a removal, the one thing we cannot do.
>
> </details>

### The precise version

For each block of left ends with the border `B` (the first position after the block):

1. Start with an empty structure and `right = B`.
2. For each question `[l, r]` in order of `r`: add the positions up to `r` permanently.
3. Remember the size of the log and the best value.
4. Add the positions `min(B - 1, r)` down to `l`.
5. Read the answer, and undo down to the remembered size.

{{code: DS-16/rollback.main.cpp region=driver}}

The structure for the example stores the length of the run at both ends of each run. A new value `v` looks at `v - 1` and `v + 1`, joins the runs there, and writes three cells.

{{code: DS-16/rollback.main.cpp region=runs}}

### Why it works

**The window is right.** At step 5 the structure holds the positions `l … min(B-1, r)` and `B … r`. Together that is `[l, r]`.

**Undoing is exact.** The log contains each changed cell with its old content, in order. If you go back from the end, each cell gets the content it had before. This is true even if a cell was written several times during the visit. The same idea carries the DSU with rollback ([[DS-14.02]]).

**In one breath.** The far end only grows, the near end is short, and short things may be redone.

### What it costs

Let the block length be `s`. The visits cost at most `s` additions per question: `q · s`. The permanent part costs at most `n` additions per block: `n · n / s`. With `s = n / √q` both are `n √q`, as for the ordinary Mo. Each addition is undone at most once, which doubles the visits.

For `n = q = 2 · 10^5` there are about `9 · 10^7` additions for the visits and as many for the permanent part. With an array as the structure, that takes one to two seconds. An extra `log` from a DSU without path compression is often too much, so look for a structure with `O(1)` additions first.

There is one additional cost: a fresh structure per block. Clearing `n` cells for each of the `√q` blocks costs `n √q` again, but it is a fast fill.

### Example problem E1: occupied rooms

> **Problem.** Given `n` room numbers from 1 to `n` and `q` questions `[l, r]`, print the length of the longest chain of consecutive room numbers that appear at the positions `l … r`.
>
> Limits: `n, q ≤ 10^5`.

**From first reading to a plan.** No updates, all questions known: offline is allowed. Is there an easy merge for a segment tree? The state of a range would be its full set of values, so no. Mo's window has `O(1)` additions but no simple removal. That is the pattern of this section.

**Repeated numbers.** The function returns at once if the value is already present. This matters for the undo: nothing was written, so nothing is logged. If you kept a counter of repetitions, you would have to log that too.

### Which structures fit

| Question about the range | State | Addition |
|---|---|---|
| longest run of consecutive values | run length at the ends | join two runs |
| the most frequent value (how often) | `cnt[v]`, best | one counter, compare |
| largest distance between two equal values | first and last position per value | compare |
| largest value of `v · cnt[v]` | `cnt[v]`, best | compare |
| number of connected parts when the edges `l … r` exist | DSU with union by size | one union |
| largest XOR of two values | binary trie | insert and search |

They all have one thing in common. The answer is a maximum, or a number of merges, over things that only grow. For **sums** such as "how many different values" or "how many equal pairs", removal is as easy as adding, and the ordinary Mo is shorter.

> [!pause] Is there a mirrored version, with "removal easy, addition hard"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes. Start with the whole range from the block's start to the end of the array. Sort by falling right ends, so that the right part only shrinks. For each question, remove the few elements on the left and undo. The classic example is the smallest number that does not appear (mex): a removal can only lower it, while an addition would need a search.
>
> </details>

### A second worked example: distance between equal values

For each question, find the largest `j - i` with `a[i] = a[j]` and `l ≤ i ≤ j ≤ r`.

Here the two directions of growth are not alike. The permanent part grows to the right. For each value keep the **first** position in the permanent part. When position `p` comes in, the candidate is `p - first[v]`. For a visit on the left at position `p`, you need the **last** position of the value in the current window. So keep the last position too.

In a visit, positions are added from right to left. For position `p` with the value `v`: if `last[v]` exists, the candidate is `last[v] - p`; otherwise set `last[v] = p`. Only this last line changes the structure, so only it is logged. The first positions of the permanent part do not have to change during the visit.

For `2 7 2 7 7` and the question [0, 4]: value 2 has the distance 2, value 7 has `4 - 1 = 3`. The answer is 3 ✓.

The lesson: write down for each of the two directions what an addition reads and what it writes. Often the visit needs fewer writes than you think.

### When another tool is better

- **Small `n`.** For `n ≤ 5000`, compute all ranges with the same left end in one go: `O(n²)`.
- **Mergeable state.** If two neighbouring ranges can be combined quickly, a segment tree is better ([[DS-08.02]]).
- **Offline by right end.** For "largest distance" or "last occurrence", a sweep with a tree is often faster ([[DS-10.03]]).
- **DSU over edges in a range.** Divide and conquer over time or a spanning forest with the newest edges can save the square root ([[DS-14.03]]).

So the rollback version is the last step before giving up the square root idea: use it when additions are easy, removals are hard and merging is impossible.

### Where the picture breaks

> [!picture] Where the notebook misleads
>
> | The picture suggests | What is true |
> |---|---|
> | tearing out pages is free | each torn page was written once; the visits count double |
> | a bookmark may stay for several questions | after each question the notebook must be back at the bookmark, or the next one starts wrong |
> | any structure can be rolled back | amortised structures may break: path compression or a rebuilt vector can make each undo expensive |

### Mistakes and misconceptions

> [!watch] Not restoring the best value
> The left part was added, `best` rose from 3 to 5, the answer is noted. The log resets the frequencies, but not `best`. The next question begins with 5, although its window has only 3. Save `best` before going left.

> [!watch] Using the zigzag order
> In ordinary Mo the right end runs up in one block and down in the next, which saves steps. Here nothing can be removed, so a falling right end is impossible: the window would keep elements that are outside. Sort the right ends **upwards** in every block, and begin each block with an empty window.

> [!watch] Questions inside one block
> If `r` lies before the border, the visit must end at `r`, not at the border. `min(B - 1, r)` takes care of it.

> [!watch] Logging the permanent part for ever
> The log of permanent additions is never used. For large inputs clear it after each permanent step, or the memory grows by `3n` entries per block. Here it is freed with the structure.

> [!watch] Path compression in the structure
> A single `find` may hang ten vertices elsewhere, and none of it is in the log. After undoing, these ten point to a root from the future. Use union by size alone; each way is then at most `log n` long.

> [!watch] Undoing from front to back
> A cell was changed from 0 to 1 and later from 1 to 2. The log says "was 0", "was 1". Read forwards, the cell ends with 1. Read **backwards**, it ends with 0, as it should.

> [!watch] Clearing with a map
> A fresh `map` or `unordered_map` per block is slow. Compress the values first and use arrays.

### Check yourself

**1. Compute by hand.** The block length is 3. Which border do questions with `l = 4` have?

<details class="answer">
<summary>Answer</summary>

`4 / 3 = 1`, so the block covers 3 to 5, and the border is 6.

</details>

**2. Predict.** All questions are the full range `[0, n-1]`. How many additions are made in total?

<details class="answer">
<summary>Answer</summary>

The permanent part is added once: at most `n`. Each question visits one block length `s`. So `n + q · s`.

</details>

**3. True or false.** The method can also answer questions online.

<details class="answer">
<summary>Answer</summary>

False. The order of the questions is chosen by the program, so all of them must be known.

</details>

**4. Find the bug.** The results are right for the first question of each block and too large afterwards.

<details class="answer">
<summary>Answer</summary>

`best` is not reset after the visit. It keeps the record of the earlier visit.

</details>

**5. Explain it back.** Why may the left part be added again for each question, although this looks wasteful?

<details class="answer">
<summary>Answer</summary>

It has at most `s` elements. The ordinary Mo also moves its left end by up to `s` per question. So the bound is the same up to a constant.

</details>

**6. What changes if.** the task asks for the number of connected parts of a graph that has only the edges `l … r`?

<details class="answer">
<summary>Answer</summary>

The structure is a DSU with union by size, and the answer is `n` minus the number of successful unions. An undo resets one parent and one size.

</details>

**7. Estimate.** `n = 10^5`, `q = 10^5`. How long should a block be?

<details class="answer">
<summary>Answer</summary>

`n / √q ≈ 316`.

</details>

### Change one thing

The room numbers can now be as large as `10^9`. Predict what has to be done first.

Compress them, but carefully: "consecutive" must survive. Sort the different values and leave a gap of one index wherever two neighbours differ by more than 1. Then `v - 1` and `v + 1` still have the right meaning.

### Quick recap

- Removal hard, addition easy: let the right part grow and rebuild the short left part for each question.
- Sort by block of `l`, then always by rising `r`.
- Log each changed cell with its old content and undo backwards. Save `best` too.
- Cost `O(n √q)` additions, like the ordinary Mo.
- The mirrored version handles "addition hard, removal easy", for example mex.
