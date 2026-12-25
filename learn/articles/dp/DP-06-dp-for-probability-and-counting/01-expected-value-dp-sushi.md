---
id: DP-06.01
title: "Expected-value DP (Sushi)"
level: L5
hard: false
prereqs: [GR-03]
cues: ["expected number of operations", "expected steps until all empty", "dp over expectations", "self-loop in expected value", "random pick until done", "counts of items with 1, 2, 3 left"]
---

> [!story] The cookie jars
> A shop has a shelf of jars. Some jars hold 1 cookie, some 2, some 3. Every minute a helper points at one jar at random, empty or not. If it holds a cookie, the helper eats one. If it is empty, nothing happens. How many minutes, on average, until every jar is empty?
>
> Nobody wants to follow every possible day. But one thing is easy to say: after one minute you are in a state that looks like today's, with one cookie fewer, or exactly the same as today.

That sentence is the whole method. Write the **expected** number of remaining steps as a function of the state, express it through the states one step later, and solve for it.

### The picture: a ladder of simpler days

> [!picture] Every useful draw makes the problem smaller
> Each jar state is a rung. A draw that eats a cookie takes you to a lower rung. A draw on an empty jar keeps you on the same rung, and you try again.
>
> | In the shop | In the program |
> |---|---|
> | how many jars hold 1, 2, 3 | the state `(a, b, c)` |
> | the jar chosen does not matter | only the counts matter |
> | eating a cookie | moving to a smaller state |
> | pointing at an empty jar | a self-loop |
> | average minutes left | `E(a, b, c)` |

![The states of the two-jar example, with their expected draws and the arrows between them.](img/jars.svg)

### The idea in plain words

**Describe the state by counts, not by positions.** Two shelves with the same number of jars holding 1, 2 and 3 cookies have the same future. So with `n = 300` jars there are only about 4.5 million states, not `4^300`.

**Average over the next step.** The expected number of minutes equals one minute plus the average of the expected numbers in the states you might move to. When one of those states is the current one, move it to the left side and solve.

**Order the states.** Every useful move reduces the total number of cookies, so computing states with fewer cookies first is always safe.

### A tiny example by hand

Two jars: one holds 1 cookie, one holds 2.

> [!pause] Before the table: predict
> With a single jar holding one cookie, how many draws do you expect? With two jars, one of which is empty?

{{trace: DP-06/jars.trace.md}}

The first row is certain: one jar with one cookie takes exactly one draw when there is one jar. With `n = 2` jars, one of them empty, a draw succeeds with chance 1/2, so it takes 2 draws on average. That is the number in the table's second row.

### The precise version

Let `n` be the number of jars and `a, b, c` the number of jars holding 1, 2 and 3 cookies. Let `z = n - a - b - c` be the empty ones. One draw picks each jar with chance `1/n`, so

`E(a,b,c) = 1 + (z/n) E(a,b,c) + (a/n) E(a-1,b,c) + (b/n) E(a+1,b-1,c) + (c/n) E(a,b+1,c-1)`.

The term with `E(a,b,c)` on the right is the self-loop. Move it left. Since `n - z = a + b + c`,

`E(a,b,c) = ( n + a E(a-1,b,c) + b E(a+1,b-1,c) + c E(a,b+1,c-1) ) / (a+b+c)`.

The base case is `E(0,0,0) = 0`.

{{code: DP-06/jars.teach.cpp region=solve}}

Rules to remember:

1. **Loop** `c` **outermost, then** `b`**, then** `a`**.** Every state on the right has a smaller `c`, or the same `c` and a smaller `b`, or only a smaller `a`.
2. **Array sizes are** `n + 1` in `a` and `b`, because moving cookies from 2 to 1 raises `a`.
3. **Never divide by zero:** skip the empty state.
4. **Use** `double`**.** The answer is not a whole number.

### Why it works

**In one breath.** The future from a state depends only on the counts, and the first step splits it into cases whose averages combine by weighted sum.

**Proof.** Let `T` be the number of draws still needed. Condition on the first draw. It costs 1, and then the process restarts from the new state, independent of the past. By the law of total expectation, `E[T] = 1 + sum over outcomes of P(outcome) E[T from that state]`. The outcomes are the four listed above. The equation holds with `E[T]` finite, because each draw succeeds with probability at least `1/n` while cookies remain, so the number of useless draws before the next success is geometric with finite mean.

