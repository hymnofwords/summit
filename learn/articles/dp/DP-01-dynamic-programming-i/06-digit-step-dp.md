---
id: DP-01.06
title: "Steps and digits"
level: L3
hard: false
prereqs: [DP-01.04, DP-01.05]
cues: ["steps and digits", "digit step dp", "fewest operations to reach a number", "operations on a number", "pull versus push dp", "dp over a number line", "dp over digit positions", "last digit as the state", "count numbers with a digit rule", "numbers whose neighbouring digits differ by one", "no leading zero", "positions and a small alphabet", "go back from n", "implicit graph of values", "each value is a state", "sum over the previous digit"]
---

> [!story] The three-button calculator
> A toy calculator has a display that starts at 1 and only three buttons: add 1, double, triple. A child wants to see the number 37 on the display with as few presses as possible. She could try all the sequences of presses, but the number of sequences grows like three to the power of the length. Instead she asks backwards: "what was on the display before the last press?" If the last press was "add 1", the display showed 36. If it was "double", 37 would have to be even, so it is not possible. If it was "triple", 37 would have to be a multiple of 3, and it is not. So the display showed 36 before. She makes a list on paper: for every number from 1 upwards, the fewest presses to show it, filling in each number from the ones before it. When she reaches 37 the list tells her the answer.

In the earlier sections a state was a position in a row, a prefix, or a remaining length. Here two new kinds of state appear. In the first problem, the state is a **number**, and the transitions are the operations that lead to it. In the second, the state is a **position in a number written in digits**, together with the digit written last. Both are small ideas, and both are the foundation of larger things: shortest paths on an implicit graph, and the digit dynamic programming of a later article ([[DP-05]]).

### The picture: stepping stones and an odometer

> [!picture] Stones with a count on them
> Think of the numbers as stones in a stream, each with the fewest presses written on it.
>
> | At the stream | In the program |
> |---|---|
> | a stone | a **state**: the number `v` |
> | the figure painted on the stone | the stored value `steps[v]`, the fewest presses to reach `v` |
> | the stone you start from | the **base case** `steps[1] = 0` |
> | a hop from a stone to the next one | an **operation**: `+1`, `×2` or `×3` |
> | looking back: from which stones could I have hopped here? | the **pull** transition: `v - 1`, `v / 2` and `v / 3` when they are whole numbers |
> | looking forward: where can I hop from this stone? | the **push** transition: `v + 1`, `2v` and `3v` |
> | an odometer with one wheel per digit | a number as a list of digit positions |
> | the wheel to the left of the one you are turning | the **previous digit**, the one thing the digit rule looks at |

![A row of boxes numbered one to thirteen. The route one, three, six, twelve, thirteen is highlighted with arrows labelled times three, times two, times two, plus one. A note gives the fewest steps for each highlighted number.](img/steps.svg)

The trace fills the whole list for the numbers up to 13. For every value it shows the three candidates, the number of presses, and the best last operation. The last line walks back from 13 to 1.

{{trace: DP-01/ops.trace.md}}

Look at the row for 6. Via `+1` from 5 it takes 4 presses; via `×2` from 3 it takes `1 + 1 = 2`; via `×3` from 2 it takes `1 + 1 = 2`. The best is 2. Look at the row for 10. Via `+1` from 9 it takes `2 + 1 = 3` presses. Via `×2` from 5 it takes `3 + 1 = 4`. The best is 3: the presses `×3`, `×3`, `+1`.

### The idea in plain words

**A number is a state when operations move between numbers.** If the problem says "start from 1 and apply operations to reach `n`", every number between 1 and `n` that you could pass through is a state. The value of the state is the number of operations used to reach it. Some numbers cannot be passed through (anything above `n` cannot lead back down, if all operations make numbers larger), so the table needs only the numbers up to `n`.

