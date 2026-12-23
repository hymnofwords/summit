---
id: LNG-16.04
title: "Recursion that builds things (all subsets, all strings)"
level: L1
hard: false
prereqs: [LNG-16.03, LNG-10.02]
cues: ["all subsets", "all strings", "generate", "decision tree", "choose and undo", "push_back pop_back", "take or leave", "2^n", "k^n", "combinations", "pruning", "count subsets with a given sum"]
---

### A suitcase with eight things

You are packing a small suitcase. On the bed lie `n` items, and you want to try every possible selection of items to bring, to see which gives the best weight. How many selections are there? For each item you can say "take it" or "leave it". Two choices for each of `n` items give `2 · 2 · … · 2 = 2^n` selections. For `n = 3` that is `8`; for `n = 20` it is about a million.

How do you go through all of them without missing one or counting one twice? Writing `n` nested loops does not work, because `n` is not known when you write the program. Recursion gives the answer. Decide the items one at a time. For item 1, say take or leave, and for each choice, hand the rest of the decisions to a clone: "decide items 2 to `n`". The clone does the same with item 2, and so on. When all items are decided, you hold one complete selection.

This is the second kind of recursion in this topic. The first kind *computed an answer*. This kind **builds things**: it makes one object after another, and it visits all of them.

> [!picture]
> **Everyday picture: a menu with take-it-or-leave-it courses.** A menu has three courses: soup, fish, dessert. For each course you say yes or no. Draw this as a tree. At the top is your first decision, soup yes or no. Under each answer comes the question about fish, and under each of those the question about dessert. A path from the top to the bottom of the tree is one complete order. The tree has `2 · 2 · 2 = 8` paths, and each path is a different order. Nothing is missing, and nothing appears twice.
>
> | At the restaurant | In C++ |
> |---|---|
> | A decision about one course | one recursive call, with the index `i` of the item |
> | "No" (left branch) | the call that leaves item `i` out |
> | "Yes" (right branch) | `push_back(item[i])`, then the call |
> | Crossing out your "yes" afterwards | `pop_back()` |
> | A complete order, bottom of a path | the base case, `i == n` |
> | All eight orders | all `2^n` subsets |
> | A course that clashes with another | a **prune**: do not go down that branch |

![A decision tree for the items 1, 2, 3: left leaves the item out, right takes it, and the eight leaves are the eight subsets](img/choices.svg)

### The idea in plain words

Make the object **piece by piece**. Keep three things in the function:

- **Where you are**: the index `i` of the next decision.
- **What you have so far**: the partial object, such as the list of chosen items.
- **Where the results go**: a place to store or count a complete object.

At each step, try every possible choice for the next piece. For each choice, **add** it to the partial object, **recurse** to build the rest, and then **remove** it again so that the next choice starts from the same state. When no decisions are left (`i == n`), you hold a complete object: record it.

The pattern "choose, explore, un-choose" is the heart of backtracking. This topic shows it in its plainest form. [[SRC-04]] extends it with permutations and with cutting off branches that cannot lead to a result.

### The precise version: all subsets

{{code: LNG-16/snippets.cpp region=subsets}}

Read it line by line.

- The base case, `i == item.size()`, means every item has been decided. The current `chosen` list is one complete subset, so it is copied into `out`. The copy is necessary: `chosen` keeps changing afterwards.
- The first recursive call leaves item `i` out. `chosen` is unchanged.
- Then `chosen.push_back(item[i])` takes the item, and the second recursive call goes on with the item in the list.
- `chosen.pop_back()` removes it again. This is the "un-choose". After it, `chosen` looks exactly like it did when this call started. Without that, the caller, which still uses `chosen`, would see a list with extra items.

For the items `{1, 2, 3}` the subsets come out in this order:

{{trace: LNG-16/subsets.trace.md}}

Follow the first rows by hand. The calls always leave the item out first. So the first complete subset leaves out `1`, `2` and `3`: it is `{}`. Then the deepest call goes back one level and takes `3`: `{3}`. Then the call for item `2` takes `2` and leaves `3` out: `{2}`, and with `3`: `{2, 3}`. Only then does the call for item `1` take it, and the same four patterns follow with `1` in front.

### The precise version: all strings

The same idea builds strings. At each position, choose one letter out of `k` letters. A string of length `n` over `k` letters has `k^n` possibilities.

{{code: LNG-16/snippets.cpp region=strings}}

This time the choice at each step is a loop over the letters, not a pair of calls. The structure is the same: add a letter, recurse, remove the letter. With `len = 2` and `k = 3`, the strings are `aa, ab, ac, ba, bb, bc, ca, cb, cc`. They appear in alphabetical order, because the loop tries the letters in order and the first position is decided first.

A subset problem is a string problem with `k = 2` ("in" or "out" for each item). A string problem with a loop over `k` letters is the general form.

### Cutting branches: the pruned version