**Why the loop order is valid.** Define the potential `a + 2b + 3c`, the number of cookies. Each successful draw lowers it by 1. So the dependency graph has no cycles apart from self-loops, which algebra removed. The loop order `c, b, a` respects it: `E(a+1,b-1,c)` has smaller `b`, and `E(a,b+1,c-1)` has smaller `c`.

**Check on the tiny example.** `E(1,1,0) = (2 + 1 * E(0,1,0) + 1 * E(2,0,0)) / 2 = (2 + 4 + 3) / 2 = 4.5`. ✓

### What it costs

States are triples with `a + b + c <= n`, about `n^3 / 6`. For `n = 300` that is 4.5 million, each computed in constant time. The array in the code is `(n+1)^3 = 27` million doubles at most when `c` runs to `n`, about 220 MB. You can size the first dimension by the number of jars that start with 3 cookies, which the code does.

| `n` | reachable states |
|:---:|:---:|
| 50 | about 23,000 |
| 100 | about 177,000 |
| 300 | about 4.5 million |

### Example problem E1: the shelf

> **Problem.** `n` jars each start with 1, 2 or 3 cookies. Every minute one jar is chosen uniformly at random; if it is not empty, one cookie is eaten. Print the expected number of minutes until all jars are empty, with error at most `10^-7`.
>
> Limits: `1 ≤ n ≤ 300`.
>
> Example: `n = 1` with one cookie gives `1`; `n = 3` with one cookie each gives `5.5`.

**Plan.** Count the jars of each kind. Fill the table. Print `E` of the starting counts.

**Check the example.** With three jars of one cookie: `E(1) = 3`, `E(2) = (3 + 2 * 3) / 2 = 4.5`, `E(3) = (3 + 3 * 4.5) / 3 = 5.5`. It is the coupon-collector sum `3/3 + 3/2 + 3/1 = 5.5`. ✓

**Testing.** The program was compared with a solver that keeps the full list of jar contents and solves the same equation on it, for up to five jars.

**Contest version.** The same recurrence with a read loop:

{{code: DP-06/jars.contest.cpp region=snippet}}

### Recognising this shape

Look for four things. A random choice repeats. You want the expected number of repetitions, or an expected score. Only some counts matter. And some choices do nothing.

The equation then reads: **expected value = cost of one step + weighted average over next states**, with the current state possibly on both sides. Solve it once on paper and the code has no loops in it.

**Variations.** The coupon collector is the case where every jar holds one cookie: the answer is `n (1 + 1/2 + ... + 1/n)`. A dice game where you move forward by the roll and stop past the end has no self-loops, so it needs no algebra at all. A game where a roll that would overshoot is ignored has a self-loop again.

### Worked example: a board game with a bounce

A token starts at square 0 and must reach square 3 exactly. Each turn a die with faces 1 and 2 is rolled; a roll that would overshoot is ignored. Let `F(s)` be the expected turns from square `s`.

`F(3) = 0`. From square 2, roll 1 reaches 3 and roll 2 overshoots, so `F(2) = 1 + 1/2 * 0 + 1/2 * F(2)`, giving `F(2) = 2`. From square 1, both rolls move: `F(1) = 1 + 1/2 * F(2) + 1/2 * F(3) = 2`. From square 0: `F(0) = 1 + 1/2 * F(1) + 1/2 * F(2) = 3`.

Compare the two programs: the board has one self-loop at one square, the shelf has one at every state with an empty jar. The treatment is identical.

### Loops that are not self-loops

If the state graph has a real cycle, such as moving back and forth between two squares, you cannot fill the table in one pass. Two remedies exist. For a chain where each state links only to its neighbours, express every `E(i)` as `p_i * E(i+1) + q_i` and solve backwards once. For a general graph, use Gaussian elimination, at cost `O(s^3)` for `s` states.

A short example. Squares `0, 1, 2`, goal 2. From 0 you move to 1. From 1 you move to 0 or 2 with equal chance. Then `E0 = 1 + E1` and `E1 = 1 + E0/2`. Substituting, `E1 = 1 + 1/2 + E1/2`, so `E1 = 3` and `E0 = 4`.

### Where the picture breaks

> [!picture] Where the rungs stop descending
> The ladder only works when every useful step goes down.
>
> | The picture says | What to remember |
> |---|---|
> | every useful draw lowers the total | if something can add cookies back, the equations have cycles |
> | only counts matter | if jars are distinguishable in the rules, the counts lose information |
> | each draw costs one | costs that depend on the state go inside the sum |
> | the average is the answer | the variance needs a second recurrence for `E[T^2]` |

