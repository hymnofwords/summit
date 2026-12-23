## The 60-second version

**Listing combinatorial objects with care:** so that neighbours are close, and each object appears exactly once.

- **Minimal change:** permutations by neighbour swaps, subsets by one exchange ([[CMB-06.01]]).
- **Gray codes:** all bit words, one bit per step, and the hypercube tour ([[CMB-06.02]]).
- **Partitions:** of numbers and of sets ([[CMB-06.03]]).
- **Strings on a ring:** necklaces, Lyndon words, de Bruijn sequences ([[CMB-06.04]]).

## Use this when

**A problem asks for every object** and the evaluation is cheap to update.

**Neighbouring configurations must differ a little,** or must be arranged in a ring.

**Rotations count as the same thing,** or every short pattern must appear.

**Not this article:**
- Plain backtracking and subsets: the earlier complete-search topics.
- Burnside and Polya counting in full: the counting topics.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **How many objects are there?** Compute the count before writing a generator.
2. **What counts as the same object?** Choose one canonical spelling.
3. **Is the evaluation updatable?** Then a minimal-change order pays off.
4. **Must neighbours differ by one change?** Try a Gray code on three items first.
5. **Do rotations identify objects?** Necklaces, or Burnside if only a count is needed.
6. **Is a parity argument available?** It settles many impossibility cases at once.

## Cheat card

| You want | You use | Count |
|---|---|---|
| permutations, one swap each | arrows and mobile value | n! |
| subsets, one item each | i XOR i shifted | 2^n |
| k-subsets, one exchange | revolving door | binomial |
| sums into parts | non-increasing recursion | p(n) |
| groups of named items | restricted growth strings | Bell |
| rings of letters | FKM | about k^n / n |
| every word of length n | de Bruijn | length k^n |

**Numbers to remember.** `10!` is 3.6 million. `B(12)` is about 4.2 million. `p(50)` is about 204 thousand. A binary necklace list for length 20 has about 52 thousand entries.

**Before you submit.** Check the smallest sizes: one item, one letter, `k = 0` or `k = n`. Count the output and compare with the formula. Verify that every neighbouring pair differs as promised.

**The three most common bugs.** A generator that repeats an object because the canonical form was not enforced. A wrong starting direction or bound that drops one object. Printing all objects when only their number was asked.

**Testing generators.** Write the slow version by filtering all words or all labellings, sort it, and compare as sets. Then check the order property separately: it is the part a set comparison cannot see. Both checks fit in a few lines and run in under a second for small sizes, which is where almost every bug already shows.

**Choosing between listing and counting.** If the statement asks for a number, look for a recurrence or a formula before writing a generator: partitions have a quadratic table, set partitions have Stirling numbers, necklaces have Burnside. Generate only when the objects themselves are needed or when the objective has no structure to exploit.

**Reading limits.** A bound near 10 invites permutations; near 20, subsets and Gray codes; near 12, set partitions; near 60, integer partitions. A much larger bound with a request for one arrangement is a constructive question, where the pattern of a Gray code or a de Bruijn sequence is the answer and nothing is enumerated.

**Memory.** Never store a whole family unless it is needed twice. Each generator here can visit the objects one at a time, keeping only the current one and a few bookkeeping values, so the limit is time and not space.

**Order matters in output.** Many judges accept any valid order for constructive tasks and only one for listing tasks. Read which it is. If any order is accepted, pick the generator with the shortest code that keeps the promised property, and write a checker for the property instead of comparing text.

Sizes that signal this article appear often in constructive rounds: a request to print a ring, a tour or a complete list, with a promise that any valid answer is accepted and a sample that looks like a known pattern. Compare the sample with the smallest case of each generator here before inventing a new one.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/CMB-06/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The seating trial

Print every permutation of `1..n`, each one neighbour swap from the last, starting with the identity and moving the largest value left first.

One integer `n`.

**Sample input**

```input
3

```

**Sample output**

```output
1 2 3
1 3 2
3 1 2
3 2 1
2 3 1
2 1 3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Arrows and the largest mobile value.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2

```

```output
1 2
2 1
```

**Test 2** — An edge case

```input
1

```

```output
1
```

**Test 3** — A random case

```input
4

```

```output
1 2 3 4
1 2 4 3
1 4 2 3
4 1 2 3
4 1 3 2
1 4 3 2
1 3 4 2
1 3 2 4
3 1 2 4
3 1 4 2
3 4 1 2
4 3 1 2
4 3 2 1
3 4 2 1
3 2 4 1
3 2 1 4
2 3 1 4
2 3 4 1
2 4 3 1
4 2 3 1
4 2 1 3
2 4 1 3
2 1 4 3
2 1 3 4
```

**Test 4** — A larger case

```input
5

```

