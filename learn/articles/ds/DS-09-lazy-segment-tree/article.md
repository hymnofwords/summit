## The 60-second version

A **lazy segment tree** updates a whole range and answers questions about a whole range, both in `O(log n)`. A plain segment tree can change one element at a time. Calling it once per element of a large range is slower than a plain loop. The lazy version writes a short note on the few nodes that cover the range and stops there.

Two rules keep it correct. First, a node's stored summary is always correct for its own range, including its own note. Second, before any walk goes below a node, its note is handed down to the two children. That hand-down is called `push`.

For range add with sums the note is one number and a node of length len gains v·len. For minimums the node gains v, with no length. If you also need "set all to x", the note becomes "maybe set, then add", and a newer set wipes older notes. For arithmetic progressions the note is a first term and a step.

One template covers all of these: a summary with a way to combine two, and a tag with a way to change a summary and stack two tags. The AtCoder Library's `lazy_segtree` is that template, with half-open ranges.

**Only painting, on a huge line?** A map of blocks needs no tree: cut twice, erase what lies between, insert one block ([[DS-09.08]]).

## Use this when

- Updates change **every element of a range** and questions ask about ranges: "add v to a[l..r]", "set a[l..r] to x", "flip a[l..r]".
- The constraints are about n, q up to 2·10^5, or larger values that rule out loops over the range.
- The question combines easily from two halves: sum, minimum, maximum, gcd of values under limited operations, count of minimums.
- Updates are a family that can be stacked: adding, assigning, affine maps, flips.
- A sweep over events needs a changing count of covered positions.

Use something simpler when the updates only touch one element ([[DS-08.01]]), when there are no queries until the end (a difference array), or when you only read single points (a note-only tree or a Fenwick tree on differences).

**Ranges are painted in one colour, or free and taken intervals are merged,** and coordinates may be as large as `10^18` ([[DS-09.08]]).

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-09.01]] | Why per-element updates are too slow, the sticky-note idea, `push` |
| [[DS-09.02]] | Range add with sum, minimum or maximum |
| [[DS-09.03]] | Assign and add together, composing tags |
| [[DS-09.04]] | Minimum with its count, uncovered positions |
| [[DS-09.05]] | Arithmetic progressions on a range |
| [[DS-09.06]] | One template from a monoid and an action |
| [[DS-09.07]] | The AtCoder Library class |
| [[DS-09.08]] | Range painting with a map of blocks, interval sets |

Read the first three in order. After that, take whichever matches your problem.

## When you're stuck on a problem like this

1. **Write the operations as verbs.** Which change a range, which ask about a range? Convert the endpoints to one convention once.
2. **What must a query report?** Start the node summary there. Then ask whether two children's answers give the parent's. If not, store more: length, count of the minimum, a second statistic.
3. **What does one update do to the summary of a whole block?** If you cannot compute the new summary from the old one and the tag, the tag or the summary is wrong.
4. **What is one tag that means two tags in a row?** Try a tiny example in both orders. If order matters, write down which argument is newer.
5. **What is the identity?** A node outside the range must not win a minimum or add to a sum.
6. **Can a value overflow?** Multiply the largest element, the number of updates and the range length.
7. **Is the update even lazy-friendly?** "Take each element mod m" or "take square roots" do not stack into one short tag. Those need a different idea.
8. **Test with tiny arrays.** Compare against loops with n up to 10 and random mixed operations. Query single elements too, since whole-range queries can hide a composition bug. When a case fails, shrink it until four elements and three operations remain, then draw that tree by hand.

To rebuild the tree from memory, draw eight leaves. Draw an update of desks 2 to 6 and circle the three covering nodes. Write their new sums and notes. Then draw a query that needs one desk inside a noted node, and move the note down. Every line of the code is one of those three drawings.

### Practice assignment

Five original tasks cover the first seven lessons. Solve them with the lesson closed, then compare. Each has starter files and a local checker in the practice folder.

#### Task 01 · Delivery ledger

Read n q, then n values. Command 1 l r x adds x to every value with index l..r. Command 2 l r prints the sum and the minimum of l..r. Indices are zero-based. 1 ≤ n, q ≤ 200,000, and values and x are at most 10^6 in size.

