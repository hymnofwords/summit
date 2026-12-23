---
id: DS-09.07
title: "Using the AtCoder Library lazy_segtree"
level: L5
hard: false
prereqs: [DS-09.06]
cues: ["ACL lazy segment tree", "atcoder lazysegtree header", "max_right on a lazy tree", "half open range library", "lazy_segtree template arguments"]
---

> [!story] The clock is running
> A contest has thirty minutes left. The problem is range add with range sum, and you have written the tree many times. A typo in `push` would cost a quarter of an hour. AtCoder contests ship a library with a tested lazy segment tree inside. You give it the same seven pieces as in [[DS-09.06]], and it does the walking.
>
> The library has its own habits: half-open ranges, a particular composition order and a few names that differ from yours. Learn them once, before the clock matters.

### The picture: renting a car

> [!picture] A rental car with its controls in other places
> You know how to drive. The rental has the same pedals and wheel, but the gear stick is on the other side and the fuel cap opens from a button. Before leaving, you find each control.
>
> | In the car | In the library |
> |---|---|
> | Your driving skill | the lazy tree idea |
> | The new dashboard | the class `atcoder::lazy_segtree` |
> | Pedals | `apply`, `prod` |
> | The fuel button | the template argument list |
> | Road signs in a new unit | half-open ranges [l, r) |

**Where the picture breaks.** A car may behave a little differently when you turn the wheel. The library behaves exactly as documented, and only its interface differs from the class you wrote.

### Where the library lives

ACL is open source under the CC0 licence, on GitHub at `atcoder/ac-library`. AtCoder's judge has it available. On other judges you may need to paste the code into your submission. The library ships an expander script for that purpose. Check the rules of each contest before using outside code.

The examples here use a single file, `acl_lazy.hpp`, which is the official `lazysegtree.hpp` and its small bit helper joined together. It is the official code, not a rewrite. In your own contest code you would write `#include <atcoder/lazysegtree>` and have the compiler find the library.

### The template arguments

```text
atcoder::lazy_segtree<S, op, e, F, mapping, composition, id>
```

| Argument | Meaning | Signature |
|---|---|---|
| S | summary type | a type |
| op | combine two summaries | `S op(S a, S b)` |
| e | neutral summary | `S e()` |
| F | tag type | a type |
| mapping | apply a tag to a summary | `S mapping(F f, S x)` |
| composition | stack two tags: f after g | `F composition(F f, F g)` |
| id | the tag that does nothing | `F id()` |

`composition(f, g)` means f(g(x)): g first, then f. That is the order in [[DS-09.03]] and [[DS-09.06]].

### The methods

| Method | Meaning |
|---|---|
| `lazy_segtree(n)` or `(vector)` | n copies of `e()`, or the given leaves |
| `set(p, x)`, `get(p)` | replace or read one element |
| `prod(l, r)` | combined summary of [l, r), `e()` if l = r |
| `all_prod()` | summary of everything |
| `apply(p, f)`, `apply(l, r, f)` | apply a tag to one element or to [l, r) |
| `max_right(l, g)` | furthest r with g(prod(l, r)) true |
| `min_left(r, g)` | smallest l with g(prod(l, r)) true |

All these cost O(log n), except `all_prod`, which is O(1).

### Half-open ranges

The library counts l in and r out. Desks 2 to 6 are `prod(2, 7)`. The number of elements is r − l, so an empty range is l = r, and it returns `e()`.

![Desks 2 to 6 in the inclusive style are the half-open call prod(2, 7).](img/07.svg)

### A complete instance

Range add with range sum needs the length in S, exactly as before.

{{code: DS-09/acl_demo.hpp region=acl}}

`Block` is the summary, and `long long` is the tag. Note the function-pointer-like template arguments: the functions are passed by name, so they must be ordinary functions or constant lambdas, declared before the `using` line.

The trace runs it on the eight desks.

{{trace: DS-09/07.trace.md}}

The first `prod(2, 7)` is 25, the same number that [[DS-09.01]] would get by adding desks 2 to 6. After adding 5 to each of five desks, it becomes 50. `prod(4, 4)` is 0 because the range is empty.

### Searching: max_right and min_left

`max_right(l, g)` finds the longest stretch starting at l for which a yes/no test stays true. The test is applied to the combined summary. It must be true for `e()`, and it should flip from true to false only once as the stretch grows. In the trace, the call with "sum at most 30" from 0 returns 3, because desks 0, 1 and 2 total 4 + 7 + 7 = 18 and adding desk 3 (14) gives 32, which is too big.

