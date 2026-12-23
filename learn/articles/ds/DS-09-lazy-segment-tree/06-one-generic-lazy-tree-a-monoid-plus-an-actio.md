---
id: DS-09.06
title: "One generic lazy tree (a monoid plus an action)"
level: L5
hard: false
prereqs: [DS-09.03, DS-09.05]
cues: ["generic lazy segment tree template", "monoid and action", "mapping composition identity", "what should the node store", "sum of squares with range add"]
---

> [!story] The fifth copy of the same tree
> By now you have written a sum tree, a minimum tree, an assign tree, a counting tree and a ramp tree. The walking code is the same in all of them: go down, push, recurse, combine. Only the node's contents and the tag rules change.
>
> Each copy is a chance for a new bug. The fifth time you type `push`, you may forget a line and lose an hour. A better plan is to write the walk once and give it the five small pieces that differ.

### The picture: one machine, swappable parts

> [!picture] A sorting machine with replaceable trays
> A factory machine moves trays along a fixed track. The track is the tree walk. What sits on the trays and what the arms do to them can be swapped: one day boxes to count, another day parts to paint. The machine never changes. You change the tray rules.
>
> | In the factory | In the template |
> |---|---|
> | The track and the arms | `apply`, `prod`, `push` |
> | What a tray holds | the summary type S |
> | How two trays join | `op` |
> | An empty tray | `e`, the identity |
> | An instruction card | the tag type F |
> | Obeying a card | `mapping(f, x)` |
> | Stacking two cards into one | `composition(new, old)` |
> | A blank card | `id` |

**Where the picture breaks.** A real machine accepts whatever you feed it. This one needs the rules to obey a few algebraic laws. Break one and the program compiles, runs and gives wrong answers.

### The idea in plain words

Two ingredients describe any lazy tree. The first is a **monoid**: a set of summaries with a way to combine neighbours, and a neutral summary. The second is an **action**: a set of tags that change summaries, with a way to stack two tags and a tag that does nothing. The word "monoid" means only "combine is associative and there is a neutral element". You have used one in every sum tree.

### The laws

Six facts must be true. Write them next to your code.

1. `op(op(a, b), c)` equals `op(a, op(b, c))`.
2. `op(e, a)` and `op(a, e)` equal `a`.
3. `mapping(id, a)` equals `a`.
4. `mapping(composition(f, g), a)` equals `mapping(f, mapping(g, a))`.
5. `mapping(f, op(a, b))` equals `op(mapping(f, a), mapping(f, b))`.
6. Composition is associative.

Law 5 is the one that makes lazy notes possible: applying a tag to the whole block must give the same summary as applying it to the halves and combining. Law 4 says that a stacked tag behaves like its parts in order.

![Applying a tag to two blocks and combining them gives the same summary as combining them first and applying the tag once.](img/06.svg)

Note what law 5 does **not** say. `op` need not be commutative: the left child always goes first.

### Build the template

{{code: DS-09/generic.hpp region=tree}}

{{code: DS-09/generic.hpp region=ops}}

Here `push` always calls both children, even with the identity tag. That costs little and removes a special case. The one line to remember is `composition(f, pend[k])`: the new tag goes first in the argument list, meaning it happens last.

### A worked instance: assign and add

{{code: DS-09/generic.hpp region=policy}}

Look at the field `len` inside the summary. The mapping function receives only a tag and a summary. It has no idea which node it is working on. If setting a block to x needs its length, the summary has to carry it. That is why `len` is part of S and not of the tree.

### Why it works

The walk is the one from [[DS-09.02]], and the proof uses the laws where it used to use arithmetic.

- **A node's value stays current** because the value is updated with `mapping` at the instant the tag arrives.
- **Children receive the same effect** because by law 5 mapping them separately and combining gives the parent's new value.
- **Many tags collapse** because by law 4 the composed tag acts like all of them in order.
- **Empty answers are harmless** because by law 2 the identity disappears from any combination.

