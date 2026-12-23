---
id: CPX-02.01
title: "Aggregate analysis"
level: L4
hard: false
prereqs: [CPX-01]
cues: ["amortised analysis", "aggregate method", "total work over all operations", "one operation can be slow", "pop many at once", "binary counter flips", "each element pushed once", "bound the whole sequence"]
---

> [!story] The kitchen sink
> A café washes plates only when the sink is full. Most customers cost the kitchen nothing: a plate goes in the sink. Now and then one unlucky customer triggers a wash of forty plates. Someone timing that one customer says service is slow. Someone timing the whole day says each customer cost about one plate of washing.
>
> Both are right about what they measured. A program with one expensive step and many cheap ones is in the same position. The useful number is usually the second: what the whole day costs.

In [[CPX-01]] you multiplied the worst cost of one step by the number of steps. That is always a safe upper bound and often a very poor one. **Amortised analysis** bounds the total cost of a whole sequence of operations, and then, if you like, shares it out per operation. This section uses the simplest way to do it: add up the total directly.

### The picture: the plates in the sink

> [!picture] Count plates, not washes
> You do not ask how long the worst wash took. You ask how many times any plate was washed. A plate can only be washed after it was used, and it is washed once per use.
>
> | In the café | In the program |
> |---|---|
> | a plate put in the sink | a push |
> | a big wash | one call that pops many |
> | each plate washed once per use | each element popped at most once per push |
> | the day's total work | the cost of the whole sequence |
> | work per customer | the amortised cost |

![Bars showing how often each bit of a counter flips over eight increments: 8, 4, 2 and 1.](img/flips.svg)

### The idea in plain words

**Change the question from "how slow can one call be?" to "how often can this line run at all?"** Find the thing that each unit of work consumes. If a loop body removes an element, it cannot run more often than elements were added. The inner loop may be long on one call and empty on many others; the total is what you pay for.

### A tiny example by hand

A binary counter starts at `0000`. Each increment turns the trailing ones into zeros, then turns one zero into a one. Count every flipped bit.

> [!pause] Before the table: predict
> The worst single increment in the first eight flips four bits. If every increment cost that much, eight would cost 32. Guess the real total.

{{trace: CPX-02/counter.trace.md}}

The total is 15, less than half the pessimistic 32. The expensive increments are rare: the step that flips four bits happens once in eight.

### The precise version

**Aggregate method.** Find an upper bound `T(n)` on the total cost of any sequence of `n` operations. The **amortised cost** per operation is `T(n) / n`.

**Binary counter.** Over `n` increments, bit `j` flips `floor(n / 2^j)` times, so the total is `n + floor(n/2) + floor(n/4) + ... < 2n`. Amortised cost: less than 2 flips per increment, even though one increment may flip `log2(n)` bits.

{{code: CPX-02/counter.teach.cpp region=solve}}

Rules to remember:

1. **The bound covers every sequence,** not a typical one. No randomness is assumed.
2. **The structure must start empty** (or you must add the starting contents to the budget).
3. **Count a consumable:** elements added, bits set, characters read.
4. **Amortised cost is an accounting statement.** It does not promise that any single call is fast.

### Why it works

**In one breath.** Add the work column by column instead of row by row.

**Proof for the counter.** The work of all increments is the number of (step, bit) pairs where that bit flips. Summed by step, each row is different. Summed by bit, it is regular: bit 0 flips on every step, bit 1 on every second step, bit `j` on every `2^j`-th step. So the total is `sum over j of floor(n / 2^j)`. Each term is at most `n / 2^j`, and `1 + 1/2 + 1/4 + ... < 2`. Hence the total is below `2n`.

**Check on the tiny example.** For `n = 8`: `8 + 4 + 2 + 1 = 15 < 16`. ✓

**The exact total** is `2n - (number of ones in n)`. For `n = 8`, `16 - 1 = 15`. The difference from `2n` is the number of ones still standing in the counter, a fact the next section explains with coins.

### What it costs