`min_left(r, g)` works leftwards from r. With "sum at most 20" from 8, it returns 6: desks 6 and 7 total 13 + 3 = 16, while adding desk 5 gives 22.

> [!pause] Recap: max_right returns a half-open right end
> What does it mean that it returns 3?

<details class="answer">
<summary>Answer</summary>

Desks 0, 1 and 2 satisfy the test, and including desk 3 does not.

</details>

### Example problem E1 · The snack budget

A school cafeteria plans n days. Each day has a cost, all non-negative. A new supplier changes prices: "add v to every day from a to b", with v non-negative. After each change the bursar asks: "starting on day s, how many days can we fund with budget B?"

**Restate.** Find the largest r with cost sum on [s, r) at most B. The answer is r − s.

**Tool.** Range add and range sum, then `max_right(s, sum <= B)`. The sum is monotone because costs never go negative, so the test flips once.

**Sketch.** Keep the `AclSumTree`. For each change call `apply(a, b + 1, v)`. For each question call `max_right(s, g)` with a lambda capturing B, and print the result minus s.

**Check.** Costs 4, 7, 2, 9. From day 1 with budget 10, days 1 and 2 cost 9 and day 3 would give 18. `max_right` returns 3, so the answer is 2 days.

If prices could drop below zero, the sum would not be monotone, and `max_right` would no longer give the longest affordable stretch. Then you would need a tree that stores prefix minima or maxima.

### Example problem E2 · The same budget, as a function

The counting step from E1 can be written once and reused.

{{code: DS-09/acl_demo.hpp region=afford}}

The tree is passed by plain reference because `max_right` is not a read-only call. As it descends, it pushes waiting tags. Values do not change, but the stored notes move.

**Hand walk.** Costs are 4, 7, 2, 9. Ask from day 0 with budget 13. The prefixes are 4, 11, 13 and 22, so three days fit and the fourth does not. The function returns 3. From day 3 with budget 8, the single cost 9 is already too large, so it returns 0. A budget of 0 returns 0 unless the first days cost nothing.

**Why monotone matters here.** Each extra day adds a non-negative cost, so the test can only change from true to false once. The library relies on that to skip whole blocks: if a block's sum fits in the remaining budget, the whole block is taken without looking inside.

### Common traps with the library

- Passing inclusive ranges. Add 1 to r.
- Writing `composition(old, new)`. The first argument is the newer tag.
- Declaring `e()` or `id()` after the `using` line. They must be visible first.
- Using a predicate for `max_right` that is false for `e()`. The documented rule requires it to be true.

### Why the library's answers match your own tree

The library stores the same summaries and tags in an array of size a power of two, and it pushes along the path to the ends of a range before using them. That is a bottom-up walk instead of your top-down one. The invariant is identical: a node's summary is correct, and its tag is owed to its children. Given the same laws on `op`, `mapping` and `composition`, both trees return the same answers. The stress test for this lesson compares the library with a plain loop on random operations.

### When to write your own instead

Write your own when the structure needs something the library does not offer. Examples are a special walk that needs node bounds, dynamically allocated nodes, or persistence. For plain range updates with a monoid, the library saves time and avoids typos.

### A second complete instance: flipping bits, counting inversions

A row of zeros and ones. Operations: flip all bits from l to r, or report how many pairs in a stretch have a 1 before a 0. What must S hold?

Joining two blocks creates new pairs: each 1 on the left with each 0 on the right. So S needs three numbers: zeros, ones and pairs.

- `op(a, b)`: zeros and ones are added, and pairs are `a.pairs + b.pairs + a.ones * b.zeros`.
- `e()`: three zeros. It must change nothing, and it does.
- F is `bool`: flip or not. `id()` is `false`.
- `mapping(f, s)`: if f is true, swap zeros and ones. And the pairs? Every pair of unequal bits is either "1 before 0" or "0 before 1". There are `zeros * ones` of them, and flipping exchanges the two kinds. So the new number is `zeros * ones − pairs`.
- `composition(f, g)`: `f != g`, because two flips cancel.

