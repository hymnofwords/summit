---
id: CMB-06.01
title: "Minimal-change orders"
level: L6
hard: false
prereqs: [DS-09]
cues: ["minimal change order", "Steinhaus-Johnson-Trotter", "adjacent transpositions", "revolving door combinations", "Heap's algorithm", "generate all permutations"]
---

> [!story] The seating trial
> A choir director wants to hear every possible line-up of the singers. Moving everyone between trials wastes the afternoon. So the rule is: between one trial and the next, only two singers who stand side by side may trade places.
>
> Is there an order of all line-ups that obeys the rule? There is, and it can be produced one swap at a time without writing any list down.

A **minimal-change order** lists all objects of a family so that each differs from the previous one by the smallest possible edit. For permutations, the smallest edit is a swap of two neighbours, and the **Steinhaus–Johnson–Trotter** method produces such an order.

### The picture: singers trading places

> [!picture] One neighbour swap at a time
> The largest singer walks to one end; then something smaller takes a single step; then the largest walks back.
>
> | In the choir | In the program |
> |---|---|
> | a line-up | a permutation |
> | which way a singer faces | the direction of a value |
> | a singer with someone shorter ahead | a mobile value |
> | the tallest who can step | the largest mobile value |
> | turning round | reversing directions of larger values |

![Every line-up appears exactly once.](img/sjt.svg)

### The idea in plain words

Give each value an arrow. A value is **mobile** when the neighbour it points at is smaller. Move the largest mobile value one step along its arrow, then turn round every value larger than it.

### A tiny example by hand

Three values, all arrows pointing left, start `123`.

> [!pause] Before the table: predict
> What are the six line-ups?

> [!pause] Predict first
> After `312`, the value 3 is at the left end. What moves?

<details class="answer">
<summary>Then check</summary>

The 2 moves one step to the left, and then the 3 turns round and walks to the right. While the largest value rests at the end, the next smaller one takes one step.

</details>

{{trace: CMB-06/sjt.trace.md}}

`123, 132, 312, 321, 231, 213`: each a single neighbour swap from the one before.

### The precise version

Start with the identity and all directions left. Repeat: find the largest mobile value; if none, stop; swap it with the neighbour it points at; reverse the direction of every larger value. Each step costs `O(n)` as written, and the whole run visits all `n!` permutations once.

{{code: CMB-06/sjt.teach.cpp region=solve}}

Rules to remember:

1. **Mobile means the target is smaller.**
2. **Always move the largest mobile value.**
3. **Turn round only the larger values.**
4. **Keep any running total up to date from the single swap.**

### Why it works

**In one breath.** The largest value sweeps back and forth, and between two sweeps the smaller values advance by one step in their own minimal-change order.

**In more detail.** Use induction on `n`. Suppose the order for `n - 1` values changes one adjacent pair at a time. Take each of its permutations and insert `n` in all `n` positions, sweeping right to left for the first, left to right for the next, and so on. Within a sweep, moving `n` one place is an adjacent swap. Between sweeps, `n` stays at the same end while the rest changes by one adjacent swap, so again only two neighbours move. Every permutation of `n` values is obtained once, from its unique remainder after deleting `n` and its unique position of `n`. The mobile-value rule is exactly this recursion without the recursion: `n` is mobile during a sweep, and when it is stuck the largest mobile smaller value takes the one step that the smaller order dictates.

**Check on the tiny example.** For `n = 3`: sweeping 3 through `12` gives `123, 132, 312`; then `12` becomes `21`, and 3 sweeps back: `321, 231, 213`. ✓

### What it costs

`n!` permutations, `n - 1` of every `n` steps move only the largest value, so a careful implementation is constant time per permutation on average. The code here scans for the mobile value, `O(n)` per step.

### Example problem E1: all line-ups

> **Problem.** Print every permutation of `1..n`, each one adjacent swap from the previous.
>
> Limits: `n ≤ 7` in the tests; in practice up to about 10.
>
> Example: `n = 1` prints one line.

**Plan.** Directions and the largest mobile value.

