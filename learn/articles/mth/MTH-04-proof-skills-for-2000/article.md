## The 60-second version

**Proof skills** are how you get from "the samples agree" to "this is right for every input". At 2000 and above, many problems give no algorithm to recall. The solution **is** a proof, turned into a short program. This article has eight tools.

1. **Invariants.** Find weights that every move leaves unchanged, then show the leftovers are pinned ([[MTH-04.01]]).
2. **Extremes.** Take the smallest, largest or first object, and ask why it cannot be improved ([[MTH-04.02]]).
3. **Pigeonhole.** Choose boxes so that sharing one gives you what you want ([[MTH-04.03]]).
4. **Colouring.** Label cells so every piece covers the same mix ([[MTH-04.04]]).
5. **Induction.** Build the big answer from smaller ones that cannot interfere ([[MTH-04.05]]).
6. **Inequalities.** Know the best shape before you compute ([[MTH-04.06]]).
7. **Potentials and exchanges.** Count steps with a number, order items with a swap ([[MTH-04.07]]).
8. **State machines.** Separate "never wrong" from "always finishes" ([[MTH-04.08]]).

### One-minute example

Accounts `0 0` must become `1 9`, working modulo 10. A move adds the same amount to both. The **difference** between the two never changes. It starts at 0 and the target's is not 0, so the answer is NO. You proved it without trying a single move.

Now change the target to `7 7`. The difference is 0 again, and one move with amount 7 reaches it. The first half ruled out, the second half built. Most problems in this article need both halves.

## Use this when

- The statement allows **any number of operations** and asks what can be reached.
- It says **"it can be proven that an answer exists"** and asks you to print one.
- The limits are huge but the answer is a short **formula** or a yes or no.
- You have a greedy order or a loop that passes the samples and you do not know **why**.
- A process is described and you must say whether, or when, it **stops**.

Do not reach for these first when the limits are small enough to search, or when a standard algorithm fits the statement. A proof skill often sits **beside** an algorithm: it says which algorithm is safe.

### Recognition clues

| The statement says | Try first | Lesson |
|---|---|---|
| "any number of operations", "can a become b" | invariant, then a construction | [[MTH-04.01]] |
| "there is always a vertex with few neighbours" | peel the smallest | [[MTH-04.02]] |
| "there must be two", digits, remainders | pigeonhole | [[MTH-04.03]] |
| "cover the board with these pieces" | colour it | [[MTH-04.04]] |
| "print any arrangement avoiding …" | split and recurse | [[MTH-04.05]] |
| "maximise the product", "assign to minimise the sum" | smoothing, rearrangement | [[MTH-04.06]] |
| "in what order should you …" | exchange two neighbours | [[MTH-04.07]] |
| "the robot repeats until …" | state, invariant, measure | [[MTH-04.08]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[MTH-04.01]] | Solving for invariants, and proving they are enough |
| [[MTH-04.02]] | Degeneracy, mixing teams, champions, descent |
| [[MTH-04.03]] | Monotone subsequences, remainders, boxes you invent |
| [[MTH-04.04]] | Tiling tests and the brick theorem |
| [[MTH-04.05]] | Halving constructions, insertion, stronger claims |
| [[MTH-04.06]] | AM–GM, Cauchy–Schwarz, rearrangement |
| [[MTH-04.07]] | Exact step counts and sort keys from swaps |
| [[MTH-04.08]] | Floyd's principle, safety and termination |

Read .01 first. Lessons .02 to .04 stand almost alone. Read .06 before .07, since the exchange argument starts there. Lesson .08 pulls .01 and .07 into one frame.

### What you need first

Induction, contradiction and loop invariants from [[MTH-02.05]] and [[MTH-02.07]]. The plain box rule from [[CMB-01.07]]. Remainders from [[MTH-01.02]]. For the graph examples, degrees and adjacency lists from [[GR-01.01]].

## When you're stuck on a problem like this

1. **Solve tiny cases by brute force** and print every reachable or solvable one. Patterns show by size 5 or 6.
2. **Ask what one move cannot change.** Write the move as a list of differences and solve for weights.
3. **Ask what is largest, smallest or first.** Then try to beat it.
4. **Ask what takes few values.** Those are your boxes.
5. **Ask what a single piece must cover.** Colour until it is always the same.
6. **Ask how you would get from size n−1,** or from two halves. If the step fails, write what you wished you knew.
7. **Swap two neighbours** and simplify until the rest cancels.
8. **Name a number that always moves one way** and find its limit.

After each idea, say which direction it proves. "Cannot be done" and "can be done" need different arguments.

