## The 60-second version

**Combinatorics IV** is about counting objects that hide a structure: symmetry, forbidden sets, floors and ceilings, trees, loops, groups and sums of choices. Eight moves cover it.

1. **Symmetry.** Average over the moves. A loop of length L is all one colour ([[CMB-05.01]]).
2. **Too many forbidden conditions.** Count conditions by size with a DP, then apply the alternating sum ([[CMB-05.02]]).
3. **Walls.** Mirror the bad walk. One wall is one binomial, two walls are a row of them ([[CMB-05.03]]).
4. **Labelled trees.** There are n^(n-2), because a tree is a word of length n-2 ([[CMB-05.04]]).
5. **One arrow out of each point.** Choose the loop points, permute them, hang a forest ([[CMB-05.05]]).
6. **Groups or cycles.** The newest item is alone or not: the two Stirling recurrences ([[CMB-05.06]]).
7. **Any number of groups.** Choose who is with the newest item: Bell numbers ([[CMB-05.07]]).
8. **Independent choices.** Multiply polynomials; divide to undo ([[CMB-05.08]]).

### One-minute example

How many ways are there to join 4 labelled towns into a tree? Every tree is a word of length 2 over 4 letters. So there are 16. No search, no drawing.

## Use this when

- The statement says objects are **the same under rotation or reflection**.
- There are **many forbidden events**, but they overlap only with near neighbours.
- A count is restricted to paths that **never cross a line** or stay in a band.
- It counts **labelled trees**, forests or functions.
- It counts **splits into groups** or permutations by cycles.
- A knapsack of counts needs **items removed** or structures made of **connected pieces**.

Choose something else when the objects are unlabelled, when conditions form a general graph, or when the question asks for a maximum. Then look at bitmask DP, matrices or a search.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "up to rotation", "bracelet" | orbit average | [[CMB-05.01]] |
| "no guest on a chair they refuse", thousands of rules | rook DP | [[CMB-05.02]] |
| "never behind", "between floor and ceiling" | reflection | [[CMB-05.03]] |
| "labelled tree", "given edges" | Prüfer, blobs | [[CMB-05.04]] |
| "each node points to one node" | cycles plus forest | [[CMB-05.05]] |
| "exactly k groups", "k cycles", "sum of powers" | Stirling | [[CMB-05.06]] |
| "split into any number of groups" | Bell | [[CMB-05.07]] |
| "remove one item", "connected ones" | series | [[CMB-05.08]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[CMB-05.01]] | Cycle index, Pólya, cube and bracelet counts |
| [[CMB-05.02]] | Rook numbers, exactly-k formula |
| [[CMB-05.03]] | Ballot theorem, cycle lemma, two walls |
| [[CMB-05.04]] | Encoding and decoding, degree and blob formulas |
| [[CMB-05.05]] | Functional graphs, cycle types, allowed lengths |
| [[CMB-05.06]] | Both Stirling triangles, power sums |
| [[CMB-05.07]] | Bell triangle, growth strings, unranking |
| [[CMB-05.08]] | Factors, division, exponential formula |

The lessons build on each other only lightly. Read .04 before .05, and .06 before .07. The rest can be taken in any order.

## When you're stuck on a problem like this

1. **Brute-force small sizes first.** Print the first few answers. 1, 1, 2, 5, 15 means Bell; 1, 3, 16, 125 means trees.
2. **Ask what is labelled.** Labelled people, unlabelled tables? This decides between k^n, k!·S(n,k) and S(n,k).
3. **Ask what "the same" means.** If two descriptions count once, name the moves.
4. **Look for one special item.** The newest guest, item 1, the first bad step.
5. **Ask which conditions can happen together.** If only neighbours clash, a line DP will count the sets.
6. **Think of the sizes.** A sum over subsets is dead past 25; a sum over sizes is not.
7. **Check the empty case.** n = 0, one vertex, no walls. Many formulas have an inverse hiding there.

## Cheat card

| You want | You write |
|---|---|
| Orbits of colourings | average over moves of product of `(1 + x^len)` or `k^loops` |
| Cube faces, k colours | `(k^6 + 3k^4 + 12k^3 + 8k^2) / 24` |
| No forbidden events | `sum (-1)^j r_j (n-j)!` |
| Exactly k events | `sum_{j>=k} (-1)^(j-k) C(j,k) r_j (n-j)!` |
| Never below -t | `C(a+b,b) - C(a+b,b-t-1)` |
| Strictly ahead | `(a-b)/(a+b) * C(a+b,a)` |
| Two walls | images `e + 2kW` minus `2(lo-1) - e + 2kW`, `W = hi-lo+2` |
| Labelled trees | `n^(n-2)`; with blobs `n^(c-2) * product of sizes` |
| Functions with c loop points | `C(n,c) * c! * c * n^(n-c-1)` |
| Cycle type | `n! / product(L^c_L * c_L!)` |
| Groups / cycles | `S = kS + S'`, `c = (n-1)c + c'` |
| Bell | `B(n+1) = sum C(n,k) B(k)` |
| Coin, once / any / undo | down `+=`, up `+=`, up `-=` |
| Connected from all | `d_n = h_n - sum C(n-1,k-1) d_k h_(n-k)` |

**Numbers to remember.** Bell: `1, 1, 2, 5, 15, 52, 203`. Cayley: `1, 1, 3, 16, 125`. Ballot with three votes each, ties allowed: `5`.

**The three most common bugs.** Counting a loop as free beads. Inverting `n` when only one blob is left. Running a knapsack loop in the wrong direction.

**Snippets.** `inventory`, `pick_refusals`, `walks_between`, `decode` and `trees_containing`, `allowed_functions`, `Stirling`, `grouping`, `add_kind` and `remove_kind`.