**Pull: ask where you came from.** To fill `steps[v]`, list every operation that could have been the last one and look at the number before it. For `+1` it is `v - 1`. For `×2` it is `v / 2`, but only when `v` is even. For `×3` it is `v / 3`, but only when `v` is a multiple of 3. The value is one more than the best of these. This is the same "choose the last step" idea as before, now with a condition on which steps are possible.

**Push: spread forward.** The same table can be filled the other way: when `steps[v]` is final, update `steps[v + 1]`, `steps[2v]` and `steps[3v]` with `steps[v] + 1` if that is better. For this to be correct, every state must be final before it pushes. Here that holds because every operation increases the number, so going upward in `v` finalises each state before it is used. Push has the advantage that you never have to worry about divisibility, and it works when the operation is easy to apply but hard to undo.

**Why it is a shortest-path problem in disguise.** The numbers are the nodes of a graph and each operation is an edge of length 1. The table is the shortest distance from node 1. Because every edge goes from a smaller number to a larger one, a left-to-right pass is enough and no queue is needed. If the operations could also go down, the order would be unclear and a breadth-first search would take over ([[GR-03]]).

**Digits: the state is the position and the last digit.** A number with `d` digits is a string of `d` characters. When a rule talks about neighbouring digits, we build the number from left to right, and the state records how many digits we have written and what the last one was. There are `d` positions and ten possible last digits, so there are at most `10 d` states. The first digit has its own rule: it cannot be 0.

**Counting digit strings is counting strings.** Section [[DP-01.03]] counted bit strings with a rule on runs. This is the same method with ten symbols instead of two. The new point is that the symbols have a structure (digits are close to each other when they differ by at most one), which decides which transitions exist.

### A tiny example by hand

**Operations, target 10.** `steps[1] = 0`.
- 2: `+1` from 1: 1. So 1.
- 3: `+1` from 2: 2; `×3` from 1: 1. So 1.
- 4: `+1` from 3: 2; `×2` from 2: 2. So 2.
- 5: `+1` from 4: 3. So 3.
- 6: `×2` from 3: 2; `×3` from 2: 2. So 2.
- 7: `+1` from 6: 3. So 3.
- 8: `+1` from 7: 4; `×2` from 4: 3. So 3.
- 9: `×3` from 3: 2. So 2.
- 10: `+1` from 9: 3; `×2` from 5: 4. So 3.

The route for 10 walks back through 9, 3, 1: presses `×3`, `×3`, `+1`.

**Digits,** `d = 2`. Numbers of one digit: digits 1 to 9, one each (ending digit `x` has 1 number for `x = 1..9` and 0 for `x = 0`). For two digits, the number ending in digit `x` can have as its first digit any `y` with `|x - y| <= 1` and `y >= 1`:
- `x = 0`: `y` in `{0, 1}`, but only `y = 1` is allowed: 1 number (`10`).
- `x = 1`: `y` in `{0, 1, 2}`, minus 0: 2 numbers (`11`, `21`).
- `x = 2..8`: three numbers each (for `x = 2`: `12`, `22`, `32`).
- `x = 9`: `y` in `{8, 9}`: 2 numbers.

The total is `1 + 2 + 7 · 3 + 2 = 26`.

### The precise version

The fewest operations. `steps[v]` takes the best of the three possible last operations.

{{code: DP-01/snippets.cpp region=fewest-ops}}

The digit strings. `ending[x]` is the number of strings of the current length whose last digit is `x`.

{{code: DP-01/snippets.cpp region=stepping}}

Rules to remember:

1. **Decide what a state is: a value or a position.** Operations on a number make the number the state. A rule on digits makes the position and the last digit the state.
2. **Pull needs conditions.** Check that `v` is divisible before dividing. Skipping a condition reads a wrong cell.
3. **Push needs final values.** A state may push only when its value is final. State the order of the loop that guarantees it.
4. **The first digit has its own rule.** Leading zeros are not allowed in most problems; set the first row of the table by hand.
5. **Limit the digits of the previous state to the ones the rule allows.** Here that is `x - 1`, `x`, `x + 1`, cut to the range 0 to 9.
6. **Check small cases by listing.** The numbers of two digits can be listed by a loop, and the table must agree.

