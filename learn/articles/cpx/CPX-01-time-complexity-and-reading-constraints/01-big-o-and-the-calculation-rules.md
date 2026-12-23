---
id: CPX-01.01
title: "Big-O and the calculation rules"
level: L1
hard: false
prereqs: [CON-01]
cues: ["Big-O", "time complexity", "order of growth", "count the steps", "calculation rules", "nested loops multiply", "phases add", "drop constants", "worst case", "O(n)", "O(n^2)", "hidden loops", "recursion calls", "input size n", "estimate before coding"]
---

### The party that got out of hand

A school plans a party. The rule of the evening is simple: every guest shakes hands with every other guest, once. With six guests that is easy to picture. Count them on your fingers and you get 15 handshakes. The organiser then asks the question that this whole topic is about: *what happens when more people come?*

Twelve guests do not make 30 handshakes. They make 66. Twenty-four guests make 276. Every time the crowd doubles, the handshakes grow by about four. The organiser can work this out without holding a single party. They only need the rule: each guest meets all the others, so the number of handshakes grows like the *square* of the number of guests.

A program is a party too. The guests are the items in the input. A handshake is one step of work. If your code compares every item with every other item, it holds the same party, and it will be slow for the same reason. This section teaches you to count the steps of a program **before you run it**, using a short list of rules. The result is written with **Big-O notation**, such as `O(n)` or `O(n²)`, and it tells you how the work grows when the input grows.

> [!picture]
> **Everyday picture: handshakes at a party.** Guests shake hands in pairs, so the work grows much faster than the crowd.
>
> | At the party | In the program |
> |---|---|
> | A guest | one item of the input |
> | The number of guests `n` | the input size `n` |
> | One handshake | one step of the innermost loop |
> | "Everybody meets everybody" | two nested loops over the input |
> | Total handshakes | total number of steps |
> | Doubling the guests | doubling `n` |
> | "About four times the handshakes" | `O(n²)`: doubling `n` makes the work about four times larger |

![Six guests make 15 handshakes; twice the guests make about four times as many](img/handshakes.svg)

### The idea in plain words

Big-O answers one question: **how does the number of steps grow as the input grows?**

We count steps, not seconds, for three reasons. A faster computer changes the seconds but not the steps. A different compiler changes the seconds but not the steps. And we want an answer before the program exists, when there are no seconds to measure.

We also throw away detail on purpose. A loop that runs `3n` times and a loop that runs `n + 5` times both grow in a straight line with `n`. We call both **O(n)**. Constants and small extra terms do not change the *shape* of the growth, and the shape is what decides whether a program survives a big input.

The size of the input is written `n`. If the input is an array, `n` is its length. If it is a string, `n` is the number of characters. If there are two sizes, such as a grid with `n` rows and `m` columns, we keep both and write `O(nm)`.

### The precise version: the calculation rules

Use these rules in order. They cover almost every program you will meet.

1. **A single command costs** `O(1)`. An addition, a comparison, an array read `a[i]`, one `push_back`.
2. **A loop costs the number of rounds times the cost of one round.** A loop that runs `n` times with an `O(1)` body costs `O(n)`.
3. **Nested loops multiply.** `k` loops inside each other, each running about `n` times, cost `O(nᵏ)`.
4. **Constants and smaller terms disappear.** `3n`, `n + 5` and `n/2` are all `O(n)`. The count `n²/2 + n/2` is `O(n²)`, because for large `n` the first term dominates.
5. **Phases that run one after another add, and the largest one wins.** A phase of `O(n)` followed by a phase of `O(n²)` costs `O(n²)`.
6. **Different sizes stay different.** A loop over `n` inside a loop over `m` costs `O(nm)`, not `O(n²)`.
7. **A recursive function costs the number of calls times the cost of one call.**
8. **Use the worst case.** If the work depends on the input, count the input that makes it largest.

