---
id: CPX-01.07
title: "Formal definitions"
level: L3
hard: false
prereqs: [CPX-01.01, CPX-01.02]
cues: ["formal definition", "Big-O definition", "Omega", "Theta", "little-o", "witness c and n0", "upper bound", "lower bound", "tight bound", "amortised analysis", "binary counter", "doubling array", "recurrence", "log of n factorial", "comparison sort lower bound", "worst case versus average case"]
---

### What "O(n²)" actually claims

In [[CPX-01.01]] you used `O(n²)` as a label for "the steps grow like `n²`". That is enough for 95 percent of contest work. But sooner or later you meet a sentence that the label cannot settle:

- "Is `3n² + 5n + 7` in `O(n²)`?" (Yes, and you can *prove* it in three lines.)
- "Is an `O(n)` method also `O(n²)`?" (Yes. That is why people say `Θ` when they mean *exactly*.)
- "Each `push_back` is `O(1)`, but sometimes it copies the whole vector. How can both be true?" (Amortised cost.)
- "Merge sort does about `n log n` steps. How do you get that from `T(n) = 2T(n/2) + n`?" (A recurrence.)
- "Can any comparison sort beat `n log n`?" (No. A lower bound.)

This section gives the exact definitions, a way to prove them, and four tools built on them: amortised counting, recurrences, `log(n!)`, and the sorting lower bound. You will not need them in every contest, but you will need them when you must *explain* why a method is fast, and in problems whose editorial says "by an amortised argument".

> [!picture]
> **Everyday picture: a runner and a fence that starts at a line.** A runner follows a path. A fence runs alongside it, and you may stretch the fence by a fixed factor `c`. The claim "the runner is `O(fence)`" means: from some starting line `n₀` onwards, the runner never gets taller than the stretched fence. Before the line, anything may happen. After it, the runner stays below.
>
> | In the picture | In the definition |
> |---|---|
> | The runner | the running time `f(n)` |
> | The fence | the simple shape `g(n)`, such as `n²` |
> | Stretching the fence | multiplying by a constant `c` |
> | The starting line | the threshold `n₀` |
> | "Stays below from the line on" | `f(n) ≤ c · g(n)` for all `n ≥ n₀` |
> | A fence below the runner | the lower-bound case `Ω` |
> | Fence above and below | the tight case `Θ` |

![A runner curve that is above the fence for small n, crosses it at n zero, and stays below the stretched fence afterwards](img/fence.svg)

### The idea in plain words

Three words give the whole family:

- `O` (big-O): an *upper* bound. "Grows no faster than."
- `Ω` (big-omega): a *lower* bound. "Grows at least as fast as."
- `Θ` (big-theta): *both*. "Grows exactly like, up to constants."

There are also the strict versions `o` ("grows strictly slower") and `ω` ("strictly faster"), which are rarer. Think of the order signs on numbers: `O` is `≤`, `Ω` is `≥`, `Θ` is `=`, `o` is `<`, `ω` is `>`, but with constants and small `n` ignored.

### The precise version

Let `f(n)` and `g(n)` be positive functions of the input size `n`.

- `f(n) = O(g(n))` means: there are constants `c > 0` and `n₀` such that `f(n) ≤ c · g(n)` for every `n ≥ n₀`.
- `f(n) = Ω(g(n))` means: there are constants `c > 0` and `n₀` such that `f(n) ≥ c · g(n)` for every `n ≥ n₀`.
- `f(n) = Θ(g(n))` means: both hold, possibly with different constants. Equivalently, there are `c₁, c₂ > 0` and `n₀` with `c₁ g(n) ≤ f(n) ≤ c₂ g(n)` for all `n ≥ n₀`.
- `f(n) = o(g(n))` means: for *every* `c > 0` there is an `n₀` after which `f(n) < c · g(n)`. The ratio `f/g` goes to 0.
- `f(n) = ω(g(n))` is the opposite: the ratio `f/g` goes to infinity.

The equals sign is a habit, not an equation. `f = O(g)` says "`f` belongs to the family of functions bounded by `g`". Nobody writes `O(g) = f`.