The analysis costs nothing at run time; it is a proof about the program. For the counter, `n` increments take `O(n)` total. The contest version replaces the simulation with the formula, which takes `O(log n)`.

{{code: CPX-02/counter.contest.cpp region=snippet}}

### Example problem E1: the odometer

> **Problem.** A binary odometer starts at zero and is advanced `n` times. Report the total number of bit flips and how many ones it shows at the end.
>
> Limits: `0 ≤ n ≤ 10^18`.
>
> Example: `8` gives `15 1`. `7` gives `11 3`.

**Plan.** The flips are the column sum `floor(n / 2^j)`; the ones are the set bits of `n`.

**Testing.** Both programs were compared with a third that adds `popcount(i XOR (i-1))` for every `i`, the number of bits that change at step `i`.

### A second example: popping many at once

A stack supports `push(x)` and `popMany(k)`, which removes up to `k` items. One `popMany` can take `O(n)` time, so the naive bound for `n` operations is `O(n^2)`.

Count the pops instead. Every popped item was pushed earlier, and it is popped once. With at most `n` pushes there are at most `n` pops in the whole run, however they are grouped. The total is `O(n)`, so the amortised cost per operation is `O(1)`.

```text
operations:  push push push popMany(2) push popMany(5)
cost:          1    1    1       2       1       2      total 8
```

The last `popMany(5)` asks for five items and finds two. Its cost is what it removes, not what it asks.

The same sentence, "each element is removed at most once", settles a long list of loops that look quadratic: the monotonic stack, the sliding window, breadth-first search (each vertex leaves the queue once, each edge is looked at once from each end), and merging small sets into big ones.

**Harmonic sums are aggregate analysis too.** The loop `for d in 1..n: for m = d, 2d, ... <= n` has an inner loop of length `n/d`. The worst inner loop is `n`, giving the useless bound `n^2`. Adding the real lengths gives `n (1 + 1/2 + ... + 1/n)`, about `n ln n`.

### Where the picture breaks

> [!picture] Where counting plates stops helping
> The sink story assumes each plate is washed once per use.
>
> | The picture says | What to remember |
> |---|---|
> | an item is removed once | if items go back in, such as reinsertion into a queue, count the reinsertions too |
> | the day starts with an empty sink | a structure that starts full adds its size to the total |
> | only the total matters | a real-time system cares about the single slow call |
> | work is attached to items | a loop that scans without consuming anything needs another argument |

**A counter that also decrements** shows the second trap. Starting at `0111`, alternating increment and decrement flips four bits every single time. The sum of bit flips is no longer bounded by `2n`, because the column argument relied on the counter only going up.

### Mistakes and misconceptions

> [!watch] Multiplying worst case by count
> "`popMany` is `O(n)` and there are `n` calls, so `O(n^2)`." The bound is true and useless: the calls cannot all be worst cases at once.

> [!watch] Charging for what is requested
> `popMany(10^9)` on a stack of two costs two, not a billion. The loop must stop when the stack is empty, or the analysis does not hold.

> [!watch] Calling it average case
> "On average `O(1)`" sounds as if a bad input could be slower. But no luck is involved here. Even the worst sequence of `n` operations costs `O(n)` in total. An average case speaks about random inputs, for example in quicksort. Write "amortised", and name the total cost of the sequence.

> [!watch] Forgetting the starting contents
> A stack already holds a million items. One call of "remove all" costs a million steps, though only one operation was made. The proof counted the items that were added before, and here nobody paid for them. The bound holds from an empty start. Otherwise add the starting size once.

> [!watch] Using it where items return
> In a shortest-path queue that re-adds a vertex when its distance improves, a vertex can leave many times. The "once per element" argument fails.

> [!watch] Resetting inside a loop
> The inner pointer `j` only moves forwards, so all its steps together are at most `n`. If `j = 0` stands inside the outer loop, it begins again every time. For `n = 10^5` that is up to `10^10` steps in place of `2·10^5`. Set it once, before the loop.