Here are the first four shapes as code, with a counter instead of a body, so that the number of steps is visible:

{{code: CPX-01/snippets.cpp region=count-loops}}

The counts match the rules. For `n = 10`: `linearSteps` gives 10, `squareSteps` gives 100, `triangleSteps` gives 45, and `twoVariableSteps(3, 7)` gives 21. The third one starts the inner loop at `i + 1`, so each pair is visited once, as in the party. Here is how the handshake count grows:

{{trace: CPX-01/handshakes.trace.md}}

Each new guest adds one more handshake than the previous one did (`+2`, `+3`, `+4`, …). Over a long run that adds up to `n(n-1)/2`. When the guests double, the count rises by a factor close to four, and the factor settles at exactly four as the numbers grow.

### Example 1 · Count a triangle by hand

Take the `triangleSteps` loop. For `i = 1` the inner loop runs `n - 1` times. For `i = 2` it runs `n - 2` times. This continues until `i = n`, where it runs zero times. The total is

`(n - 1) + (n - 2) + … + 1 + 0 = n(n - 1) / 2`.

For `n = 1000` that is `499,500` steps. Expand the product and you get `n²/2 - n/2`. Rule 4 removes the constant `1/2` and the smaller term, so the cost is **O(n²)**.

Notice the order of events. You counted exactly first, then simplified. That is a good habit. If a loop looks strange, write the exact count for a small `n`, check it with a counter, and only then drop the detail.

### Example 2 · Phases add, the biggest wins

Three phases, one after another:

{{code: CPX-01/snippets.cpp region=phases}}

The first phase runs `n` steps. The second runs `n²`. The third runs `n` again. For `n = 1000` the total is `1,002,000`, and the middle phase alone accounts for `1,000,000` of those steps, which is about 99.8%. Rule 5 says the total is `O(n²)`.

This rule also tells you where to spend effort. Speeding up the two linear phases would change nothing that matters. Only the middle phase is worth improving.

### Example 3 · The same job in two shapes

*Task:* given `n` numbers, find the smallest difference between any two of them.

The direct way looks at every pair. The second way sorts first. After sorting, the closest pair must be neighbours, so one pass over adjacent numbers is enough.

{{code: CPX-01/snippets.cpp region=closest-gap}}

`gapPairs` has two nested loops of the triangle shape, so it costs `O(n²)`. `gapSorted` costs a sort, `O(n log n)`, plus one pass of `O(n)`. By rule 5 the total is `O(n log n)`. Both give the same answer. Their speed is very different:

{{code: CPX-01/closest.run.md}}

At `n = 10,000` the pair loop already needs a couple of hundredths of a second. At `40,000` it needs about a third of a second. Multiply `n` by 2.5 and the time grows by about six, which is `2.5²`. Extending that line, `100,000` numbers would need about two seconds, and a million numbers about four minutes. The sorted version handles a million numbers in a few hundredths of a second.

No clever tuning closes that gap. The difference is the shape of the growth. This is the reason we count steps before we code.

### When the rule over-counts

Rule 3 says that nested loops multiply, but it assumes each loop really runs about `n` rounds *every time*. Look at this function, which counts the words in a text:

{{code: CPX-01/snippets.cpp region=scan-words}}

There is a loop inside a loop inside a loop. Does it cost `O(n³)`? No. The index `i` only ever moves **forward**, and no inner loop ever moves it back. Each position is visited once by the whole function, so the total work is `O(n)`.

The safe method is to ask: *how many times can the whole program execute this line in total?* If a shared index or pointer only moves in one direction, the total of all its moves is at most `n`. This idea is called an **amortised** argument. [[CPX-01.07]] makes it precise.

### Recursion: count the calls

Rule 7 turns a recursive function into a counting problem. Three small functions show the three common outcomes:

{{code: CPX-01/snippets.cpp region=recursion-calls}}