### Why it works

**In one breath.** Every route to `v` has a last operation, so the shortest route to `v` is one more than the shortest route to the number before it; the table takes the best over the operations that can be the last one, and the digit table takes every possible previous digit.

**The full argument.** We prove it for the operations; the digit version is the same argument as in the third section.

Let `OPT(v)` be the fewest presses to show `v`. Take a best route to `v` with `v > 1`. Its last press was one of three: `+1`, so the display showed `v - 1`; `×2`, so it showed `v / 2` and `v` is even; or `×3`, so it showed `v / 3` and `v` is divisible by 3. The part of the route before the last press is a route to that earlier number, and it must be a shortest one, or replacing it by a shortest one would shorten the whole route. So `OPT(v)` is one plus `OPT` of the number before, for the operation that was used. Every operation that is possible gives a route of that length, so none can beat `OPT(v)`. So `OPT(v)` is one plus the smallest `OPT` over the possible predecessors. The predecessors `v - 1`, `v / 2`, `v / 3` are all smaller than `v`, so filling in increasing order has them ready.

*Digits.* Let `N(len, x)` be the number of strings of `len` digits with no leading zero, neighbouring digits differing by at most 1, ending in `x`. A valid string of length `len` ending in `x` is a valid string of length `len - 1` ending in `y`, with `|x - y| <= 1`, followed by `x`. The two maps (remove the last digit; append `x`) are inverse to each other on the valid strings, so `N(len, x)` is the sum of `N(len - 1, y)` over the allowed `y`.

*Push and pull agree.* Both fill the same table because both use the same set of edges, `u -> v` for each operation that turns `u` into `v`. Pull reads the edges that enter `v`; push writes the edges that leave `u`. The value of a state is final when all the edges into it have been used, and in an order where every edge goes upward both loops satisfy this.

**Check on the tiny example.** The table for 10 gives 3, and the route `1 -> 3 -> 9 -> 10` has three presses. A route with only two presses would have to reach 10 from `{2, 3}`, and two presses reach only `3, 4, 6` and `9`; 10 is not among them. So 3 is the least. The digit table gave 26 for two digits, and a loop over the numbers 10 to 99 that tests each pair of digits finds the same 26.

### What it costs

The operation table has `n` states and three transitions each: `O(n)` time and memory. The digit table has `d` lengths, ten digits and up to three previous digits: about `30 d` steps, `O(d)` time and `O(1)` memory with two rows.

How rare are the numbers that satisfy the digit rule? The run shows, for several lengths `d`, how many `d`-digit numbers have all neighbouring digits within 1 of each other, and the share.

{{code: DP-01/digits.run.md}}

At 14 digits only about 9 million of the `9 · 10^13` numbers qualify, around one in ten million. The count grows by a factor of about 2.9 per digit, while the total grows by 10, so the share falls quickly. The table never lists them; it counts them in 14 short steps.

### Example problem E1: the three-button calculator

> **Problem.** A display shows 1. One press does one of three things: add 1, multiply by 2, multiply by 3. Print the fewest presses after which the display shows exactly `n`.
>
> Limits: `1 <= n <= 10^6`.
>
> Sample input: `10`. Sample output: `3`.

In the sample, `1 -> 3 -> 9 -> 10` takes 3 presses, and 2 presses cannot show 10.

**Plan.**
1. **State.** `steps[v]` is the fewest presses to show `v`.
2. **Transition.** One plus the smallest of `steps[v - 1]`, `steps[v / 2]` (if `v` is even) and `steps[v / 3]` (if `v` is a multiple of 3).
3. **Base.** `steps[1] = 0`. **Answer.** `steps[n]`.

{{code: DP-01/reach.teach.cpp region=solve}}

For `n = 1` the loop does not run and the answer is 0. Every number from 1 to `n` can be reached by adding 1 repeatedly, so no cell is ever left empty.