```output
1 2 3 4 5
1 2 3 5 4
1 2 5 3 4
1 5 2 3 4
5 1 2 3 4
5 1 2 4 3
1 5 2 4 3
1 2 5 4 3
1 2 4 5 3
1 2 4 3 5
1 4 2 3 5
1 4 2 5 3
1 4 5 2 3
1 5 4 2 3
5 1 4 2 3
5 4 1 2 3
4 5 1 2 3
4 1 5 2 3
4 1 2 5 3
4 1 2 3 5
4 1 3 2 5
4 1 3 5 2
4 1 5 3 2
4 5 1 3 2
5 4 1 3 2
5 1 4 3 2
1 5 4 3 2
1 4 5 3 2
1 4 3 5 2
1 4 3 2 5
1 3 4 2 5
1 3 4 5 2
1 3 5 4 2
1 5 3 4 2
5 1 3 4 2
5 1 3 2 4
1 5 3 2 4
1 3 5 2 4
1 3 2 5 4
1 3 2 4 5
3 1 2 4 5
3 1 2 5 4
3 1 5 2 4
3 5 1 2 4
5 3 1 2 4
5 3 1 4 2
3 5 1 4 2
3 1 5 4 2
3 1 4 5 2
3 1 4 2 5
3 4 1 2 5
3 4 1 5 2
3 4 5 1 2
3 5 4 1 2
5 3 4 1 2
5 4 3 1 2
4 5 3 1 2
4 3 5 1 2
4 3 1 5 2
4 3 1 2 5
4 3 2 1 5
4 3 2 5 1
4 3 5 2 1
4 5 3 2 1
5 4 3 2 1
5 3 4 2 1
3 5 4 2 1
3 4 5 2 1
3 4 2 5 1
3 4 2 1 5
3 2 4 1 5
3 2 4 5 1
3 2 5 4 1
3 5 2 4 1
5 3 2 4 1
5 3 2 1 4
3 5 2 1 4
3 2 5 1 4
3 2 1 5 4
3 2 1 4 5
2 3 1 4 5
2 3 1 5 4
2 3 5 1 4
2 5 3 1 4
5 2 3 1 4
5 2 3 4 1
2 5 3 4 1
2 3 5 4 1
2 3 4 5 1
2 3 4 1 5
2 4 3 1 5
2 4 3 5 1
2 4 5 3 1
2 5 4 3 1
5 2 4 3 1
5 4 2 3 1
4 5 2 3 1
4 2 5 3 1
4 2 3 5 1
4 2 3 1 5
4 2 1 3 5
4 2 1 5 3
4 2 5 1 3
4 5 2 1 3
5 4 2 1 3
5 2 4 1 3
2 5 4 1 3
2 4 5 1 3
2 4 1 5 3
2 4 1 3 5
2 1 4 3 5
2 1 4 5 3
2 1 5 4 3
2 5 1 4 3
5 2 1 4 3
5 2 1 3 4
2 5 1 3 4
2 1 5 3 4
2 1 3 5 4
2 1 3 4 5
```

**Test 5** — Another large case

```input
6

```

