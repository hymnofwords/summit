---
id: STR-04.08
title: "Counting occurrences"
level: L6
hard: false
prereqs: [STR-04.07]
cues: ["count occurrences of every pattern", "propagate counts up links", "link tree", "dictionary of patterns", "one pass then accumulate"]
---

> [!story] The counter at the turnstile
> At an exhibition there is one turnstile per room. Whoever enters the room "she" has automatically also visited the room "he", which lies inside it. But the turnstile counts only the innermost room. In the evening, the numbers are passed on: from the inner rooms to the outer ones.
>
> When searching for many patterns in a text, listing all matches can be hopeless: there may be billions. For counting, one does not have to list them.

### The picture: count first, pass on later

> [!picture] Adding up in the evening
> During the day only one counter is increased per visitor. In the evening, each room passes its number on to the next larger one.
>
> | At the exhibition | In the program |
> |---|---|
> | one step of a visitor | one letter of the text |
> | the innermost room | the present node |
> | the turnstile | `seen[v]` |
> | passing on in the evening | `seen[link[v]] += seen[v]` |
> | from the inside to the outside | from the deepest node to the root |

![One pass over the text, one over the nodes.](img/count.svg)

### The idea in plain words

After each letter, the machine stands at one node. All patterns that end here lie on the chain of exits. In place of walking along the chain each time, increase only the counter of the present node. At the end, push the counters along the exits, the deepest ones first.

### A tiny example by hand

The text `ushers` with the patterns he, she, his, hers:

{{trace: STR-04/count.trace.md}}

Each visited node has the count 1. In the evening, `hers` passes 1 on to `s`, `she` passes 1 on to `he`, and `sh` passes 1 to `h`. So `she` 1, `he` 1, `hers` 1, `his` 0.

> [!pause] Predict first
> How often is the node `he` visited directly in this text?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Never. After `s`, `h`, `e` the machine is at `she`. The 1 for `he` comes only from passing on.
>
> </details>

### The precise version

1. Build the machine ([[STR-04.07]]) and note the end node of each pattern.
2. Read the text: `v = next[v][c]`, `seen[v] += 1`.
3. Go through the nodes in **reverse** breadth-first order (without the root): `seen[link[v]] += seen[v]`.
4. The answer for a pattern is `seen` at its end node.

{{code: STR-04/count.teach.cpp region=solve}}

### Why it works

**What the machine knows.** After reading `t[0 … i]`, the node is the longest ending of the text so far that lies in the tree. A pattern `p` ends at the place `i` exactly when it is an ending of the text so far. It lies in the tree, so it is an ending of the present node's word as well, and it can be reached over the exits.

**So the number of matches of `p`** is the number of places at which the present node has `p` on its exit chain. That is the sum of the direct visits over all nodes "below" `p` in the tree of exits. This is a subtree sum, and going from deep to shallow computes it.

**The order.** Each exit leads to a shorter word. In reverse breadth-first order, all nodes that pass on to `v` come before `v`.

**In one breath.** Each place is counted once at its deepest node, and the exits distribute it to everybody concerned.

**Check on the tiny example.** `he` in `ushers`: once, at the place 3 ✓.

### What it costs

`O(n + M·A)` for the text length `n` and the total pattern length `M`, no matter how many matches there are. For comparison: `a`, `aa`, `aaa`, … up to 1000 letters in a text of 10^6 letters `a` have about 10^9 matches.

### Example problem E1: all numbers

> **Problem.** For each pattern, print how often it occurs in the text, overlaps included.
>
> Limits in the local tests: `n ≤ 20`, `m ≤ 7`.
>
> Example: two equal patterns get equal numbers.

**From first reading to a plan.** All patterns are known, and only numbers are asked. If they are not known in advance, use [[STR-04.04]].

**Testing.** For each pattern, test every place.

{{code: STR-04/count.contest.cpp region=snippet}}

### A second run

The patterns `a`, `ab`, `bab`, `bc`, `caa` of the table in [[STR-04.07]] and the text `abaabcaa`:

| letter | a | b | a | a | b | c | a | a |
|---|---|---|---|---|---|---|---|---|
| node | a | ab | ba | a | ab | bc | ca | caa |

