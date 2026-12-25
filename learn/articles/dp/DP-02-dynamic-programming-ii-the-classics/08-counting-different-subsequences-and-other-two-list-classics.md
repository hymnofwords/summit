---
id: DP-02.08
title: "Counting different subsequences, and more classics on lists"
level: L5
hard: false
prereqs: [DP-02.03, DS-07.02]
cues: ["number of distinct subsequences", "number of longest increasing subsequences", "shortest common supersequence", "longest common increasing subsequence", "count each result once"]
---

> [!story] Name tags from a ribbon
> A shop prints a long word on a ribbon. Customers may cut out letters, keep the rest in order, and wear the result as a name tag. From the ribbon `abab` you can cut `ab` in three ways: letters 1 and 2, 1 and 4, or 3 and 4. All three tags look the same.
>
> The shop wants to know how many **different** tags one ribbon can give. Counting the ways to cut is easy: there are `2^n`. Counting results without counting any of them twice takes one more idea.

### The picture

> [!picture] A catalogue that grows letter by letter
> Read the ribbon from left to right. Keep a catalogue of all tags that can be made so far, including the empty tag. When a new letter arrives, copy the whole catalogue and write the letter at the end of each copy.
>
> | In the shop | In the program |
> |---|---|
> | the size of the catalogue | `all` |
> | the fresh copies | `fresh`, as many as the catalogue had before |
> | tags that already ended in this letter | `endsWith[c]`, the last batch of copies for `c` |
> | throwing out duplicates | subtracting `endsWith[c]` |

![Each letter doubles the catalogue, and the tags that already ended in that letter are removed](img/subseq.svg)

### The idea in plain words

Which copies are duplicates? A new tag ends in the letter `c`. If it is not new, it was already in the catalogue as a tag that ends in `c`. And every old tag that ends in `c` does come back: remove its last letter, and you have a tag that was in the catalogue when the previous `c` arrived, so it is still there and gets copied now. So the duplicates are exactly the old tags that end in `c`, and we know how many there are.

### A tiny example by hand

The ribbon `abab`:

| letter | before | fresh copies | of these known | after |
|:---:|:---:|:---:|:---:|:---:|
| start | | | | 1 (the empty tag) |
| a | 1 | 1 | 0 | 2 |
| b | 2 | 2 | 0 | 4 |
| a | 4 | 4 | 1 | 7 |
| b | 7 | 7 | 2 | 12 |

Without the empty tag there are 11 different tags. After the second letter the catalogue holds the empty tag, `a`, `b` and `ab`. The third letter creates `a`, `aa`, `ba` and `aba`. Only `a` was known ✓.

### The precise version

`all` starts at 1. `endsWith[c]` starts at 0 for each letter. For each letter `c` of the text:

1. `fresh = all`.
2. `all = all + fresh - endsWith[c]`.
3. `endsWith[c] = fresh`.

{{code: DP-02/subseq.main.cpp region=distinct}}

In step 3 all tags that end in `c` are counted: there are exactly `fresh` of them now, one for each tag of the old catalogue.

### Why it works

The invariant has two parts. `all` is the number of different subsequences of the part read so far. `endsWith[c]` is the number of those that end in `c`.

Take a new letter `c`. The subsequences of the longer text are the old ones and the old ones with `c` appended. The second group has `fresh` members, all different, since different tags stay different after appending the same letter. The two groups overlap in the tags that are old and end in `c`. We subtract the overlap once. Afterwards each tag that ends in `c` belongs to the second group, so their number is `fresh`.

**In one breath.** Count both groups and subtract the overlap.

### What it costs

`O(n)` time and one counter per letter. If the list contains large numbers instead of letters, keep `endsWith` in a map.

### Example problem E1: how many longest climbs?

> **Problem.** Given `n` numbers, print the length of the longest strictly increasing subsequence and how many there are, modulo `10^9 + 7`. Two subsequences are different if they use different positions.
>
> Limits: `n ≤ 2 · 10^5`.
>
> Example: `1 3 2 5 4`. The length is 3, and there are 4: `1 3 5`, `1 3 4`, `1 2 5`, `1 2 4`.