```output
1 2 3 4 5 6
1 2 3 4 6 5
1 2 3 6 4 5
1 2 6 3 4 5
1 6 2 3 4 5
6 1 2 3 4 5
6 1 2 3 5 4
1 6 2 3 5 4
1 2 6 3 5 4
1 2 3 6 5 4
1 2 3 5 6 4
1 2 3 5 4 6
1 2 5 3 4 6
1 2 5 3 6 4
1 2 5 6 3 4
1 2 6 5 3 4
1 6 2 5 3 4
6 1 2 5 3 4
6 1 5 2 3 4
1 6 5 2 3 4
1 5 6 2 3 4
1 5 2 6 3 4
1 5 2 3 6 4
1 5 2 3 4 6
5 1 2 3 4 6
5 1 2 3 6 4
5 1 2 6 3 4
5 1 6 2 3 4
5 6 1 2 3 4
6 5 1 2 3 4
6 5 1 2 4 3
5 6 1 2 4 3
5 1 6 2 4 3
5 1 2 6 4 3
5 1 2 4 6 3
5 1 2 4 3 6
1 5 2 4 3 6
1 5 2 4 6 3
1 5 2 6 4 3
1 5 6 2 4 3
1 6 5 2 4 3
6 1 5 2 4 3
6 1 2 5 4 3
1 6 2 5 4 3
1 2 6 5 4 3
1 2 5 6 4 3
1 2 5 4 6 3
1 2 5 4 3 6
1 2 4 5 3 6
1 2 4 5 6 3
1 2 4 6 5 3
1 2 6 4 5 3
1 6 2 4 5 3
6 1 2 4 5 3
6 1 2 4 3 5
1 6 2 4 3 5
1 2 6 4 3 5
1 2 4 6 3 5
1 2 4 3 6 5
1 2 4 3 5 6
1 4 2 3 5 6
1 4 2 3 6 5
1 4 2 6 3 5
1 4 6 2 3 5
1 6 4 2 3 5
6 1 4 2 3 5
6 1 4 2 5 3
1 6 4 2 5 3
1 4 6 2 5 3
1 4 2 6 5 3
1 4 2 5 6 3
1 4 2 5 3 6
1 4 5 2 3 6
1 4 5 2 6 3
1 4 5 6 2 3
1 4 6 5 2 3
1 6 4 5 2 3
6 1 4 5 2 3
6 1 5 4 2 3
1 6 5 4 2 3
1 5 6 4 2 3
1 5 4 6 2 3
1 5 4 2 6 3
1 5 4 2 3 6
5 1 4 2 3 6
5 1 4 2 6 3
5 1 4 6 2 3
5 1 6 4 2 3
5 6 1 4 2 3
6 5 1 4 2 3
6 5 4 1 2 3
5 6 4 1 2 3
5 4 6 1 2 3
5 4 1 6 2 3
5 4 1 2 6 3
5 4 1 2 3 6
4 5 1 2 3 6
4 5 1 2 6 3
4 5 1 6 2 3
4 5 6 1 2 3
4 6 5 1 2 3
6 4 5 1 2 3
6 4 1 5 2 3
4 6 1 5 2 3
4 1 6 5 2 3
4 1 5 6 2 3
4 1 5 2 6 3
4 1 5 2 3 6
4 1 2 5 3 6
4 1 2 5 6 3
4 1 2 6 5 3
4 1 6 2 5 3
4 6 1 2 5 3
6 4 1 2 5 3
6 4 1 2 3 5
4 6 1 2 3 5
4 1 6 2 3 5
4 1 2 6 3 5
4 1 2 3 6 5
4 1 2 3 5 6
4 1 3 2 5 6
4 1 3 2 6 5
4 1 3 6 2 5
4 1 6 3 2 5
4 6 1 3 2 5
6 4 1 3 2 5
6 4 1 3 5 2
4 6 1 3 5 2
4 1 6 3 5 2
4 1 3 6 5 2
4 1 3 5 6 2
4 1 3 5 2 6
4 1 5 3 2 6
4 1 5 3 6 2
4 1 5 6 3 2
4 1 6 5 3 2
4 6 1 5 3 2
6 4 1 5 3 2
6 4 5 1 3 2
4 6 5 1 3 2
4 5 6 1 3 2
4 5 1 6 3 2
4 5 1 3 6 2
4 5 1 3 2 6
5 4 1 3 2 6
5 4 1 3 6 2
5 4 1 6 3 2
5 4 6 1 3 2
5 6 4 1 3 2
6 5 4 1 3 2
6 5 1 4 3 2
5 6 1 4 3 2
5 1 6 4 3 2
5 1 4 6 3 2
5 1 4 3 6 2
5 1 4 3 2 6
1 5 4 3 2 6
1 5 4 3 6 2
1 5 4 6 3 2
1 5 6 4 3 2
1 6 5 4 3 2
6 1 5 4 3 2
6 1 4 5 3 2
1 6 4 5 3 2
1 4 6 5 3 2
1 4 5 6 3 2
1 4 5 3 6 2
1 4 5 3 2 6
1 4 3 5 2 6
1 4 3 5 6 2
1 4 3 6 5 2
1 4 6 3 5 2
1 6 4 3 5 2
6 1 4 3 5 2
6 1 4 3 2 5
1 6 4 3 2 5
1 4 6 3 2 5
1 4 3 6 2 5
1 4 3 2 6 5
1 4 3 2 5 6
1 3 4 2 5 6
1 3 4 2 6 5
1 3 4 6 2 5
1 3 6 4 2 5
1 6 3 4 2 5
6 1 3 4 2 5
6 1 3 4 5 2
1 6 3 4 5 2
1 3 6 4 5 2
1 3 4 6 5 2
1 3 4 5 6 2
1 3 4 5 2 6
1 3 5 4 2 6
1 3 5 4 6 2
1 3 5 6 4 2
1 3 6 5 4 2
1 6 3 5 4 2
6 1 3 5 4 2
6 1 5 3 4 2
1 6 5 3 4 2
1 5 6 3 4 2
1 5 3 6 4 2
1 5 3 4 6 2
1 5 3 4 2 6
5 1 3 4 2 6
5 1 3 4 6 2
5 1 3 6 4 2
5 1 6 3 4 2
5 6 1 3 4 2
6 5 1 3 4 2
6 5 1 3 2 4
5 6 1 3 2 4
5 1 6 3 2 4
5 1 3 6 2 4
5 1 3 2 6 4
5 1 3 2 4 6
1 5 3 2 4 6
1 5 3 2 6 4
1 5 3 6 2 4
1 5 6 3 2 4
1 6 5 3 2 4
6 1 5 3 2 4
6 1 3 5 2 4
1 6 3 5 2 4
1 3 6 5 2 4
1 3 5 6 2 4
1 3 5 2 6 4
1 3 5 2 4 6
1 3 2 5 4 6
1 3 2 5 6 4
1 3 2 6 5 4
1 3 6 2 5 4
1 6 3 2 5 4
6 1 3 2 5 4
6 1 3 2 4 5
1 6 3 2 4 5
1 3 6 2 4 5
1 3 2 6 4 5
1 3 2 4 6 5
1 3 2 4 5 6
3 1 2 4 5 6
3 1 2 4 6 5
3 1 2 6 4 5
3 1 6 2 4 5
3 6 1 2 4 5
6 3 1 2 4 5
6 3 1 2 5 4
3 6 1 2 5 4
3 1 6 2 5 4
3 1 2 6 5 4
3 1 2 5 6 4
3 1 2 5 4 6
3 1 5 2 4 6
3 1 5 2 6 4
3 1 5 6 2 4
3 1 6 5 2 4
3 6 1 5 2 4
6 3 1 5 2 4
6 3 5 1 2 4
3 6 5 1 2 4
3 5 6 1 2 4
3 5 1 6 2 4
3 5 1 2 6 4
3 5 1 2 4 6
5 3 1 2 4 6
5 3 1 2 6 4
5 3 1 6 2 4
5 3 6 1 2 4
5 6 3 1 2 4
6 5 3 1 2 4
6 5 3 1 4 2
5 6 3 1 4 2
5 3 6 1 4 2
5 3 1 6 4 2
5 3 1 4 6 2
5 3 1 4 2 6
3 5 1 4 2 6
3 5 1 4 6 2
3 5 1 6 4 2
3 5 6 1 4 2
3 6 5 1 4 2
6 3 5 1 4 2
6 3 1 5 4 2
3 6 1 5 4 2
3 1 6 5 4 2
3 1 5 6 4 2
3 1 5 4 6 2
3 1 5 4 2 6
3 1 4 5 2 6
3 1 4 5 6 2
3 1 4 6 5 2
3 1 6 4 5 2
3 6 1 4 5 2
6 3 1 4 5 2
6 3 1 4 2 5
3 6 1 4 2 5
3 1 6 4 2 5
3 1 4 6 2 5
3 1 4 2 6 5
3 1 4 2 5 6
3 4 1 2 5 6
3 4 1 2 6 5
3 4 1 6 2 5
3 4 6 1 2 5
3 6 4 1 2 5
6 3 4 1 2 5
6 3 4 1 5 2
3 6 4 1 5 2
3 4 6 1 5 2
3 4 1 6 5 2
3 4 1 5 6 2
3 4 1 5 2 6
3 4 5 1 2 6
3 4 5 1 6 2
3 4 5 6 1 2
3 4 6 5 1 2
3 6 4 5 1 2
6 3 4 5 1 2
6 3 5 4 1 2
3 6 5 4 1 2
3 5 6 4 1 2
3 5 4 6 1 2
3 5 4 1 6 2
3 5 4 1 2 6
5 3 4 1 2 6
5 3 4 1 6 2
5 3 4 6 1 2
5 3 6 4 1 2
5 6 3 4 1 2
6 5 3 4 1 2
6 5 4 3 1 2
5 6 4 3 1 2
5 4 6 3 1 2
5 4 3 6 1 2
5 4 3 1 6 2
5 4 3 1 2 6
4 5 3 1 2 6
4 5 3 1 6 2
4 5 3 6 1 2
4 5 6 3 1 2
4 6 5 3 1 2
6 4 5 3 1 2
6 4 3 5 1 2
4 6 3 5 1 2
4 3 6 5 1 2
4 3 5 6 1 2
4 3 5 1 6 2
4 3 5 1 2 6
4 3 1 5 2 6
4 3 1 5 6 2
4 3 1 6 5 2
4 3 6 1 5 2
4 6 3 1 5 2
6 4 3 1 5 2
6 4 3 1 2 5
4 6 3 1 2 5
4 3 6 1 2 5
4 3 1 6 2 5
4 3 1 2 6 5
4 3 1 2 5 6
4 3 2 1 5 6
4 3 2 1 6 5
4 3 2 6 1 5
4 3 6 2 1 5
4 6 3 2 1 5
6 4 3 2 1 5
6 4 3 2 5 1
4 6 3 2 5 1
4 3 6 2 5 1
4 3 2 6 5 1
4 3 2 5 6 1
4 3 2 5 1 6
4 3 5 2 1 6
4 3 5 2 6 1
4 3 5 6 2 1
4 3 6 5 2 1
4 6 3 5 2 1
6 4 3 5 2 1
6 4 5 3 2 1
4 6 5 3 2 1
4 5 6 3 2 1
4 5 3 6 2 1
4 5 3 2 6 1
4 5 3 2 1 6
5 4 3 2 1 6
5 4 3 2 6 1
5 4 3 6 2 1
5 4 6 3 2 1
5 6 4 3 2 1
6 5 4 3 2 1
6 5 3 4 2 1
5 6 3 4 2 1
5 3 6 4 2 1
5 3 4 6 2 1
5 3 4 2 6 1
5 3 4 2 1 6
3 5 4 2 1 6
3 5 4 2 6 1
3 5 4 6 2 1
3 5 6 4 2 1
3 6 5 4 2 1
6 3 5 4 2 1
6 3 4 5 2 1
3 6 4 5 2 1
3 4 6 5 2 1
3 4 5 6 2 1
3 4 5 2 6 1
3 4 5 2 1 6
3 4 2 5 1 6
3 4 2 5 6 1
3 4 2 6 5 1
3 4 6 2 5 1
3 6 4 2 5 1
6 3 4 2 5 1
6 3 4 2 1 5
3 6 4 2 1 5
3 4 6 2 1 5
3 4 2 6 1 5
3 4 2 1 6 5
3 4 2 1 5 6
3 2 4 1 5 6
3 2 4 1 6 5
3 2 4 6 1 5
3 2 6 4 1 5
3 6 2 4 1 5
6 3 2 4 1 5
6 3 2 4 5 1
3 6 2 4 5 1
3 2 6 4 5 1
3 2 4 6 5 1
3 2 4 5 6 1
3 2 4 5 1 6
3 2 5 4 1 6
3 2 5 4 6 1
3 2 5 6 4 1
3 2 6 5 4 1
3 6 2 5 4 1
6 3 2 5 4 1
6 3 5 2 4 1
3 6 5 2 4 1
3 5 6 2 4 1
3 5 2 6 4 1
3 5 2 4 6 1
3 5 2 4 1 6
5 3 2 4 1 6
5 3 2 4 6 1
5 3 2 6 4 1
5 3 6 2 4 1
5 6 3 2 4 1
6 5 3 2 4 1
6 5 3 2 1 4
5 6 3 2 1 4
5 3 6 2 1 4
5 3 2 6 1 4
5 3 2 1 6 4
5 3 2 1 4 6
3 5 2 1 4 6
3 5 2 1 6 4
3 5 2 6 1 4
3 5 6 2 1 4
3 6 5 2 1 4
6 3 5 2 1 4
6 3 2 5 1 4
3 6 2 5 1 4
3 2 6 5 1 4
3 2 5 6 1 4
3 2 5 1 6 4
3 2 5 1 4 6
3 2 1 5 4 6
3 2 1 5 6 4
3 2 1 6 5 4
3 2 6 1 5 4
3 6 2 1 5 4
6 3 2 1 5 4
6 3 2 1 4 5
3 6 2 1 4 5
3 2 6 1 4 5
3 2 1 6 4 5
3 2 1 4 6 5
3 2 1 4 5 6
2 3 1 4 5 6
2 3 1 4 6 5
2 3 1 6 4 5
2 3 6 1 4 5
2 6 3 1 4 5
6 2 3 1 4 5
6 2 3 1 5 4
2 6 3 1 5 4
2 3 6 1 5 4
2 3 1 6 5 4
2 3 1 5 6 4
2 3 1 5 4 6
2 3 5 1 4 6
2 3 5 1 6 4
2 3 5 6 1 4
2 3 6 5 1 4
2 6 3 5 1 4
6 2 3 5 1 4
6 2 5 3 1 4
2 6 5 3 1 4
2 5 6 3 1 4
2 5 3 6 1 4
2 5 3 1 6 4
2 5 3 1 4 6
5 2 3 1 4 6
5 2 3 1 6 4
5 2 3 6 1 4
5 2 6 3 1 4
5 6 2 3 1 4
6 5 2 3 1 4
6 5 2 3 4 1
5 6 2 3 4 1
5 2 6 3 4 1
5 2 3 6 4 1
5 2 3 4 6 1
5 2 3 4 1 6
2 5 3 4 1 6
2 5 3 4 6 1
2 5 3 6 4 1
2 5 6 3 4 1
2 6 5 3 4 1
6 2 5 3 4 1
6 2 3 5 4 1
2 6 3 5 4 1
2 3 6 5 4 1
2 3 5 6 4 1
2 3 5 4 6 1
2 3 5 4 1 6
2 3 4 5 1 6
2 3 4 5 6 1
2 3 4 6 5 1
2 3 6 4 5 1
2 6 3 4 5 1
6 2 3 4 5 1
6 2 3 4 1 5
2 6 3 4 1 5
2 3 6 4 1 5
2 3 4 6 1 5
2 3 4 1 6 5
2 3 4 1 5 6
2 4 3 1 5 6
2 4 3 1 6 5
2 4 3 6 1 5
2 4 6 3 1 5
2 6 4 3 1 5
6 2 4 3 1 5
6 2 4 3 5 1
2 6 4 3 5 1
2 4 6 3 5 1
2 4 3 6 5 1
2 4 3 5 6 1
2 4 3 5 1 6
2 4 5 3 1 6
2 4 5 3 6 1
2 4 5 6 3 1
2 4 6 5 3 1
2 6 4 5 3 1
6 2 4 5 3 1
6 2 5 4 3 1
2 6 5 4 3 1
2 5 6 4 3 1
2 5 4 6 3 1
2 5 4 3 6 1
2 5 4 3 1 6
5 2 4 3 1 6
5 2 4 3 6 1
5 2 4 6 3 1
5 2 6 4 3 1
5 6 2 4 3 1
6 5 2 4 3 1
6 5 4 2 3 1
5 6 4 2 3 1
5 4 6 2 3 1
5 4 2 6 3 1
5 4 2 3 6 1
5 4 2 3 1 6
4 5 2 3 1 6
4 5 2 3 6 1
4 5 2 6 3 1
4 5 6 2 3 1
4 6 5 2 3 1
6 4 5 2 3 1
6 4 2 5 3 1
4 6 2 5 3 1
4 2 6 5 3 1
4 2 5 6 3 1
4 2 5 3 6 1
4 2 5 3 1 6
4 2 3 5 1 6
4 2 3 5 6 1
4 2 3 6 5 1
4 2 6 3 5 1
4 6 2 3 5 1
6 4 2 3 5 1
6 4 2 3 1 5
4 6 2 3 1 5
4 2 6 3 1 5
4 2 3 6 1 5
4 2 3 1 6 5
4 2 3 1 5 6
4 2 1 3 5 6
4 2 1 3 6 5
4 2 1 6 3 5
4 2 6 1 3 5
4 6 2 1 3 5
6 4 2 1 3 5
6 4 2 1 5 3
4 6 2 1 5 3
4 2 6 1 5 3
4 2 1 6 5 3
4 2 1 5 6 3
4 2 1 5 3 6
4 2 5 1 3 6
4 2 5 1 6 3
4 2 5 6 1 3
4 2 6 5 1 3
4 6 2 5 1 3
6 4 2 5 1 3
6 4 5 2 1 3
4 6 5 2 1 3
4 5 6 2 1 3
4 5 2 6 1 3
4 5 2 1 6 3
4 5 2 1 3 6
5 4 2 1 3 6
5 4 2 1 6 3
5 4 2 6 1 3
5 4 6 2 1 3
5 6 4 2 1 3
6 5 4 2 1 3
6 5 2 4 1 3
5 6 2 4 1 3
5 2 6 4 1 3
5 2 4 6 1 3
5 2 4 1 6 3
5 2 4 1 3 6
2 5 4 1 3 6
2 5 4 1 6 3
2 5 4 6 1 3
2 5 6 4 1 3
2 6 5 4 1 3
6 2 5 4 1 3
6 2 4 5 1 3
2 6 4 5 1 3
2 4 6 5 1 3
2 4 5 6 1 3
2 4 5 1 6 3
2 4 5 1 3 6
2 4 1 5 3 6
2 4 1 5 6 3
2 4 1 6 5 3
2 4 6 1 5 3
2 6 4 1 5 3
6 2 4 1 5 3
6 2 4 1 3 5
2 6 4 1 3 5
2 4 6 1 3 5
2 4 1 6 3 5
2 4 1 3 6 5
2 4 1 3 5 6
2 1 4 3 5 6
2 1 4 3 6 5
2 1 4 6 3 5
2 1 6 4 3 5
2 6 1 4 3 5
6 2 1 4 3 5
6 2 1 4 5 3
2 6 1 4 5 3
2 1 6 4 5 3
2 1 4 6 5 3
2 1 4 5 6 3
2 1 4 5 3 6
2 1 5 4 3 6
2 1 5 4 6 3
2 1 5 6 4 3
2 1 6 5 4 3
2 6 1 5 4 3
6 2 1 5 4 3
6 2 5 1 4 3
2 6 5 1 4 3
2 5 6 1 4 3
2 5 1 6 4 3
2 5 1 4 6 3
2 5 1 4 3 6
5 2 1 4 3 6
5 2 1 4 6 3
5 2 1 6 4 3
5 2 6 1 4 3
5 6 2 1 4 3
6 5 2 1 4 3
6 5 2 1 3 4
5 6 2 1 3 4
5 2 6 1 3 4
5 2 1 6 3 4
5 2 1 3 6 4
5 2 1 3 4 6
2 5 1 3 4 6
2 5 1 3 6 4
2 5 1 6 3 4
2 5 6 1 3 4
2 6 5 1 3 4
6 2 5 1 3 4
6 2 1 5 3 4
2 6 1 5 3 4
2 1 6 5 3 4
2 1 5 6 3 4
2 1 5 3 6 4
2 1 5 3 4 6
2 1 3 5 4 6
2 1 3 5 6 4
2 1 3 6 5 4
2 1 6 3 5 4
2 6 1 3 5 4
6 2 1 3 5 4
6 2 1 3 4 5
2 6 1 3 4 5
2 1 6 3 4 5
2 1 3 6 4 5
2 1 3 4 6 5
2 1 3 4 5 6
```