### Practice assignment · Seven problems

Seven original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · Gold in the bracelet

A bracelet has `n ≤ 60` beads in a ring, exactly `r` of them gold. Two bracelets are the same design if one can be turned or flipped into the other. Print the number of designs. Input `n r`.

```input
6 3
```

```output
3
```

Six beads with three gold: the three designs are `111000`, `110100` and `101010`.

<details class="answer">
<summary>Hint</summary>

Grow the 2n moves from one turn and one flip. For each, multiply one factor per loop. See [[CMB-05.01]].

</details>

<details>
<summary>02 · At most one grudge</summary>

Guests `0..n-1` sit on chairs `0..n-1`, one each. Guest `i` has a grudge against chair `i` if character `i` of the first string is 1, and against chair `i+1` if character `i` of the second is 1. The last character of the second string means nothing. Count seatings where **at most one** guest is on a chair they grudge. Input `n` and the two strings, `n ≤ 2000`. Output modulo 1000000007.

```input
3 111 111
```

```output
2
```

Three guests who grudge every chair they can: one seating is free of grudges and one more has exactly one guest on a grudged chair.

<details class="answer">
<summary>Hint</summary>

Rook numbers along the staircase, then add the counts for exactly 0 and exactly 1. Keep switched-off cells in the order. See [[CMB-05.02]].

</details>
</details>

<details>
<summary>03 · Touch the roof</summary>

A performer starts at height 0 and makes `n ≤ 10^6` moves of one unit up or down. The height stays in `[0, h]`, ends at 0, and reaches `h` at least once. Count the routines modulo 1000000007. Input `n h`, with `h ≥ 1`.

```input
4 2
```

```output
1
```

Four moves with roof 2: only `up up down down` and `up down up down` stay legal, and just the first reaches 2.

<details class="answer">
<summary>Hint</summary>

Count with roof `h`, then subtract the count with roof `h-1`. See [[CMB-05.03]].

</details>
</details>

<details>
<summary>04 · Cables already laid</summary>

Villages are `1..n`, with `k` cables already laid. Count the trees on all villages that use every laid cable, modulo `m`. A loop among laid cables gives 0, and a repeated cable is a loop. Input `n k m`, then the cables. `n ≤ 200000`, `m ≤ 10^9`.

```input
4 1 1000 1 2
```

```output
8
```

The laid cable 1–2 makes blobs of sizes 2, 1, 1, so the count is 4 to the power 1, times 2, which is 8.

<details class="answer">
<summary>Hint</summary>

Union-find gives blob sizes. The modulus need not be prime, so never divide. Handle a single blob separately. See [[CMB-05.04]].

</details>
</details>

<details>
<summary>05 · Machines with short loops</summary>

A machine maps each of `n ≤ 3000` states to one state. Count the machines in which every loop has a length from a given list. Input `n k`, then `k` lengths. Output modulo 1000000007.

```input
3 1 1
```

```output
16
```

With 3 states and only loops of length 1, the machine is a rooted forest: 16 of them.

<details class="answer">
<summary>Hint</summary>

Count permutations of the loop states with allowed lengths, then hang a forest. See [[CMB-05.05]].

</details>
</details>

<details>
<summary>06 · The k-th set of tables</summary>

People `0..n-1` are split into exactly `b` unmarked tables, `n ≤ 25`. Person 0 gets label 0 and each later person a used label or the next unused one. Among all label sequences with exactly `b` tables, in dictionary order, print the one at 0-based position `index`, or `-1`. Input `n b index`.

```input
4 2 3
```

```output
0 1 0 0
```

For four people at two tables there are 7 sequences: `0001 0010 0011 0100 0101 0110 0111`. Position 3 is `0100`.

<details class="answer">
<summary>Hint</summary>

Count completions from (items left, tables used), ending with exactly `b`. Walk as in [[CMB-05.07]] and [[CMB-05.06]].

</details>
</details>

<details>
<summary>07 · Sold-out coins</summary>

There are `m ≤ 2000` coin kinds, kind `i` with weight `w` and at most `c` coins. For each kind in turn, print the number of ways to make `S ≤ 5000` with all the **other** kinds. Input `S m`, then `m` lines `w c`. Output `m` numbers modulo 1000000007.

```input
4 3 1 2 2 2 3 1
```

```output
1 1 2
```

Without weight 1, only weights 2 and 3 remain and one way makes 4, which is `2+2`. Without weight 2 the choices are `1+3` alone. Without weight 3 they are `2+2` and `2+1+1`.

<details class="answer">
<summary>Hint</summary>

Multiply all factors into one table, then divide one factor out of a copy each time. See [[CMB-05.08]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| A count comes out as a fraction | [[CMB-05.01]] |
| Signs flip or terms are missed | [[CMB-05.02]] and [[CMB-05.03]] |
| Tree or forest counts are off by a factor of n | [[CMB-05.04]] |
| Function counts do not add to n^n | [[CMB-05.05]] |
| Labelled and unlabelled confused | [[CMB-05.06]] and [[CMB-05.07]] |
| A removed item gives negative counts | [[CMB-05.08]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| Concrete Mathematics | [[book:CM:270|§6.1 (p. 257)]] | Both Stirling triangles and their identities |
| generatingfunctionology | [[book:GFO:78|ch. 3 (p. 73)]] | The exponential formula and labelled trees |
| CPH | [[book:CPH:224|p. 214]] | Burnside and Cayley in brief |
| Guide to CP | [[book:GCP:181|§11.2.4 (p. 170)]] | The same, with Prüfer codes |
| Arndt | [[book:ARN:366|ch. 17 (p. 354)]] | Generating set partitions |
| MCS | [[book:MCS:743|ch. 16 (p. 735)]] | Generating functions from the start |
