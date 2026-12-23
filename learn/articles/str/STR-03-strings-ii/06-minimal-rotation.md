---
id: STR-03.06
title: "Minimal rotation"
level: L5
hard: false
prereqs: [STR-03.05, STR-02]
cues: ["smallest rotation", "cyclic strings", "necklace", "compare circular words", "canonical form of a rotation"]
---

> [!story]
> A jeweller records each bracelet as the letters of its beads, read from whichever bead the camera found first. The same bracelet appears as `cabab`, `ababc` or `babca`. The shop wants to know how many different bracelets it has.

A **rotation** of a string moves some letters from the front to the back. `cabab` turns into `ababc` by moving `c`. There are n rotations of a string of length n, and on a circle they are all the same object.

### The picture

> [!picture] A round table with two readers
> Sit the letters round a circular table. Two readers each pick a starting chair and read clockwise, one letter at a time, comparing. When they first disagree, the one with the later letter in the alphabet loses, and so do all the chairs they have just walked over.
>
> | At the table | In the method |
> |---|---|
> | a chair | a start index |
> | the two readers | the candidates i and j |
> | letters read so far in agreement | the length k |
> | a first disagreement | `s[i+k]` differs from `s[j+k]` |
> | a loser leaves | the losing candidate jumps forward |

### Where the picture breaks

Readers around a table would remember what they heard. The method remembers only two chairs and one number, yet never needs to go back to the earlier chairs.

### The idea in plain words

Give every string one official spelling: the rotation that comes first in dictionary order. Two circular strings are equal exactly when their official spellings are equal. To find that rotation, hold two candidate starts and compare them letter by letter. The loser's run of starts can all be thrown away.

### A tiny example by hand

Take `cabab`, and read it in a circle.

{{trace: STR-03/06.trace.md}}

At first i = 0 and j = 1. The letter `c` is larger than `a`, so start 0 loses. Now i jumps to 1, which equals j, so j moves to 2. Next the reader at 2 sees `b` against `a` and loses. Then starts 1 and 3 agree on `a` and `b`, and differ at the third letter: `a` against `c`. The start at 3 loses, and three starts, 3, 4 and 5, go with it. The candidate j passes n, and start 1 wins.

![A ring of five beads c, a, b, a, b, comparing the readings from beads 1 and 3.](img/06.svg)

> [!pause] Why is it safe to remove start 4 along with start 3?
> <details class="answer">
> <summary>Look at the shifted comparison</summary>
>
> Start 4 is one step after 3, and start 2 is one step after 1. They agree for one letter and then 2's rotation is smaller. So 4 is not minimal either.
>
> </details>

### The precise version

Indices are taken modulo n. Keep i = 0, j = 1 and k = 0. While i, j and k are all below n:

1. Let a = `s[i+k]` and b = `s[j+k]`.
2. If a = b, add 1 to k.
3. If a > b, set i = i + k + 1. If a < b, set j = j + k + 1.
4. After a jump, if i = j add 1 to j, and reset k to 0.

The answer is `min(i, j)`.

### Why it works

**Claim.** The smallest index of a minimal rotation is never removed.

**Idea.** When two readings agree for k letters and then differ, the same comparison, shifted, beats every start in the loser's run.

Suppose `s[i+k] > s[j+k]`, after k equal letters. Take any t from 0 to k. The rotations starting at i + t and j + t agree for k − t letters. The next letter is the same pair as before, so the one from j + t is smaller. Therefore every start from i to i + k is beaten by a matching start from j to j + k. None of them is minimal, so jumping to i + k + 1 loses nothing.

So every start that was skipped is strictly worse than some other. When i or j reaches n, every start except the other candidate has been removed. When k reaches n, the two rotations are equal. The starts between them and below them were removed, so the smaller of the two is the first minimal one.

The rule that adds 1 to j when i = j is safe, because that start is still held by i.

### What it costs

Look at the sum i + j + k. A tie adds 1 to k. A mismatch adds k + 1 to one candidate and resets k, so the sum rises by at least 1. While the loop runs, i, j and k are each below n, so the sum is below 3n. The number of comparisons is O(n). The method uses no extra memory.

On a string of 2,000 letters, with 999 `a`s, a `b`, 999 `a`s and a `c`, it needs 1,999 comparisons. A version that steps each loser forward by only 1 still gives the answer, but it hits a million comparisons in the demo.

### C++20 code

{{code: STR-03/str3.hpp region=rotation}}

{{code: STR-03/teach06.cpp}}

It prints `1 ababc`, then `3 abbac` for `bacab`, then `0 zzz`. In the last word every rotation is the same, so the first index wins.

### How many different rotations are there?

A string can repeat a shorter block, as `abab` repeats `ab`. Turning it by the block length gives the same string again. So some rotations coincide.

Let d be the length of the shortest block that fills s a whole number of times. STR-02.05 finds d with the prefix function. Then s has exactly d different rotations.

**Why.** Turning by d changes nothing, so there are at most d different ones. Suppose turns by t and u gave equal strings, with 0 ≤ t < u < d. Then turning by u − t changes nothing either. A turn that changes nothing forces a repeating block of length gcd(u − t, n), which is shorter than d. That cannot happen. So the d turns are all different.