**From first reading to a plan.** For each position store a pair: the length of the best climb that ends here, and the number of such climbs. A position looks at all earlier positions with a smaller value. Among them it takes the largest length and adds up the counts of all with that length.

For the example:

| value | 1 | 3 | 2 | 5 | 4 |
|---|:---:|:---:|:---:|:---:|:---:|
| length | 1 | 2 | 2 | 3 | 3 |
| number | 1 | 1 | 1 | 2 | 2 |

The best length is 3, and the counts add up to 4 ✓.

"Largest length, and the sum of the counts that reach it" is a merge that can be done in any order. So a Fenwick tree over the values can store such pairs ([[DS-07.02]]), and each position costs `O(log n)`.

{{code: DP-02/subseq.main.cpp region=lis}}

The pair `(0, 0)` means "nothing here". A position with nothing before it starts a climb of its own, with length 1 and count 1.

### Worked example: how often does one word hide in another?

The question can also be turned round. Given a long text `s` and a short word `t`, in how many ways can you cut `t` out of `s`? Here different positions count as different ways.

Let `ways[j]` be the number of ways to cut the first `j` letters of `t` out of the part of `s` read so far. At the start `ways[0] = 1`. When a letter `c` arrives, each `j` with `t[j-1] = c` gains `ways[j-1]`, because the new letter can finish a way for `j - 1` letters.

{{code: DP-02/subseq.main.cpp region=hidden}}

For `s = abab` and `t = ab`:

| letter | `ways[0]` | `ways[1]` | `ways[2]` |
|:---:|:---:|:---:|:---:|
| start | 1 | 0 | 0 |
| a | 1 | 1 | 0 |
| b | 1 | 1 | 1 |
| a | 1 | 2 | 1 |
| b | 1 | 2 | 3 |

There are three ways, as in the story ✓. The loop over `j` runs downwards. Otherwise one letter of `s` could serve two letters of `t`, as with the word `aa`. It is the same reason as in the 0/1 knapsack ([[DP-02.01]]).

This small table is worth knowing for a second reason. Problems like "how many subsequences of the text spell `abc`" with a few special characters, for example a `?` that may become any letter, use the same states. A `?` first multiplies every entry by the number of letters, and then adds the matching steps.

Compare the two questions once more. The catalogue counts different **results**, so it must subtract. This table counts different **choices of positions**, so nothing is subtracted. Read the statement twice before you decide, and test your choice on `aa`: it has two different non-empty subsequences, but three non-empty choices of positions.

### Worked example: the shortest text that contains both

You are given two words and look for the shortest text that contains both as subsequences. For `abcbdab` and `bdcaba` the answer has 9 letters.

**The link to the longest common subsequence.** Put both words one after the other: `n + m` letters. Each letter that both share can be written once instead of twice. The most letters you can save is the length of the longest common subsequence, `L`. So the answer has `n + m - L` letters, here `7 + 6 - 4 = 9` ✓.

To print the text, use the table of [[DP-02.03]] but measured from the back. Stand at `i` in the first word and `j` in the second. If the letters are equal, write the letter once and move both. Otherwise write the letter whose step leads to the smaller rest.

{{code: DP-02/subseq.main.cpp region=super}}

Building the table from the back has an advantage: the text comes out in the right order, and at each step you may choose. If the task wants the **smallest text in dictionary order**, compare the two letters whenever both steps are equally good.

### Worked example: common and increasing at once

Two lists of numbers; find the longest sequence that is increasing **and** a subsequence of both. A direct attempt has a state for each pair of positions and a loop over the previous element: `O(n·m·m)`. One loop can be saved.

Go through the first list. For its value `x`, walk through the second list from left to right. Keep `before`, the best length that ends at a smaller value further left. Whenever `b[j] == x`, the answer ending at `j` is `before + 1`.

{{code: DP-02/subseq.main.cpp region=lcis}}

For `1 3 2 5 4` and `3 1 2 4` the result is 3: the sequence `1 2 4`. The variable `before` does the work of the inner loop, because `x` is fixed during the walk. That is a general lesson: **if the condition compares with something that is fixed in the inner loop, a running best can replace a search.**

### Where the picture breaks