The program was compared with a slow one that is a different method: a breadth-first search forward from 1 over the three operations, which stops adding values above `n`, and reads off the distance to `n`. The random inputs are `n` from 1 to 200 (three times in four) or from 1 to 5000. The hand-made inputs are `n` = 1, 2, 3, 4, 5, 6, 7, 10 (the sample), 11, 12, 17, 27, 100, 243, 1000 and 5000.

**Cost.** `O(n)` time and memory.

**Contest version.** The same loop.

{{code: DP-01/reach.contest.cpp region=snippet}}

### Example problem E2: neighbouring digits within one

> **Problem.** Count the numbers with exactly `d` digits (no leading zero) in which every two neighbouring digits differ by at most 1. For example `1232` and `4556` qualify; `1357` does not. Print the count modulo `10^9 + 7`.
>
> Limits: `1 <= d <= 10^6`.
>
> Sample input: `3`. Sample output: `75`.

For `d = 2` the count is 26 (listed above); for `d = 3` it is 75.

**Plan.**
1. **State.** `ending[x]` is the number of qualifying strings of the current length that end in the digit `x`.
2. **Transition.** For each `x`, the new `ending[x]` is the sum of the old `ending[y]` for `y` from `x - 1` to `x + 1` inside `0..9`.
3. **Base.** Length 1: `ending[x] = 1` for `x = 1..9`, and 0 for `x = 0`. **Answer.** The sum of the cells at length `d`.

{{code: DP-01/stepping.teach.cpp region=solve}}

The new row is built in a separate array and then swapped in. If the row were updated in place, `ending[x]` would read values that have already moved on to the next length.

The program was compared with a slow one that runs through every `d`-digit number, writes it out as text and checks every neighbouring pair of digits. The random inputs have `d` from 1 to 6 (up to 900 000 numbers for the largest). The hand-made inputs are `d` = 1, 2, 3, 4, 5, 6 and 7.

**Cost.** `O(d)` time with a constant of about 30, and `O(1)` memory.

**Contest version.** The same loop with the first row set directly.