</details>

<details class="spoiler">
<summary>Task 02 · The dial</summary>

#### 02 · The dial

Print all `n`-bit numbers as the reflected Gray code XOR `s`, then on a second line the index `i` with `i XOR (i >> 1) = g`.

Three integers `n s g`.

**Sample input**

```input
3 0 6

```

**Sample output**

```output
0 1 3 2 6 7 5 4
4
```

<details class="spoiler">
<summary>Hint for 02</summary>

XOR with the start; invert by repeated shifting.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2 3 2

```

```output
3 2 0 1
3
```

**Test 2** — An edge case

```input
1 1 1

```

```output
1 0
1
```

**Test 3** — A random case

```input
4 5 9

```

```output
5 4 6 7 3 2 0 1 9 8 10 11 15 14 12 13
14
```

**Test 4** — A larger case

```input
5 17 100

```

```output
17 16 18 19 23 22 20 21 29 28 30 31 27 26 24 25 9 8 10 11 15 14 12 13 5 4 6 7 3 2 0 1
71
```

**Test 5** — Another large case

```input
3 7 4095

```

```output
7 6 4 5 1 0 2 3
2730
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Stones and teams</summary>

#### 03 · Stones and teams

Print the number of partitions of `n` and the partitions, largest parts first; then the number of set partitions of `m` items and their label strings in increasing order.

