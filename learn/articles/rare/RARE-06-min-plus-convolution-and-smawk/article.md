## The 60-second version

**Min-plus convolution asks for the cheapest way to split every total between two price lists.** For arrays `a` and `b` it produces `c[k]`, the smallest `a[i] + b[j]` with `i + j = k`. Computing it directly costs one addition for every pair of entries.

No general fast transform exists, because a minimum cannot be undone the way a sum can. Speed comes from shape:

- **Both arrays convex:** merge their slope lists. Linear time, a dozen lines.
- **One array convex, the other arbitrary:** the table of candidates is Monge, so the best column only moves rightwards. SMAWK finds every row minimum in linear time; divide and conquer does it with one extra logarithm and less code.
- **Neither:** none of this applies. Look for bounded values, a few convex pieces, or small limits.

The full lesson is [[RARE-06.01]]. It builds on fast convolution from [[ALG-04]] by contrast: ordinary convolution is fast for every input, this one is not.

## Use this when

**The statement combines two resources** and asks for the best result for every total amount: two shops, two machines, two subtrees of a tree.

**A dynamic program has the form** `new[k] = min over i of old[i] + cost[k - i]`, and `cost` has non-decreasing differences. The words "each further unit costs at least as much as the one before" are the usual sign.

**A maximisation has diminishing returns.** Each further item of the same kind adds no more than the previous one. That is concavity, and after negating the values it is the convex case.

**A cost matrix satisfies the quadrangle inequality** and you need the best column for each row. SMAWK solves that directly, with the matrix given as a function.

**Not this article:**

- Ordinary products of polynomials and counting pair sums: [[ALG-04]].
- A recurrence where row values depend on minima of earlier rows needs an online technique; plain SMAWK cannot read cells that do not exist yet.
- Limits of a few thousand: write the double loop.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write the quadratic transition.** Name the two indices and the total. If you cannot write it as a minimum or maximum over a split, this is a different problem.
2. **Print the differences** of each array on sample data and on your own reasoning about the model. Non-decreasing differences mean convex, non-increasing mean concave.
3. **Check the direction.** Minimum wants convex; maximum wants concave. The wrong combination does not merely run slowly, it gives wrong answers.
4. **Both shaped?** Merge slopes and stop.
5. **One shaped?** Put the shaped array in the `row - column` position. Use divide and conquer first; switch to SMAWK if the logarithm is too slow.
6. **Neither shaped?** Ask whether items can be grouped so that each group is shaped, for example by equal weight in a knapsack.
7. **Test the matrix property** by brute force on small inputs before trusting a proof: for adjacent rows and columns, the main diagonal sum must not exceed the other diagonal sum.
8. **Compare with the double loop** on thousands of random small inputs, including arrays of length one and many ties.

A useful warning sign: if a solution using a monotone best column passes the samples but fails a hidden test, the property was probably assumed and not true. Add an assertion that compares the two diagonals on random cells of your real input.

## Cheat card

| You see | Think |
|---|---|
| best split of k between two lists | min-plus convolution |
| each extra unit costs more, on both sides | merge the slopes |
| one side irregular, the other convex | SMAWK or divide and conquer |
| maximise with diminishing returns | negate, then convex |
| many convex tables merged up a tree | pool slopes, small to large |
| equal-weight items in a knapsack | one convolution per remainder class |
| Monge cost, offline rows | SMAWK on a value function |
| no structure at all | quadratic, or rethink the model |

**Costs.** All pairs: `n·m`. Slope merge: `n + m`. Divide and conquer on the best column: `(n + m) log(n + m)`. SMAWK: `n + m` evaluations.

**Three bugs to check before submitting.** The shaped array is passed as the second argument. Impossible cells are padded by continuing the convex array with a very steep slope, not by one constant. All sums are 64-bit and the padding cannot overflow for your actual lengths.

**Edge cases.** Either array of length one, all values equal, all slopes zero, negative values, and totals that only one split can reach.

### A note on the shape assumption

Convexity is a property of the whole array. A single dent is enough to break both methods, and the failure is quiet: the program prints a plausible array with a few entries that are too large. When the data come from the statement, the guarantee is usually written there. When they come from your own earlier computation, prove it. Sums and min-plus convolutions of convex arrays stay convex, so tables built only by those operations keep the property. Taking a pointwise minimum of two convex arrays does not keep it, and neither does adding the option of doing nothing at a fixed extra price. After any such step, either fall back to the method that needs only one shaped array, or split the table into shaped pieces and combine them one at a time.

### Modelling examples

**Scheduling on two machines.** Each machine slows down as it is loaded, so its total time grows faster with each extra job. Splitting a batch between them is a convex merge, and the answer for every batch size comes out together.

**Merging subtrees.** In a tree, suppose the best value of choosing `i` vertices inside one child is known for every `i`. Combining two children is exactly a convolution over the total. If a proof shows each child table is concave, merging slopes is enough, and the slopes can be kept in heaps, pouring the smaller into the larger.

**A layered dynamic program.** Splitting an array into `t` groups often gives `dp[t][k] = min over i of dp[t-1][i] + w(i, k)`. When `w` satisfies the quadrangle inequality, each layer is a row minima problem. The previous layer is already complete, so the matrix is available and SMAWK or divide and conquer applies to every layer in turn.

**A knapsack with three sizes.** Items weigh one, two or three. Sorting each weight class by value makes its prefix sums concave. The three classes can then be combined one remainder class at a time, with no table over individual items.

### How to verify the property

On random inputs produced by your model, build the quadratic table once and check two things: that the leftmost best column of each row never decreases, and that the diagonal inequality holds for adjacent cells. The second is stronger and is what SMAWK needs. A single failure means the model is wrong or an assumption was lost along the way, and it is far cheaper to find it this way than from a rejected submission.

### Practice assignment

Three tasks. The files are in the practice folder of this topic; solve each in its own file and run the checker named at the top.

#### 01 Two price lists

Both suppliers charge at least as much for each further unit as for the one before. Input: `n m`, then the two arrays. Output the `n + m - 1` cheapest totals.

```input
3 3
4 1 3
0 2 6

```

```output
4 1 3 5 9
```

#### 02 Bundles and a steady supplier

The first list quotes a price for exactly `i` units and follows no pattern; the second is convex. Input and output as in task 01.

```input
4 3
5 1 4 0
0 1 3

```

```output
5 1 2 0 1 3
```

#### 03 Leftmost minima

You are given a Monge matrix. Print for every row the column of its smallest value, taking the leftmost on ties, columns numbered from 0. Input: `n m`, then the rows.

```input
3 4
1 2 5 9
4 3 4 6
9 6 5 5

```

```output
0 1 2
```

### Where to return if you get stuck

- Task 01: the slope merge and its proof by picture in [[RARE-06.01]].
- Task 02: the reduction with convex padding in the same lesson.
- Task 03: the reduce, recurse and interpolate steps.
