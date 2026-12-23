---
id: DP-07.01
title: "Prefix minimums to speed up transitions"
level: L5
hard: false
prereqs: [GR-03]
cues: ["prefix minimum speeds up a DP", "next choice must not be smaller than the previous one", "dp over stages where you can only move one way", "min over all k <= j of the previous row", "cost grows with distance moved", "two sweeps left and right", "O(n m^2) DP is too slow"]
---
> [!story] The ferry that only drifts east
> A courier crosses a chain of islands. Between each pair of islands there are m docks, numbered from west to east. The current only pushes east, so after using dock k you may land the next crossing at dock k or at any dock east of it, never west. Landing at dock j on crossing i costs a harbour fee. Each dock you drift also costs fuel. You want the cheapest way across.
>
> The first program is the honest one. For each crossing and each landing dock j, try every earlier dock k from 0 to j. With 2,000 crossings and 2,000 docks that is about 2,000 · 2,000 · 2,000 / 2 = 4·10^9 steps. A one-second limit allows about 10^8.

The waste is easy to see once you look at two neighbouring docks. Dock 7 searches docks 0 to 7. Dock 8 searches docks 0 to 8. That is the same search with one extra entry. Why start it again?

### The picture: walking a market with one note in your pocket

> [!picture] The best price seen so far
> You walk along a row of stalls from west to east, looking for the cheapest apple. You do not walk back to compare. You keep one note: the best price seen so far. At each stall you read its price, update the note if it is better, and carry on. At any stall, the note answers "what is the cheapest among this stall and all the stalls behind me?"
>
> | In the market | In the program |
> |---|---|
> | the row of stalls | the docks of the previous crossing |
> | a stall's price | `best[k]` |
> | the note in your pocket | the running minimum |
> | the stall you are standing at | landing dock j |
> | "cheapest so far" | the minimum over all k ≤ j |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Four docks with old costs 4, 9, 7, 8; after subtracting twice the dock number they are 4, 7, 3, 2; the running minimum reads 4, 4, 3, 2.](img/01.svg)

### The idea in plain words

The new row looks only westwards in the old row. So walk the docks from west to east and remember the best old value met so far. Each new cell is then one comparison and one addition. The whole row costs m steps instead of about m²/2.

The fuel charge needs one small trick. It depends on where you came from and where you land. Split it into a part you can write down when you pass the old dock and a part you add when you land.

### A tiny example by hand

Fuel costs 2 per dock drifted. There are 3 crossings and 4 docks. The fees are:

```text
crossing 0:  4  9  7  8
crossing 1:  9  6  3  9
crossing 2:  8  9  9  1
```

On the first crossing you choose any dock and pay only its fee. So `best` starts as 4, 9, 7, 8. The program fills the next two rows. Read the columns from left to right.

> [!pause] Predict
> For crossing 1, dock 1, which old dock will the running minimum point at: dock 0 or dock 1?
>
> <details class="answer">
> <summary>Compare them after the adjustment</summary>
>
> Dock 0. Its adjusted value is 4 − 0 = 4. Dock 1 has 9 − 2 = 7. So coming from dock 0 and paying 2 fuel (4 + 2 = 6) beats staying at dock 1 (9).
>
> </details>

{{trace: DP-07/01.trace.md}}

Check one cell by hand. Crossing 1, dock 3: the options are 4 + 6, 9 + 4, 7 + 2 and 8 + 0, so the cheapest way to arrive is 8. Add the fee 9 and you get 17, which is what the table shows.

### The precise version

Let `fee[i][j]` be the fee and `w` the fuel cost per dock. Let `dp[i][j]` be the cheapest total for crossings 0 to i that ends at dock j. Then:

$$dp[i][j] = fee[i][j] + \min_{0 \le k \le j} \big(dp[i-1][k] + w\,(j-k)\big)$$

In words: pick the old dock k at or west of j, pay its total, pay the drift, then pay the new fee. The first row is `dp[0][j] = fee[0][j]`.

Now rearrange the inside. The term `w·j` does not depend on k, so it can leave the minimum:

