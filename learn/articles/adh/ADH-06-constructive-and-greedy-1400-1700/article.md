## The 60-second version

**Constructive problems ask you to build an answer, or to show none exists.** Greedy problems ask you to make choices that never need to be taken back. The same nine ideas serve both.

- **Work backwards.** The last step is often the only visible one. Peel it off and face a smaller problem of the same kind.
- **Count before you build.** Parity, totals and colours can prove "impossible" in a line. Then a construction proves "possible".
- **Exchange.** Take a best answer, swap two neighbours that disagree with your rule, and show nothing got worse.
- **Repair on graphs.** Make a move that strictly improves a whole number with a ceiling. When no move exists, you are done.
- **Trees and permutations.** Remove one leaf or one item and recurse.
- **Draw it.** A bar chart or a distance and time picture shows what a list of numbers hides.
- **Recast it.** Cards become roads, pairs become points.
- **Change the view.** Follow what does not interact: ghosts instead of beads.
- **Use symmetry.** Extremes pin the mirror. If there is none, invent one by reflecting.

A proof has two halves. Show that nothing better, or nothing at all, is possible. Then show that your method reaches that limit.

## Use this when

Look for these signs in a statement.

- "Print any valid answer" or "print NO if impossible". Suspect a necessary condition and a matching construction.
- Operations that overwrite earlier ones, or a process whose last step leaves the clearest mark. Think backwards.
- "Arrange", "order", or "schedule" to make a maximum or total as small as possible. Try an exchange argument and then sort.
- "Split", "colour", "assign" with a local condition. Try repairing moves with a rising count.
- A tree, a permutation, or a degree list. Peel a leaf or follow cycles.
- Many objects that interact when they meet. Ask whether identities can be swapped to make them independent.
- Numbers that form a shape: heights, intervals, times. Draw them.

The limits matter too. n up to 200,000 rules out search. A tiny limit such as n ≤ 8 means the setter allows brute force, which is also your tool for checking a guess.

This topic is level L4. It assumes sorting, sets, queues, basic graph storage and loops from the earlier articles, such as [[ADH-04.04]] for constructions on strings and [[GRD-02.02]] for exchange arguments.

## When you're stuck on a problem like this

Work through these questions in order. Spend a few minutes on each, then move on.

1. **What can never happen?** Count something every move changes by a fixed amount or keeps the same. Test parity, sums modulo small numbers, colour counts and totals of degrees. If the requested end violates it, the answer is no.
2. **What does the smallest case look like?** Solve n = 1, 2, 3, 4 by hand or with a brute force. Look for which cases fail and what the successful ones share.
3. **What is the last step?** If you can name the final move, remove it. Does the smaller problem have the same form? If not, choose a different "last thing".
4. **Which element is extreme?** The largest, smallest, leftmost, longest or first often has only one possible role. Handle it first.
5. **What happens when two neighbours swap?** Write the cost of both orders for two items with small numbers. If one order is never worse, derive the sort key and sweep.
6. **Can a small repair always help?** Define a bad spot, move one object, and count what strictly improves. Make sure the count has a ceiling.
7. **Can I say it in another language?** Turn objects with two choices into edges, pairs into points, conditions into differences.
8. **Draw it.** Put time across the page and position up. Draw the heights as columns. Draw a small graph.
9. **Is there symmetry?** If the object is symmetric, study half. If it is not, reflect or rotate to make the problem symmetric.

When you believe you have an answer, test it against brute force on tiny inputs before submitting. For construction problems, compare with a **checker** that verifies the promise, not a fixed expected output, because many answers may be valid. See [[ADH-01.05]] for hunting counterexamples.

### A debugging routine for constructions

A construction that fails usually fails at a boundary. Test n = 1 and n = 2 first. Then test the smallest case on each side of your parity rule. Then check inputs that make a step empty, such as a tree with no vertex of degree two or more. Print the answer and re-read the statement's conditions one at a time against it. Write the verifier before the solution when you can; it forces you to state the promise exactly.