Two integers `n m`.

**Sample input**

```input
4 3

```

**Sample output**

```output
5
4
3 1
2 2
2 1 1
1 1 1 1
5
0 0 0
0 0 1
0 1 0
0 1 1
0 1 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Non-increasing parts; restricted growth strings.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
5 2

```

```output
7
5
4 1
3 2
3 1 1
2 2 1
2 1 1 1
1 1 1 1 1
2
0 0
0 1
```

**Test 2** — An edge case

```input
1 1

```

```output
1
1
1
0
```

**Test 3** — A random case

```input
7 4

```

```output
15
7
6 1
5 2
5 1 1
4 3
4 2 1
4 1 1 1
3 3 1
3 2 2
3 2 1 1
3 1 1 1 1
2 2 2 1
2 2 1 1 1
2 1 1 1 1 1
1 1 1 1 1 1 1
15
0 0 0 0
0 0 0 1
0 0 1 0
0 0 1 1
0 0 1 2
0 1 0 0
0 1 0 1
0 1 0 2
0 1 1 0
0 1 1 1
0 1 1 2
0 1 2 0
0 1 2 1
0 1 2 2
0 1 2 3
```

**Test 4** — A larger case

```input
10 5

```

```output
42
10
9 1
8 2
8 1 1
7 3
7 2 1
7 1 1 1
6 4
6 3 1
6 2 2
6 2 1 1
6 1 1 1 1
5 5
5 4 1
5 3 2
5 3 1 1
5 2 2 1
5 2 1 1 1
5 1 1 1 1 1
4 4 2
4 4 1 1
4 3 3
4 3 2 1
4 3 1 1 1
4 2 2 2
4 2 2 1 1
4 2 1 1 1 1
4 1 1 1 1 1 1
3 3 3 1
3 3 2 2
3 3 2 1 1
3 3 1 1 1 1
3 2 2 2 1
3 2 2 1 1 1
3 2 1 1 1 1 1
3 1 1 1 1 1 1 1
2 2 2 2 2
2 2 2 2 1 1
2 2 2 1 1 1 1
2 2 1 1 1 1 1 1
2 1 1 1 1 1 1 1 1
1 1 1 1 1 1 1 1 1 1
52
0 0 0 0 0
0 0 0 0 1
0 0 0 1 0
0 0 0 1 1
0 0 0 1 2
0 0 1 0 0
0 0 1 0 1
0 0 1 0 2
0 0 1 1 0
0 0 1 1 1
0 0 1 1 2
0 0 1 2 0
0 0 1 2 1
0 0 1 2 2
0 0 1 2 3
0 1 0 0 0
0 1 0 0 1
0 1 0 0 2
0 1 0 1 0
0 1 0 1 1
0 1 0 1 2
0 1 0 2 0
0 1 0 2 1
0 1 0 2 2
0 1 0 2 3
0 1 1 0 0
0 1 1 0 1
0 1 1 0 2
0 1 1 1 0
0 1 1 1 1
0 1 1 1 2
0 1 1 2 0
0 1 1 2 1
0 1 1 2 2
0 1 1 2 3
0 1 2 0 0
0 1 2 0 1
0 1 2 0 2
0 1 2 0 3
0 1 2 1 0
0 1 2 1 1
0 1 2 1 2
0 1 2 1 3
0 1 2 2 0
0 1 2 2 1
0 1 2 2 2
0 1 2 2 3
0 1 2 3 0
0 1 2 3 1
0 1 2 3 2
0 1 2 3 3
0 1 2 3 4
```

