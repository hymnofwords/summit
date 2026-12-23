---
id: ADH-10.06
title: "Greedy with a clever order"
level: L6
hard: false
prereqs: [ADH-10.05]
cues: ["exchange argument", "custom sort order", "minimum initial energy", "gain first then loss", "greedy with a clever order"]
---

> [!story] The mountain hike
> A hiker has several stages to do, in any order. Each needs a minimum of energy at the start. During some, there is an inn, and the hiker ends with **more** energy than before. Others only cost. With how little energy can the hiker set out?
>
> The order decides. The stage (needs 5, costs 5) and the stage (needs 3, gains 2): with the costly one first, you need 8. With the other one first, only 3.

There are two kinds of stages, and the best order for one kind is not the best for the other. The first idea, one sort key for all, fails here.

### The picture: fill up first, then spend carefully

> [!picture] Two kinds of stages, two rules
> Go to the inns first, the easiest ones at the start. Then do the costly stages so that as much as possible is left for the end.
>
> | On the hike | In the program |
> |---|---|
> | the energy needed at the start of a stage | `need` |
> | the change of energy | `delta` |
> | stages with an inn | `delta ≥ 0` |
> | costly stages | `delta < 0` |
> | what is left after a costly stage at the least | `need + delta` |

![First the gains by rising need, then the losses by falling reserve](img/energy.svg)

### The idea in plain words

First do all stages that give energy, beginning with the one that needs the least. Afterwards you are as strong as you will ever be. Then do the costly stages. Here the order follows from a comparison of neighbours, and the key is `need + delta`, the energy that is left if you begin with exactly `need`. The largest goes first.

### A tiny example by hand

{{trace: ADH-10/energy.trace.md}}

With the loss first, you need 5 for the start, and after it at least 3 for the next stage: `3 + 5 = 8`. With the gain first you need 3; you then have 5, exactly enough.

> [!pause] Predict first
> Two losses: (need 10, change −2) and (need 6, change −5). Which one first?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The keys are 8 and 1, so the first stage goes first. Then the need is `max(10, 6 + 2) = 10`. In the other order: `max(6, 10 + 5) = 15`.
>
> </details>

### The precise version

An order `t_1, …, t_n` with a start energy `S` works if, before each stage, the current energy is at least `need`. The current energy before stage `i` is `S` plus the sum of the earlier changes. So the smallest start is

`S = max over i of (need_i − (delta_1 + … + delta_(i−1)))`, and at least 0.

In words: each stage makes a demand on the start, and the largest demand decides.

The order:

1. Stages with `delta ≥ 0` first, by rising `need`.
2. Then stages with `delta < 0`, by falling `need + delta`.

{{code: ADH-10/energy.teach.cpp region=solve}}

The variable `change` is the sum of the earlier changes. The comparator has three parts: which group comes first, the order within the gains, and the order within the losses.

### Why it works

**In one breath.** Gains never hurt what comes later, and among losses the comparison of two neighbours gives a clean key.

**Gains before losses.** Suppose a loss `y` stands directly before a gain `x`. Swap them. `x` is done with more energy than before, since `y` has not been subtracted yet. `y` is done with more energy too, because the gain of `x` came first. All others see the same sums. So the swap never hurts.

**Within the gains.** Let `x` and `y` be neighbours with `need_x ≤ need_y`. With `x` first, the demands on the start (apart from a common shift) are `need_x` and `need_y − delta_x`. Both are at most `need_y`. With `y` first, one demand is `need_y`. So `x` first is at least as good.

**Within the losses.** Write `delta = −c` with a cost `c > 0`. With `x` first the demands are `need_x` and `need_y + c_x`. With `y` first they are `need_y` and `need_x + c_y`. Since `need_x < need_x + c_y` and `need_y < need_y + c_x`, only the second demand of each order matters for the comparison:

- `x` first is better if `need_y + c_x < need_x + c_y`,
- which is `need_x − c_x > need_y − c_y`, that is `need_x + delta_x > need_y + delta_y`.

Each side speaks about one stage only, so it is a sort key ([[GRD-03.09]]).

**Check on the tiny example.** Keys 8 and 1: the larger first. ✓

**The mirror.** You can also find the rule for the losses by letting the film run **backwards**. Read from the end, each loss becomes a gain with the need `need + delta`. For gains, a small need comes first. In real time that is a small `need + delta` last.

### What it costs

`O(n log n)` for the sort, `O(n)` for the sum. The sums can reach `n` times the largest value: use 64 bits.

### Example problem E1: the hike

> **Problem.** Each task has a minimum energy and a change. All tasks must be done, in any order. Print the smallest start energy.
>
> Limits in the local tests: `n ≤ 6`, with `need ≥ max(0, −delta)`.
>
> Example: `(5, −5) (3, +2)` gives `3`.

**From first reading to a plan.** "Any order" and "smallest start" call for an exchange argument. Test one key for all first, for example "smallest need first". The brute force rejects it with two losses. Then separate gains and losses.

The condition `need ≥ −delta` says that the energy never becomes negative during a task. If a statement does not promise it, replace `need` by `max(need, −delta)`.

**Testing.** The comparison goes through all orders. The special cases are only gains, only losses, and changes of 0.

{{code: ADH-10/energy.contest.cpp region=snippet}}

### How to find an unusual order

1. **Write the cost of an order as a formula,** with prefix sums. Here it is a maximum of `need − prefix`.
2. **Swap two neighbours.** Write down both versions.
3. **Look at the signs.** If the comparison depends on whether something is positive, you have groups. Treat them one after another.
4. **Ask which group goes first,** again with a swap.
5. **Check the key with a brute force** over all orders for `n ≤ 7`.
6. **Try the film backwards.** A difficult rule can be an easy one in reverse.