`callsLinear(n)` calls itself once with `n - 1`. That makes `n` calls, so `O(n)`. `callsDouble(n)` calls itself twice with `n - 1`. The number of calls doubles with every level, and the total is `2ⁿ - 1`. `callsHalving` calls itself once with `n / 2`, which takes about `log₂ n` calls.

{{trace: CPX-01/calls.trace.md}}

The `g` column is why a recursive function that branches twice with a small step is dangerous. At `n = 30` it has already made over a billion calls. You met this shape in [[LNG-16.03]] with Fibonacci.

> [!why]
> **Why we may ignore constants and smaller terms.** Take `f(n) = 3n² + 5n + 7`. At `n = 1000` it is `3,005,007`. The term `3n²` alone is `3,000,000`, which is 99.8% of the total. At `n = 1,000,000` the share is above 99.9999%. As `n` grows, everything except the biggest term becomes a rounding error. The constant `3` is also not a stable fact about the algorithm. It depends on the compiler, the machine and how you write the loop body. What stays the same on every machine is the *shape*: if you double `n`, the work grows about four times. Big-O keeps exactly that and drops the rest. [[CPX-01.07]] gives the exact definition with the constants `c` and `n₀`.

### What it costs

Counting steps is cheap. Reading code and applying eight rules takes a minute, and no running is needed. The price you pay is what Big-O hides:

- **The constant factor.** `O(n)` may mean `n` steps or `50n` steps. [[CPX-01.03]] and [[CPX-01.06]] come back to this.
- **The size of a step.** An array read and a `set` insert both count as one step in the rules, yet one is hundreds of times slower. [[LNG-17.09]] measured that gap.
- **Small inputs.** For `n = 10` the fastest-looking algorithm may lose, because the setup costs more than the saving.

Big-O is a map of growth. It is not a stopwatch.

### Where the picture breaks

The party picture works for *pairs*. Not every loop is a party:

- A loop that halves its range, such as `for (i = n; i >= 1; i /= 2)`, is nothing like all-pairs shaking. It takes about `log₂ n` rounds. [[CPX-01.02]] collects these shapes.
- In a real party every handshake costs the same. In a program, one "step" may be a plain addition or a `substr` that copies a long string. The rules treat both as one step, so you must check what the body does.
- Guests who are already friends skip a handshake. The worst-case rule says to count the input that gives the most work, not the friendly one.

### Common mistakes

> [!watch]
> **Counting lines, not rounds.** Symptom: you say a ten-line program is "small" and it times out. Cause: the cost lives in how often lines run, not how many there are. Fix: find the loops, and write how many rounds each makes.

> [!watch]
> **Adding when you should multiply.** Symptom: you write `O(n + n)` for two nested loops. Cause: nesting means "for each round of the outer loop, run the whole inner loop". Fix: nested means multiply; one after the other means add.

> [!watch]
> **Keeping constants.** Symptom: answers such as `O(2n)`, `O(n² + n)` or `O(3n²)`. Cause: not applying rule 4. Fix: keep only the largest term, without its constant: `O(n)`, `O(n²)`, `O(n²)`.

> [!watch]
> **Calling a library call** `O(1)`. Symptom: a loop with `v.erase(v.begin())`, `s.substr(i)` or `count(...)` inside is "linear", but runs far too long. Cause: those calls hide a loop of their own. Fix: look up the cost of every call in the loop body ([[LNG-17.01]]).

> [!watch]
> **Mixing up the sizes.** Symptom: a grid solution with `n` rows and `m` columns called `O(n²)`. Cause: using one letter for two sizes. Fix: write `O(nm)`, and put the real limits of `n` and `m` into it later.

> [!watch]
> **Trusting the happy input.** Symptom: the program is fast on your samples and slow on the judge. Cause: your samples are the easy case. Fix: count the worst case, and test with it.