### Mistakes and misconceptions

> [!watch] Forgetting that a draw may hit an empty jar
> Two jars, one empty and one with a single cookie: half of the draws find nothing, so you need 2 draws on average. With `E = 1 + (a · E(...) + ...) / n` you get 1, as if an empty draw ended the game. The state may stay the same. Bring that part to the left side, or divide by `a + b + c`.

> [!watch] Dividing by n instead of a+b+c
> Of three jars, one still has a cookie. You wait for the right jar: 3 draws on average. If you move the empty draws to the left and still divide by `n`, you get `3 / 3 = 1`. The draws that change nothing are already on the left side. Divide by the number of non-empty jars.

> [!watch] Loop order by a first
> `E(a+1,b-1,c)` is read before it is computed if `a` is the outer loop.

> [!watch] An array that is too small for the first count
> Start with 300 jars of two cookies each: `a = 0`, `b = 300`. While playing, jars with two become jars with one, and `a` climbs to 300. An array with the size of the **starting** `a` is left at once. Give every dimension `n + 1` cells.

> [!watch] Simulating the game
> With a million random games, the error still sits near the third digit, because it shrinks only with the square root of the number of games. The judge wants nine correct digits. Set up the equations between the states and compute them exactly.

> [!watch] Using memoisation with a hash map
> For 300 jars there are 4,590,551 states. In a hash map each of them costs a hash, a search and extra memory, and the program can be many times slower. The answers stay right, so only the time limit shows it. The three indices are small: use an array.

> [!watch] Letting a drawn-from jar disappear
> Taking a cookie from a jar with three leaves a jar with two. If you go to `E(a, b, c-1)` instead of `E(a, b+1, c-1)`, a single jar with three cookies is empty after one draw, and you print 1 instead of 3. Every step moves one jar to the class below.

### Check yourself

**1. Predict.** Two jars, one cookie each. Expected draws?

<details class="answer">
<summary>Coupon collector</summary>

`E(1,0,0) = 2`, `E(2,0,0) = (2 + 2 * 2) / 2 = 3`.

</details>

**2. True or false.** The expected number depends on which jar holds which amount.

<details class="answer">
<summary>Symmetry</summary>

False. The jars can be renamed, and only the numbers of jars with 1, 2 and 3 cookies decide.

</details>

**3. Find the bug.** `sum = 1;` then `E = sum / full` with the same weighted terms.

<details class="answer">
<summary>What replaced the 1?</summary>

After the empty draws have moved to the left, both sides were multiplied by `n`. So the constant is `n` and not `1`.

</details>

**4. What changes if...** a draw on an empty jar refills it with one cookie?

<details class="answer">
<summary>Cycles</summary>

The total can rise, so the states are no longer ordered. A system of equations is needed.

</details>

**5. Compute by hand.** `F(1)` for the board game.

<details class="answer">
<summary>Average of the next two</summary>

`2`. `F(1) = 1 + 1/2 · F(2) + 1/2 · F(3) = 1 + 1 + 0`.

</details>

**6. Explain it back.** Why is the expected wait for a success of chance `p` equal to `1/p`?

<details class="answer">
<summary>Self-loop</summary>

One attempt is always needed. With chance `1 - p` you are back at the start: `W = 1 + (1 - p) W`, so `p · W = 1`.

</details>

### Change one thing

Each jar holds up to 4 cookies. Predict the change. The state gets a fourth count, the equation gets a fourth term, and the number of states grows to about `n^4 / 24`, so `n` must be smaller, around 100.

### Variants and extensions

- **Collecting with unequal chances.** The expected time until all have appeared is the sum over non-empty sets `S` of `(−1)^(|S|+1) / p(S)`, with `p(S)` the total chance of `S` ([[PRB-02.03]]).
- **Expected score** adds the gain inside the sum.
- **Spread.** Keep a second table for `E[X²]`. The variance is `E[X²] − E[X]²` ([[PRB-02.06]]).
- **Chains with loops.** If a state can lead back to an earlier one, write one equation per state and solve them ([[ALG-06.07]]).

### What to practise next

- Fill the table for jars `(0, 0, 1)` by hand.
- Code the board game with the bounce.
- Continue with precision care.

### Quick recap

- State: counts, not positions.
- `E = 1 + average of E over the next states`.
- Move self-loops to the left and solve.
- Loop so that smaller states come first.
