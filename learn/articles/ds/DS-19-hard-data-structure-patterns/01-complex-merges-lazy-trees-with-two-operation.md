---
id: DS-19.01
title: "Complex merges, and lazy trees with two operations"
level: L8
hard: true
prereqs: [DS-09, DS-10.01]
cues: ["complex merges", "lazy trees with two operations (affine maps)", "range multiply and add", "a*x+b on a range", "sum of squares with range updates", "composition of functions in a segment tree"]
---

> [!story] The price file
> A wholesaler keeps 200,000 prices. Head office sends "multiply shelves `l` to `r` by `a`, then add `b`". Auditors ask for three totals on a range. They want the sum of the prices and the sum of their squares. They also want a weighted total: first price once, second price twice, and so on.
>
> Looping costs 200,000 steps for each of 200,000 messages. That is 4·10^10 steps.

You know the lazy tree from [[DS-09.01]] and the multi-field node from [[DS-10.01]]. This lesson is about designing both halves at once, when the request is new and no template fits.

All totals here are kept modulo 998244353, a common prime in contest statements.

### Design the card before the code

Cormen, Leiserson, Rivest and Stein describe augmenting a tree in four steps. Pick a base structure. Pick the extra fields. Check that the normal operations can keep them true. Then write the new operations. For a segment tree, the third step splits into two questions.

1. **Merge.** Can a parent work out its fields from its two children alone?
2. **Apply.** Can a node work out its new fields from its old fields and the memo alone?

If both answers are yes, you have a lazy tree. If the second is no, you need another idea, such as the beats method of [[DS-17.01]].

Start from the questions. The sum needs `sum`. A new sum after `x → a·x + b` is `a·sum + b·len`, so `len` is needed too.

The sum of squares needs a new field `sq`. Expand one square: `(a·x + b)² = a²x² + 2ab·x + b²`. Add this over all items of the node. The result is `a²·sq + 2ab·sum + b²·len`. It uses `sum`, which you already have.

The weighted total needs one trick. The weight of an item counts from the left end of the **query**, and a node does not know the query. So store weights counted from the start of the array: `wsum` is the total of `index × value`. Then `a·wsum + b·pos` is its new value, where `pos` is the sum of the indices in the node. At the end, subtract `(l − 1) · sum`.

So the card holds `len`, `pos`, `sum`, `sq` and `wsum`. Two of them never change. All five merge by addition.

> [!pause] First sub-idea
> A node covers two items with values 3 and 5. The memo is "double and add 1". Work out the new sum of squares from the fields, not from the items.
>
> <details class="answer">
> <summary>Four, four and one</summary>
>
> `sum = 8`, `sq = 34`, `len = 2`. The new `sq` is `4·34 + 4·8 + 1·2 = 170`. The items become 7 and 11, and 49 + 121 = 170.
>
> </details>

### The picture: a memo pinned on a team leader's desk

> [!picture] Recipe memos
> The org chart of [[DS-09.01]] gets richer memos. A memo is a two-step recipe: scale your figure, then add to it. A leader updates the team totals at once and keeps one memo for the people below.
>
> | In the office | In the tree |
> |---|---|
> | the team's report card | `len`, `pos`, `sum`, `sq`, `wsum` |
> | a memo "scale by a, add b" | the tag `(a, b)` |
> | rewriting the card from the memo | `apply` |
> | a second memo arriving before the first is passed on | composing the tags |
> | writing a parent's card from two cards | `merge` |

**Where the picture breaks.** An office could keep a pile of memos in order. The tree must not, because the pile could grow to `q` memos. Two memos have to fold into one.

### Folding two memos into one

The older memo is `x → a1·x + b1`. The newer one is `x → a2·x + b2`. Doing the older first gives `a2·(a1·x + b1) + b2`. That is `(a2·a1)·x + (a2·b1 + b2)`. So the folded memo is again a scale and an add. This closure is what makes one tag enough.

![Two memos fold into a single memo.](img/01.svg)

The order matters. Multiply-then-add is not add-then-multiply. Code it once, give it a name that says the order, and reuse it everywhere. In this article a memo is called a **booth**, as at a currency exchange. It takes an amount and returns an amount. `then(f, g)` means: go to booth `f` first, then booth `g`.

{{code: DS-19/fn.hpp region=fn}}

This little type appears in all six lessons. It is **associative**: `then(then(f, g), h)` equals `then(f, then(g, h))`. It is not **commutative**, which means swapping `f` and `g` can change the result. It usually has no inverse either, since a booth with `a = 0` forgets its input.

