---
id: PRB-01.07
title: "Expected-value DP"
level: L4
hard: false
prereqs: [PRB-01.06]
cues: ["expected number of steps", "expected number of rolls", "until the total reaches", "random process DP", "coupon collector", "expected moves to finish"]
---

> [!story] Racing to six
> You roll a three-sided die and add up the faces. You stop when the total is at least 6. How many rolls on average? The game can last 2 rolls or as many as 6, and the paths multiply quickly.
>
> But the future from a total of 3 does not care how you reached 3. So compute "rolls still needed" once per total, starting from the end.

This is dynamic programming where the value of a state is an expectation. The transition reads: one step now, plus the average of what is still needed afterwards.

### The picture: signposts on a trail

> [!picture] Distances written on posts
> A trail has numbered posts and a finish. At each post a die decides how far you jump. Each post carries the average number of jumps still left. A post's number is 1 plus the average of the numbers on the posts you may land on. Fill the signs from the finish backwards.
>
> | On the trail | In the program |
> |---|---|
> | a post | a state `s` |
> | the number on it | `E[s]` |
> | the finish | states with `s >= n`, value 0 |
> | one jump | one transition |
> | average of possible next posts | weighted sum of their values |

![Totals 0 to 5 in a row, each with its expected number of rolls, then a box of value 0 for 6 or more. An arrow shows the order of filling from right to left.](img/ladder.svg)

### The idea in plain words

**Expected value of a state = cost of this step + average over next states.** It is total probability and linearity applied together. If the states only move forward, fill them backwards and every value you need is ready.

### A tiny example by hand

> [!pause] Before the table: predict
> What is `E[5]`? Then `E[4]`?

{{trace: PRB-01/race.trace.md}}

From 5 any face finishes, so `E[5] = 1`. From 4 one roll is needed, plus `E[5]` with chance `1/3`: `4/3`. From 0 the value is about `3.33`.

Work out two lines. From 4, the faces 1, 2, 3 lead to 5, 6 and 7. The last two finish the game, so nothing more is needed there: `1 + (1 + 0 + 0)/3 = 4/3`. From 3, the faces lead to 4, 5 and 6: `1 + (4/3 + 1 + 0)/3 = 16/9`, which is 1.7778.

Each line needs only **larger** totals. That is why the table is filled from the end.

### The precise version

**Recurrence** for reaching `n` with faces `1..m`:

- `E[s] = 0` for `s >= n`.
- `E[s] = 1 + (E[s+1] + ... + E[s+m]) / m` otherwise.

The answer is `E[0]`. A running window sum makes each step constant time.

{{code: PRB-01/race.teach.cpp region=solve}}

**When a state can return to itself.** If with chance `q` nothing changes, then `E = 1 + q E + rest`, so `E = (1 + rest) / (1 - q)`. Solve the equation; do not iterate.

### Why it works

**In one breath.** Condition on the first roll, then use linearity.

**Proof.** Let `T(s)` be the number of rolls needed from total `s`. If `s >= n`, `T = 0`. Otherwise `T = 1 + T'` where `T'` is the number needed from `s + f` after the first face `f`. The process after the first roll is a fresh copy of the same game. Conditioning on `f`, `E[T] = 1 + sum over f of (1/m) E[s + f]`. States only increase, so the recursion ends.

**A second view.** `E[T] = sum over t >= 0 of P(T > t)`: each possible roll counts if the game is still going. The brute force used in testing computes exactly this, so it checks the recurrence from another side.

**Check on the tiny example.** `E[3] = 1 + (E[4] + E[5] + 0)/3 = 1 + (4/3 + 1)/3 = 16/9`. ✓

### What it costs

`O(n)` with the window, `O(nm)` without. Doubles are accurate to many digits here because each value is an average of earlier ones.

### Example problem E1: the race to n

> **Problem.** Roll a die with faces `1..m` until the total reaches `n`. Print the expected number of rolls.
>
> Limits: `1 ≤ n ≤ 10^6`, `1 ≤ m ≤ 10^6`.
>
> Example: `1 6` gives `1`. `6 3` gives about `3.3251`.

**Plan.** Fill backwards with a window.

**Testing.** The program was compared with the survival-probability brute force, with a tolerance of `10^-6`.

**Contest version,** the direct double loop for small `m`:

{{code: PRB-01/race.contest.cpp region=snippet}}

**Coupon collector.** There are `n` kinds of stickers, one random sticker per packet. With `k` kinds already owned, a packet is new with chance `(n-k)/n`. The wait is geometric with mean `n/(n-k)`. Adding over `k` gives `n (1 + 1/2 + ... + 1/n)`. For six kinds that is `14.7`.