When a greedy rule fails, shrink the failing input until you can see the two choices that matter. The smallest failure tells you which quantity your key forgot. A rule that sorted by one field usually needs a combination of two.

### Lesson map

| If you need to... | Go to |
|---|---|
| undo overwriting steps | [[ADH-06.01]] |
| decide possible or impossible | [[ADH-06.02]] |
| prove a sort order | [[ADH-06.03]] |
| repair a graph split | [[ADH-06.04]] |
| build a tree or permutation | [[ADH-06.05]] |
| see a lower bound in a picture | [[ADH-06.06]] |
| translate the problem | [[ADH-06.07]] |
| ignore identities | [[ADH-06.08]] |
| reflect and pair | [[ADH-06.09]] |

### Book shelf

[[book:ZTZ:65|Zeitz, pages 65-73]] covers drawing pictures, recasting and changing your point of view, and [[book:ZTZ:75|pages 75-85]] covers symmetry and the pairing tool. [[book:ENG:53|Engel, pages 53-72]] presents the extremal principle with many worked proofs. [[book:ENG:219|Engel, pages 219-234]] shows induction as a way to build objects. The lessons here use their own examples; try the book problems afterwards.

## Cheat card

| Idea | First line to write | Check |
|---|---|---|
| backwards | which last step is visible? | removing it leaves the same kind of problem |
| parity and counting | what does one move change? | then construct when the test passes |
| exchange | cost of AB against BA | others unaffected, rule transitive |
| repair | what rises on each move? | strict rise and a ceiling |
| trees | sum of degrees = 2(n−1) | n = 1 separate |
| permutations | cycles; fewest swaps = n − cycles | inversions lie in 0..n(n−1)/2 |
| picture | rises in a skyline | lower bound and construction meet |
| recast | cards to edges | each component: edges = vertices |
| view | ghosts keep times, order keeps names | ties |
| symmetry | extremes fix the mirror | work with twice the axis |

### Practice assignment

Five tasks, easiest first. Write each as a complete program. The sample is visible and more cases sit in the local checker. Hints are folded. Do not look at them until you have tried for a while. A solution passing the checker is evidence, not proof.

#### Task 01 · Front door, back door

A list started as [1]. Then the numbers 2, 3, ..., n were added one by one, each either at the front or at the back. You see the final list. Find which choices were made.

**Input.** n, then the n numbers of the list. 2 ≤ n ≤ 200000; the list contains 1 to n once each.

**Output.** `YES` and, on the next line, n − 1 letters, `F` or `B`, for the numbers 2 to n. If no sequence works, print `NO`.

**Sample.**

```input
4
3 1 2 4
```

```output
YES
BFB
```

2 went to the back, then 3 to the front, then 4 to the back.

<details class="spoiler">
<summary>A hint for task 01</summary>

Which number could you remove without asking about the others? Where must it be?

</details>

<details>
<summary>More cases to try</summary>

The list 1 2 gives B. The list 2 1 gives F. The list 1 3 2 is impossible.

```input
3
1 3 2
```

```output
NO
```

</details>

If stuck, return to [[ADH-06.01]].

<details>
<summary>Task 02 · Exactly f in their seats</summary>

Among the permutations of 1 to n, consider those with exactly f positions i holding the number i. Print the smallest one in dictionary order, or `NO` if none exists.

**Input.** n and f, with 1 ≤ n ≤ 100000 and 0 ≤ f ≤ n.

**Output.** n numbers on one line, or `NO`.

**Sample.**

```input
5 2
```

```output
1 2 4 5 3
```

The first two positions keep 1 and 2, and the other three are all moved.

<details class="spoiler">
<summary>A hint for task 02</summary>

Count first: can exactly n − 1 numbers stay put? Then ask what the smallest way to move everyone else is, in groups of two and three.