### Telling the look-alikes apart

An **invariant** never changes and rules states out. A **potential** always changes the same way and counts or bounds steps. An **extremal** argument picks one object and shows it has the property. An **exchange** argument is an extremal argument about orderings: take a best order and show it can be sorted. Pigeonhole proves that something exists without saying which.

## Cheat card

| Goal | Write down |
|---|---|
| Invariant of "add pattern anywhere" | weights with `w · pattern = 0` |
| Moves on `i` and `i+k` | alternating sum of every chain, mod `m` |
| Degeneracy | remove a minimum-degree vertex, keep the largest degree seen |
| Each half of friends opposite | flip while someone has more on their own side |
| Monotone subsequence | more than `(p-1)(q-1)` distinct values |
| Repeated-digit multiple | at most `n` steps of `r = (10r + d) % n` |
| Bricks `a × b` in `m × n` | `a`, `b` each divide a side; `m`, `n` each `= ax + by` |
| No three in progression | odds, then evens, recursively |
| Largest product with sum `s`, `k` parts | parts differ by at most 1 |
| Min or max of `Σ a_i b_σ(i)` | opposite or same sort order |
| Cards `ax + b` | `f` before `g` if `f.b(g.a−1) > g.b(f.a−1)` |
| Loop is correct | invariant + stop condition; stops: a falling whole number |

### Coding assignment · eight C++20 problems

Each problem asks for one complete program. Try it from the statement before opening the hint. Write two lines first: what never changes or why the best shape is forced, and why your method finishes. The local pack holds these statements, starter files and a checker with the same published cases.

<details>
<summary>01 · The transfer desk</summary>

There are `n` accounts holding values modulo `m`. One operation picks an account `i` with `i + k <= n` and any amount `d`, and adds `d` to both account `i` and account `i + k`. You may use any number of operations. Can the balances `a` become the balances `b`?

**Input.** `n k m`, then the `n` values of `a`, then the `n` values of `b`.
**Output.** `YES` or `NO`.
**Limits.** 1 ≤ n, k ≤ 200000, 1 ≤ m ≤ 10⁹, 0 ≤ values < m.

```input
5 1 10 3 8 1 6 2 5 2 9 1 3
```

```output
NO
```

The fixed chain of forced moves leaves the last cell at 1, not 3.

<details class="answer">
<summary>Hint</summary>

Positions with different remainders mod k never talk to each other.

</details>

Return to [[MTH-04.01]] if your program accepts too much.

</details>

<details>
<summary>02 · The toughest core</summary>

A club has `n` members and `m` friendships. Find the smallest `d` such that every non-empty group of members contains someone with at most `d` friends inside that group.

**Input.** `n m`, then `m` lines `u v` with members numbered from 1. No friendship is listed twice and nobody is their own friend.
**Output.** One whole number.
**Limits.** 1 ≤ n ≤ 200000, 0 ≤ m ≤ 200000.

```input
6 8 1 2 1 3 2 3 3 4 3 5 4 5 4 6 5 6
```

```output
2
```

Two triangles joined by two edges. Peeling never meets a count above 2.

<details class="answer">
<summary>Hint</summary>

The answer is a maximum over a sequence of minimums.

</details>

Return to [[MTH-04.02]] if you printed the smallest degree.

</details>

<details>
<summary>03 · Only one digit</summary>

A display shows the digit `d` repeated: `d`, `dd`, `ddd` and so on. Print the smallest number of digits whose value is divisible by `n`, or -1 if no length works.

**Input.** `n d`.
**Output.** One whole number.
**Limits.** 1 ≤ n ≤ 10⁶, 1 ≤ d ≤ 9.

```input
7 1
```

```output
6
```

111111 is the first run of ones divisible by 7.

<details class="answer">
<summary>Hint</summary>

How many different situations can the computation be in?

</details>

Return to [[MTH-04.03]] if you cannot say why -1 is certain.

</details>

<details>
<summary>04 · Lay the floor</summary>

Can an `m` by `n` floor be covered exactly, with no overlaps and no cutting, by `a` by `b` bricks? Bricks may be turned either way.

**Input.** `m n a b`.
**Output.** `YES` or `NO`.
**Limits.** 1 ≤ m, n ≤ 10⁹, 1 ≤ a, b ≤ 10⁶.

```input
5 6 2 3
```

```output
YES
```

A side of 5 is one brick of width 2 plus one of width 3, and a side of 6 takes three of width 2 or two of width 3.

<details class="answer">
<summary>Hint</summary>