Often only some of the objects are wanted. Suppose you want the strings in which no two neighbouring letters are equal. You could build all `k^n` and filter, but that wastes work. It is better to refuse a bad letter at once:

{{code: LNG-16/snippets.cpp region=strings-pruned}}

The line `if (!cur.empty() && cur.back() == ch) continue;` skips a letter that would repeat the last one. The whole subtree below it is never visited. This is called **pruning**. The trace for `n = 3` and `k = 2` shows every step:

{{trace: LNG-16/prefixes.trace.md}}

Every prefix is listed. The rows "pruned" show the branches that were cut. Only `aba` and `bab` are complete strings. How much does this save? The program counts both ways for `k = 3`:

{{trace: LNG-16/string-counts.trace.md}}

For `n = 8`, there are `6,561` strings in all, and `9,841` calls to build them. With the check, there are `384` good strings, and only `766` calls. The calls are about twice the number of good strings, because the tree is bushy and most calls are leaves. Without the check, the filter would build all `6,561` strings and throw most of them away. For `k = 3`, the share of good strings falls with every step: `(2/3)^(n−1)` of all strings are good, so the saving grows with `n`.

### Example 1: counting subsets with a given sum

Count the subsets of `{1, 2, 3, 4}` whose sum is `5`. They are `{1, 4}` and `{2, 3}`, so there are two.

Do we need to build every subset? No. We only need to count. Instead of a list, carry the remaining sum `left`, which is the target minus what has been taken. At the base case, a subset counts if `left == 0`.

{{code: LNG-16/snippets.cpp region=subset-count}}

The function returns the count from its two branches: subsets without item `i`, plus subsets with item `i`. When an item is taken, the remaining sum goes down by its value. This is the idea that no list is needed. The partial object is reduced to the one number that matters for the answer.

The recursion is the same decision tree, with `2^n` leaves. For `n = 20` that is about a million leaves, which is fast. For `n = 40` it is a trillion, which is not.

If all numbers are positive, a good prune is `if (left < 0) return 0;`: once the taken items have gone over the target, no extension can fix it. The practice problem uses exactly this.

### Example 2: choosing `k` out of `n`

How do you list all ways to choose `k` numbers out of `1 … n`, each way as an increasing list? The choice at each step is "which number comes next", and it must be larger than the previous one. This avoids listing `{1, 2}` and `{2, 1}` as different.

{{code: LNG-16/snippets.cpp region=combinations}}

The parameter `next` is the smallest number that may still be chosen. After picking `v`, the next pick starts at `v + 1`. For `n = 4` and `k = 2`, the lists come out as `12, 13, 14, 23, 24, 34`, six in all, which is `C(4, 2)`. The base case is `cur.size() == k`, and for `k = 0` there is exactly one result, the empty list.

> [!why]
> **Why every subset appears exactly once.** Write each root-to-leaf path of the tree as a string of `n` decisions, each "leave" or "take". Different strings are different paths, because they differ at some position, where one path goes left and the other right. Every string of `n` take-or-leave decisions is a path, because at each node both choices exist. So the leaves are in one-to-one correspondence with the strings of length `n` over two symbols. There are `2^n` of those. Each leaf is also a different subset: two paths that differ at item `j` differ in whether `j` is in the set. And each subset is reached: its membership pattern is one of the strings. So every subset appears once, and the same argument with `k` choices per position gives `k^n` strings.

### What it costs

Separate **visiting a subset** from **writing it down**. For three items there are eight leaves. Four subsets include item 1. Four include item 2 and four include item 3. If you copy every subset, you write `4 + 4 + 4 = 12` items, even though there are only eight subsets.

For `n ≥ 1`, each item belongs to half the subsets. Fix that item as taken and the other `n − 1` choices are free. The full tree has `2^(n+1) − 1` calls, but storing all its answers copies `n · 2^(n−1)` items. That is why `subsets` needs `O(n · 2^n)` time and storage. If you only need a count, you can avoid those copies.

| `n` | `2^n` | verdict |
|---:|---:|---|
| 10 | 1,024 | instant |
| 20 | about 10^6 | fine, even with a copy per subset |
| 25 | about 3 · 10^7 | fine if you only count |
| 30 | about 10^9 | too slow in most contests |
| 40 | about 10^12 | impossible |

For strings, `k^n` grows the same way. Statements that ask for a full listing keep `n` small, around `10`. When the statement allows `n = 40`, it is asking for something smarter than listing: meeting in the middle, or dynamic programming.

The stack depth is only `n`, because the tree is deep and narrow. Memory for the stack is never the problem here.

### Where the picture breaks

A menu has a few courses, and diners ignore silly combinations. A program has no taste. It builds every path, including the useless ones, unless you prune.

Also, in a restaurant you do not need to cross out your choices before the next diner's order. The program shares one `chosen` list between all calls, so the un-choose step is vital. The picture of eight separate orders hides the shared notepad.

### Common mistakes

