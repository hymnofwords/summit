## The 60-second version

**Probability II** is about answering "how many, on average?" and "how long, on average?" without listing outcomes. Five moves cover most of it.

1. **Indicators.** Write the count as a sum of yes-or-no facts. The expected count is the sum of their chances, even when the facts are linked.
2. **Contributions.** For a total over all subsets or subarrays, ask what each element contributes, and count the structures that pay it.
3. **Levels.** For a maximum or minimum, add the chances of reaching each level: E[X] = P(X ≥ 1) + P(X ≥ 2) + ….
4. **States.** For waiting times, give each state one equation: one step plus the average of where you land. Solve them.
5. **Spread.** Variance is E[X²] − E[X]². Markov and Chebyshev turn mean and variance into ceilings on rare events.

Random permutations are a favourite testing ground: half of all pairs are inverted, and the expected number of cycles of length k is 1/k.

### One-minute example

Shuffle 10 names. How many people draw their own name, on average? Give each person a lamp "drew own name". Each lamp lights with chance 1/10. Ten lamps give 1. The lamps are linked, and linearity does not care.

## Use this when

- The statement says **expected number of** things, especially pairs, distinct values, blocks or fixed points.
- It asks for a **sum over all** subarrays, subsets, pairs or orderings, often modulo a prime.
- It asks for the expected **largest** or **smallest** of random draws.
- It describes a process that **continues until** something happens and may return to where it was.
- It asks how likely a result is far from its mean, or you need to judge a randomised method.

Choose something else when you need the full distribution, such as the chance of exactly k successes. Then count outcomes or run a DP over counts, as in [[PRB-01.07]].

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "expected number of pairs, colours, blocks" | indicators | [[PRB-02.01]] |
| "sum over all subarrays or subsets" | contributions | [[PRB-02.02]] |
| "expected maximum of the rolls" | tail sum | [[PRB-02.03]] |
| "expected flips until the pattern" | state equations | [[PRB-02.04]] |
| "random permutation: inversions, cycles" | symmetry | [[PRB-02.05]] |
| "variance", "at most what probability" | variance and bounds | [[PRB-02.06]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[PRB-02.01]] | One lamp per thing, column-wise adding, existence by averages |
| [[PRB-02.02]] | Owners, credits for subarrays, subsets and pairs |
| [[PRB-02.03]] | Level sums, maxima, minima, the gap argument |
| [[PRB-02.04]] | State equations, the a + bE₀ trick, Gaussian elimination |
| [[PRB-02.05]] | Inversions, cycles, erased permutations |
| [[PRB-02.06]] | Variance, covariance, Markov, Chebyshev |

Read them in order. If you already know linearity from [[PRB-01.06]], lesson .01 is a fast review with new patterns.

## When you're stuck on a problem like this

1. **Write the answer as a sum.** Sum of what, over what? If you cannot say it, you have not found the units yet.
2. **Ask about one unit.** One position, pair, value or person. What is its chance, or how many structures pay it?
3. **Try symmetry.** In a random order, every element is equally likely to be first among any group.
4. **Is it a maximum?** Do not add averages. Ask for P(all below t).
5. **Does it repeat?** Name the state. Check that the end is reachable from every state you can visit.
6. **Too many states?** Look for merged states, forward-only moves or a single return point.
7. **Test small.** Enumerate every outcome for n ≤ 7 and compare. A wrong rule shows at n = 2.

To rebuild from memory, write the three swaps: sum over outcomes and lamps (.01), over structures and owners (.02), over outcomes and levels (.03). Then the state equation (.04). Symmetry arguments (.05) and the square (.06) complete the set.

### Practice assignment

Six original tasks cover the six lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Decimal answers may differ by 10^-6, relative for large values.

#### Task 01 · Doubled stickers

An album has `n` slots. Each of `m` stickers is glued into a slot chosen uniformly and independently. Print the expected number of slots that hold two or more stickers. Input `n m`, with 1 ≤ n ≤ 100000 and 0 ≤ m ≤ 100000.

```input
3 3
```

```output
0.777777778
```

With 3 slots and 3 stickers there are 27 equally likely outcomes. In 6 of them all slots differ. In the other 21 exactly one slot holds two or more, so the average is 21/27.

<details class="answer">
<summary>Hint</summary>

One lamp per slot. "Two or more" is easiest as one minus "none" minus "exactly one". See [[PRB-02.01]].

</details>

<details>
<summary>Task 02 · Loners in every window</summary>

A value is a **loner** in a window of consecutive entries if it appears exactly once inside it. Add the number of loners over every non-empty window. Input `n` then `n` integers, with 1 ≤ n ≤ 200000 and values from 1 to 1000000.

```input
5 4 7 4 4 7
```

```output
15
```

For `4 7 4 4 7` there are 15 windows, and their loner counts add to 15.