$$dp[i][j] = fee[i][j] + w\,j + \min_{0 \le k \le j} \big(dp[i-1][k] - w\,k\big)$$

The minimum now ranges over numbers that depend only on k. As j grows by one, exactly one new number joins the set. So:

```pseudo
for i from 1 to n − 1:
    low ← ∞
    for j from 0 to m − 1:
        low ← min(low, best[j] − w·j)     (best[j] is still the old row)
        best[j] ← low + w·j + fee[i][j]
```

### Why it works

**The reason in one breath:** after the line that updates `low`, it holds the smallest `dp[i−1][k] − w·k` for every k from 0 to j.

**Start.** Before dock 0, `low` is infinity, the minimum of nothing. After the update at j = 0 it holds the single value for k = 0.

**Keeping it true.** Assume `low` covers k = 0 to j − 1. The update takes the smaller of `low` and the value for k = j. So it covers 0 to j.

**The read must happen first.** `best[j]` still holds `dp[i−1][j]` at the moment we read it, because we only overwrite it on the next line. Every dock east of j is also still old. Dock indices west of j are already new, but the loop never reads them again.

**End.** After the last row, the smallest entry of `best` is the cheapest trip, since any dock may be the last one.

### What it costs

Time is O(n·m): one update per cell. Memory is O(m), because only the previous row matters. With n = m = 2,000 that is 4·10^6 steps, a thousand times fewer than before.

Watch the number sizes. With fees up to 10^9 and 2,000 crossings, a total can reach 2·10^12. That needs `long long`. The adjusted value `best − w·j` can be negative. That is fine, because it is only an intermediate number.

### The code

{{code: DP-07/01.cpp region=main}}

Line by line. The first `for` fills row 0 with plain fees. The variable `cheapestStart` is created anew for each crossing, so nothing leaks from the previous row. Inside the column loop, the update reads the old `best[j]` and the next line writes the new one.

The compact contest form looks different but does the same job. It relaxes the old row in place: after it, `best[j]` is the cheapest way to **arrive** at dock j. Then you add the fees.

{{code: DP-07/01c.cpp region=snippet}}

The line `best[j] = min(best[j], best[j − 1] + walk)` says: either start here, or arrive at the dock just west and drift one more. Chains of one-dock drifts give any longer drift. Both programs passed 1,000 random tests against a search that tries every path.

> [!why] Two ways to see the same trick
> The first form keeps the minimum of `dp[k] − w·k` and adds `w·j` back. The second carries the value along, adding `w` at each step. They are equal because `w·(j − k)` is `w` added `j − k` times.

### Example problem E1: the ferry that can turn back

**Statement.** The same crossings, but now you may drift either way. Every dock moved costs w.

**What changes.** The old dock k can now be on either side of j, at cost `w·|j − k|`. One sweep from the west handles the old docks at or west of j. A second sweep from the east handles the rest. Because both sweeps take minima, running one after the other gives the true minimum over all k.

{{code: DP-07/01w.cpp region=main}}

Why is chaining the two sweeps safe? After the first sweep, `best[j]` is the cheapest arrival from the west. The second sweep compares that with arrivals from the east. A route that goes west then east would pay for extra docks, so it can never win. So mixing the sweeps does not invent cheaper routes that do not exist.

For the tiny fees above, the two-way answer is 13, the same as the one-way answer. The cheapest trip never wanted to go back. The program was checked against a triple loop on 1,000 random grids.

### A wider view: which transitions are this shape

The pattern is: the new cell takes the best over a **prefix** of the old row. You meet it under many disguises.

- A sequence that must never decrease: `dp[i][v] = cost(i, v) + min over u ≤ v of dp[i−1][u]`, where v is the value chosen for item i.
- "Choose positions in increasing order": position j must be later than the previous one.
- Counting instead of minimising: replace min with a running sum. That was the odometer of [[DP-02.06]].

The sum version and the minimum version differ in one important way. A window sum can be found by subtraction. A window minimum cannot, because removing an old item may remove the best one. A prefix never removes anything, so the minimum works.