```input
8 4
4 7 2 9 5 1 8 3
2 2 6
1 2 6 5
2 2 6
2 0 7
```

```output
25 1
50 6
64 3
```

The first question covers desks 2..6 with sum 25 and minimum 1. After adding 5 to them, the sum is 50 and the minimum 6.

<details class="answer">
<summary>Hint</summary>

Sum tags scale with node length. Minimum tags do not. See [[DS-09.02]].

</details>

<details>
<summary>Task 02 · Price board</summary>

Read n q, then n values. Command 1 l r x sets every value l..r to x. Command 2 l r x adds x. Command 3 l r prints the sum and the minimum. Limits as in task 01.

```input
8 7
4 7 2 9 5 1 8 3
2 4 7 3
1 2 7 10
2 4 7 2
3 0 7
1 5 5 0
3 0 7
3 4 5
```

```output
79 4
67 0
12 0
```

The second command erases the earlier addition on desks 4..7, because a newer assignment replaces older notes.

Hint: store (sets, value, add) and define "older then newer". Return to [[DS-09.03]].

</details>

<details>
<summary>Task 03 · Lamps in the corridor</summary>

A corridor of n metres starts dark. Command 1 l r switches on a lamp lighting l..r. Command 2 l r removes an identical lamp added earlier. After every command print the number of dark metres. 1 ≤ n, q ≤ 200,000.

```input
8 5
1 1 4
1 3 6
2 1 4
1 0 0
1 7 7
```

```output
4
2
4
3
2
```

A metre is dark only when its lamp count is zero.

Hint: keep the smallest count and how many metres have it. Return to [[DS-09.04]].

</details>

<details>
<summary>Task 04 · Rising steps</summary>

All n values start at zero. Command 1 l r a d adds a, a+d, a+2d, … to values l..r. Command 2 l r prints the sum of l..r. 1 ≤ n, q ≤ 200,000 and |a|, |d| ≤ 100.

```input
8 6
1 1 6 2 3
2 2 4
2 0 7
1 3 5 10 -10
2 0 7
2 5 5
```

```output
24
57
57
4
```

The first command adds 2, 5, 8, 11, 14, 17 to positions 1..6.

Hint: the right child's first term is shifted by the step times the left length. Return to [[DS-09.05]].

</details>

<details>
<summary>Task 05 · Flip and find</summary>

A string of n lamps (0 or 1) supports 1 l r (flip), 2 l r (count the lit lamps) and 3 k (index of the k-th lit lamp, or -1). 1 ≤ n, q ≤ 200,000.

```input
8 7
10011010
2 0 7
1 1 4
2 0 7
3 2
3 5
1 0 7
3 1
```

```output
4
4
1
-1
3
```

Two flips of the same range cancel.

Hint: the summary is (lit, length); the tag is one true or false. Search for the k-th lamp through prefixes, or walk down. Return to [[DS-09.06]].

</details>

## Cheat card

| Piece | Rule |
|---|---|
| Invariant | node summary is correct for its range; its tag is owed to the children |
| apply | change summary, compose the tag |
| push | before going below a node, apply its tag to both children, then clear |
| Sum add | sum += v·len |
| Min / max add | value += v |
| Assign and add | set wipes older notes; add goes after set |
| Progression | (first, step); right child first + step·left length |
| Template laws | f(op(a, b)) = op(f a, f b); composition means older first |
| ACL | half-open [l, r); composition(newer, older) |
| Cost | O(log n) per operation, O(n) memory with 4n nodes |

Three common bugs: push after recursing instead of before; wrong length in a sum tag; swapped composition order.

### Book shelf

- **GCP** (*Guide to Competitive Programming*, 3rd ed.), "Lazy Propagation", PDF pages 278–281: range add with sum, propagation figures, and a note on polynomial updates.
- **CPH** (*Competitive Programmer's Handbook*), "Lazy propagation", PDF pages 268–271: the same idea with the same pair notation, a note on combining updates, and polynomial updates.

**Exercises worth doing:** neither section sets numbered exercises. Re-do the figures in either book on your own array, then check them by loop.

### Related and next

Read [[DS-08.01]] first if a segment tree is new to you, and keep its picture of the office in mind. After this topic, the roadmap continues with more segment tree techniques, including searching on the tree and storing richer node values.
