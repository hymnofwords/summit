---
id: LNG-15.05
title: "Stable_sort"
level: L1
hard: false
prereqs: [LNG-15.04]
cues: ["stable_sort", "stable", "keep input order", "ties", "equal elements", "sort twice", "multi-key sort", "index as last key", "equivalent elements", "unstable sort"]
---

### Who was first in the queue?

A teacher has a list of students in the order they handed in their homework. Now she sorts the list by grade. Two students have the same grade. Who should stand first? In her mind the answer is plain: the one who handed in first. The sorted list should not shuffle students who are equal as far as grades go.

`sort` makes no such promise. For elements that tie, it may leave them in any order. For plain numbers this is harmless: two `5`s look the same. For records, where the tie is only in one field, it can matter a great deal.

A **stable** sort keeps the original order of equal elements. The library has one, called `stable_sort`. This section shows when the difference matters, how to get the same effect in two other ways, and a trick that sorts by two keys with two simple passes.

> [!picture]
> **Everyday picture: clicking column headings in a spreadsheet.** You have a table of students with a column for the grade and a column for the points. Click "points" and the table is sorted by points. Click "grade". The table is now sorted by grade, and inside each grade the students are *still in the order of the points*. The spreadsheet kept the earlier order for rows that tie in the newest column. That is stability. If it did not, the second click would destroy the work of the first.
>
> | In the spreadsheet | In C++ |
> |---|---|
> | Click the "points" heading | `stable_sort` by points |
> | Click the "grade" heading afterwards | `stable_sort` by grade |
> | Rows with the same grade keep the points order | stability: ties keep their old order |
> | A spreadsheet that shuffles tied rows | `sort`, which makes no promise |
> | The most important column is clicked **last** | the main key is sorted in the **last** pass |

![Five students sorted by points and then by grade; students equal in both keep their input order](img/passes.svg)

### The idea in plain words

Two elements are **equivalent** when neither goes before the other according to the comparator. Equivalent elements are not necessarily equal. Two students with grade `1` are equivalent if the rule looks only at the grade, even though their names differ.

A sort is **stable** if equivalent elements stay in the same relative order as before the sort. If Ann stood before Cid in the input and the rule ties them, then Ann stands before Cid in the output.

`stable_sort` has the same call as `sort`. Only the promise differs.

### The precise version

{{code: LNG-15/snippets.cpp region=stable-basic}}

The rule compares only the `grade`, larger first. The list is `ann 2, bob 5, cid 2, dee 5`. After the call it reads `bob, dee, ann, cid`. Bob and Dee both have `5`, and Bob came first, so Bob stays first. The same holds for Ann and Cid.

You do not need to do anything else. Include `<algorithm>` and call `stable_sort(first, last, rule)`, with or without the rule.

How different is `sort`? Run the same job on 40 cards and print the original positions of the first ten:

{{code: LNG-15/ties.cpp}}

{{code: LNG-15/ties.run.md}}

Every card has a value, `0` or `1`, and a position. The rule compares only the value. After `stable_sort`, the cards with value `0` stand in the order of their positions: `0 2 4 6 …`. After `sort`, the same cards appear as `0 26 24 28 22 …`, in an order that has nothing to do with the input.

One more fact is worth knowing, because it explains why the problem hides. In the library used here, `sort` handles very short ranges, up to about 16 elements, with a method that happens to keep ties in order. So on small test inputs, `sort` *looks* stable. With more elements the order of ties changes. A program can pass the sample and fail a big test for this reason alone. The standard does not promise the small-range behaviour, so do not count on it.

### Example 1: the two-pass method

The task: sort the students by grade, lowest grade first. Within a grade, the students with the most points first. Students that agree in both keep their input order.

One way is a comparator with two keys. There is another, which works even when writing a combined rule is awkward: **sort twice, with the least important key first.**

1. Pass 1: `stable_sort` by points, most first.
2. Pass 2: `stable_sort` by grade, lowest first.

Here is the data from the picture, `ann 2/7, bob 1/5, cid 2/9, dee 1/7, eve 1/5`. Each entry shows `grade/points`:

{{trace: LNG-15/passes.trace.md}}