{{code: DP-01/stepping.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the stones and the odometer stop helping
> The stones show one-way hops, and the odometer shows a fixed width. Real problems differ in these ways.
>
> | The picture says | What the program must also handle |
> |---|---|
> | every hop goes upward | if an operation can go down (subtract, divide), the order of filling is lost and the table needs a search that revisits states ([[GR-03]]) |
> | every stone up to `n` is needed | for large `n` (say `10^18`) the table does not fit; only the numbers reachable backwards from `n` matter, and a memoised recursion with a hash map can visit only those |
> | an odometer has a fixed number of wheels | the numbers in a range have different numbers of digits, and the bound on the number (not only the digit count) is the subject of digit DP ([[DP-05]]) |
> | a wheel shows any of the digits 0 to 9 | the first wheel may not show 0; a leading zero breaks the count |
> | the stone has one painted figure | for some problems a state needs a pair (the fewest presses and the number of ways to reach it), which is the next level of the same idea |

### Mistakes and misconceptions

> [!watch] Dividing without checking
> `steps[v / 2]` for odd `v` reads the cell of the rounded-down number, which is a different state. Test `v % 2 == 0` first.

> [!watch] Believing a greedy rule is enough
> Going upward and always taking the biggest press that does not pass `n` is not safe. For `n = 8` it gives `1, 3, 6, 7, 8`, which is 4 presses, while `1, 2, 4, 8` takes 3. Always use the table.

> [!watch] Allowing a leading zero
> The digit table must start the first position with the digits 1 to 9. If you start with `ending[0] = 1`, the strings that start with 0 are counted.

> [!watch] Updating the digit row in place
> An in-place update lets a cell read its neighbour after the neighbour has already been changed. Use a second row, or go through the digits in an order that avoids it.

> [!watch] Forgetting the modulus
> The counts grow by a factor of about 2.9 per digit, so for `d` of a few dozen they pass `10^18`. Reduce after every addition.

> [!watch] Using the digit-count formula for numbers below a bound
> The table counts numbers with exactly `d` digits. A problem that asks for numbers up to a bound that is not a power of 10 needs the digit DP of [[DP-05]], where the state also records whether the prefix is still equal to the bound.

> [!watch] Building the table for a huge number
> A table up to `n` is fine for 10^6. For `n = 10^18` it can never be stored. Look at which cells are really read: halving leads to very few numbers. A recursion with a map stores only these.

### Check yourself

**1. Pull.** Which cells does `steps[12]` read, and which does `steps[13]` read?

<details class="answer">
<summary>Show answer</summary>

`steps[12]` reads `steps[11]`, `steps[6]` (12 is even) and `steps[4]` (12 is a multiple of 3). `steps[13]` reads only `steps[12]`, since 13 is odd and not a multiple of 3.

</details>

**2. Push.** In the push version, why must the outer loop go upward in `v`?

<details class="answer">
<summary>Show answer</summary>

All operations increase the number, so every route to `v` passes only through smaller numbers. By the time the loop reaches `v`, all the states that can push into `v` have already done so, and `steps[v]` is final.

</details>

**3. Hand run.** What is `steps[8]`, and which presses achieve it?

<details class="answer">
<summary>Show answer</summary>

3: `1 -> 2 -> 4 -> 8` with three doublings. The `+1` route from 7 needs 4.

</details>

**4. Digits.** How many three-digit qualifying numbers end in the digit 0?

<details class="answer">
<summary>Show answer</summary>

The strings of length 2 that end in 0 or 1 can be extended by a final 0: `ending2[0] + ending2[1] = 1 + 2 = 3` (`100`, `110`, `210`).

</details>

**5. Counting growth.** The number of qualifying numbers grows by a factor of about 2.9 per digit. About how many digits make the count pass `10^9`?

<details class="answer">
<summary>Show answer</summary>

About 19 digits. The count is 9.4 million at 14 digits, and each extra digit multiplies it by about 2.9, so five more digits give about `2 · 10^9`. The table gives the exact digit.

</details>

**6. Spot the bug.** A student starts the digit table with `ending[x] = 1` for all `x` from 0 to 9. What does it count for `d = 2`?

<details class="answer">
<summary>Show answer</summary>

It also counts the two strings `00` and `01`, which start with 0, so the result is 28 and not 26.

</details>

### Variants and extensions

- **More operations.** Add `×5` or `-1`: the pull transition gets another term. With a subtraction the table is no longer ordered, and a search is needed.
- **Counting the routes.** Keep a second table with the number of shortest routes: the count for `v` is the sum of the counts of the predecessors that give the best value.
- **Rebuilding the route.** Store the winning predecessor for each `v` and walk back, as in the trace.
- **Other digit rules.** "No two equal neighbours", "digit sum at most `s`", "no digit 4": all use the position and a small summary of the digits written so far as the state.
- **Bounded numbers.** Counting the numbers up to a bound with such a rule is the digit DP of [[DP-05]]; the state gets one more flag.

### What to practise next

- Go on to [[DP-01.07]], where the state is a cell of a grid.
- Fill the operation table by hand up to 20 and mark which numbers have more than one best last operation.
- Count by hand the three-digit numbers whose digits all differ by at most 1 from the next, and check against 75.

### Quick recap

- When operations turn one number into another, the numbers are the states and the table holds the fewest operations.
- Pull asks "which numbers could come directly before", with conditions such as divisibility; push spreads the value forward. Both fill the same table.
- If every operation goes up, a left-to-right pass is enough, and the problem is a shortest path on an implicit graph.
- For a rule on neighbouring digits, the state is the length so far and the last digit; the first digit has its own rule.
- Counts of digit strings grow exponentially and are taken modulo a prime after every addition.
- A greedy choice of operations is often wrong; the table is not.