Two conditions come from colouring and one from the edge of the floor.

</details>

Return to [[MTH-04.04]] if area was your only test.

</details>

<details>
<summary>05 · Who stands there</summary>

`P(1)` is the list `1`. For `n > 1`, take `P(ceil(n/2))` and replace each value `v` by `2v − 1`. Then take `P(floor(n/2))` and replace each `v` by `2v`. `P(n)` is the first list followed by the second. For each question `k`, print the value in place `k` of `P(n)`.

**Input.** `n q`, then `q` values of `k`.
**Output.** `q` lines.
**Limits.** 1 ≤ n ≤ 10¹⁸, 1 ≤ q ≤ 10000, 1 ≤ k ≤ n.

```input
6 6 1 2 3 4 5 6
```

```output
1
5
3
2
6
4
```

`P(6)` is `1 5 3 2 6 4`.

<details class="answer">
<summary>Hint</summary>

One question only ever needs one of the two halves.

</details>

Return to [[MTH-04.05]] if your program builds the list.

</details>

<details>
<summary>06 · Split the power</summary>

Split `s` energy points into exactly `k` engines, each getting a positive whole number. The power is the product of the shares. Print the largest possible power modulo 1000000007. The product is maximised first and the remainder taken afterwards.

**Input.** `s k`.
**Output.** One whole number.
**Limits.** 1 ≤ k ≤ s ≤ 10¹⁸.

```input
10 3
```

```output
36
```

The shares 4, 3, 3 give 36.

<details class="answer">
<summary>Hint</summary>

What happens to the product if two shares differ by 2?

</details>

Return to [[MTH-04.06]] if you rounded every share the same way.

</details>

<details>
<summary>07 · The order of the cards</summary>

You start with score `x`. Card `i` turns a score `s` into `a_i·s + b_i`. Use every card exactly once, in any order. Print the largest possible final score modulo 1000000007, maximising first and taking the remainder afterwards.

**Input.** `n x`, then `n` lines `a b`.
**Output.** One whole number.
**Limits.** 1 ≤ n ≤ 200000, 0 ≤ x ≤ 10⁹, 1 ≤ a, b ≤ 10⁹.

```input
2 0 3 2 2 3
```

```output
11
```

Card (2, 3) first gives 3, then card (3, 2) gives 11.

<details class="answer">
<summary>Hint</summary>

Write both orders of two cards and cross out what they share.

</details>

Return to [[MTH-04.07]] if you compared remainders.

</details>

<details>
<summary>08 · Halve and subtract</summary>

A machine holds positive numbers `x` and `y` and a counter starting at 0. While `x` and `y` differ it takes exactly one step, by the first rule that applies. Both even: halve both and add 1 to the counter. Exactly one even: halve that one. Both odd: replace the larger by half of the difference. When they are equal it stops with result `x·2^counter`. For each pair print the result and the number of steps.

**Input.** `t`, then `t` lines `x y`.
**Output.** `t` lines `result steps`.
**Limits.** 1 ≤ t ≤ 10000, 1 ≤ x, y ≤ 10¹⁸.

```input
2 84 60 12 8
```

```output
12 5
4 4
```

(84, 60) takes five steps and (12, 8) takes four.

<details class="answer">
<summary>Hint</summary>

Follow the rules exactly. Then say why the loop ends and what it returns.

</details>

Return to [[MTH-04.08]] if you cannot state the invariant.

</details>

### Books, by page

| Book | Pages | Look for |
|---|---|---|
| [[book:ENG:15|Engel ch.1–2]] | p. 1–38 | invariance and colouring |
| [[book:ENG:53|Engel ch.3–4]] | p. 39–84 | extremal principle and box principle |
| [[book:ENG:175|Engel ch.7]] | p. 161–204 | means, Cauchy–Schwarz, rearrangement |
| [[book:ZTZ:74|Zeitz ch.3]] | p. 58–104 | symmetry, extremes, pigeonhole, invariants |
| [[book:ZTZ:190|Zeitz §5.5]] | p. 174–188 | inequalities |
| [[book:MCS:181|Lehman et al. ch.6]] | from p. 173 | state machines and derived variables |
| [[book:KT:142|Kleinberg–Tardos ch.4]] | from p. 116 | greedy stays ahead and exchange |
| [[book:POLYA:OPS/xhtml/part3.html|Pólya, part III]] | entries | working backwards, specialisation, auxiliary problem |

Pólya's habits fit every lesson here. **Specialise** to a tiny case, **generalise** the claim until induction works, and **work backwards** from the target state to what must have come just before.
