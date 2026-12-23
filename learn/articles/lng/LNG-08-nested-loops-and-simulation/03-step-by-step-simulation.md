---
id: LNG-08.03
title: "Step-by-step simulation"
level: L1
hard: false
prereqs: ["LNG-08.02", "LNG-06.05"]
cues: ["step-by-step simulation", "implementation problems", "ad hoc simulation", "state variables", "clamping max 0", "assert invariant", "splitting simulation into helper functions", "absorbing state early stop", "game rules warning", "mapping symbols to integers"]
---

> [!story] Money back for having too much flour
> A bakery checks `n` ingredients for tomorrow's bake. For each ingredient, you read `have` (already in the pantry), `need` (required by the recipe), and `price` (cost per unit). Suppose the bakery has `10` bags of flour and needs `4` (at `50` each), has `2` packs of yeast and needs `5` (at `100` each), and has `5` cartons of milk and needs `5` (at `30` each). You must buy `3` packs of yeast for `300`. Look at the program below — it prints `0`!
>
> {{code: LNG-08/bakery-bug.cpp region=bug}}

{{trace: LNG-08/bakery-bug.run.md}}

The author computed `(need - have) * price` directly. For flour, `4 - 10 = -6`. That subtracted `300` from the bill — as if the shop paid you for spare flour! It cancelled out the `300` owed for yeast.

**Implementation and simulation problems** ask you to follow a list of rules step by step. PAPS warns that they look "easy" because you know *how* to solve them. Yet contestants lose more tries on missed edge details than on hard ideas [[book:PAPS:82|(PAPS, p. 70)]]. In one famous contest simulation (`Game Rank`), **none** of the top six teams solved it on try one. They averaged `3.59` attempts per team [[book:PAPS:84|(PAPS, p. 72)]].

Design a simulation cleanly before typing. Pick exact state variables. Clamp every quantity that cannot go negative or pass a ceiling. Split messy rules into tiny functions. Guard your assumptions with `assert()`.

### The picture

> [!picture] A board game on a kitchen table
> Think of playing a board game with a rulebook beside the board. Everything for the next turn sits right in front of you: where the **token** stands, where its arrow points, and what numbers sit on your **scorecard**. Every turn, flip one **command card**. Follow the exact rulebook line for that card. Keep your token on the board. Then move on to the next card.
>
> | Board game | Simulation program |
> |---|---|
> | Token position, arrow, remaining battery | Named **state variables** (`pos`, `dir`, `fuel`) |
> | Reading the next command card | One iteration of the loop (`cin >> cmd;`) |
> | A rule that stops you walking off the table | **Clamping** (`max(0LL, ...)`, `min(maxFuel, ...)`, wall bounce) |
> | Checking the game is still valid after a turn | `assert(...)` **invariants** catching bugs immediately |
> | Putting the rule for each card in its own box | Small helper functions (`stepMove`, `applyCommand`) |
> | Reaching the finish tile and packing up | Early exit (`break;`) when an absorbing state is hit |

![A cycle diagram showing the state box holding pos, dir, and fuel entering one event rule, checking invariants with assert, and either stopping on goal or battery empty or continuing to the next tick.](img/sim.svg)

CP4-1 flags one key warning for game and real-life simulations. **Your real-world memory of a game can mislead you** if the statement tweaks one rule [[book:CP4-1:64|(CP4-1, p. 34)]]. Trust the exact sentence in the statement over your memory every time.

### A 4-step routine before writing a simulation