So the three-case walk is correct for every policy that obeys the laws. That is the value of writing it once.

### Test composition order

The trace below runs add 1 to everyone, then set everyone to 10, with two policies that differ only in the order of their composition arguments.

{{trace: DS-09/06.trace.md}}

The broken policy still gets the sum and minimum right, because the root applied `set 10` correctly to its own value. But element 3 reads 11, since the wrongly composed tag reached it through pushes. A test that asks only about whole ranges would miss this bug. Ask for single elements and partial ranges too.

> [!pause] Why did the whole-array sum look right?

<details class="answer">
<summary>Answer</summary>

The root applied each tag to its own value directly, in the right order. Only the stored pending tag was composed wrongly, and it affects only descendants.

</details>

### Example problem E1 · Sum of squares

A shop holds n stock levels. Messages add v to a stretch of levels, possibly negative. Questions ask for the **sum of the squares** of the levels in a stretch.

**First look.** A sum-only summary cannot answer, since (x + v)² depends on x. Expand it: (x + v)² = x² + 2vx + v². Summed over len values, the new total of squares is squares + 2v·sum + v²·len.

**So the summary needs three numbers:** sum, sum of squares and length. All three can be updated from themselves and v. The action is "add v", and composing two is plain addition.

**Order matters inside** `mapping`**.** The new squares use the **old** sum. Compute the squares line with the old `sum` before changing it, which the code does by building a fresh struct.

{{code: DS-09/squares.hpp region=policy}}

{{trace: DS-09/06b.trace.md}}

Check the second row by hand. Desks 2 to 6 held 2, 9, 5, 1, 8. After adding 5 they hold 7, 14, 10, 6, 13. Their sum is 50, and the squares are 49 + 196 + 100 + 36 + 169 = 550.

**Size check.** With levels up to 10^6 and n = 200,000, the sum of squares can reach 2·10^17, still within signed 64-bit. Additions push it up quickly, so confirm the statement's limits.

### Designing your own policy

Ask four questions in order.

1. **What answer must a node report?** That is the core of S.
2. **Can two children's answers be combined?** If not, add more fields until it can.
3. **How does each tag change a summary, using only that summary?** If some fact is missing, such as the length or the old sum, put it in S.
4. **What tag means "old, then new"?** Check it with a tiny example of two tags in both orders.

If question 3 cannot be answered, the problem needs a different structure, not a cleverer tag.

### A second design: maximum with its position

Suppose a question asks for the busiest desk in a stretch and, if two are equally busy, the leftmost one. Messages add v to a stretch. Run the four questions from above.

**What must a node report?** The largest value and where it is, so S is (best, position). A block of one desk i has (value, i). **Can two children be combined?** Yes: take the larger value, and on a tie take the left child. **How does "add v" change a summary?** Every desk rises by v, so the best value rises by v and the winner stays the same. **What is old then new?** Two additions add.

Check the rules on four desks holding 3, 8, 8 and 2, at positions 0 to 3. The leaves merge to (8, 1) on the left and (8, 2) on the right. The root keeps (8, 1), because a tie prefers the left. Add 1 to desks 2..3: the right pair becomes (9, 2), and the root is now (9, 2).

The identity needs care. Use a best value smaller than anything real, such as the lowest 64-bit number, and no position. An outside node then never wins. `mapping` must leave the identity alone, or adding a negative v would overflow it.

Notice that no length was needed. The summary carries exactly what the rules use. Sum needs a length, minimum and maximum do not, and a position travels without ever changing.

### What it costs

The walk makes O(log n) calls, each with a constant number of `op`, `mapping` and `composition` calls. If your functions are constant-time, operations are **O(log n)**. A policy with large S, for example a small matrix, multiplies both time and memory by its size.

### Where the picture breaks