The pair `(c, n₀)` is called a **witness**. To prove a claim you *show* a witness. To disprove it you show that none can exist.

### Example problem E1 · Prove `3n² + 5n + 7 = O(n²)`

*Problem.* Show that the running time `f(n) = 3n² + 5n + 7` is `O(n²)`, and find out how large `n₀` must be for the constant `c = 4`.

*Step 1: pick the fence.* `g(n) = n²`. The functions are:

{{code: CPX-01/snippets.cpp region=witness}}

*Step 2: try a constant.* We need `3n² + 5n + 7 ≤ c n²`. Try `c = 4`. Then we need `5n + 7 ≤ n²`, which says `n² - 5n - 7 ≥ 0`. This is false for small `n` and true for large `n`, and the crossing point sits at `n = (5 + √53) / 2 ≈ 6.1`. So `n₀ = 7` should work.

*Step 3: check numerically.* The table below tests every `n` from 1 to 10 and then some big ones:

{{trace: CPX-01/witness.trace.md}}

At `n = 6`, `f = 145` is barely above `144`: the runner is still outside the fence. At `n = 7`, `f = 189` is below `196`, and it stays below. The witness is `(c, n₀) = (4, 7)`.

*Step 4: prove it for all `n`.* For `n ≥ 7` we have `5n ≤ (5/7) n²` and `7 ≤ (1/7) n²`. So `5n + 7 ≤ (6/7) n² ≤ n²`, and `f(n) ≤ 3n² + n² = 4n²`. This holds for every `n ≥ 7`, which is exactly what the definition asks. A table can only check finitely many `n`. The proof covers all of them.

*Step 5: other witnesses.* The pair is not unique. With `c = 15` you may take `n₀ = 1`, because `5n ≤ 5n²` and `7 ≤ 7n²` for `n ≥ 1`, so `f(n) ≤ 15n²` from the start. A larger constant buys a smaller threshold.

*Step 6: lower bound.* Also `f(n) ≥ 3n²` for all `n ≥ 1`, so `f = Ω(n²)`. Together, `f = Θ(n²)`.

### Example 2 · Why an `O(n)` method is also `O(n²)`

By the definition, if `f(n) ≤ c n` for `n ≥ n₀`, then also `f(n) ≤ c n²` for the same `n`, since `n ≤ n²`. So every linear method is `O(n²)`, and `O(n³)`, and `O(2ⁿ)`. The statement is true but weak. It is why careful writing uses `Θ` when it means *exactly*, and why "this method is `O(n²)`" says only that it is no worse.

In contests, people write `O` and mean `Θ` almost every time. Be aware of the difference, because a *lower* bound statement such as "any correct method needs at least `n` steps" is an `Ω` claim, and mixing the two causes mistakes.

### Example 3 · `log(n!)` is `Θ(n log n)`

A method that tries every ordering of `n` items has `n!` orderings. A sorting lower bound (below) will need `log₂(n!)`. How big is that?

*Upper bound.* `n! = n · (n-1) ⋯ 1 ≤ nⁿ`. So `log₂(n!) ≤ n log₂ n`.

*Lower bound.* The top half of the product has `n/2` factors, each at least `n/2`. So `n! ≥ (n/2)^(n/2)`, and `log₂(n!) ≥ (n/2) log₂(n/2)`.

Both bounds are `Θ(n log n)`, so `log₂(n!) = Θ(n log n)`. The table checks the sandwich:

{{trace: CPX-01/logfact.trace.md}}