</details>

<details>
<summary>More cases to try</summary>

```input
4 3
```

```output
NO
```

```input
1 0
```

```output
NO
```

</details>

If stuck, return to [[ADH-06.02]] and [[ADH-06.05]].

</details>

<details>
<summary>Task 03 · Order of the potion bench</summary>

A liquid starts with strength x. There are n jars. Jar (a, b) turns strength v into a · v + b. Use every jar exactly once, in an order you choose, and report the largest final strength.

**Input.** x and n, then n lines with a and b. 0 ≤ x ≤ 1000, 1 ≤ n ≤ 15, 1 ≤ a ≤ 10, 1 ≤ b ≤ 1000. The answer fits in `long long`.

**Output.** One number.

**Sample.**

```input
1 2
2 1
1 5
```

```output
13
```

Adding first, then doubling, gives (1 + 5) · 2 + 1 = 13.

<details class="spoiler">
<summary>A hint for task 03</summary>

Compare two neighbouring jars and ask which order gives the larger value. The starting strength should cancel out of the comparison. Then check what your rule says about jars with a = 1.

</details>

<details>
<summary>More cases to try</summary>

```input
0 2
10 1
2 9
```

```output
91
```

```input
3 3
1 4
1 7
3 1
```

```output
43
```

</details>

If stuck, return to [[ADH-06.03]].

</details>

<details>
<summary>Task 04 · Switching roads</summary>

A tree has n towns and n − 1 two-way roads, numbered 1 to n − 1 in input order. You are given k towns. Choose a set of roads so that the towns touching an odd number of chosen roads are exactly the given k towns.

**Input.** n, then n − 1 lines u v, then k, then the k distinct towns. 1 ≤ n ≤ 100000.

**Output.** The number of chosen roads, then their numbers in increasing order. Print `-1` if no set works. An empty set is printed as `0`.

**Sample.**

```input
4
1 2
2 3
3 4
2
1 4
```

```output
3
1 2 3
```

On the path 1 − 2 − 3 − 4, choosing all three roads makes only towns 1 and 4 odd.

<details class="spoiler">
<summary>A hint for task 04</summary>

A leaf has one road. Its state decides that road. What is left after you remove the leaf? Count the marked towns before you start.

</details>

<details>
<summary>More cases to try</summary>

```input
4
1 2
2 3
3 4
1
2
```

```output
-1
```

```input
5
1 2
1 3
1 4
1 5
4
2 3 4 5
```

```output
4
1 2 3 4
```

</details>

If stuck, return to [[ADH-06.02]] and [[ADH-06.05]].

</details>

<details>
<summary>Task 05 · The turning picture</summary>

You have n distinct points with whole coordinates. Is there a centre such that a half turn about it maps the set onto itself?

**Input.** n, then n lines x y. 1 ≤ n ≤ 200000, coordinates between −10^9 and 10^9.

**Output.** `YES` followed by twice the x and twice the y of the centre, or `NO`.

**Sample.**

```input
4
0 0
4 2
1 3
3 -1
```

```output
YES 4 2
```

The centre is (2, 1), so twice it is (4, 2).

<details class="spoiler">
<summary>A hint for task 05</summary>

A half turn reverses the dictionary order of points. What must the first point be paired with?

</details>

<details>
<summary>More cases to try</summary>

```input
3
0 0
1 1
2 0
```

```output
NO
```

```input
2
0 0
1 0
```

```output
YES 1 0
```

</details>

If stuck, return to [[ADH-06.09]] and [[ADH-06.08]].

</details>

### Where to return if you get stuck

Task 01 uses peeling from [[ADH-06.01]]. Task 02 uses a counting test and a construction from [[ADH-06.02]]. Task 03 is an exchange argument, [[ADH-06.03]]. Task 04 mixes parity and tree peeling, [[ADH-06.05]]. Task 05 uses extremes and symmetry, [[ADH-06.09]].