**Test 5** — Another large case

```input
2 3

```

```output
2
2
1 1
5
0 0 0
0 0 1
0 1 0
0 1 1
0 1 2
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Beads on a ring</summary>

#### 04 · Beads on a ring

Print how many necklaces of length `n` over `k` letters there are, the necklaces in order, and the de Bruijn sequence.

Two integers `n k`.

**Sample input**

```input
4 2

```

**Sample output**

```output
6
0000
0001
0011
0101
0111
1111
0000100110101111
```

<details class="spoiler">
<summary>Hint for 04</summary>

Track the Lyndon prefix length.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
3 3

```

```output
11
000
001
002
011
012
021
022
111
112
122
222
000100201101202102211121222
```

**Test 2** — An edge case

```input
1 4

```

```output
4
0
1
2
3
0123
```

**Test 3** — A random case

```input
6 2

```

```output
14
000000
000001
000011
000101
000111
001001
001011
001101
001111
010101
010111
011011
011111
111111
0000001000011000101000111001001011001101001111010101110110111111
```

**Test 4** — A larger case

```input
8 2

```

```output
36
00000000
00000001
00000011
00000101
00000111
00001001
00001011
00001101
00001111
00010001
00010011
00010101
00010111
00011001
00011011
00011101
00011111
00100101
00100111
00101011
00101101
00101111
00110011
00110101
00110111
00111011
00111101
00111111
01010101
01010111
01011011
01011111
01101111
01110111
01111111
11111111
0000000010000001100000101000001110000100100001011000011010000111100010001001100010101000101110001100100011011000111010001111100100101001001110010101100101101001011110011001101010011011100111011001111010011111101010101110101101101011111011011110111011111111
```