The factory can swap trays freely. In code, the tags must be closed under composition. "Add v" and "multiply by m" are fine together as v → mv + c. "Add v" and "take the absolute value" are not closed, and `mapping` on a sum cannot be computed from the summary.

> [!booknote] The same words in ACL
> The AtCoder Library uses `S`, `op`, `e`, `F`, `mapping`, `composition`, `id`. These names are what the code above copies. [[DS-09.07]] shows the library itself.

### Mistakes and misconceptions

> [!watch] Forgetting the identity of S
> `e()` for a minimum must be a huge value and for a length must be 0. A zero minimum identity spoils every partial query.

> [!watch] Changing the empty summary
> "Set to 5" for a part of length 0: the sum stays 0, but the maximum becomes 5, from an element that does not exist. A question outside the range then returns 5. If the length is 0, return the summary unchanged.

> [!watch] Composing in the wrong order
> "First set to 1, then add 4" gives 5. In the other order it gives 1. If `composition(f, g)` applies the wrong one first, tests on the whole array may still pass. Check it with one element: `mapping(composition(f, g), x)` must equal `mapping(f, mapping(g, x))`.

> [!watch] Keeping the length outside the summary
> `mapping` sees only the tag and the summary. For a sum it needs to know how many elements there are. A length kept in the tree itself is not visible there. Put it into the summary, and add it in `op`.

> [!watch] Using the new sum for the squares
> `Σ(x + v)² = Σx² + 2v·Σx + len·v²` needs the **old** sum. For the single level 3 and `v = 1` the right value is `9 + 6 + 1 = 16`. If the sum was already changed to 4, you get 18. Update the squares first.

> [!watch] A note that cannot be combined
> "Replace every value by its square root" twice in a row is not one square root. "Raise to at least 3, then add 4" can be written with two numbers, that one cannot. If two notes do not become **one** of the same form, the tree must not postpone them.

> [!watch] Assuming that the order does not matter
> For sums, `op(a, b)` and `op(b, a)` are equal. For "the longest run of ones" or for matrices they are not. If your query combines the pieces in the order in which it finds them, the answer is wrong. Always combine left before right.

### Check yourself

What must `mapping(id(), x)` return?

<details class="answer">
<summary>Law 3</summary>

`x`, unchanged: the neutral tag does nothing.

</details>

Which law fails if the root's value disagrees with its children after a push?

<details class="answer">
<summary>Split and combine</summary>

Law 5: mapping then combining differs from combining then mapping.

</details>

Why is `len` part of S?

<details class="answer">
<summary>No node bounds</summary>

`mapping` has only the tag and summary, so it cannot find the length elsewhere.

</details>

For sum of squares under add, which fields are needed?

<details class="answer">
<summary>Expand the square</summary>

The sum, the sum of squares and the length. From `(x + v)² = x² + 2v·x + v²` the new sum of squares is the old one plus `2v · sum + v² · length`.

</details>

What is the composition of add 3 then add 5?

<details class="answer">
<summary>Commutes</summary>

Add 8. Both are additions, so the order does not matter here. For "set" and "add" it would.

</details>

Name a tag pair that composes but does not commute.

<details class="answer">
<summary>Order matters</summary>

"Set 4" and "add 1": set then add gives 5, add then set gives 4.

</details>

What happens if `composition` ignores the old tag?

<details class="answer">
<summary>Lost history</summary>

Messages still waiting on a node are dropped, so deeper values miss them.

</details>

**Change one thing.** In `Wrong` in the trace source, keep the swapped composition but make both tags additions. Predict whether the output changes, then run it.

### Variants

**Walking down.** Because summaries are monoids, the walking search from [[DS-08.03]] also works here. Push before entering a child, then choose a half by looking at its value.

**Point set.** A point assignment can be done by walking to the leaf, pushing on the way, replacing its value and recombining.

### Quick recap

Write the walk once. Supply S, op, e, F, mapping, composition and id. Check the laws, especially split-then-combine and composition order.