> [!watch]
> **Forgetting the** `pop_back`. Symptom: subsets contain items that were never chosen on that path, and later subsets are too long. Cause: the choice was added and never removed. Fix: every `push_back` before a recursive call needs a `pop_back` after it.

> [!watch]
> **Storing a reference to the working list.** Symptom: all stored results look the same, or are empty at the end. Cause: `out.push_back(chosen)` copies, but storing a pointer or reference to `chosen` would show its final state. Fix: store copies, or print at the base case.

> [!watch]
> **A wrong base case.** Symptom: subsets of the wrong size, or a crash. Cause: stopping at `i == n - 1`, which leaves the last item undecided. Fix: the base case is `i == n`, when every item has been decided.

> [!watch]
> **Treating equal items as different without noticing.** Symptom: the same set appears more than once. Cause: the items `{1, 1, 2}` are chosen by position, so `{1}` appears twice, once for each `1`. Fix: if the statement counts subsets by value, handle duplicates deliberately ([[SRC-04]]).

> [!watch]
> **Starting at the wrong value in combinations.** Symptom: `{2, 1}` and `{1, 2}` both appear. Cause: the next pick starts at `1` again instead of `v + 1`. Fix: pass `v + 1` down.

> [!watch]
> **Trying a size that is too large.** Symptom: time limit, or a program that never ends for `n = 40`. Cause: `2^40` leaves. Fix: check the limit before choosing this method, and look for pruning or a different idea.

> [!watch]
> **Storing the list at every call.** Symptom: for 2 items you get 7 subsets instead of 4. Cause: `out.push_back(chosen)` stands before the base case, so half-finished choices are stored too. Fix: in this version only the leaves, where every item is decided, are results. Store inside the base case.

### Check yourself

1. **Q1:** How many subsets does a set of 5 items have? How many leaves does the tree have?

<details class="answer">
<summary>Show answer</summary>

`2^5 = 32` subsets, and the tree has 32 leaves, one per subset.

</details>

2. **Q2:** What would the output of `strings(2, 2, …)` be, in order?

<details class="answer">
<summary>Show answer</summary>

The first recursive branch fixes `a` in the first position and tries `a`, then `b`, in the second. The next branch fixes `b` and repeats. The output order is `aa`, `ab`, `ba`, `bb`.

</details>

3. **Q3:** Why does `subsets` need `pop_back` after the second call?

<details class="answer">
<summary>Show answer</summary>

The list `chosen` is shared by all calls. The caller continues with the list it had before this call, so the chosen item must be removed again.

</details>

4. **Q4:** How many calls does the pruned `noRepeat(n, 3)` make for `n = 3`? Use the table.

<details class="answer">
<summary>Show answer</summary>

`22` calls, and `12` good strings. The table shows both numbers for `n = 3`.

</details>

5. **Q5:** How many ways are there to choose 3 numbers out of `1 … 5`?

<details class="answer">
<summary>Show answer</summary>

`C(5, 3) = 10`. The program lists them in increasing order: `123, 124, 125, 134, 135, 145, 234, 235, 245, 345`.

</details>

6. **Q6:** How many strings of length 3 from the letters a and b have no two neighbouring a's?

<details class="answer">
<summary>Answer</summary>

Five: `abb`, `aba`, `bab`, `bba` and `bbb`. A pruned recursion never builds a string that begins with `aa`.

</details>

### Variants and extensions

- **The loop version.** A loop over `mask` from `0` to `2^n − 1`, where bit `i` says whether item `i` is taken, visits the same subsets without recursion. [[LNG-16.06]] shows it. It is shorter, but it only works for up to about 30 items, and it has no easy way to prune.
- **Permutations.** Listing all orders of `n` different items is a recursion with `n` choices at the first place, `n − 1` at the second, and so on. It is the subject of the backtracking article, [[SRC-04]].
- **Brackets.** Building all correct bracket sequences of length `2n` is a nice pruned string problem: never close more than you opened.
- **Meet in the middle.** For `n = 40`, split the items into two halves, list the `2^20` subsets of each, and combine. This lowers `2^40` to about `2^21` work.
- **Counting is not listing.** If you only need a count, ask first whether a formula or a table gives it faster than going through the tree.

### What to practise next

- **Drill 1:** list all strings of length 3 over `{a, b, c}` and check that there are 27, in alphabetical order.
- **Drill 2:** count the subsets of `{3, 5, 7, 9, 11}` with an odd sum, once by hand and once with the recursion.
- **Drill 3:** solve practice problems 03, "Subset sums", and 04, "Strings without repeats".

### Quick recap

- To build objects piece by piece, decide one piece per call, and recurse for the rest.
- Choose, explore, un-choose: `push_back`, call, `pop_back`. The shared working object is restored after each branch.
- Subsets: `2^n` leaves of a take-or-leave tree. Strings over `k` letters: `k^n`.
- Prune with a check before the call, so that dead branches are never explored.
- To count, carry only what matters, such as the remaining sum, in place of the whole list.
- The number of objects decides the cost, so check `n` against the limit first.