After pass 1 the list is ordered by points: `cid 9`, then `ann 7` and `dee 7`, then `bob 5` and `eve 5`. Pass 2 sorts by grade. The students with grade `1` come first: `dee`, `bob`, `eve`. Their order is the order from pass 1, which is points, highest first. Then the grade `2` students, `cid` and `ann`, also in points order.

Look at the last two of grade `1`: `bob 1/5` and `eve 1/5`. They are equal in both keys, so they stay in input order, `bob` before `eve`.

> [!why]
> **Why two stable passes give the combined order.** After pass 2, the list is sorted by grade, which is what the main key demands. Take two students with the same grade. Pass 2 treats them as equivalent, and being stable, it leaves them in the order that pass 1 produced. Pass 1 had ordered everybody by points, so these two stand in the order of their points. So within each grade the points are in order, and the combined rule holds. Students who also tie in points were tied in pass 1 as well, and pass 1 was stable too, so they keep the input order. Each pass keeps what the earlier passes achieved, because stability forbids undoing it. The proof fails with an unstable `sort`: pass 2 may shuffle the points order inside a grade.

Which pass needs stability? If the grade pass swaps Cid and Ann, the higher score can end up second. So the last pass must preserve the points order. The first pass needs stability too **if you want Bob before Eve when both keys tie**. If the problem accepts either order for complete ties, an ordinary points sort followed by a stable grade sort works.

### Example 2: the same result with a single sort

You can get exactly the effect of a stable sort from an ordinary `sort`. Add the **original position** as the last key of the rule. Then no two elements are ever equivalent, because their positions differ. When there are no ties, there is nothing to keep in order.

{{code: LNG-15/snippets.cpp region=stable-index}}

The function receives the grades and returns the positions, highest grade first and the smaller position first among equal grades. For `{2, 5, 2, 5}` the answer is `{1, 3, 0, 2}`: first the fives at positions `1` and `3`, then the twos at positions `0` and `2`.

Which method should you prefer?

| Need | Choice |
|---|---|
| Ties must keep the input order, simple data | `stable_sort` |
| You sort indices anyway | add the index as the last key |
| You need several keys in different directions | one comparator with all keys, index last |
| Equal elements are really identical | `sort`, order does not matter |

The index method works with `sort` and with `set` and `priority_queue` too, because it makes every element different. In a `set`, ties would cause elements to disappear ([[LNG-14.05]]).

### Example 3: when order of ties does not matter

Not every sort needs stability. If you sort numbers and only print them, equal numbers are indistinguishable, and the order among them cannot show up in the output. If the comparator looks at **all** fields of the struct, no two different elements are equivalent, and again nothing can differ. Stability matters only when two elements that look different to a human tie according to the rule.

A quick test: "Is there any field that the rule ignores, and does the output show that field?" If yes, think about stability. If no, plain `sort` is right.

### What it costs

With enough temporary memory, `stable_sort` uses `O(n log n)` comparisons. With limited space the bound can rise to `O(n log² n)`. For a sense of scale, an extra half a million four-byte integers take about `2 MB`.

Adding the original index also takes space. If the records already contain it, you can use that field as the last key without storing anything extra.

Two stable passes with enough buffer space still take `O(n log n)` comparisons. Both passes sort the same `n` records.

### Where the picture breaks

A spreadsheet remembers the earlier order because it is shown on the screen. The library remembers nothing: stability is a property of the method, not of the data. A copy of the data that you sort elsewhere, with an unstable method, loses it.

Also, a spreadsheet user clicks the most important column last on purpose. A program that sorts by the main key *first* and the minor key second ends up sorted by the minor key. The order of the passes is the reverse of the order of importance.

### Common mistakes

> [!watch]
> **Using** `sort` **where ties must keep the input order.** Symptom: small tests pass, a larger test prints tied students in a different order. Cause: `sort` makes no promise about equivalent elements. Fix: `stable_sort`, or add the position as the last key.

> [!watch]
> **Passes in the wrong order.** Symptom: the list is sorted by the minor key. Cause: the main key was sorted first. Fix: sort by the least important key first and the most important last.