### Worked example: whose pattern comes first?

Two players choose patterns of three tosses. A coin is tossed until one of them appears. Are all patterns equally good? This contest is known as **Penney's game**.

How long does one wait for a single pattern? There is a neat rule. Look for every length at which the **end** of the pattern equals its **beginning**, and add `2^length`.

| pattern | matching lengths | average wait |
|:---|:---|:---:|
| HHH | 1, 2, 3 | `2 + 4 + 8 = 14` |
| HTH | 1, 3 | `2 + 8 = 10` |
| HHT | 3 | 8 |
| THH | 3 | 8 |

Every pattern is equally frequent in a long row. But HHH comes in clusters, so between the clusters you wait longer.

Now the game. HHH against THH: HHH wins only if the first three tosses are all heads, with chance `1/8`. Otherwise there is a T before the first HHH, and then THH comes earlier. So THH wins with chance `7/8`.

It gets stranger. Against HHT, THH wins with `3/4`. Against HTH, HHT wins with `2/3`. Against HTT, HHT also wins with `2/3`. For **every** pattern the second player can choose a better one: put the opposite of the opponent's middle toss in front, and drop the last. There is no best pattern, just as there was no best die in [[PRB-01.02]].

**As a DP.** The state is how much of each pattern has just been matched. For any set of words this is the automaton from [[STR-06]]. Each state has two arrows of chance 1/2, and the words are end states. Cycles appear, so solve a linear system. With two or three short words, that is ten unknowns at most.

When you test such a program, use a single coin and the pattern HH. The average wait must come out as 6, and the pattern HT must give 4.

### Where the picture breaks

> [!picture] Where the signposts fail
> The trail runs one way. Many processes wander.
>
> | The picture says | What to remember |
> |---|---|
> | you only move forward | with moves both ways, the equations are a system; use elimination |
> | the sign depends on the post | if the future depends on history, the state must record it |
> | there is a finish | if the finish may never be reached, the expectation may be infinite |
> | the die is fixed | with choices, take the best option before averaging |

### Mistakes and misconceptions

> [!watch] Filling the table from the start
> `E[0]` needs `E[1]`, `E[2]` and `E[3]`. In a forward loop they are still 0, and every entry becomes 1. Begin at the goal, where the value is known, and go back to the start.

> [!watch] Forgetting the 1 for this roll
> Without it `E[5]` is the average of zeros, so 0, and then all states are 0. The table says that the game ends without a roll. Each step costs something: write `1 + average`.

> [!watch] Dividing by the faces that do not finish
> From 4 only the face 1 leads to another state. `1 + E[5] / 1 = 2` is wrong. The other two faces finish the game and count with the value 0: `1 + (1 + 0 + 0) / 3 = 4/3`. The divisor is always the number of all faces.

> [!watch] Treating a self-loop as ordinary
> Reading `E[s]` while computing `E[s]` reads an unfinished value. Move it to the left side.

> [!watch] Averaging the maximum instead of maximising the average
> With choices, the decision is made before the die is rolled, or after, depending on the rules. Put the max where the choice happens.

> [!watch] Reading states behind the goal
> From 5 the faces 2 and 3 lead to 7 and 8. The array ends at 6, so you read foreign memory. Rolling past the goal also finishes the game. Treat every `s >= n` as 0, or make the array `m` places longer.

> [!watch] Dividing the way by the average roll
> Six squares and an average roll of 2 suggest 3 rolls. The true value is about 3.33. The last roll usually goes too far, and this waste is not in the average. For long tracks the ratio is nearly right, exactly it never is. Fill the table.

### Check yourself

**1. Predict.** Expected rolls of a fair coin until the first head?

<details class="answer">
<summary>One state with a self-loop</summary>

`E = 1 + E/2`, so `E = 2`.

</details>

**2. True or false.** With `m = 1` the answer is `n`.

<details class="answer">
<summary>Only face 1</summary>

True. The only face is 1, so each roll goes one square further.

</details>

**3. Find the bug.** The window loop does `window += E[s]` and never removes `E[s+m]`.

<details class="answer">
<summary>How many terms should it hold?</summary>

Only `m`. Without removal the sum grows and the averages are too large.

</details>

**4. What changes if...** a face 0 is added, faces `0..m`?

<details class="answer">
<summary>Self-loop</summary>

With the chance `1/(m+1)` you stay where you are, so `E[s]` occurs on both sides. Solve for it: `E[s] = (1 + sum of next/(m+1)) / (1 − 1/(m+1))`.

</details>

**5. Compute by hand.** `E[4]` for `n = 6`, faces 1 to 3.

