---
id: REF-10.001
title: "Which data structure? Six families and the questions to ask"
level: L4
book: ADM
pages: [448, 477]
---

The second half of Skiena's book is a catalogue: you name your problem and learn what is known about it. This shelf does the same for contest work, in six cards. Here come the data structures.

> [!picture] A tool wall in a workshop
> You choose a tool by the job, not by its beauty.
>
> | Workshop | Data structure |
> |---|---|
> | "What do I want to do?" | Which operations do I need? |
> | "How often?" | How many of each? |
> | The simple screwdriver first | An array or a sorted vector first |
> | A machine for one job | A suffix array, a k-d tree |

**Dictionaries.** Store keys, find them, delete them. *Ask first:* do the keys change after the start? Do you need them in order? Can you number them? *Known:* a sorted vector if nothing changes; an array if the keys are small numbers; a hash map for bare look-ups; `std::set` or `std::map` when you ask for the next larger key. *See* [[LNG-17.05]], [[LNG-18.01]], [[DS-04.03]].

**Priority queues.** Always hand out the smallest element. *Ask first:* do you also delete from the middle or change keys? *Known:* `priority_queue` for insert and take out. For deletions use a `set`, or leave old entries in the heap and skip them when they come up. *See* [[DS-04.01]], [[LNG-18.05]].

**Suffix trees and arrays.** All suffixes of a text in one structure. *Ask first:* is there one long text with many questions, or many patterns known at the start? *Known:* suffix array with LCP for the first, Aho–Corasick for the second. *See* [[STR-04.01]], [[STR-05.04]], [[STR-04.07]].

**Graph structures.** *Ask first:* how many edges are there compared with `n²`? Do edges change? *Known:* neighbour lists nearly always; a matrix for `n ≤ 500` or for Floyd–Warshall; bit rows when you intersect neighbourhoods. *See* [[GR-01.02]], [[GR-01.03]], [[DS-16.03]].

**Set structures.** Which group does an element belong to? *Ask first:* do groups only merge, or split too? *Known:* union–find for merging. If groups split, read time backwards or work offline. *See* [[DS-06.01]], [[DS-14.05]], [[DS-14.03]].

**K-d trees.** They split points by `x` and `y` in turn. *Ask first:* how many dimensions? Are all questions known before? *Known:* in two dimensions sorting plus a Fenwick tree is often enough. A k-d tree finds the nearest point fast for random points. A rectangle count costs `O(√n)` in the worst case. *See* [[GEO-04.06]], [[DS-10.06]].

### Example: three wishes, one structure

A task has `10⁵` operations: insert a number, delete a number, "how many are smaller than `x`?".

1. Hash map: can do the first two, not the third.
2. Sorted vector: the third in `O(log n)`, but each insertion moves up to `10⁵` elements. That is up to about `10¹⁰/4` moves altogether when the vector grows evenly. Too slow in theory, borderline in practice.
3. `std::set`: finds `x`, but counts the smaller ones only by walking.
4. A Fenwick tree over compressed values: all three in `O(log n)`. This needs all values known beforehand. If they are not, use the order-statistics tree from [[DS-15.03]].

The decision came from the **third** operation. Look for the operation that rules out most structures.

> [!watch] Choosing the strongest structure to be safe
> A treap can do nearly everything here, takes 60 lines and is several times slower than a Fenwick tree. Take the weakest structure that does the job.