**By hand.** The row is 0 1 0 0 1. The 1 at the second place stands before two zeros, so 2 pairs. Flip places 2 to 4. That block, 1 0 0, has 2 zeros, 1 one and 2 pairs. Afterwards it is 0 1 1 with `2 · 1 − 2 = 0` pairs. ✓ The row is now 0 0 1 1 1, without any pair.

The order of work never changes: first find out what joining needs, then what the operation does to that summary. If the second step gets stuck, S lacks a number. Here `pairs` alone could not be updated. The product needs the two counts.

### Assigning in place of adding

For "set everything from l to r to v" the tag must also be able to say "nothing to do". A value that can never occur serves as `id()`, for example −1 for prices. Then `composition(newer, older)` is `newer` unless that is −1, in which case it is `older`. If every number can occur, use a pair of a flag and a value.

### Where the picture breaks

A rental car analogy suggests only cosmetic differences. But `mapping` gets no node bounds, so any length must live in S. A hand-written tree with `lo` and `hi` in hand may have skipped that, and porting it breaks silently.

> [!booknote] In the books
> Neither of Laaksonen's books uses ACL. Its interface comes from the official documentation. Compare its `prod(l, r)` with the books' inclusive [a, b] when moving code.

### Mistakes and misconceptions

> [!watch] Giving the last index to `prod`
> `prod(2, 5)` covers 2, 3 and 4. If the task says "from 2 to 5", the last element is missing, and all answers are slightly too small. Call `prod(l, r + 1)`.

> [!watch] Leaving `len` at 0 in leaves
> A leaf built as {x, 0} makes every add do nothing to sums. Every leaf needs len 1.

> [!watch] Making leaves with `S(n)`
> The constructor with n fills `e()`, which has len 0. Pass a vector of real leaves.

> [!watch] A condition that can become true again
> `max_right` goes on as long as the condition holds. With the costs 5, -4 and the budget 3 it stops before the first day, although two days together cost only 1. The search is right only if the sum cannot fall, that is, without negative costs.

> [!watch] A neutral element that is not neutral
> For the minimum, `e()` must not change anything: `min(e(), x) = x`. With `e() = 0` every range with a gap gives 0. Take a value above all possible ones, but not so large that an addition overflows.

> [!watch] Confusing the two forms of `apply`
> `apply(3, f)` changes only element 3. `apply(3, 7, f)` changes 3 to 6. If you mean a range and leave out an argument, the program compiles, and nearly all elements keep their old value.

> [!watch] Expecting the library on every judge
> `#include <atcoder/lazysegtree>` is known on AtCoder. On other sites it is a compile error in the middle of a contest. Keep a copy of the source that you can paste in, and test it once beforehand.

### Check yourself

Which call covers desks 0 to 7 of an 8-desk tree?

<details class="answer">
<summary>Half-open</summary>

`prod(0, 8)` or `all_prod()`. The range is half open: the right end 8 is the first desk that does **not** belong to it.

</details>

What does `composition(f, g)` do first?

<details class="answer">
<summary>Order</summary>

First `g`, then `f`, as in `f(g(x))`.

</details>

Why must a leaf have length 1?

<details class="answer">
<summary>Mapping</summary>

The sum rule adds tag × len, so a zero length ignores every add.

</details>

What must g(e()) return for `max_right`?

<details class="answer">
<summary>Empty stretch</summary>

True, since an empty stretch must be acceptable.

</details>

`prod(5, 5)` returns what?

<details class="answer">
<summary>Empty range</summary>

`e()`: the range is empty.

</details>

In the trace, why does `max_right(0, sum <= 30)` return 3 and not 4?

<details class="answer">
<summary>Add the next desk</summary>

Desks 0..2 sum to 18; desk 3 is 14 after the update, giving 32 > 30.

</details>

Can `mapping` read the node's bounds?

<details class="answer">
<summary>No</summary>

Only the tag and summary arrive, so put the length into S.

</details>

**Change one thing.** In `make_tree`, build the leaves with length 0. Predict what `prod(2, 7)` returns after `apply(2, 7, 5)`, then run it.

### Variants

**Lambdas instead of functions.** The library accepts stateless lambdas as template arguments from C++20. Plain functions are easier to read.

**Range affine.** A tag `{b, c}` with mapping `b·sum + c·len` supports multiply and add together. The composition is `{f.b·g.b, f.b·g.c + f.c}`.

### Quick recap

Seven template arguments, half-open ranges, and composition with the newer tag first. The library walks the tree; your laws do the thinking.