**Testing.** Compared with the recursive insert-and-sweep construction.

**Contest version.**

{{code: CMB-06/sjt.contest.cpp region=snippet}}

### Why minimal change is worth it

Suppose each permutation has a cost that is a sum over adjacent pairs, such as the total walking distance when visits are made in that order. Recomputing the sum from scratch takes `O(n)` per permutation. After one adjacent swap, only three of the pairs change, so the update takes constant time. Over `10!` permutations that is the difference between thirty million and ten million operations, and the gap grows with `n` and with the price of the evaluation. The same idea applies whenever a score can be repaired locally: inversion counts change by exactly one, a determinant changes sign, and the parity of the permutation flips at every step.

That last fact is a useful check. Because each step is a single swap, the order alternates between even and odd permutations. Exactly half of all permutations are even, and they sit at the even positions of the list.

### The other orders for permutations

**Heap's algorithm** also uses one swap per step, not necessarily of neighbours, and its code is shorter: keep an array of counters, and depending on whether the current level is even or odd, swap the first element or the element indexed by the counter with the element at that level. It is the usual choice when only "one swap" matters.

**Lexicographic order**, as produced by `next_permutation`, is not minimal-change: from `1432` to `2134` every position changes. Choose it when you need the sorted order itself, or when duplicate values must be skipped, because it handles multisets for free and the swap methods do not.

### Combinations: the revolving door

The same question for `k`-element subsets: can they be listed so that each step removes one element and adds one? Yes. Define the list for `n` items and size `k` as the list for `n - 1` items and size `k`, followed by the **reverse** of the list for `n - 1` items and size `k - 1`, each of those with item `n` added. The reversal is what makes the junction between the two halves a single exchange. It is called the revolving-door order, as if one person leaves the room for each one who enters.

For `n = 4`, `k = 2` the list is `12, 23, 13, 34, 24, 14`. Check any two neighbours: `23` to `13` removes 2 and adds 1. There is a second way to see it. Write each subset as a bit mask and walk the binary reflected Gray code of the next section, keeping only the masks with exactly `k` bits set. What remains is the revolving-door order. That is a two-line generator, at the price of visiting masks that are thrown away.

### Which to reach for

For permutations of up to about ten items in a contest, `next_permutation` is almost always enough. Reach for an adjacent-swap order when the evaluation is expensive and local updates are easy, when a problem explicitly asks for an ordering in which neighbours differ by one swap, or when you are building a Hamiltonian path on the graph of permutations as part of a constructive answer. For subsets of fixed size, the revolving door is the natural choice when adding or removing an item is cheap to apply and expensive to recompute.

### Debugging a generator

Test three properties rather than reading the output by eye. First, the count equals `n!` or the binomial coefficient. Second, putting the objects in a set keeps them all, so nothing repeats. Third, every neighbouring pair differs by the promised edit. Those three checks, run for every `n` up to 7, catch essentially every mistake, including the usual one of reversing the wrong directions.

### Where the picture breaks

> [!picture] Where the choir differs
> The singers never get tired; the program only remembers arrows.
>
> | The picture says | What to remember |
> |---|---|
> | singers remember where they stood | only the current line-up and arrows are kept |
> | any two may trade by agreement | only neighbours, and only by the rule |
> | the rehearsal can stop early | stopping early covers only part of the set |
> | identical voices are fine | repeated values break the method |

### Mistakes and misconceptions

> [!watch] Moving any mobile value
> At `123` both 3 and 2 are mobile. If you move the 2, you get `213`, and one step later you may be back at `123`: permutations repeat and others never appear. Always move the **largest** mobile value.

> [!watch] Turning all arrows round
> After 3 has reached the left end, 2 moves and only 3 turns round. If you also turn 2, it moves straight back in its next turn, and you get `132` twice. Turn only the values larger than the one you moved.

> [!watch] Using it with repeated values
> In `1 1 2` the two ones are never mobile towards each other, because neither is smaller. The method also treats them as different. Some rows are missing, or appear twice. For repeated values take `next_permutation` on the sorted list.