### A second picture: a factory belt

> [!picture] Stations on a belt
> A part passes station after station. Each station stretches it and then adds a fixed length. A whole stretch of belt behaves like one bigger station.
>
> | On the belt | In the tree |
> |---|---|
> | one station | a booth `(a, b)` |
> | the order along the belt | the order of `then` |
> | replacing a section by one machine | a node's combined booth |
> | the part's final length | applying the booth to `x` |

**Where the picture breaks.** A real belt runs one way. In later lessons the path is sometimes walked backwards, and then you need a second combined station for that direction.

> [!pause] Second sub-idea
> A node holds `x → 2x + 1`. A newer memo `x → 3x` arrives. What single memo goes to the children later?
>
> <details class="answer">
> <summary>Triple the old result</summary>
>
> `x → 6x + 3`. The old memo runs first and the new one scales its whole output.
>
> </details>

### The code

The node and its two rules come first.

{{code: DS-19/affine.hpp region=node}}

{{code: DS-19/affine.hpp region=apply}}

{{code: DS-19/affine.hpp region=merge}}

Look at the order inside `apply`. `sq` is updated while `sum` still holds the old value. Then `sum` changes. The last line folds the memo, old first.

The rest is the lazy tree you know. `push` applies the memo to both children and clears it. `update` and `query` push before going down.

### A worked example by hand

The array is 2 5 1 4. Multiply the first two by 3 and add 1. Then double everything. Then add 10 to everything. Then ask about positions 1 and 2.

{{trace: DS-19/01.trace.md}}

Follow the root memo. It holds `2x + 0`, then `2x + 10`: the second whole-array message folded in. The left half still holds its own older memo `3x + 1`. It is applied first, and the root's memo is applied on top of it during the final question.

### Why it works

> [!why] One sentence
> Every node's card is always right for its own items, and its memo records, in order, exactly what the children have not yet been told.

**Claim.** After each operation, a node's card equals the true totals of its segment, ignoring memos waiting at its ancestors. Its tag is the composition, in arrival order, of the messages not yet given to its children.

**Start.** Building makes each leaf from its value, and each parent by addition. All tags change nothing.

**Apply.** The card formulas were derived by adding the new value of each item. So the card stays true. The tag becomes `then(old, new)`, which is the old pending work followed by the new one.

**Push.** Each child receives the parent's pending work. That work is newer than anything in the child's own tag, so composing it after the child's tag keeps arrival order.

**Merge.** All five fields are sums over items, so the parent's fields are the sums of the children's. By induction on the order of operations, the claim always holds.

### What it costs

Each operation visits `O(log n)` nodes, with constant work at each. The memory is `4n` nodes of seven numbers. Products of two numbers below 998244353 stay below 10^18, so 64-bit integers are enough. Never multiply three of them before reducing.

### When the merge is not addition

Suppose each shelf holds a booth, not a price. You may replace one booth. You are asked where an amount `x` ends up after booths `l` to `r`. Here the merge itself is composition.

{{code: DS-19/chain.hpp region=chain}}

The walk from the bottom keeps two partial answers. `left` grows towards the right, and `right` grows towards the left. Joining them in the wrong order gives a wrong answer with no crash.

The general rule: **the merge must be associative, and you must preserve the order**. Commutativity is not needed. That opens up many "complex" nodes: booths, 2×2 matrices (see [[ALG-01]] for matrix powers), bracket counts, or small transfer tables.

### Example problem E1: the loyalty ladder

**Statement.** A shop lists 10^5 rules in order. Rule `i` turns a point balance `x` into `a·x + b` modulo 998244353. Managers edit single rules. Customers ask what a balance becomes after rules `l` to `r`.

**First thought.** Apply the rules one by one. That is 10^5 steps per question.

**Key observation.** A stretch of rules is itself one rule. So a node can store the combined rule of its segment. The question never needs `x` until the very end.

**Solution.** Use `Chain`. `set` recomputes the nodes above one leaf. `get(l, r)` returns one booth, and you apply it to `x`. Both cost `O(log n)`.

**Check on a tiny case.** Rules: add 1, double, add 3. A balance of 5 gives 6, then 12, then 15. The combined rule is `x → 2x + 5`, and `2·5 + 5 = 15`.

### A second example: ask for the square spread

Auditors also want the spread of a range: `len · sq − sum²`. No new tag is needed, because both numbers are already on the card. Combine them after the query. A new question often needs no new field.

### A third example: assignment is a booth

