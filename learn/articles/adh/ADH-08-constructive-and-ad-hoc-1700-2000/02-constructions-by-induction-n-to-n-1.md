---
id: ADH-08.02
title: "Constructions by induction (n to n + 1)"
level: L5
hard: false
prereqs: [ADH-08.01]
cues: ["print any set of n numbers", "build for n from n - 1", "schedule for 2^k players", "answer for small n is easy"]
---

> [!story] Every share divides the pot
> Print `n` **different** positive whole numbers so that each of them divides their total. For `n = 10`, what would you print?
>
> Random guessing fails quickly. Ten numbers must all divide one total, and the total depends on all ten.

The statement gives you a free parameter, `n`. When small sizes are easy, ask whether an answer of size `n` can be **grown** into one of size `n + 1`. That is induction used as a building tool.

### The picture

> [!picture] A house that can always take one more room
> A builder has a house plan with three rooms that passes every rule. She also has a recipe that adds one room to **any** passing house and keeps it passing. She can now deliver a house of any size.
>
> | For the builder | In the proof and program |
> |---|---|
> | the three-room plan | the base case |
> | a finished house that passes | the hypothesis |
> | the recipe for one more room | the step |
> | inspecting the rules again | proving the step |
> | building room after room | a loop from 3 to n |
>
> **Where the picture breaks:** real rooms can be added anywhere. The recipe often relies on a special feature of the old house. That feature must also be true of the new one.

### The idea in plain words

Solve a tiny size by hand. Find a change that adds one item and repairs the rule. Then check that the new object satisfies everything the change needed, so it can be changed again.

The last sentence is where most attempts fail. You often have to promise **more** than the statement asks, so that the next step has something to work with.

### A tiny example by hand

For `n = 3` the list 1, 2, 3 works: the total is 6. To grow it, we add a number `x` and the total becomes `6 + x`. The old numbers divide 6. So they divide `6 + x` if they divide `x`. The new number divides `6 + x` if it divides 6. The choice `x = 6` does both.

**Predict** the list for `n = 5` before reading the table.

{{trace: ADH-08/02.trace.md}}

![Three rows of boxes. Each row adds a new box holding the previous total, and the total doubles.](img/02.svg)

*The new box copies the old total, so the total doubles.*

### The precise version

Claim: for every $n \ge 3$ there is a list of $n$ different positive numbers, each dividing the total $T_n$.

1. **Base.** $n = 3$: the list 1, 2, 3 with $T_3 = 6$.
2. **Hypothesis.** A valid list of size $n$ exists with total $T_n$.
3. **Step.** Append $T_n$. The new total is $2T_n$.

### Why it works

> [!why] Check all three promises again
> **Divisibility of old entries.** Each old entry divides $T_n$, so it divides $2T_n$.
>
> **Divisibility of the new entry.** $T_n$ divides $2T_n$.
>
> **Different.** The total of at least two positive numbers is bigger than each of them. So $T_n$ is not already in the list.

The third check needs the list to hold at least two numbers. That is why the base matters: from the list `1` the step would give `1, 1`.

Small sizes fall outside the pattern. `n = 1` is the list `1`. For `n = 2` there is no answer: if `a` divides `a + b` then `a` divides `b`, and the reverse also holds, so `a = b`.

### The proof, walked through n = 4

Take the list 1, 2, 3 with total 6 and append 6. Now check as a suspicious reader would.

- Does 1 divide 12? Yes. Do 2 and 3? Yes, because each divided 6, and 12 is twice 6.
- Does the new entry 6 divide 12? Yes, 12 is exactly two of them.
- Is 6 new? The old entries are all below the old total.
- Can we do it again? The new list has at least two entries, and every promise holds. Those are all the step asked for.

The fourth question is the engine. If the answer were "only if the last entry is odd", the second step would fail, however nicely the first went. Always run your recipe **twice** by hand. Many broken recipes survive one step and die on the second.

In code, the same habit is a loop that builds sizes 1 to 50 and checks each with a verifier. The verifier is short: right size, all different, all positive, each divides the sum. It does not care how the list was made, so it can judge any future idea too.

### What it costs

The loop is $O(n)$. The numbers are the problem: they double each step. At $n = 60$ the total is about $8.6 \times 10^{17}$, which still fits in `long long`. A statement asking for $n = 1000$ needs a different construction or big integers. Read the value limit before you commit to a recursion that doubles.

### The code

{{code: ADH-08/divide.hpp region=solve}}

### Example problem E1: a timetable for a club

> **Problem.** `n` players, where `n` is a power of two. Plan `n − 1` days. Each day everyone plays exactly one game, and each pair meets exactly once.

**Natural attempt.** Pair players greedily day by day. Late days often leave two players who have already met, and you must undo earlier days.

**Induct on a doubling.** Suppose you can plan a club of size `h`. A club of size `2h` is two halves.

1. For the first `h − 1` days, each half follows the small plan among itself.
2. For the last `h` days, everyone plays someone in the other half. On day `s`, player `p` of the first half meets player `h + (p + s) mod h`.

Pairs inside a half meet once, by the hypothesis. A pair across halves meets on the one day whose shift matches. That is `(h − 1) + h = 2h − 1` days, exactly what is needed. The base is one player and no days.

Here the step goes from `h` to `2h`, not from `n` to `n + 1`. Choose the step that keeps the structure.

{{code: ADH-08/rounds.hpp region=build}}