Spend one quiet minute on paper before opening your editor (as PAPS and CP4-1 advise [[book:PAPS:97|(PAPS, p. 85)]], [[book:CP4-1:65|(CP4-1, p. 35)]]):
1. **List the state.** Find the smallest set of variables that lets you resume if paused mid-run. Give each a clear name (`pos`, `dir`, `fuel`, `riders`) and write its valid range (`0 <= fuel <= maxFuel`).
2. **Map awkward symbols to numbers.** Cards, suits, compass letters, and rank names are messy as strings. Map them to small integers on input (`0..51` for cards [[book:CP4-1:63|(CP4-1, p. 33)]], `+1`/`-1` for direction).
3. **Write one rule per helper or** `if` **branch.** Put clamping (`max(0, ...)` / `min(cap, ...)`) inside the step that changes the value.
4. **Add** `assert(...)` **checks at the end of every step.** If a rule sends `pos` off the track or `fuel` below `0`, `assert()` halts on the failing step. It never silently prints a wrong final answer [[book:PAPS:85|(PAPS, pp. 73–74)]].

### Example 1 · Bakery shopping list (clamping deficits)

**The task.** Read `n` (`1 <= n <= 10^5`) ingredients. Each line gives `have`, `need`, and `price` (non-negative integers). For each ingredient, buy only the shortfall (never negative), and print the total bill in `long long`.

This captures the exact clamping lesson from PAPS's opening example (*The Recipe*, [[book:PAPS:81|(PAPS, pp. 69–70)]]), using our bakery numbers. Wrap the difference in `max(0LL, need - have)`:

{{code: LNG-08/bakery.teach.cpp region=bakery}}

On the story input (`bakery.in`):

{{trace: LNG-08/bakery.run.md}}

Notice the `0LL` suffix in `max(0LL, need - have)`. Because `need - have` is `long long`, plain `0` (`int`) fails to compile (`max` needs matching types, [[LNG-06.04]]). The contest version skips `max` with a short `if` guard:

{{code: LNG-08/bakery.contest.cpp region=bakery}}

Both versions agreed on 1,000 random bakeries and 4 boundary cases. They matched a brute-force loop buying one unit at a time. (Edge cases included all surplus, `need == have`, and `0 0 100`.)

### Example 2 · A 1D greenhouse rover (state machine + helpers)

**The task.** A watering rover rides a straight rail with slots `0` through `L` (`1 <= L <= 10^4`). It starts at `startPos` facing right (`dir = +1`), with full battery `maxFuel` (`0 <= maxFuel <= 10^4`). Read `m` (`0 <= m <= 10^5`) single-letter commands:
- `'M'` (**Move**): if `fuel == 0`, do nothing. Otherwise move 1 slot along `dir` and spend `1` fuel. If moving leaves `[0, L]`, **first** flip `dir` (`-dir`), **then** move 1 slot inward.
- `'T'` (**Turn**): flip `dir`. This costs `0` fuel, even when `fuel == 0`!
- `'C'` (**Charge**): add `2` to `fuel`, capped at `maxFuel`.

Print the final `pos`, direction (`'R'` or `'L'`), and `fuel`.

Bundle the state into a small `struct Rover`. Put the move and command logic into two tiny helpers (full `struct` guide comes in `LNG-14`):

{{code: LNG-08/rover.teach.cpp region=rover}}

The shortest allowed rail has `L = 1`. At slot 0 facing left, a move with fuel flips the direction to right and lands at slot 1. The next move with fuel returns to slot 0. Both landings are inside the rail.

> [!pause] Trace all seven commands before looking
> Start at `L = 3, pos = 2, dir = R, fuel = 3`. Commands: `M M M M C M T`. Where does step 2 bounce, what happens on step 4 when `fuel == 0`, and what is the final state?

{{trace: LNG-08/rover.trace.md}}

And on `rover.in`:

{{trace: LNG-08/rover.run.md}}

In contest code, once the logic is crystal clear, the whole state machine fits tightly inside `main`:

{{code: LNG-08/rover.contest.cpp region=rover}}