"Set every price in the range to `v`" is the booth `a = 0, b = v`. The same code handles it, with no special case. Compare the two-field tag of [[DS-09.03]], which did this for add and assign only.

### Where the picture breaks

- **Memos are not text.** Two memos fold only because scale-and-add is closed. "Add, then take the maximum with `c`" folds too, but "add, then square" does not.
- **The card is chosen for the questions.** A sum of cubes needs `sq` in its update, so all lower powers must be stored.
- **Modular totals cannot be compared.** Under a modulus you can keep sums, but a maximum would be meaningless.

### Mistakes and misconceptions

Every case below was run against the correct program.

> [!watch] Folding memos in the wrong order
> Prices 1 1. Message one: `x + 1`. Message two: `2x`. The sum of the first item and the second is 8, and the first alone is 4. Writing `then(f, d.tag)` prints 3 for the first item.

> [!watch] Updating sum before the squares
> One price 3, message `2x + 1`, ask the squares. The answer is 49. The wrong program prints 65, because it used the new sum inside the square formula.

> [!watch] Forgetting the cross term
> One price 3, message `x + 1`. The answer is 16. Without `2ab·sum` it prints 10.

> [!watch] Adding b once per node
> Prices 1 1, message `x + 5`, ask the sum. The answer is 12, and `b` without `len` gives 7.

> [!watch] Using the length in the weighted total
> Prices 0 0, add 1 to both. The weighted total is `1·1 + 2·1 = 3`. Writing `b·len` for `wsum` prints 4.

> [!watch] Leaving the memo after push
> Prices 1 1, add 1 to both, ask the first item twice. The answers are 2 and 2. The wrong program prints 2 and then 3, because the memo was delivered again.

> [!watch] Joining the right-hand booths backwards
> Booths `x+1`, `2x`, `x+3`, `2x`. Send 1 through booths 0 to 2. The answer is 7. Building `right` in the wrong order prints 10.

### Check yourself

**1. Fold.** A node holds `x → 3x + 2`. Then `x → 5x + 1` arrives. What is the tag now?

<details class="answer">
<summary>Old inside, new outside</summary>

`x → 15x + 11`, because `5·(3x + 2) + 1 = 15x + 11`.

</details>

**2. Predict.** A node has `len = 3`, `sum = 6`. The message is `x → 0·x + 4`. What is the new sum?

<details class="answer">
<summary>Old values are forgotten</summary>

`0·6 + 4·3 = 12`. All three values become 4, and the old sum no longer matters.

</details>

**3. Design.** You need the sum of `x³` under scale-and-add. Which fields?

<details class="answer">
<summary>Every lower power</summary>

`len`, `sum`, `sq` and the cube sum. The expansion of `(ax + b)³` uses all of them.

</details>

**4. True or false, with a reason.** A segment tree merge must be commutative.

<details class="answer">
<summary>Order is kept</summary>

False. It must be associative. The tree keeps left-to-right order, so composition works.

</details>

**5. Find the bug.** A query returns `merge(right_part, left_part)` for the booth tree.

<details class="answer">
<summary>Read the signature</summary>

The left part must be applied first. Swapping gives the composition in the wrong order.

</details>

**6. What changes if** the message is "add `b`" only?

<details class="answer">
<summary>Fields you can drop</summary>

`a` is always 1. `sq` still needs `2b·sum + b²·len`, so `sum` stays. A tag of one number is enough.

</details>

**7. Explain it back.** Why is `wsum` stored from the start of the array, not from the node's left end?

<details class="answer">
<summary>Merging stays addition</summary>

With fixed indices, a parent adds its children's values. With local weights it would have to shift the right child by the left length, which works but is one more step.

</details>

### Change one thing

Replace `wsum` by a count of pairs: ask for the sum of `x_i · x_j` over all pairs `i < j` in a range. No new field is needed. That total is `(sum² − sq) / 2`, using a modular inverse of 2 ([[NT-02]] has inverses).

### Variants and extensions

- **Matrix tags.** If each item is a short vector, a memo is a matrix. Composition is matrix product, so the order rule is the same.
- **Maximum under add.** Keep the maximum and an add tag. Under scale by a negative number, the maximum becomes the minimum, so keep both.
- **Tags that fail.** "Replace each value by its remainder" has no card formula. That is the next lesson.

### Book shelf for this lesson

| Book | Where | What to read |
|---|---|---|
| CLRS | [[book:CLRS:640\|§17.2]] | How to augment a structure, step by step |