Then look at what you built. For suitable shifts the doubling gives a closed form: on day `d`, player `p` meets `p XOR d`. It is its own inverse, it never equals `p` when `d > 0`, and each pair `p, q` meets only on day `p XOR q`. Induction found the structure, and three short facts now prove it directly.

{{code: ADH-08/rounds.hpp region=xor}}

Both versions take $O(n^2)$ time, which is the size of the output.

### When the step will not go through

- **Promise more.** A circle is easier to extend than a line if the new item needs two neighbours. Add "first and last also fit" to the hypothesis.
- **Jump by two or four.** If parity blocks `n → n + 1`, go `n → n + 2` and give two base cases.
- **Split in halves**, as above, when the structure mirrors itself.
- **Remove first.** Take a valid object of size `n + 1`, delete something, and see what is left. The step is that deletion run backwards. [[ADH-06.01]] used the same move.

### Building the recipe: patterns that differ in half the places

Here is a construction where the step doubles the size, and the promise has to be chosen with care. You have `n` positions, with `n` a power of two. Make `n` patterns of +1 and −1, such that any two different patterns disagree in **exactly half** the positions.

**Sizes by hand.** For `n = 1` the single pattern is `+`. For `n = 2` take `++` and `+−`. They disagree in one place of two.

**Look for a doubling.** Each old pattern `u` has length `h`. Make two new patterns of length `2h` from it: `u` followed by `u`, and `u` followed by `−u`, where `−u` flips every sign.

**Check every kind of pair.** This is the part not to skip.

1. `uu` against `vv`, with `u ≠ v`. They disagree in half of each half, by the hypothesis. That is `h/2 + h/2 = h`.
2. `uu` against `u(−u)`. The first halves agree everywhere. The second halves disagree everywhere. That is `h`.
3. `uu` against `v(−v)`, with `u ≠ v`. The first halves disagree in `h/2` places. The second halves disagree exactly where the first agreed, another `h/2`. Total `h`.

The case `u(−u)` against `v(−v)` is the same as case 1. All pairs disagree in `h` of `2h` places, so the step holds. The number of patterns doubled along with the length.

As with the timetable, a formula falls out afterwards. Position `j` of pattern `i` is −1 exactly when `i AND j` has an odd number of ones. A short script confirms that the doubling and the formula agree up to size 16, and that every pair differs in half the places. In a contest you would discover it by doubling and then code whichever version you trust more.

This example shows why you should **write out the pairs**. A new object creates new relationships: old with old, old with new and new with new. Each needs a reason.

### Where the picture breaks

A house accepts any new room. A combinatorial object may not. If your recipe needs "the old list contains 1", then say so in the hypothesis and check that the new list still contains 1. An unstated feature is a hole in the proof.

### Mistakes and misconceptions

> [!watch] Adding the total plus one
> From 1, 2, 3 adding 7 gives total 13. Now 2, 3 and 7 all fail to divide it.

> [!watch] Starting from too small a base
> From `1`, appending the total gives `1, 1`. The entries are no longer different.

> [!watch] Answering for `n = 2`
> For two numbers `a < b` the total is `a + b`. The larger one, `b`, must divide it, so it divides `a`, which is smaller. That is impossible. A program that prints 1, 2 is wrong, since 2 does not divide 3. Treat `n = 2` on its own.

> [!watch] An int total
> With 32-bit integers the total first overflows at n = 32, where it should be 3,221,225,472.

> [!watch] Using XOR for six players
> On day 2 the formula pairs players 4 and 5 with "6" and "7". The shortcut needs a power of two.

> [!watch] Forgetting to shift the second half
> Copying the small plan to players `h … 2h − 1` without adding `h` sends them to opponents in the first half.

> [!watch] Recording one side of a game
> On cross days you must set both `partner[p] = q` and `partner[q] = p`.

### Check yourself

**1. Predict** the list for `n = 8`.

<details class="answer">
<summary>Double the last total</summary>

1, 2, 3, 6, 12, 24, 48, 96. From 6 on, each number equals the total before it.

</details>

**2. Why** must the list have two numbers before the step?

<details class="answer">
<summary>Compare total and entry</summary>

With one number the total equals that number, so the appended entry is a repeat.

</details>

**3. What if** the entries need not differ?

<details class="answer">
<summary>The easy cheat</summary>

`n` ones work at once, because 1 divides every total. The word "different" is what makes the problem.

</details>

**4. Compute.** With 8 players, whom does player 5 meet on day 3?

<details class="answer">
<summary>Write both in binary</summary>

Player 6: `101 XOR 011 = 110`, which is 6.

</details>

**5. Find the flaw:** "Any n players: add one player to a plan for n − 1."

<details class="answer">
<summary>Count the days</summary>

With an odd number of players someone rests each day. The step changes the number of days and the rest pattern, so the hypothesis must describe who rests.

</details>

**6. Explain** the difference between a base case and a special case.

<details class="answer">
<summary>Which one does the step start from?</summary>

The base is where the step begins. A special case such as n = 1 or n = 2 is handled on its own and never fed into the step.

</details>

### Change one thing

Ask instead that **no** entry divides the total. The doubling recipe is useless, and you need a new base and a new step. Try sizes 2 and 3 by hand first.

**Book shelf.** [[book:ENG:219|Engel, chapter 8]] is about induction as a building method. [[book:ZTZ:86|Zeitz, section 3.2]] shows the partner trick of removing extremes and applying the hypothesis to what is left.

> [!pause] Before moving on
> A construction by induction is a base, a recipe, and a re-check of every promise. Next the object being grown is a path inside a network.