> [!watch]
> **Losing the earlier order.** Symptom: the grades are right, but points within a grade are mixed up. Cause: an ordinary sort by grade may rearrange ties. Fix: make the grade pass stable.

> [!watch]
> **A comparator with** `<=` **to "keep the order".** Symptom: a runtime error. Cause: people hope that `<=` means "keep ties as they were". It breaks the rules ([[LNG-15.04]]). Fix: use `<` with `stable_sort`.

> [!watch]
> **Forgetting the position when sorting indices.** Symptom: equal elements come out in different orders on different machines. Cause: the rule leaves ties undecided. Fix: finish the rule with `return i < j;`.

> [!watch]
> **Assuming that stability is needed everywhere.** Symptom: slower code with no benefit. Cause: `stable_sort` is used for plain numbers out of habit. Fix: use `sort` when equal elements cannot be told apart in the output.

> [!watch] **Reversing a stable result.** Symptom: marks are now decreasing, but students with equal marks stand in the opposite order. Cause: `reverse` after `stable_sort` turns the ties round as well. Fix: call `stable_sort` once with the rule `a.mark > b.mark`. Then ties keep the input order.


### Check yourself

**Stable relative to which order?** Three entries arrive as Zoe, Ana, Bo. Their scores are 8, 8, 7. Sort alphabetically first, then stably by descending score. Who wins the tie?

<details class="answer">
<summary>Show the reasoning</summary>

Ana comes first. The alphabetical pass put Ana before Zoe, and the stable pass preserves that current order among equal scores. To keep arrival order instead, stably sort the original list by score alone or carry the original position as an explicit tie-breaker.

</details>

1. **Q1:** After a stable sort by grade, in which order do two students with the same grade stand?

<details class="answer">
<summary>Show answer</summary>

In the order they had before the sort. The student who came first still comes first.

</details>

2. **Q2:** You want "by grade, then by points" using two stable passes. Which key do you sort first?

<details class="answer">
<summary>Show answer</summary>

Points first, then grade. The last pass decides the main order, and because it is stable, the order by points survives inside each grade.

</details>

3. **Q3:** How do you get a stable result from `sort` without `stable_sort`?

<details class="answer">
<summary>Show answer</summary>

Add the original index as the last key in the comparator. Then no two elements tie.

</details>

4. **Q4:** Why can `sort` seem stable on a sample with 8 students?

<details class="answer">
<summary>Show answer</summary>

For short ranges the library used here switches to a simple method that keeps ties in order. The promise is not part of the standard, and it ends with larger ranges.

</details>

5. **Q5:** Does `stable_sort` need a different comparator than `sort`?

<details class="answer">
<summary>Show answer</summary>

No. The comparator is the same strict rule. Only the promise about equivalent elements differs.

</details>

### Variants and extensions

- `list`. `l.sort()` on a `list` is stable by definition. It is the only member sort you will meet.
- `stable_partition`. It moves all elements that satisfy a condition to the front and keeps the order inside both groups.
- **Radix thinking.** Sorting by one key at a time, least important first, is exactly how **radix sort** works. Each pass is stable, and a few passes sort numbers of any size.
- `ranges::stable_sort`. The C++20 form: `ranges::stable_sort(v, rule)`.
- `inplace_merge`. If two halves of a range are already sorted, `inplace_merge(first, middle, last)` combines them stably.

### What to practise next

- **Drill 1:** read `n` words and sort them by length, keeping the input order among words of equal length.
- **Drill 2:** solve practice problem 03, "Class lists", once with two `stable_sort` passes and once with one comparator and the index as last key. Compare the outputs.
- **Drill 3:** write a test that runs `sort` and `stable_sort` on 40 cards with two values and prints whether the results differ.

### Quick recap

- Stable means: equivalent elements keep their input order. `stable_sort` promises it, `sort` does not.
- One run that preserves ties tells you what happened on that input. Only `stable_sort` promises to preserve them.
- To sort by two keys with two passes, sort the minor key first and the main key last, both stably.
- Adding the position as the last key gives a stable order from a normal `sort`.
- Use stability when the output shows a field that the rule ignores. Otherwise plain `sort` is fine.