### Another example: brackets

You have pieces of a bracket string, for example `))((`, `(()` and `)`. Join all pieces in a suitable order to one correct string, if possible.

Each piece has two numbers: `low`, the lowest level inside it when starting from 0, and `sum`, its total change. A piece `))((` has `low = −2` and `sum = 0`. It needs at least 2 open brackets before it. So `need = −low` and `delta = sum`. It is the hike with a start energy of 0. The pieces can be joined exactly when the order above needs no start energy and all changes add up to 0.

> [!pause] Quick check
> Can the pieces `)`, `(()` and `(` … `)` with the changes −1, +1 and 0 be joined, if the last one is `()`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Yes: `(()`, `()`, `)` gives `(()())`. The gains and zeros come first, the loss last.
>
> </details>

### When you may skip tasks

Now you have a fixed start energy and want to do as many tasks as possible.

**Gains:** take each gain as soon as you can, in the order of need. That never hurts.

**Losses:** the order is known, but which should be done? Use the sorted list and a DP: `dp[j]` is the largest remaining energy after `j` chosen losses. For each task, go through `j` from high to low: if `dp[j] ≥ need`, then `dp[j + 1] = max(dp[j + 1], dp[j] + delta)`. This takes `O(n²)`.

With a heap it is faster: go through the sorted losses, accept each, and if the energy does not suffice, give back the task with the largest cost, as in [[GRD-03.06]].

### Where the picture breaks

> [!picture] Where the hike differs
> The order is only a tool for one number, the start energy.
>
> | The picture suggests | What is true |
> |---|---|
> | the easiest stage first, always | true for gains, wrong for losses |
> | the inn with the largest gain first | its need may be too high; the need decides |
> | the energy at the end matters | it is the same for every order: start plus all changes |
> | stages have fixed neighbours | then it is a path problem and not a sorting problem |

### Mistakes and misconceptions

> [!watch] Sorting all tasks by need
> For the losses (6, −5) and (10, −2) it takes the 6 first and needs 15 instead of 10.

> [!watch] Sorting the losses by cost
> "Cheap losses first" takes (3, −1) before (9, −4). The need is `max(3, 9 + 1) = 10`. The key `need + delta` gives 2 and 5, so the second goes first: `max(9, 3 + 4) = 9`.

> [!watch] Doing the losses first to "have them behind you"
> In the first example this costs 8 instead of 3. Energy from the inns helps with every later stage.

> [!watch] Sorting the gains by gain
> (8, +10) before (2, +7) needs 8. The other order: `max(2, 8 − 7) = 2`.

> [!watch] Forgetting the 0
> If all demands are negative, the maximum is negative. A start energy below 0 makes no sense. The code begins with `start = 0`.

> [!watch] Treating `delta = 0` as a loss
> It may belong to the gains, since doing it never harms. In the loss group with the key `need` it also works. But in the gain group its place is found by the need alone. Choose one group, and handle it the same way everywhere in the comparator.

> [!watch] An inconsistent comparator
> If the first part tests `x.second > 0` and the second `x.second >= 0`, tasks with change 0 belong to both groups. `std::sort` may then behave arbitrarily.

### Check yourself

**1. Compute by hand.** (4, +1), (1, +3), (6, −2). What is the smallest start?

<details class="answer">
<summary>Answer</summary>

Order: need 1, need 4, then the loss. The demands are 1, `4 − 3 = 1` and `6 − 4 = 2`. The answer is 2.

</details>

**2. Predict.** All tasks are gains with need 0. What is the answer?

<details class="answer">
<summary>Answer</summary>

0. You start with 0, every demand is met, and no stage takes anything away.

</details>

**3. Compute by hand.** The losses (7, −7) and (5, −1).

<details class="answer">
<summary>Answer</summary>

The keys are 0 and 4, so the second first. The demands are 5 and `7 + 1 = 8`. The answer is 8. In the other order: 7 and `5 + 7 = 12`.

</details>

**4. True or false.** The energy at the end does not depend on the order.

<details class="answer">
<summary>Answer</summary>

True. It is the start energy plus the sum of all changes.

</details>

**5. Find the bug.** The comparator returns `x.first + x.second > y.first + y.second` for all tasks.

<details class="answer">
<summary>Answer</summary>

For the gains the order must follow the need. For (1, +1) and (5, +9), it would put the second first and need 5 instead of `max(1, 5 − 1) = 4`.

</details>

**6. What changes if.** the need is only checked at the **end** of a task?

<details class="answer">
<summary>Answer</summary>

Then `need` becomes `need − delta` in the old sense: the energy before the task must be at least that. Convert, and use the same program.

</details>

**7. Explain it back.** Why do only the second demands matter for two losses?

<details class="answer">
<summary>Answer</summary>

Each stage's own need is smaller than the same need after a loss has been subtracted. So in both orders the larger demands are the ones of the later stage, and they contain the others.

</details>

### Change one thing

The hiker has a partner. The tasks may be shared between the two, each with the same start energy. Predict what happens to the rule.

The order **within** each person's tasks is still the one above. But who does what is a new decision with `2^n` possibilities. For small sums a DP over the sorted list works. In general it is hard. The rule for the order does not solve the choice.

### Quick recap

- The smallest start is the maximum of `need − (sum of the earlier changes)`.
- Gains first, by rising need.
- Losses then, by falling `need + delta`.
- Find such rules by swapping neighbours and looking at the signs.
- Reading the process backwards turns losses into gains.
