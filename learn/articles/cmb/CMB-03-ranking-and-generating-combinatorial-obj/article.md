## The 60-second version

**Ranking counts the objects before a given object. Unranking constructs the object at a given position.** When every prefix choice leaves a known number of completions, skip those entire blocks using counting.

- For distinct permutations, each choice at a position leaves a factorial number of suffixes. Divide by that factorial to unrank, or count smaller unused labels and multiply by the factorial to rank ([[CMB-03.01]], [[CMB-03.02]]).
- To list combinations in lexicographic order, increase the rightmost element that can still move, then reset the suffix to its smallest legal values ([[CMB-03.03]]).
- To walk every subset with one bit changed between neighbours, use binary reflected Gray code. Its index-to-mask formula is i XOR (i shifted right by one) ([[CMB-03.04]]).

Choose the ordering before writing code. A permutation is a sequence of distinct items. A combination is a set stored as an increasing sequence. A Gray code is an ordering designed to make transitions small. These descriptions refer to different requirements.

## Use this when

The problem asks for a particular arrangement by its numeric position, or the position of a given arrangement. Full enumeration is often too expensive because n! grows rapidly. The counting solution directly chooses a block rather than walking past every object inside it.

The problem asks you to enumerate only choices of a given size. A fixed-size increasing tuple represents each team once. Unlike a sequence of chosen items, the order inside the team is irrelevant. The lexicographic successor visits these tuples in a predictable order without storing previous results.

The task involves updating a score for every subset. If the score can be maintained by inserting or removing an item, flipping one bit at a time reduces work. The Gray traversal still has 2^n states. Check that this many iterations fit. It may save a factor of n without solving the underlying exponential growth.

## When you're stuck on a problem like this

1. Write down the representation. For a permutation, every label appears exactly once and position matters. For a combination, only membership matters. For a mask, define which item corresponds to bit zero.
2. Decide which ordering the question uses. Lexicographic comparisons depend on the first differing item. Colex order compares the largest differing label. Numeric mask order depends on bit significance. The word "next" is ambiguous until the ordering is fixed.
3. Decide whether you need to construct every object, find one object by rank, or obtain a count. When only one object is requested, calculate how many objects each choice skips. When all objects are requested, estimate the output size. When only a count is requested, a generation algorithm may waste nearly all its work.
4. Convert rank bases at the input and output boundaries. In these lessons zero-based rank means the number of objects before the target. Rank zero is the first object. A one-based input must be positive and should be reduced by one exactly once.
5. Determine what remains after choosing a prefix. For a distinct permutation, the remaining labels form a sorted list. For a combination, only greater labels are allowed. For repeated symbols, use remaining multiplicities to calculate unequal block sizes.
6. Verify the largest factorial or binomial count before calculating it. A valid answer may fit in 64 bits while a naive intermediate product does not. Use a capped count when the only comparison needed is whether a block exceeds a bounded rank.
7. Decide whether each update depends on the entire object or on what changed. If the answer changes cheaply when one mask bit flips, Gray ordering is worth considering. If the output must be lexicographic, you cannot replace that requirement with a convenient traversal.
8. Build a tiny independent oracle. Enumerate three or four items with next_permutation or an explicit set of masks. Test the empty subset, the first rank, the last rank, and conversions in both directions. Check the ordering, not only the number of results.

Here is a way to recover the rank method from memory. Ask which permutations precede the target. Each one first differs at a unique position. At that position it chooses a smaller unused value. Count the possible suffixes for each smaller choice. Sum those disjoint blocks. To recover the inverse method, find the block containing the given rank and reduce the rank to an offset inside the block. These arguments work together because the same blocks are being counted in both directions.

When a successor procedure feels difficult, list six or ten objects by hand. Circle the first position that changed between two neighbouring objects. The changed position usually identifies the movement rule. Check whether later positions must restart at their smallest choices. In a combination, they do. In a reflected Gray sequence, the goal is a small change, so it uses a different ordering.

## Cheat card

| Task | Rule | Typical cost |
|---|---|---|
| rank distinct permutation | sum smaller-unused count times factorial of suffix length | O(n^2) vector; O(n log n) count tree |
| unrank permutation | quotient gives index, remainder gives suffix rank | O(n^2) vector |
| next k-combination | rightmost c[i] below n-k+i+1; increment and reset | O(k) |
| binary reflected Gray code | g = i XOR (i>>1) | O(1) per word |
| inverse Gray code | XOR shifted copies of g | O(word width) |