> [!why] Why the three `assert()` invariants hold after every single command
> Check that each command preserves `0 <= pos <= L`, `dir ∈ {-1, +1}`, and `0 <= fuel <= maxFuel`:
>
> - **Start:** input guarantees `0 <= startPos <= L`, `dir = +1`, and `fuel = maxFuel >= 0`. All three hold before step 1.
> - `'M'`: if `fuel == 0`, nothing changes. Otherwise `fuel >= 1`, so `fuel - 1` stays in `[0, maxFuel)`. Now check `pos`: if `pos + dir` leaves `[0, L]`, either `pos == L` with `dir = +1` (flipping gives `L - 1 >= 0`), or `pos == 0` with `dir = -1` (flipping gives `1 <= L`). Every move lands safely inside `[0, L]`.
> - `'T'`: negating `dir` swaps `+1` and `-1`. `pos` and `fuel` stay untouched.
> - `'C'`: Charging adds at most two units. A full battery stays full, so the result is still in `[0, maxFuel]`.
>
> By induction on command count, all three invariants hold at every tick. Both versions matched a verbose `switch` oracle on 1,000 random strings and 5 boundary inputs (`L = 1`, `maxFuel = 0`, `m = 0`).

*(If a simulation asks for `k = 10^18` steps — far past `10^8`/sec in [[LNG-08.02]] — stop and find a cycle or formula. Never simulate `10^18` ticks!)*

> [!booknote] The full ad-hoc map in CP4-1
> CP4-1 §1.6 groups simulation problems into eight families [[book:CP4-1:64|(CP4-1, pp. 34–35)]]: card games, chess, other games, real-life rules, time/calendars, Roman numerals, ciphers, and parsing/formatting (plus careful "time-wasters"). Every family uses the same habit: state first, symbols mapped to integers, small helpers, and `assert()` every invariant. Extra book-shelf exercises include PAPS's `gamerank` and `mateinone` (listed only — never solved here).

### What it costs

Each command in `bakery` and `rover` does $O(1)$ work — a few integer ops. Even `m = 10^5` commands finish in a few milliseconds. Memory is only a few bytes, because you process each command as you read it.

`assert()` compiles into local tests and **stops immediately** on the first broken rule. Even on tight limits, a tiny integer `assert` costs about 1 nanosecond per tick.

### Where the picture breaks

- **Real board-game players silently apply unwritten habits ("you never go below zero").** A computer obeys only the lines you wrote. Without `max(0LL, ...)`, it prints negative bills and negative battery!
- **On a physical board, moving off the edge leaves your piece on the table.** In C++, stepping past `0` or `n - 1` corrupts memory or traps.
- **Prior game knowledge can trip you up.** Contest problems often tweak one edge rule, like our free turn on `0` fuel. Re-read every clause literally.

### Seven small failures

> [!watch] Forgetting to clamp a deficit to zero
> In `bakery-bug.cpp`, `(4 - 10) * 50` subtracted `300` from the bill and printed `0` instead of `300`. Clamp every non-negative shortfall with `max(0LL, need - have)`.

> [!watch] Forgetting to cap a resource at its maximum
> Adding `fuel += 2;` without `min(maxFuel, fuel + 2)` let a full rover (`fuel = 3, maxFuel = 3`) climb to `5`, breaking the battery rule on the very next `M` sequence.

> [!watch] Checking wall bounce *after* moving `pos += dir`
> On `L = 3, pos = 3, dir = +1`, moving first pushed `pos` to `4` (out of bounds!) before turning around. Test `pos + dir < 0 || pos + dir > L` **before** updating `pos`.

> [!watch] Spending fuel on a free action (or moving when `fuel == 0`)
> Decrementing `fuel--` outside `if (cmd == 'M')` drains battery on `'T'` turns; skipping the `if (fuel == 0)` guard lets `fuel` go negative (`-1`).

> [!watch] Using `max(0, need - have)` with `long long`
> Plain `0` is `int`, while `need - have` is `long long`, so `std::max` refuses to compile. Write `0LL` or `max<long long>(0, ...)`.

> [!watch] Skipping the legality check in one branch (the *Mate in One* bug)
> PAPS shows a 300-line chess simulation where the author checked legality inside the helper function yet forgot to check whether the player's own king was left in check inside `main()` [[book:PAPS:96|(PAPS, p. 84)]]. Reuse one shared helper instead of duplicating rule checks.