Direct visits: a 2, ab 2, ba 1, bc 1, ca 1, caa 1. Now from deep to shallow: `caa` passes 1 on to `a`, `ab` passes 2 to `b`, `ba` 1 to `a`, `bc` 1 to `c`, `ca` 1 to `a`. So `a` has `2 + 1 + 1 + 1 = 5`. The result: a 5, ab 2, bab 0, bc 1, caa 1 ✓ (count the letters a in the text).

> [!pause] Quick check
> Where do the 2 visits go that `b` now has?
>
> <details class="answer">
> <summary>Answer</summary>
>
> To the root. Its counter is not needed.
>
> </details>

### The other questions

**The total number of matches of all patterns together.** `total[v]` = number of patterns on the exit chain of `v`, prepared in breadth-first order. Then add `total[v]` after each letter. No passing on is needed.

**At which places does something occur?** Mark each place with `total[v] > 0`.

**List all matches.** Follow the chain of "next exit with a word". It costs one step per match. How many can there be? Patterns that end at the same place have different lengths. If all patterns together have `M` letters, there are at most about `√(2M)` different lengths. So at most `n·√(2M)` matches: for `n = M = 10^5` about `4.5·10^7`.

**Which patterns are contained in which others?** Read the patterns themselves as texts. For each pattern, the nodes on its way and their exits are the contained ones.

**The number of different patterns in a text,** for many texts. For each text, mark the visited nodes and go up the exits until a node is already marked for this text. Each node is entered once per text.

**Why only √(2M) different lengths?** Different lengths `1 + 2 + … + d` need at least `d(d + 1)/2` letters in all. This must be at most `M`. So `d ≤ √(2M)`. For `M = 10^5`, at most 446 patterns of different lengths can end at one place. The same thought appears for weights in [[DP-10.07]].

### Checking with a total

Take the patterns `a`, `aa`, `aaa` and the text `aaaa`. The nodes visited are a, aa, aaa, aaa.

- **Per place:** `total` is 1, 2, 3, 3. The sum is 9.
- **Per pattern:** the direct visits are 1, 1, 2. Passed on: `aaa` 2, `aa` `1 + 2 = 3`, `a` `1 + 3 = 4`. The sum is 9 ✓.

Both ways count the same matches, once by columns and once by rows. Put this comparison into your test program: it finds a wrong order in the passing on at once. For a mistake in the machine itself, compare with a direct search in short texts over two letters. Use patterns that are endings of one another, such as `b`, `ab`, `bab`. Without such patterns, all exits lead to unmarked nodes, and a program without any passing on would pass the test.

### Choosing between passing on and walking

| Situation | Method |
|---|---|
| number per pattern | one counter per place, pass on at the end |
| number per place | prepared sums along the chain |
| all pairs (place, pattern) are needed | walk along the exits with words |
| a decision per place, such as "longest pattern ending here" | prepare it per node: own length or that of the exit |
| patterns are switched on and off | exit tree with a Fenwick tree |

The first two are the most frequent ones, and they are opposite to each other. For numbers per **pattern**, information flows from deep nodes to shallow ones. For numbers per **place**, it flows from shallow nodes to deep ones. If you write down this direction before programming, the order of the loop follows by itself: reverse breadth-first order in the first case, normal order in the second.

### Questions about a tree of texts

If the texts themselves are given as a trie, or if letters are typed and deleted: store the node for each state. "Delete" is then a step back on a stack. This works only with the **complete** table, in which each step costs one look-up ([[STR-04.07]]).

**Subtree instead of passing on.** If the counters change while questions are asked ("add this text", "how often does the pattern `p` occur so far?"), number the exit tree by an Euler tour ([[TR-04.03]]). A visit is then a point update at one place, and a pattern's count is a range sum: `O(log M)` each with a Fenwick tree. For texts that must count only once per text, add corrections at the lowest common ancestors of neighbouring nodes. This combination, "text = points, pattern = subtree", solves many hard problems.

### Where the picture breaks