<details class="answer">
<summary>One step back</summary>

`1 + (1 + 0 + 0)/3 = 4/3`.

</details>

**6. Explain it back.** Why does the state ignore the history?

<details class="answer">
<summary>What decides the future?</summary>

Only the current total and fresh rolls, so two histories with the same total have the same future.

</details>

### Worked example: waiting for two heads

How many fair flips until two heads in a row? The state is the number of heads just seen, 0 or 1. Let `E0` and `E1` be the flips still needed.

- From 0: one flip, then state 1 on heads and state 0 on tails: `E0 = 1 + E1/2 + E0/2`.
- From 1: one flip, then done on heads and state 0 on tails: `E1 = 1 + E0/2`.

Put the second into the first: `E0 = 1.5 + 0.75 E0`, so `E0 = 6`.

Now wait for heads followed by tails. From state 1, another head keeps you in state 1: `E1 = 1 + E1/2`, so `E1 = 2`, and `E0 = 2 + E1 = 4`. Both patterns have chance `1/4` on any two given flips, yet the waits differ. After a failure for "HH" you start again, while after a failure for "HT" you keep your head.

### Cycles larger than a self-loop

Here the two states refer to each other, and substitution solved them. With a long chain where every state can fall back to the start, write `E[s] = a[s] + b[s] x E0` and carry the two coefficients backwards. At the end, `E0 = a[0] + b[0] x E0` gives `E0`. This handles "a failure sends you home" in linear time without any matrix.

For general movement, such as a random walk on a graph, the equations form a system solved by Gaussian elimination, at cost cubic in the number of states. Look for structure first: a tree or a line usually allows the coefficient trick.

### Forwards or backwards?

Probabilities flow forwards: from the start, push weight to the next states. Expectations of remaining cost are computed backwards: a state is answered from its successors. Both work on the same graph. Choose backwards when there is one start and many ways to finish, and forwards when you need the chance of each final state.

### Worked example: keep or roll again

You roll a die and may keep the result or roll once more. What should you do, and what is it worth? A fresh roll averages `3.5`. So keep 4, 5 or 6 and reroll otherwise. The value is `(3.5 + 3.5 + 3.5 + 4 + 5 + 6)/6 = 4.25`.

With two rerolls available, compare the first roll with `4.25`: keep only 5 or 6. The value is `(4.25 x 4 + 5 + 6)/6 = 14/3`. Each extra chance is one more layer, computed from the layer below. The maximum sits inside the average, because you choose after seeing the roll.

If the choice had to be made before rolling, the maximum would sit outside the average. Reading the statement for the order of "see" and "decide" settles where the `max` goes.

### Worked example: waiting for the third six

You roll a die until you have seen three sixes. How many rolls on average? Split the wait into three parts: until the first six, from there to the second, and from there to the third. Each part is a fresh wait with success chance `1/6`, so it takes 6 rolls on average. Together: 18. In general, waiting for `r` successes with chance `p` each takes `r/p` tries on average.

And the chance that roll `n` brings the third six? The last roll is a six. Among the `n − 1` rolls before it there are exactly two. So the chance is `C(n − 1, 2) · (1/6)³ · (5/6)^(n − 3)`. For `n = 5` that is `6 · 25/7776 = 25/1296`, about 1.9%.

The first part uses a rule that stands behind every table in this lesson, the **law of total expectation**: split the world into cases, take the expected value inside each case, and add them up weighted by the chances of the cases. "One step, then the state I land in" is one way to split. Splitting by the last event, or by the position of the largest value, works just as well. Choose the split that leaves a smaller copy of the same question.

### A sanity check for large n

In the race to `n`, each roll adds `(m+1)/2` on average, so the number of rolls is near `2n/(m+1)` plus a constant. For a six-sided die the value approaches `2n/7 + 10/21`. If your program gives something far from this for large `n`, the recurrence is wrong.

### Change one thing

Stop only when the total is exactly 6, and ignore any roll that would overshoot. Predict whether the game gets longer. It does, because wasted rolls become self-loops: solve each state's equation as above.

### Variants and extensions

- **Probability DP** carries probabilities forward instead of expectations backward.
- **Boards.** The state is the cell. Its expected value is 1 plus the average over the cells one can move to.
- **Systems of equations** for cyclic processes, by Gaussian elimination.
- **Expected value of squares** needs a second array for `E[T^2]`.

### What to practise next

- Derive `E` for two independent collectors.
- Add the face 0 to the program.
- Continue with probabilities modulo `p`.

### Quick recap

- `E[state] = step cost + average of next states`.
- Fill from the finish.
- Solve self-loops algebraically.
- Coupon collector: `n H_n`.