This explains two facts about the two-candidate method. The minimal rotation appears at starts that are d apart, and the method returns the first of them. And the loop can end with k = n exactly when d is smaller than n and the two candidates are d apart, or a multiple of it.

**Counting necklaces.** If you count circular strings by their names, each necklace counts once, whatever its period. If you instead count **strings** that belong to one necklace, the answer is d, not n. Read which of the two the problem asks.

### The hashing way

You can also compare two rotations by binary searching their common prefix with hashes, then looking at the next letter. Build the hash of `s + s`, try all n starts and keep the best. That is O(n log n). It is easy to write when you already have a hash class. The two-candidate method is shorter and exact.

A tempting shortcut is wrong: the smallest **suffix** of `s + s`. On `aba` the doubled word is `abaaba`, whose smallest suffix is `a` alone. The smallest rotation is `aab`. Always compare pieces of length n. Another route, the Lyndon factorisation, appears in STR-05.

#### Comparing two starts by hashing

Build one hash of `s + s`. To compare the starts x and y, binary search the largest L ≤ n with equal hashes of the pieces `[x, x + L)` and `[y, y + L)`. If L = n the rotations are equal. Otherwise compare the single letters at x + L and y + L. Keep the better start while you go through all n of them.

Each comparison costs O(log n), so the whole search costs O(n log n). A false equal hash is the only risk, and the random base keeps it tiny. This route is worth knowing when the problem also needs hashes for something else.

### A bigger example

#### Example problem E1 · Same bracelet?

Two strings describe two bracelets. They are the same if one can be turned, and also flipped over, into the other.

**Read it.** Turning gives rotations. Flipping reverses the order of beads.

**The tool.** Give each string its smallest rotation, and take the smaller of that for the string and for its reverse. This is one official name for the whole set.

{{code: STR-03/06.cpp}}

For `abc` and `acb`, the plain rotations differ, but flipping `abc` gives `cba`, which turns into `acb`. So they are the same bracelet.

**Why it is right.** The set of all turns and flips of a string is exactly the rotations of s together with the rotations of reversed s. The name is the minimum of that whole set, so strings in one set share it.

**Cost.** O(n) for each string.

#### Using the name in a larger problem

The name turns a question about circles into a question about plain strings. Once every word has its name, any tool for strings applies. Group words with a set or a map. Count how many are equal with the trie of [[STR-03.01]], using `ends` at the last node. Sort the names to list the necklaces in order.

A common shape is "how many pairs of words are the same circle?" Count each group, then add `g(g − 1)/2` for a group of size g. The names make the grouping exact, with no pairwise comparison of rotations.

### Mistakes and misconceptions

> [!watch] Stepping the loser forward by one
> The answer is right but the time becomes quadratic. The demo string needs 1,999 comparisons with jumps of k + 1.

> [!watch] Forgetting to separate i and j
> Without the `if (i == j) ++j` line, the word `cba` gives start 1 instead of 2.

> [!watch] Jumping by k instead of k + 1
> On `ba` the jump of 0 makes no progress. The loop never ends.

> [!watch] Taking the smallest suffix
> The smallest suffix of `baa` is `a`, at position 2. The rotation that starts there is `aba`. The smallest rotation is `aab`, from position 1. For `bab` both agree, so tests may hide the difference. A suffix **ends**, while a rotation goes on. Compare on the doubled string or use the two pointers.

> [!watch] Forgetting the flip
> `abc` and `acb` differ as turn-only necklaces, yet match when flipping is allowed. Read which the statement means.

> [!watch] Comparing the sorted letters
> `aabb` and `abab` have the same letters, but no rotation turns one into the other. Sorting destroys the order round the circle, and exactly this order matters. Compare the smallest rotations: `aabb` and `abab` are different.

> [!watch] Comparing different lengths
> `ab` and `abab` repeat the same block, but they are different strings. Compare the whole canonical strings, which include the length.

### Check yourself

**1. What is the minimal rotation of** `baca`**?**

<details class="answer">
<summary>List the four rotations</summary>

`abac`. The rotations are `baca`, `acab`, `caba` and `abac`, and `abac` is first.

</details>

**2. How many different rotations does** `abab` **have?**

<details class="answer">
<summary>Look for a repeating block</summary>

2: `abab` and `baba`. It repeats a block of length 2.

</details>

**3. When the loop ends with k = n, what is true of the string?**

<details class="answer">
<summary>Two rotations are equal</summary>

It has a period that divides n, so several starts give the same rotation.

</details>

**4. Why does a plain rotation test** `find t in s + s` **need a length check?**

<details class="answer">
<summary>Try a short t</summary>

Without equal lengths, any substring of `s + s` would be accepted.

</details>

**5. You need to count distinct necklaces among 10⁵ words. What do you store?**

<details class="answer">
<summary>Use one official spelling</summary>

The canonical string of each, in a set or a trie, and count the distinct ones.

</details>

**6. Is the two-candidate method affected by the alphabet?**

<details class="answer">
<summary>Only comparisons are used</summary>

No. The symbols only need an order, so numbers work as well as letters.

</details>

### Change one thing

Change the question to the **largest** rotation. Reverse the two comparisons, so that the smaller letter loses. Predict the answer for `cabab` before running it: it starts with `c`.