Hint: a copy is a loner when the window holds neither its previous nor its next copy. Return to [[PRB-02.02]].

</details>

<details>
<summary>Task 03 · Best of k draws</summary>

A hat holds `n` cards numbered `a_i`. You draw, note the number and put the card back, `k` times. Print the expected largest number noted. Input `n k` then `n` integers, with n ≤ 200000, k ≤ 100 and 0 ≤ a_i ≤ 1000000.

```input
3 2 1 2 3
```

```output
2.444444444
```

The sorted cards are 1, 2, 3 and two draws are taken. The largest is 1, 2 or 3 in 1, 3 and 5 of the 9 cases, giving 22/9.

Hint: the largest is at most the i-th smallest card with chance (i/n)^k. Return to [[PRB-02.03]].

</details>

<details>
<summary>Task 04 · The slippery ladder</summary>

You stand on rung 0 of a ladder with `n` rungs. From rung `i` one attempt climbs one rung with probability `p_i` percent, otherwise you slip to the ground. Print the expected number of attempts to reach rung `n`. Input `n` then `p_0 … p_{n−1}`, with n ≤ 15 and 10 ≤ p_i ≤ 100.

```input
3 50 50 50
```

```output
14.000000000
```

With three fair rungs this is the three-heads game of [[PRB-02.04]].

Hint: express each state's cost through the ground state, or find how the cost to reach a rung grows.

</details>

<details>
<summary>Task 05 · Twin heads</summary>

Coin `i` shows heads with probability `p_i` percent. Let `X` count the positions where coins `i` and `i+1` both show heads. Print `E[X]` and `Var(X)`. Input `n` then `n` percentages, with n ≤ 200000.

```input
3 50 50 50
```

```output
0.500000000 0.500000000
```

With three fair coins `X` is 0, 1 or 2 in 5, 2 and 1 of the 8 patterns.

Hint: which pairs of indicators share a coin? Only those have a covariance. Return to [[PRB-02.06]].

</details>

<details>
<summary>Task 06 · Circles by size</summary>

`n` people draw names, and givers form closed circles. Print the expected number of circles with size from `lo` to `hi`, then the expected number of people inside those circles. Input `n lo hi`, with 1 ≤ lo ≤ hi, lo ≤ n ≤ 1000000; `hi` may exceed `n`.

```input
10 1 10
```

```output
2.928968254 10
```

All sizes from 1 to 10 give H₁₀ circles and all 10 people.

Hint: circles of length k are expected 1/k. People are k times that. Return to [[PRB-02.05]].

</details>

### Where to return if you get stuck

| Symptom | Go to |
|---|---|
| "at least two" comes out wrong | complement, [[PRB-02.01]] |
| total too big for windows | the owner rule, [[PRB-02.02]] |
| maximum too small | you averaged before taking the maximum, [[PRB-02.03]] |
| answer infinite or wrong on loops | the state equations, [[PRB-02.04]] |
| circles confused with people | [[PRB-02.05]] |
| variance too big | linked neighbours, [[PRB-02.06]] |

## Cheat card

| Piece | Rule |
|---|---|
| Indicator | E[I_A] = P(A); add, never require independence |
| Contribution | total = Σ over owners of (number of structures paying) |
| First copy owns subarrays | (i − previous) · (n − i) |
| Subsets, sorted | max part 2^i, min part 2^(n−1−i) |
| Tail sum | E[X] = Σ_{t≥1} P(X ≥ t) |
| Gap formula | E[max of k of n distinct] = k(n+1)/(k+1) |
| State equation | E_s = 1 + Σ p(s,t) E_t, E_final = 0 |
| Permutation | inversions n(n−1)/4; cycles of length k: 1/k |
| Variance | E[X²] − E[X]²; add 2·covariance for linked parts |
| Bounds | Markov E/a (X ≥ 0); Chebyshev Var/a² |

**Three common bugs:** adding the maximum of averages; assuming independence where only linearity is free; forgetting that a state loop needs algebra.

**Code to copy:** `expected_blocks` in [[PRB-02.01]], `sum_distinct` in [[PRB-02.02]], `expected_peak` in [[PRB-02.03]], `expected_steps` in [[PRB-02.04]].

### Book shelf

- [[book:CPH:238|CPH, random variables to Markov chains (pp. 228–231 printed)]].
- [[book:GCP:192|GCP §11.4.2–11.4.3 (pp. 181–183 printed)]].
- [[book:MCS:889|MCS §19.5 and chapter 20 (from p. 881 printed)]].
- [[book:CLRS:202|CLRS §5.4]]: birthdays, balls in bins, streaks.
- [[book:CM:400|Concrete Mathematics §8.2 (p. 387 printed)]]: mean and variance.

### Related and next

Expected-value DP and modular fractions are in [[PRB-01]]. The next probability article (PRB-03) covers randomised methods and the stronger bounds. Longer random walks and hitting times belong to PRB-04.