**Test 5** — Another large case

```input
4 3

```

```output
24
0000
0001
0002
0011
0012
0021
0022
0101
0102
0111
0112
0121
0122
0202
0211
0212
0221
0222
1111
1112
1122
1212
1222
2222
000010002001100120021002201010201110112012101220202110212022102221111211221212222
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The revolving door</summary>

#### 05 · The revolving door

Print all `k`-element subsets of `1..n` so that each differs from the last by one exchange: the list for `n-1, k`, then the reversed list for `n-1, k-1` with `n` added.

Two integers `n k`.

**Sample input**

```input
4 2

```

**Sample output**

```output
1 2
2 3
1 3
3 4
2 4
1 4
```

<details class="spoiler">
<summary>Hint for 05</summary>

Follow the recursion exactly.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
5 3

```

```output
1 2 3
1 3 4
2 3 4
1 2 4
1 4 5
2 4 5
3 4 5
1 3 5
2 3 5
1 2 5
```

**Test 2** — An edge case

```input
3 3

```

```output
1 2 3
```

**Test 3** — A random case

```input
6 2

```

```output
1 2
2 3
1 3
3 4
2 4
1 4
4 5
3 5
2 5
1 5
5 6
4 6
3 6
2 6
1 6
```

**Test 4** — A larger case