Use a 64-bit exact factorial rank only for n up to 20. An unsigned type does not prevent overflow when a factorial exceeds its range. In the vector methods, the choice index refers to the remaining sorted list. In combination generation, initialise the first choice before advancing. In Gray generation, guard shifts and do not enumerate more masks than the constraints permit.

### Book shelf

Read [[book:ARN:244|Matters Computational, PDF pages 244-256]] for factorial representations and permutation generation. [[book:ADM:527|Skiena, PDF pages 527-537]] discusses ranking, unranking and generation. For combinations and ordering conventions see [[book:ARN:188|Matters Computational, PDF pages 188-191]] and the wider generation discussion. [[book:ARN:53|Matters Computational, PDF pages 53-60]] develops the reflected Gray formula and inverse.

### Before practice

The problems below test four independent abilities. The first asks you to construct an object from its rank. The second reverses that process. The third asks for one successor of an increasing tuple. The fourth decodes a mask from a Gray traversal. For each one, write the contract and numeric range before the implementation. A sample can pass even when the program uses an incorrect ordering. Test the beginning and end of each sequence, and check the complexity against the maximum constraints. Try to explain why each algorithm stops, and why every skipped block contains precisely the number of possibilities you claim.

### Practice assignment

#### Task 01: Order number

Read n and zero-based rank r. Print the lexicographic permutation of 1 through n at rank r.

**Constraints.** 1 <= n <= 20; 0 <= r < n!.

**Output.** Print the n distinct labels separated by spaces.

**Sample input**

```input
4 13

```

**Sample output**

```output
3 1 4 2
```

For four labels and rank 13, the rank lies in the block beginning with 3, with residual rank one; the permutation is 3 1 4 2.

<details class="spoiler">
<summary>A hint for task 01</summary>

Divide by the number of possible suffix arrangements.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0

```

```output
1
```

```input
3 0

```

```output
1 2 3
```

```input
3 5

```

```output
3 2 1
```

```input
5 72

```

```output
4 1 2 3 5
```

</details>

<details class="spoiler">
<summary>Task 02: Report the rank</summary>

Read n and a permutation of 1 through n. Print its zero-based lexicographic rank.

**Constraints.** 1 <= n <= 20; the input contains each label exactly once.

**Output.** Print one decimal integer.

**Sample input**

```input
5
4 2 5 1 3

```

**Sample output**

```output
82
```

4 2 5 1 3 skips 72, 6 and 4 earlier arrangements, giving 82.

<details class="spoiler">
<summary>A hint for task 02</summary>

At each position count only smaller labels that remain unused.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1
1

```

```output
0
```

```input
3
1 2 3

```

```output
0
```

```input
3
3 2 1

```

```output
5
```

```input
3
2 1 3

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 03: Next inspection team</summary>

Read n and k, then a strictly increasing k-element combination of 1 through n. Print its immediate lexicographic successor, or -1 if it is the final combination.

**Constraints.** 1 <= n <= 200000; 0 <= k <= n.

**Output.** Print the successor as space-separated labels, or -1.

**Sample input**

```input
5 3
1 4 5

```

**Sample output**

```output
2 3 4
```

For n=5, k=3, 1 4 5 advances the first position and resets the suffix to give 2 3 4.

<details class="spoiler">
<summary>A hint for task 03</summary>

Find the last position that leaves room to increase.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
1 0


```

```output
-1
```

```input
1 1
1

```

```output
-1
```

```input
6 2
2 4

```

```output
2 5
```

```input
5 3
3 4 5

```

```output
-1
```

</details>

</details>

<details class="spoiler">
<summary>Task 04: Decode the switch log</summary>

Read an unsigned integer g representing a binary reflected Gray mask. Print its ordinary binary index as a decimal integer.

**Constraints.** 0 <= g < 2^63.

**Output.** Print the index in decimal.

**Sample input**

```input
11

```

**Sample output**

```output
13
```

Mask 11 in decimal is binary 1011, whose index is binary 1101, decimal 13.

<details class="spoiler">
<summary>A hint for task 04</summary>

Recover binary bits from the highest bit towards zero.

</details>

<details class="spoiler">
<summary>More boundary cases</summary>

```input
0

```

```output
0
```

```input
1

```

```output
1
```

```input
3

```

```output
2
```

```input
7

```

```output
5
```

</details>

</details>

### Where to return if you get stuck

Task 01: revisit the factorial block table in [[CMB-03.01]].

Task 02: return to the first-difference proof in [[CMB-03.02]].

Task 03: revisit the upper-bound derivation in [[CMB-03.03]].

Task 04: revisit the prefix-XOR proof in [[CMB-03.04]].