### Where the picture breaks

- **The note only grows better.** A shopper's note is correct only for stalls behind them. A window "the last k stalls" needs a queue of candidates, not one note.
- **Real stalls have one price.** Here the comparison uses `price − w·k`, an adjusted price. Forgetting the adjustment gives wrong answers.
- **You cannot walk a row twice in opposite directions with one note.** The two-way version needs two sweeps.
- **A transition with any k** (no order at all) needs only the minimum of the whole row, computed once.

### Mistakes and misconceptions

> [!watch] Overwriting before reading
> If you write `best[j]` before adding its old value to the running minimum, the new value leaks into the next dock. Smallest breaking case: fees (4, 6) and (9, 5), w = 1. It prints 11 instead of 10.

> [!watch] Forgetting to subtract the drift
> Using `best[k]` without `− w·k` charges the drift from dock 0 instead of from k. With fees (1, 2), (15, 0) and w = 5 it prints 6, not 2.

> [!watch] Keeping the minimum from the previous crossing
> Declaring the running minimum outside the row loop lets a cost from two crossings back slip in. Three crossings with one dock and fees 2, 3, 4 print 6 instead of 9.

> [!watch] Charging drift on the first crossing
> The first landing has no earlier dock. Charging `w·j` there turns the fees (9, 1) with w = 5 from 1 into 6.

> [!watch] Answering with the last dock
> The trip may end anywhere. Fees (1, 9) print 9 if you read only the last entry.

> [!watch] The row in an `int`
> Each single fee of 10^9 fits. Three crossings cost 3·10^9, and the `int` row prints −1294967296. A negative cost then also wins every later minimum. Use `long long` for the rows, the running minimum and the answer.

> [!watch] One sweep for a two-way problem
> With fees (9, 1) then (1, 9) and w = 1, a single west-to-east sweep prints 10. The true cost is 3: start east, drift west.

### Check yourself

**1. Compute a row.**
Old row 5, 2, 8 and w = 1, fees 0, 0, 0. What is the new one-way row?

<details class="answer">
<summary>Carry the value east, adding 1 per step</summary>

Arrivals are 5, then min(2, 6) = 2, then min(8, 3) = 3. So the row is 5, 2, 3.

</details>

**2. Explain the order.**
Why is it safe to update `best` in place in the one-way code?

<details class="answer">
<summary>Which cells are read after they are written?</summary>

Dock j reads only its own old value and the running minimum. After it is written, no later dock reads `best[j]` again.

</details>

**3. Change the rule.**
The current pushes west instead. What changes?

<details class="answer">
<summary>Turn the sweep round</summary>

Loop j from m − 1 down to 0 and use `best[k] + w·k` as the carried value. The fee is added as before.

</details>

**4. Predict.**
Every fee is equal and w = 0. What is the answer?

<details class="answer">
<summary>Nothing depends on the docks</summary>

It is n times the fee. Any path costs the same.

</details>

**5. Find the flaw.**
A student claims a sliding window "at most 3 docks east" can use the same running minimum. Why not?

<details class="answer">
<summary>Think about an old favourite</summary>

The minimum would keep a dock that has fallen out of reach. A window needs a structure that can forget, such as a deque (DS-12).

</details>

**6. Estimate.**
n = 5,000 and m = 5,000. Is O(n·m) fine in time and memory?

<details class="answer">
<summary>Multiply, then count the arrays you keep</summary>

Time is 2.5·10^7 steps, fine. Memory is one row of 5,000 numbers. Storing the whole table would be 2.5·10^7 `long long`, about 200 MB.

</details>

### Change one thing

Make the drift free but forbid staying at the same dock: the next dock must be strictly east. Then `low` must be updated **after** dock j uses it. Set `best[j]` from `low` first, then add the old `best[j]` to `low`. You must keep the old value in a temporary variable, because you have just overwritten it. Try it on paper with the row 5, 2, 8: the arrivals are impossible, 5, 2.

The next section keeps the idea of "best so far", but asks for the best over values instead of positions: [[DP-07.02]].