> [!picture] Where the catalogue stops
>
> | The picture suggests | What is true |
> |---|---|
> | you could print the catalogue | its size doubles; the count is all you can keep |
> | different positions mean different tags | for tags the text counts, for climbs in E1 the positions count; read the statement |
> | the trick works for blocks too | different **substrings** need a suffix structure ([[STR-04.03]]) |

### Mistakes and misconceptions

> [!watch] Subtracting all earlier batches
> The batch for the previous `c` already contains all older tags ending in `c`. Subtract only the last one.

> [!watch] Forgetting the empty tag
> For the ribbon `a`, there is one tag. The rule "double, then subtract the known ones" starts with 1, the empty tag, and gives 2. If you start with 0, doubling gives 0 for every ribbon, because a single letter is the empty tag plus this letter. Start with 1, and subtract 1 only at the very end.

> [!watch] A negative number after the subtraction
> Modulo a prime, `all + fresh - endsWith[c]` may drop below 0. Add the modulus first.

> [!watch] Counting climbs by text
> For `2 2`, there are two longest climbs of length 1 if positions count, and one if the values count. The Fenwick version counts positions. To count values, a new pair for a value must replace the old one at the same length, as in the ribbon.

> [!watch] Equal values in a strict climb
> Query only the values **smaller** than `x`. If you include `x` itself, `2 2` becomes a climb of length 2.

> [!watch] Adding the lengths in the supersequence
> The shared letters are saved once, not twice: `n + m - L`, not `n + m - 2L`.

> [!watch] Remembering only the tags that were new
> For the next `c` you need **all** copies of the last batch, including those that were already known. If you store only the new ones, `aaa` gives 4 tags instead of 3. The first two letters still work. Set `endsWith[c] = fresh`, with the value before the subtraction.

### Check yourself

**1. Compute by hand.** How many different non-empty tags does `aab` give?

<details class="answer">
<summary>Answer</summary>

The sizes with the empty tag are 1, 2, 3, 6. So there are 5: `a`, `aa`, `b`, `ab`, `aab`.

</details>

**2. Predict.** All `n` letters are different. What is the result?

<details class="answer">
<summary>Answer</summary>

Nothing is ever subtracted, so the catalogue doubles each time: `2^n - 1` without the empty tag.

</details>

**3. Explain it back.** Why are the duplicates exactly the old tags that end in `c`?

<details class="answer">
<summary>Answer</summary>

A copy ends in `c`, so a duplicate must be an old tag ending in `c`. In the other direction, an old tag ending in `c`, without its last letter, is an old tag too. It gets copied, so the tag appears again.

</details>

**4. Find the bug.** For the number of climbs, the merge takes `x.second = max(x.second, y.second)` when the lengths are equal.

<details class="answer">
<summary>Answer</summary>

The climbs through both are different, so their numbers must be added. With `max`, the example gives 1 instead of 4.

</details>

**5. What changes if.** you want the number of different tags with **exactly** `k` letters?

<details class="answer">
<summary>Answer</summary>

Keep one catalogue size per length. A new letter makes tags of length `k` from tags of length `k - 1`, and you subtract the last batch for this letter and length. The cost is `O(n·k)`.

</details>

**6.** Compute by hand. What does the catalogue hold after each letter of `aaa`, with the empty tag?

<details class="answer">
<summary>Answer</summary>

2, 3 and 4 tags. The batches have 1, 2 and 3 copies, and 0, 1 and 2 of these are known. So there are 3 non-empty tags: `a`, `aa` and `aaa`.

</details>

### Change one thing

The shop only wants tags in which no two neighbouring letters are equal. Predict what changes in step 1.

The new letter may not follow a tag that already ends in `c`. So `fresh = all - endsWith[c]`: all tags that end in another letter, and the empty one. In step 2 the old tags that end in `c` are still the duplicates.

### Quick recap

- Different subsequences: double the catalogue and subtract the last batch for the same letter.
- Number of longest climbs: store pairs (length, count) and merge them in a Fenwick tree.
- Shortest common supersequence: `n + m - LCS`, and walk the table to print it.
- Longest common increasing subsequence: `O(n·m)` with one running best.
- Always ask what makes two results different: the positions or the content.