> [!picture] Where the exhibition differs
> Rooms lie inside one another. Patterns lie at the **end** of one another.
>
> | The picture suggests | What is true |
> |---|---|
> | whoever is in the room `she` was in `sh` too | the exits do not lead to the beginning of the word but to an ending: `he` |
> | each visitor is in one room | each **place** of the text counts for up to `√(2M)` patterns |
> | the evening can be left out | without passing on, `he` in `ushers` has the count 0 |
> | passing on works in any order | only from deep to shallow |

### Mistakes and misconceptions

> [!watch] Walking along the chain for each letter
> For `aaaa…` as text and pattern, that is `n·m` steps. Exactly this case is in the tests.

> [!watch] Passing on from the root downwards
> The patterns are `a`, `ba` and `cba`, and the text is `cba`. Only the node `cba` is visited. From the top, `ba` passes on its 0 before it gets the 1 from `cba`, and `a` ends with 0 instead of 1. Go from the deepest nodes upwards, so that every number is complete when it is passed on.

> [!watch] Equal patterns
> Two equal patterns have the same end node. If only one index is stored per node, the other gets no answer. Store the node per pattern, as here.

> [!watch] `int` for the counters
> A counter is at most `n`, but the total over all patterns can reach `n·√(2M)`.

> [!watch] The order from the trie
> Insert `cba`, then `ba`, then `a`. The nodes of `ba` have the numbers 4 and 5, and `cba` has 3. In falling number order, `ba` passes on its count before `cba` has given its own, and `a` gets 0. The number says when a node was made, not how deep it is. Use the breadth-first order backwards.

> [!watch] The machine not reset between texts
> The pattern is `ab`, the first text ends in `a`, and the second begins with `b`. If the state is kept, a match is reported that lies in neither of them. Set `v = 0` before every text. The counters must be set to zero as well.

> [!watch] Letters that occur in no pattern
> The text contains a `-`. `'-' - 'a'` is −52, and the program reads in front of the table. It may crash or go to any state. A foreign letter ends every match, so it leads to the root: write `v = 0` for it, or make the table wide enough for all characters.

### Check yourself

**1. Compute by hand.** The patterns `a`, `aa` in the text `aaa`?

<details class="answer">
<summary>Answer</summary>

Nodes: a, aa, aa. Direct: a 1, aa 2. Passed on: a 3. So 3 and 2.

</details>

**2. Predict.** The sum of all direct visits?

<details class="answer">
<summary>Answer</summary>

`n`, the length of the text. Each letter leads to exactly one node, and visits to the root count too.

</details>

**3. True or false.** If a pattern is an ending of another, it occurs at least as often.

<details class="answer">
<summary>Answer</summary>

True. It lies on the exit chain of the longer one, so every match of the longer pattern counts for it as well.

</details>

**4. Compute by hand.** `total` at the node `caa` for the patterns above?

<details class="answer">
<summary>Answer</summary>

2: `caa` itself, and `a`, which is an ending of it.

</details>

**5. Find the bug.** A program counts with `if (end[v]) ++count[end[v]]` only at the present node.

<details class="answer">
<summary>Answer</summary>

Patterns that are endings of the present node are missed. In `ushers`, `he` is never counted, because the machine stands at `she`.

</details>

**6. What changes if.** overlapping matches of the **same** pattern must not be counted?

<details class="answer">
<summary>Answer</summary>

Then passing on is no longer possible, since the decision depends on the last counted place. List the matches of each pattern and take them greedily; by the limit above there are at most `n·√(2M)`.

</details>

**7. Explain it back.** Why does the number of matches not matter for the time?

<details class="answer">
<summary>Answer</summary>

Each place increases one counter only. The distribution to the patterns happens once per node, not once per place.

</details>

### Change one thing

Each pattern has a value, and you want for each **place** of the text the sum of the values of all patterns ending there. Predict the preparation.

`value[v] = own values + value[link[v]]`, in breadth-first order. While reading, print `value[v]` after each letter.

### Quick recap

- One counter per letter at the present node.
- Then pass on along the exits, the deepest ones first.
- `O(n + M·A)`, independent of the number of matches.
- Totals per place: prepared sums along the chain.
- Changing texts: exit tree, Euler tour, Fenwick tree.