For every `n`, `log₂(n!)` lies between the two columns. For `n = 1024` it is 8,769, between 4,608 and 10,240. The exact value is close to the upper column (this is Stirling's formula: `log₂ n! ≈ n log₂ n − 1.44 n`).

### Example 4 · Amortised cost: the binary counter

A *counter* stores a number in binary. Adding one flips a trailing run of ones to zeros and one zero to a one. Adding one to `0111` makes `1000` and flips four bits. Adding one to `1000` flips one. So one increment may cost `O(log n)` flips. Do `n` increments cost `O(n log n)`?

They cost far less. Here are the first sixteen:

{{trace: CPX-01/counter.trace.md}}

The "flips so far" column never exceeds `2 ×` the number of increments. The expensive steps (4 flips at step 8, 5 at step 16) are rare, and each pays for itself with many cheap steps. The code that counts them:

{{code: CPX-01/snippets.cpp region=binary-counter}}

*Proof by counting each bit.* The lowest bit flips on every increment: `n` flips. The next bit flips every second increment: `n/2`. The next flips every fourth: `n/4`. The total is `n + n/2 + n/4 + … < 2n`. So `n` increments cost at most `2n` flips, which is `O(1)` *per increment on average*, even though a single increment may cost `log n`. This averaging over a *sequence* of operations is called **amortised analysis**. It is not a probability: it is a guarantee for the worst possible sequence.

*The same pattern in a vector.* For this calculation, suppose a full vector doubles its capacity and copies the elements. C++ guarantees amortised constant time for appending one element, while the growth factor can vary. One `push_back` can cost `n`. But the copies happen only at sizes `1, 2, 4, 8, …`:

{{code: CPX-01/snippets.cpp region=doubling-moves}}

For 10 pushes the copies total `1 + 2 + 4 + 8 = 15`. For 1000 pushes they total `1023`, which is below `2n`. Over `n` pushes the copy cost is `O(n)`, so a `push_back` is `O(1)` *amortised*. If the capacity grew by a *fixed* amount instead (say 100 cells), the total would be quadratic. Doubling is what makes it work.

### Example 5 · A recurrence: merge sort

Merge sort splits `n` items into two halves, sorts each, and merges them in `n` steps. If `T(n)` is the cost, then

`T(n) = 2 T(n/2) + n`, with `T(1) = 0`.

*Unrolling.* The top level costs `n`. The next level has two problems of size `n/2`, each costing `n/2` to merge, so `n` again. The next has four of size `n/4`, again `n` in total. Each level costs `n`, and there are `log₂ n` levels before the size reaches 1. So `T(n) = n log₂ n`.

The recurrence in code:

{{code: CPX-01/snippets.cpp region=merge-recurrence}}

Its values at powers of two:

{{trace: CPX-01/recurrence.trace.md}}

The two columns agree for every power of two. For other `n` the code splits into `⌊n/2⌋` and `⌈n/2⌉` and the value stays within a few steps of `n log₂ n` (9,976 against 9,966 for `n = 1000`).

The general case is the **master theorem**. For `T(n) = a T(n/b) + n^d`, compare the number of subproblems `a` with `b^d`:

- if `a < b^d`, the top level dominates and `T = Θ(n^d)`;
- if `a = b^d`, every level costs the same and `T = Θ(n^d log n)`;
- if `a > b^d`, the bottom level dominates and `T = Θ(n^(log_b a))`.

Merge sort has `a = 2`, `b = 2`, `d = 1`, so `a = b^d` and `T = Θ(n log n)`. Binary search has `a = 1`, `b = 2`, `d = 0`, so again `a = b^d` and `T = Θ(log n)`.

### Example 6 · Why no comparison sort beats `n log n`

A sort that only *compares* two items at a time can be pictured as a decision tree. Each comparison has two outcomes, so after `k` comparisons the tree has at most `2ᵏ` leaves. Every one of the `n!` possible orderings of the input must reach a different leaf, or two inputs would get the same permutation and one would be wrong. So `2ᵏ ≥ n!`, which gives `k ≥ log₂(n!)`.

By Example 3, `log₂(n!) = Θ(n log n)`. So *every* comparison sort needs `Ω(n log n)` comparisons in the worst case. Merge sort and heap sort match this bound, so `Θ(n log n)` is the exact cost of sorting by comparisons. The bound does not forbid faster sorts that do more than compare: counting sort uses the values themselves as array indices, and runs in `O(n + k)`.

> [!why]
> **Why constants and small cases are thrown away.** The definition ignores the constant `c` and every `n < n₀` for a reason. Machines differ: a step on one machine takes twice as long as on another, so a statement that depends on the constant cannot be true across machines. The *shape* of growth is the same everywhere, and the shape is what decides the winner as `n` grows. But the cost of this choice is real. `n₀` can be huge, and `c` can be 1000. A method with a running time of `1000 n` is `O(n)` and loses to `n²` for every `n` below 1000. That is why this topic has the whole of [[CPX-01.06]] about constants: Big-O tells you who wins *eventually*, and the constant tells you how long "eventually" takes.

### What it costs

Proofs with witnesses are cheap for the sums you meet in contests: bound each term by the biggest, or split the sum in two halves, as in `log(n!)`. The expensive part is knowing *which* kind of claim you need:

- To argue a method is **fast enough**, an upper bound `O` suffices.
- To argue **no method can do better** you need a lower bound `Ω`, which is a statement about *all* methods and is much harder to prove.
- To compare **two methods** you need `Θ` for both, or at least a tight constant for one.

### Where the picture breaks

The runner-and-fence picture shows a *single* curve below a fence. It misses four things:

- `n` **can have several dimensions.** For a grid with `n` rows and `m` columns, `f(n, m) = O(nm)` needs a bound that holds when *both* grow. A single `n₀` is not enough, and a claim such as `O(n²)` is meaningless if `m` is the big one.
- **Best, worst and average are different functions.** Insertion sort is `Θ(n²)` in the worst case and `Θ(n)` on sorted input. "The method is `O(n²)`" is a statement about the worst case unless it says otherwise. Quick sort is `O(n²)` in the worst case and `O(n log n)` on average. Contests judge the worst case.
- **Amortised is not average.** It holds for any sequence. Average-case claims depend on a probability model of the input.
- **The picture suggests** `f` **is smooth.** Real running times are lumpy. A hash table that rebuilds itself has a spike in time at the rebuild, and the amortised bound hides it. In a real-time system that spike matters.

### Common mistakes

> [!watch]
> **Using** `O` **where** `Θ` **is meant, and reading** `O` **as "exactly".** Symptom: "my method is `O(n²)`, so it is slow" when it may be `O(n)`. Cause: `O` is an upper bound only. Fix: say `Θ` when you mean exactly, and read `O` as "at most".

> [!watch]
> **Forgetting that the witness must work for all** `n ≥ n₀`. Symptom: a proof checks five values and stops. Cause: a table feels like evidence. Fix: give an algebraic argument that holds for every `n ≥ n₀` (Example E1, step 4).

> [!watch]
> **Dropping the base of a logarithm in the wrong place.** Symptom: `log₂ n` and `log₁₀ n` treated as different classes, or an exponent's base ignored. Cause: confusing constants with exponents. Fix: `log_a n = log_b n / log_b a`, so the base of a log is a constant factor and may be dropped. But `2ⁿ` and `3ⁿ` are *different* classes, because the base is not a constant factor of the whole.

> [!watch]
> **Thinking** `O(2n)` **is bigger than** `O(n)`. Symptom: the two are compared. Cause: the constant 2 is not discarded. Fix: `c` absorbs it, so `O(2n) = O(n)`.

> [!watch]
> **Treating amortised** `O(1)` **as a per-call guarantee.** Symptom: a single `push_back` is assumed to be quick in a time-critical step. Cause: the average hides a rare spike. Fix: if one slow call matters, call `reserve` first, or use a method with a worst-case bound.

> [!watch]
> **Mixing up the recurrence's cases.** Symptom: `T(n) = 3T(n/2) + n` is called `n log n`. Cause: matching on the shape instead of comparing `a` with `b^d`. Fix: here `a = 3 > 2¹`, so `T = Θ(n^(log₂ 3)) ≈ n^1.58`.

> [!watch] **Comparing two upper bounds.** Symptom: "A is `O(n²)`, B is `O(n³)`, so A is faster". Cause: `O` only says "at most". B may in truth take `n` steps, and `O(n³)` is still a true sentence about it. Fix: compare tight bounds (`Θ`), and say for which input they hold: worst case or average.


### Check yourself

1. **Q1:** Is `n² + 100n = O(n²)`? Give a witness.

<details class="answer">
<summary>Show answer</summary>

Yes. For `n ≥ 100` we have `100 n ≤ n²`, so `f(n) ≤ 2 n²`. The witness is `c = 2`, `n₀ = 100`.

</details>

2. **Q2:** Is `2ⁿ⁺¹ = O(2ⁿ)`?

<details class="answer">
<summary>Show answer</summary>

Yes. `2ⁿ⁺¹ = 2 · 2ⁿ`, so `c = 2` and `n₀ = 1` work. Adding a constant to the exponent is a constant factor, unlike multiplying the exponent.

</details>

3. **Q3:** Is `2²ⁿ = O(2ⁿ)`?

<details class="answer">
<summary>Show answer</summary>

No. `2²ⁿ = (2ⁿ)²`, so the ratio `2²ⁿ / 2ⁿ = 2ⁿ` grows without limit. No constant `c` can bound it.

</details>

4. **Q4:** The `n` increments of a binary counter flip fewer than `2n` bits in total. What is the amortised cost of one increment?

<details class="answer">
<summary>Show answer</summary>

`O(1)`: fewer than 2 flips per increment on average, though a single increment can flip `log n` bits.

</details>

5. **Q5:** What does `T(n) = 2T(n/2) + 1` give?

<details class="answer">
<summary>Show answer</summary>

`a = 2`, `b = 2`, `d = 0`, so `a > b^d` and `T = Θ(n^(log₂ 2)) = Θ(n)`. It is the cost of a recursion that visits every node of a balanced tree with `n` leaves.

</details>

6. **Q6:** Show with a limit whether `n log n = O(n²)` holds, and whether `n² = O(n log n)` holds.

<details class="answer">
<summary>Answer</summary>

`(n log n) / n² = (log n) / n` tends to `0`, so the first one holds. The reverse quotient `n / log n` grows without limit, so no constant is large enough, and the second one is false.

</details>

### Variants and extensions

- **Space bounds** use the same definitions. A table of `n²` cells is `Θ(n²)` memory ([[CPX-01.05]]).
- **Potential method.** A more general form of amortised analysis: define a "stored credit" that cheap steps build up and expensive steps spend. The binary counter's credit is the number of ones.
- **Expected time.** Randomised methods (a random pivot, hashing) have an *expected* running time over their own coin flips, not over the input.
- **Other bounds.** `Õ(n)` hides logarithmic factors. `O(n^(1+ε))` hides smaller ones. You will see both in papers and some editorials.
- **Little-o in limits.** `f = o(g)` is the same as `lim f/g = 0`. Calculus tools such as L'Hôpital's rule show that every power of `log n` is `o(n^ε)` for every `ε > 0`, which is why `n (log n)^5` still beats `n²`.
- **Reductions between problems** carry lower bounds: if sorting can be done with a method for problem `P`, then `P` is at least as hard as sorting.

### What to practise next

- **Drill 1:** write a witness `(c, n₀)` for `5n² - 3n + 20 = O(n²)`, then check it for `n` from 1 to 50 in a short program.
- **Drill 2:** find a witness for `n log₂ n = O(n²)`. Why is `Θ` false here?
- **Drill 3:** count the flips of a counter that can also *decrement*. Show a sequence of `n` operations that costs `n log n`, so amortised `O(1)` fails.
- **Drill 4:** solve `T(n) = T(n/2) + n` by unrolling.

### Quick recap

- `f = O(g)`: for some `c` and `n₀`, `f(n) ≤ c g(n)` for all `n ≥ n₀`. `Ω` reverses the inequality. `Θ` is both.
- A claim is proved by a witness `(c, n₀)` and an argument valid for every `n ≥ n₀`.
- `O(n)` is also `O(n²)`. Use `Θ` for "exactly".
- Amortised cost averages over a sequence: the binary counter and the doubling vector cost `O(1)` per operation.
- A recurrence `T(n) = a T(n/b) + n^d` is solved by comparing `a` with `b^d`.
- `log(n!) = Θ(n log n)`, which gives the `Ω(n log n)` lower bound for comparison sorting.