> [!watch] Dividing by the wrong number
> A thousand pushes and then one `popMany(1000)` cost 2,000 in total. If you divide by the number of `popMany` calls, one of them costs 2,000, and you think the structure is slow. Divide by **all** 1,001 operations: about 2 each. The cheap calls belong to the average, since they made the expensive one possible.

### Check yourself

**1. Predict.** How many flips do 16 increments make from zero?

<details class="answer">
<summary>Add by bit</summary>

`16 + 8 + 4 + 2 + 1 = 31 = 2 x 16 - 1`.

</details>

**2. True or false.** If every operation is amortised `O(1)`, then each operation takes `O(1)`.

<details class="answer">
<summary>Look at the counter</summary>

False. One increment can flip `log2(n)` bits. Only totals are bounded.

</details>

**3. Find the flaw.** "The outer loop runs `n` times, the inner `while` pops from a stack, so the code is `O(n^2)`."

<details class="answer">
<summary>Count pops</summary>

Pops cannot exceed pushes, and there are `n` pushes, so all inner iterations together are at most `n`.

</details>

**4. What changes if...** `popMany` were replaced by `pushMany(k)` with arbitrary `k`?

<details class="answer">
<summary>Is the work still paid for?</summary>

A single call can add a billion items, so the total is not `O(number of operations)`. It is `O(total items pushed)`.

</details>

**5. Compute by hand.** The cost of `push, push, popMany(9), push, popMany(1)`.

<details class="answer">
<summary>Count real removals</summary>

6. The pushes cost 1 each, three in total. `popMany(9)` finds only 2 elements, and `popMany(1)` removes 1.

</details>

**6. Explain it back.** Why does adding by bit instead of by step help?

<details class="answer">
<summary>Which view is regular?</summary>

Each bit flips on a fixed schedule, so its count is a single division. Steps have no such simple formula.

</details>

### A third example: charging a growing list

A program keeps the active segments on a sorted list. Each new segment removes all older segments that it covers, then inserts itself. One insertion may remove thousands, and another none. How long do `n` insertions take?

Count removals. A segment is inserted once and removed at most once, so there are at most `n` removals in total. Each removal and insertion costs `O(log n)` in a balanced tree, giving `O(n log n)` for the whole run. The same argument powers the interval set used in many "paint the line" problems.

### How to find the consumable

When a loop worries you, ask these questions in order.

1. What does one turn of the inner loop **destroy or use up**?
2. How many of those can ever be **created**?
3. Can one be used up twice, or created again for free?

If the third answer is no, the total number of inner turns is at most the number created.

| loop | consumable | created at most |
|:---|:---|:---|
| popping while the stack top is smaller | a stack entry | once per input element |
| shrinking a window from the left | a position leaving the window | once per position |
| queue loop of breadth-first search | a vertex entering the queue | once per vertex |
| merging smaller set into larger | an element moving | `log2(n)` times each |

The last row is different: an element can move more than once, but each move puts it in a set at least twice as big. So the count per element is logarithmic, and the total is `O(n log n)`.

### Change one thing

Let increment cost be measured as `j` time units for flipping bit `j`, not 1. Predict the total. Bit `j` flips `n / 2^j` times at cost `j`, so the total is `n * sum j / 2^j`, which is at most `2n`. The counter stays linear. If flipping bit `j` cost `2^j` units, each bit would cost `n`, and the total would be `n log n`.

### Variants and extensions

- **Base-**`k` **counters** flip fewer than `n * k/(k-1)` digits.
- **The accounting and potential methods** give the same bounds with different bookkeeping, next section.
- **Smaller-to-larger merging** is an aggregate bound of `O(n log n)`.
- **Harmonic loops** are the same idea applied to two nested `for` loops.

### What to practise next

- Trace a stack with `popMany` and write the cost under each operation.
- Find the consumable in your last breadth-first search.
- Continue with coins and potential.

### Quick recap

- Bound the total, then divide.
- Count what each unit of work consumes.
- Binary counter: fewer than `2n` flips.
- Amortised is not average, and not a per-call promise.