> [!watch] **Forgetting the work outside the loop.** Symptom: "one loop, so `O(n)`", and the program needs seconds. Cause: a `sort` before the loop costs `O(n log n)`, and filling a table of `n × n` costs `O(n²)`, even if the loop after it is short. Fix: write down the cost of each block from top to bottom, then keep the largest.


### Check yourself

1. **Q1:** What is the time complexity of a loop `for (i = 1; i <= n; i += 2)` with an `O(1)` body?

<details class="answer">
<summary>Show answer</summary>

`O(n)`. It runs about `n/2` times, and the constant `1/2` disappears by rule 4.

</details>

2. **Q2:** A program has a loop of `n` rounds, then two nested loops of `n` rounds each, then another loop of `n` rounds. What is the total?

<details class="answer">
<summary>Show answer</summary>

`O(n²)`. The phases add: `n + n² + n`, and the largest phase wins.

</details>

3. **Q3:** How many handshakes do 100 guests make? What is the complexity of that count?

<details class="answer">
<summary>Show answer</summary>

`100 · 99 / 2 = 4,950`. The count `n(n-1)/2` is `O(n²)`.

</details>

4. **Q4:** The loop `for (i = 1; i <= n; ++i) for (j = 1; j <= m; ++j)` has an `O(1)` body. What is its complexity, and why not `O(n²)`?

<details class="answer">
<summary>Show answer</summary>

The body runs `n · m` times, giving `O(nm)` for positive bounds. If `m = 2n`, the count is `2n²`, still `O(n²)`. If `m = n²`, the count is `n³`. Without a bound relating `m` to `n`, keep both variables.

</details>

5. **Q5:** A function calls itself three times with `n - 1`, and stops at `n = 1`. Roughly how many calls does `f(20)` make?

<details class="answer">
<summary>Show answer</summary>

About `3²⁰`, which is over three billion. Each level triples the calls, so the total is `O(3ⁿ)`.

</details>

6. **Q6:** The outer loop runs `n` times. The inner loop is `for (j = 1; j < 100; ++j)`. Is that `O(n²)`?

<details class="answer">
<summary>Answer</summary>

No, it is `O(n)`. The inner loop always makes `99` rounds, no matter how large `n` is, and `99n` is a constant times `n`. In seconds the factor `99` still counts.

</details>

### Variants and extensions

- **Big-O is an upper bound.** Saying a linear loop is `O(n²)` is true but unhelpful. We write the tightest bound we can. [[CPX-01.07]] introduces `Θ` and `Ω` for exact and lower bounds.
- **The base of a logarithm does not matter.** `log₂ n` and `log₁₀ n` differ by a constant factor, so both are written `O(log n)`.
- **Several sizes.** Algorithms on graphs are written with the number of nodes and edges, such as `O(n + m)`.
- **Space complexity.** The same notation counts memory. [[CPX-01.05]] does this for contests.
- **Best, average and worst case.** Contests judge you on the worst case that the problem setters can build.
- **Output-sensitive work.** If the answer itself is large (say, printing all subsets), no method can be faster than the size of the output.

### What to practise next

- **Drill 1:** write the exact step count and the Big-O of five loops of your own choice. Make one with `i += 3`, one with a triangle shape, and one with two sizes. Check each count with a counter variable.
- **Drill 2:** take your solution to any earlier exercise, and write its complexity as a comment above `main`.
- **Drill 3:** time `gapPairs` against `gapSorted` yourself for `n = 5,000`, `10,000` and `20,000`, and check that the pair version is four times slower each time you double.

### Quick recap

- Big-O says how the number of steps grows with the input size `n`. It is not a stopwatch.
- Count loop rounds. Nested loops multiply. Phases add, and the largest wins.
- Drop constants and smaller terms. `3n² + 5n + 7` is `O(n²)`.
- A recursive function costs the number of calls times the cost of one call.
- A loop inside a loop is not always quadratic. Ask how many times the whole program runs the line.
- Library calls can hide loops. Count them.
- Use the worst case.