```input
7 4

```

```output
1 2 3 4
1 2 4 5
2 3 4 5
1 3 4 5
1 2 3 5
1 2 5 6
2 3 5 6
1 3 5 6
3 4 5 6
2 4 5 6
1 4 5 6
1 2 4 6
2 3 4 6
1 3 4 6
1 2 3 6
1 2 6 7
2 3 6 7
1 3 6 7
3 4 6 7
2 4 6 7
1 4 6 7
4 5 6 7
3 5 6 7
2 5 6 7
1 5 6 7
1 2 5 7
2 3 5 7
1 3 5 7
3 4 5 7
2 4 5 7
1 4 5 7
1 2 4 7
2 3 4 7
1 3 4 7
1 2 3 7
```

**Test 5** — Another large case

```input
5 1

```

```output
1
2
3
4
5
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Counting the rings</summary>

#### 06 · Counting the rings

Print the number of necklaces and the number of Lyndon words of length `n` over `k` letters.

Two integers `n k`.

**Sample input**

```input
4 2

```

**Sample output**

```output
6 3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Burnside with gcd; Mobius for the aperiodic ones.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
6 2

```

```output
14 9
```

**Test 2** — An edge case

```input
1 3

```

```output
3 3
```

**Test 3** — A random case

```input
12 2

```

```output
352 335
```

**Test 4** — A larger case

```input
8 3

```

```output
834 810
```

**Test 5** — Another large case

```input
4 4

```

```output
70 60
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the arrows in [[CMB-06.01]].
- Task 02: the formula in [[CMB-06.02]].
- Task 03: canonical spellings in [[CMB-06.03]].
- Task 04: the period in [[CMB-06.04]].
- Task 05: the revolving door in [[CMB-06.01]].
- Task 06: the counting formulas in [[CMB-06.04]].