> [!watch] Not resetting state between `t` test cases
> Declaring `int fuel = maxFuel;` outside the `while (t--)` loop lets test case 1's leftover battery leak into test case 2. Reset every state variable inside `solve()` ([[LNG-02.03]]).

### Check yourself

**1. On the bakery input** `(10, 4, 50)`**,** `(2, 5, 100)`**,** `(5, 5, 30)`**, what does** `bakery-bug.cpp` **print, and what does** `bakery.teach.cpp` **print?**

<details class="answer">
<summary>Watch the first ingredient (`have = 10 > need = 4`)</summary>

`bakery-bug.cpp` computes `(4 - 10) * 50 + (5 - 2) * 100 + (5 - 5) * 30 = -300 + 300 + 0 = 0`. `bakery.teach.cpp` clamps the first term to `0`, printing `300`.

</details>

**2. Trace the rover on a tiny rail** `L = 1`**, starting at** `pos = 0, dir = R, fuel = 5`**, running five** `'M'` **commands (**`M M M M M`**). What is** `(pos, dir)` **after each move?**

<details class="answer">
<summary>Remember: wall bounce reverses direction and moves 1 slot inward</summary>

After move 1: `1 R` (fuel 4). Move 2 bounces at `1`: `0 L` (fuel 3). Move 3 bounces at `0`: `1 R` (fuel 2). Move 4: `0 L` (fuel 1). Move 5: `1 R` (fuel 0).

</details>

**3. In** `rover.teach.cpp`**, why doesn't** `assert(0 <= r.pos && r.pos <= r.trackLen);` **ever fire on** `L = 1`**, and when** *would* **it fire?**

<details class="answer">
<summary>What happens if a rail has length `L = 0`?</summary>

On any `L >= 1`, flipping `dir` from either wall lands at `1` or `L - 1`, both inside `[0, L]`. On a degenerate `L = 0` rail, flipping at `0` pushes `pos` to `+1` or `-1`, immediately triggering the `assert`! (You would need `if (L == 0) return;` for that case.)

</details>

**4. Name the exact** `assert` **you would write in a simulation of an elevator serving floors** `1` **through** `F` **with capacity** `cap` **and riders** `count`**.**

<details class="answer">
<summary>Check every quantity that has a lower and upper bound</summary>

`assert(1 <= floor && floor <= F);` and `assert(0 <= count && count <= cap);` placed right at the end of every stop iteration.

</details>

**5. Why does CP4-1 recommend mapping playing-card names like** `"D2"`**..**`"SA"` **to integers** `0..51`**?**

<details class="answer">
<summary>Compare checking `suit` and `rank` strings against `/` and `%`</summary>

Once mapped, `card / 13` is the suit (`0..3`), `card % 13` is the rank (`0..12`), comparing ranks is a single `<`, and indexing a frequency table is direct. No repeated string comparisons in the simulation loop!

</details>

**6. A rover receives** `k = 10^18` **consecutive move commands on a rail of length** `L = 10`**. How can you find its final position without simulating every command?**

<details class="answer">
<summary>Check `k` against `10^8` operations/sec</summary>

With no charging or turning, only `min(k, fuel)` moves occur. The rest leave the rover still. For position alone, each block of `2L = 20` successful moves returns it to the same slot, so simulate only `min(k, fuel) % 20` moves. For example, starting at 0 facing right with 7 fuel ends at 7. With unlimited fuel, `10^18 % 20 = 0`, so it ends at its starting slot. The direction at a wall can differ from the initial direction, and fuel consumption still counts every successful move.

</details>

### Change one thing

Suppose the rover stops **permanently** the very first time it reaches a target slot `target = 3` (ignoring all remaining commands). Where does the check go?

Place `if (pos == target) break;` at the top of the loop (to handle starting already on `target`!) and/or right after updating `pos`. Tested on `L = 4, start = 0, fuel = 10, target = 3` with six `'M'` commands, it stopped after `3` steps at `pos = 3` with `fuel = 7` left.