> [!watch] Expecting sorted output
> The order for three values is `123, 132, 312, 321, 231, 213`. After `132` a sorted list would go on with `213`. If the task wants the permutations sorted, or "the `k`-th one", this method is the wrong tool.

> [!watch] Storing all permutations
> Twelve values have 479 million orders. With 12 bytes each that is nearly 6 GB. The strength of the method is that only two neighbours change: update your score, compare, and forget the row.

> [!watch] Not testing for "nobody is mobile"
> After `213` with all arrows blocked, the search finds no value. If the code then moves position 0 or an old index, it reads outside or runs for ever. No mobile value is the signal to stop.

> [!watch] Computing the new score after the exchange
> You exchange first and then subtract "the old pairs". What you read now are already the new ones, and the score stays wrong. Order: subtract the pairs concerned, exchange, add the new pairs.

### Check yourself

**1. Predict.** How many steps does the method take for 4 values?

<details class="answer">
<summary>Count permutations</summary>

23. There are `4! = 24` arrangements, and one exchange lies between each two of them.

</details>

**2. True or false.** The first and last permutations differ by one neighbour swap.

<details class="answer">
<summary>Look at three values</summary>

True: `123` and `213`.

</details>

**3. Find the bug.** `if (p[j] > p[i])` in the mobile test.

<details class="answer">
<summary>Mobile</summary>

The neighbour must be **smaller**: `p[j] < p[i]`. As written, only small values move.

</details>

**4. What changes if....** only even permutations are wanted?

<details class="answer">
<summary>Parity</summary>

Take every second one. Each swap changes the parity, so even and odd orders alternate.

</details>

**5. Compute by hand.** The revolving-door list for 3 items, size 2.

<details class="answer">
<summary>Recursion</summary>

`12, 23, 13`.

</details>

**6. Explain it back.** Why sweep in alternating directions?

<details class="answer">
<summary>Junctions</summary>

So that the largest value does not jump between sweeps.

</details>

**7. Cost.** Updating a path length per step?

<details class="answer">
<summary>Three edges</summary>

Constant time: only the edges beside the two swapped places change.

</details>

### A second worked example: keeping a path length current

Four cities must be visited in some order, and the cost of an order is the sum of distances between consecutive cities. Start with `1234` and compute the cost in full. The first swap exchanges the last two cities, giving `1243`. Only two legs changed: the leg into the swapped pair and the leg inside it. The inner leg joins the same two cities as before, so for symmetric distances only the outer legs differ: subtract the distance from 2 to 3 and add the distance from 2 to 4. In general a swap of positions `i` and `i+1` touches the legs from `i-1` to `i` and from `i+1` to `i+2`; at either end of the order one of them does not exist.

Write the update as a small function, then check it against a full recomputation on every step for `n = 6`. The comparison costs a few lines and finds the off-by-one at the ends immediately.

### When the minimal-change property is the answer

Sometimes nothing is evaluated at all: the statement asks for the list itself, with the rule that neighbours differ by one adjacent swap, or by one exchange of members. Then print the order as the generator produces it and test the property with a checker instead of comparing against one sample, because more than one valid order usually exists.

### Change one thing

Require that the last permutation also differs from the first by one swap for the revolving door. Predict. It does for combinations: the list starts at `{1..k}` and ends at `{1..k-1, n}`, one exchange apart.

### Variants and extensions

- **Heap's algorithm** for one arbitrary swap per step.
- **Loopless versions.** They find the next change in a constant number of steps every time, not only on average, by storing where the next change will be.
- **Subsets of fixed size.** The revolving-door order goes from one `k`-subset to the next by one element out and one in.
- **Equal elements.** With repeated letters one can still move by swaps of neighbours in some cases, but not always: for `aabb` no such list of all six words exists.

### What to practise next

- Write out four items by hand for the first eight steps.
- Add an incrementally maintained inversion count.
- Continue with Gray codes.

### Quick recap

- One adjacent swap per step.
- Largest mobile value moves.
- Larger values turn round.
- Update scores locally.
