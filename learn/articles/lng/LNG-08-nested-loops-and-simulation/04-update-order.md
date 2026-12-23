---
id: LNG-08.04
title: "Update order"
level: L1
hard: false
prereqs: ["LNG-08.03", "LNG-05.08"]
cues: ["update order", "simultaneous update", "snapshot buffer next array", "in-place corruption", "left to right vs right to left", "ordered sub-rules per tick", "i++ inside for loop body", "double increment skip", "swap without temp"]
---

> [!story] Five litres teleport through two tanks in one second
> Three water tanks sit in a row holding `10, 0, 0` litres. Every second, **all at once**, every tank (except the last) sends half of its current water (`floor(water / 2)`) one step to the right. After `1` second, tank `0` should send `5` litres to tank `1`, while tank `1` had `0` litres at the start of the second and sends nothing — leaving `5, 5, 0`. Look at the program below. It prints `5, 3, 2`!
>
> {{code: LNG-08/tanks-bug.cpp region=bug}}

{{trace: LNG-08/tanks-bug.run.md}}

Tank `0` sent `5` litres into `a[1]`, turning it from `0` to `5`. Next, the same `for` loop stepped to `i = 1`. It saw `a[1] == 5` and sent `5 / 2 = 2` litres straight into `a[2]` — inside the **same second**!

[[LNG-05.08]] taught the two-variable form of this bug. In simulations, the same bug hits whole arrays and multi-step ticks. Before writing any update loop, ask one question. Should step `B` read the old snapshot from the start of the round? Or should it read the new value that step `A` wrote?

### The picture

> [!picture] Photographing the shop shelves before restocking
> Suppose a shop manager calculates every shelf's change from **opening time** (9:00 AM). Suppose staff read shelf 0 and restock shelf 1 right away. When they inspect shelf 1 next, they see the 9:05 AM state, not 9:00 AM. Instead, snap a **photo** first (`cur`). Write every new count onto a fresh clipboard (`nxt`). Swap the clipboard onto the shelves (`cur = nxt`) only when every shelf is done.
>
> | Shop shelves | Simultaneous update loop |
> |---|---|
> | The shelves frozen at 9:00 AM | The read-only snapshot `cur` |
> | The fresh clipboard for 9:01 AM counts | The new buffer `nxt` (`vector<long long> nxt = cur;`) |
> | Reading exclusively from the 9:00 AM photo | Computing `send = cur[i] / 2` |
> | Writing every change onto the clipboard | Updating `nxt[i] -= send; nxt[i + 1] += send;` |
> | Putting all 9:01 AM labels up at once | Assigning `cur = nxt;` at the end of the round |
> | Restocking shelf 1 before reading it | Buggy in-place left-to-right update (`tanks-bug.cpp`) |

![Top row shows wrong in-place update on three tanks 10, 0, 0: tank 0 sends 5 to tank 1, then tank 1 immediately sends 2 to tank 2, giving 5, 3, 2. Bottom row shows correct snapshot update: all tanks read old 10, 0, 0 and write into next, giving 5, 5, 0.](img/order.svg)

Look closely at the bottom half of `img/order.svg`. Notice that **every** cell reads from `cur` and writes only to `nxt`. No cell can ever accidentally peek at another cell's new value.

### Three update patterns — and how to tell them apart

Problem statements tell you which update order applies, if you read the wording slowly:

| Wording in the statement | What it means | Safe code pattern |
|---|---|---|
| *"simultaneously"*, *"at the same instant"*, *"all cells at once"* | Every cell reads the **old** round | Copy `nxt = cur;`, read `cur`, write `nxt`, then `cur = nxt;` |
| *"in order from left to right"*, *"first do A, then do B"* | Step `B` reads the **new** value left by `A` | Update `cur` in place in the exact stated order |
| *"swap"*, *"transfer"*, *"rotate"* | Save before overwriting | Store `tmp` first (or use `swap(a, b)` / reverse loop) |

Never guess between simultaneous and sequential! Re-read the exact sentence and test one 3-item case by hand.

### Example 1 · Water tanks levelling simultaneously

**The task.** Given `n` tanks (`1 <= n <= 1000`), `rounds` (`0 <= rounds <= 1000`), and starting litres `cur[0]..cur[n - 1]`. Every round, simultaneously, every tank `i` (`0 <= i < n - 1`) sends `floor(cur[i] / 2)` litres to tank `i + 1`. Print the `n` amounts after `rounds` rounds.

The teaching version uses the **snapshot pattern**. It never tries to be clever about loop direction, so it works for **any** simultaneous rule — left, right, both neighbours, or a whole 2D grid:

{{code: LNG-08/tanks.teach.cpp region=tanks}}

> [!pause] Compare all three rounds on `[10, 0, 0]`
> Before looking at the table, trace round 1 and round 2 of the **right** snapshot version starting at `[10, 0, 0]`. How much water should the three tanks hold in total after every round?

{{trace: LNG-08/tanks.trace.md}}

And on `tanks.in` (`3 1`, `[10, 0, 0]`):

{{trace: LNG-08/tanks.run.md}}

Notice two things in `tanks.trace.md`:
1. The total water stays `10` on every round in both programs. Conservation checks alone cannot catch an update-order bug!
2. By round 3, the buggy cascade pushed `6` litres to tank `2` (`[2, 2, 6]`). The true simultaneous rule gives `[2, 4, 4]`.

Is there an in-place shortcut for **this specific** one-way rule? Yes. Walk **right to left** (`i = n - 2` down to `0`):

{{code: LNG-08/tanks.contest.cpp region=tanks}}

> [!why] Why reversing the loop matches the snapshot — and when it breaks
> Look at what step `i` reads and writes in `tanks.contest.cpp`:
>
> - Step `i` reads `a[i]`, subtracts `send` from `a[i]`, and adds `send` to `a[i + 1]`.
> - Going **right to left** (`i = n - 2, n - 3, ..., 0`), earlier steps only touched indices `> i`.
> - Step `i + 1` subtracted from `a[i + 1]`, never from `a[i]`. So `a[i]` still holds its **old** value from the start of the round!
> - Check `[10, 0, 0]`: `i = 1` reads `a[1] = 0` and sends `0` to `a[2]`. Then `i = 0` reads `a[0] = 10` and sends `5` to `a[1]`. Result: `[5, 5, 0]`.
>
> Notice the limit. **Reversing only works when water flows one way.** If tanks also sent water left to `i - 1`, reversing would corrupt `a[i - 1]`. Stick with `nxt = cur;` whenever flow goes both ways! Both versions agreed on 1,000 random tests and 6 boundary cases (`n = 1`, `rounds = 0`).

### Example 2 · Ordered sub-rules inside one tick

Sometimes update order is **between rules**, not between array cells.

**The task.** A space station starts with `hull`, `shield` (capped at `maxShield`), and per-tick `regen`. For each of `ticks` incoming hits `hit`:
1. Damage hits `shield` first; any leftover damage hits `hull`.
2. If `hull <= 0`, set `hull = 0` and stop immediately (the station is destroyed).
3. Otherwise, recharge `shield` by `regen`, capped at `maxShield`.

Print how many full ticks the station survived, its final `hull`, and its final `shield`.

Swap step 2 and step 3 by mistake, and a destroyed station (`hull == 0`) still recharges its shield to `3` from beyond the grave! Keeping the exact order from the statement makes every line unmistakable:

{{code: LNG-08/station.teach.cpp region=station}}

On `station.in` (`hull=10, shield=4, maxShield=8, regen=3`, hits `6, 5, 10, 0`):

{{trace: LNG-08/station.run.md}}

Trace it by hand:
- Tick 1 (`hit = 6`): shield absorbs `4` (`0` left), hull takes `2` (`8` left). Survives → shield recharges to `3`. `survived = 1`.
- Tick 2 (`hit = 5`): shield absorbs `3` (`0` left), hull takes `2` (`6` left). Survives → shield recharges to `3`. `survived = 2`.
- Tick 3 (`hit = 10`): shield absorbs `3` (`0` left), hull takes `7` (`-1 <= 0`). Destroyed! Clamp `hull = 0` and `break;` **before** regen runs. Final output: `2 0 0`.

The contest version writes the hit split with a short `if / else`:

{{code: LNG-08/station.contest.cpp region=station}}

Both versions agreed on 1,000 random battle logs and 5 boundary inputs against a brute-force 1-damage-point-at-a-time simulator.

### Manual index updates inside a `for` loop

One sneaky update-order bug hides inside `for` loop headers! Suppose you scan a string `"XXYYX"` to count **non-overlapping** identical adjacent pairs (`"XX"` and `"YY"` → `2` pairs). If you match `s[i] == s[i + 1]`, you want to jump forward by `2` positions so you do not reuse `s[i + 1]`.

Watch what happens with `i++` inside a `for` loop body alongside `i++` in the header:

{{code: LNG-08/skip-bug.cpp region=skip}}

{{trace: LNG-08/skip-bug.run.md}}

Both print `2` here. The header adds `1`, and the body adds `1` more (`+2` on a match, `+1` on a miss). **Still**, writing `i++` in two places invites subtle skip bugs once you add `continue;` or a second `if`. Use a `while` loop whenever the step size changes. Put one clear `i += 2` or `i += 1` inside each branch.

### When in-place *is* the right choice

Not every loop needs a snapshot buffer `nxt`. Some statements are **sequential on purpose**. For example, suppose a queue passes a baton down the line: *"from left to right, each person adds half of their current coins to the next person."* Here, person `1` is *supposed* to forward coins they just received from person `0`. In-place left-to-right matches the English sentence word for word. Before picking `nxt` or in-place, always underline the words *"simultaneously"* vs *"in order"* in the problem statement, and test one 3-item case by hand.

### What it costs

A snapshot buffer `vector<long long> nxt = cur;` uses $O(n)$ extra memory. For `n = 10^4`, that is only `80 KB`. It adds `n` fast copy steps per round. Next to bug freedom, `80 KB` is practically free. Reversing the loop (`tanks.contest.cpp`) drops extra memory to $O(1)$ only for one-way flow.

### Where the picture breaks

- **A photo of shop shelves freezes everything instantly.** In code, you must allocate `nxt = cur;` yourself. Remember to read `cur` (never `nxt`!) on the right side of every formula.
- **On a real shelf, new labels go up after clearing old ones.** In C++, one typo (`send = nxt[i] / 2`) compiles cleanly and brings the in-place bug straight back!
- **A photo never helps with rule-ordering bugs inside one object.** In `station.teach.cpp`, there is no array at all. Only three sub-steps (`damage → death check → regen`) must match the English order.

### Seven small failures

> [!watch] Updating in place during a "simultaneous" step
> In `tanks-bug.cpp`, tank `1` forwarded `2` litres it had received during the same round. That gave `[5, 3, 2]` instead of `[5, 5, 0]`. Copy into `nxt = cur;`, read `cur`, write `nxt`, and finish with `cur = nxt;`.

> [!watch] Reading `nxt[i]` instead of `cur[i]` in the snapshot loop
> Creating `nxt = cur;` fails if you accidentally write `send = nxt[i] / 2;`. Put a comment `// read cur, write nxt` above the loop.

> [!watch] Reversing the loop when updates flow both ways
> Right-to-left works only for strictly rightward flow. If every cell reads **both** `i - 1` and `i + 1`, neither direction is safe. Use `nxt`.

> [!watch] Checking `hull <= 0` *after* shield regen
> Recharging a destroyed station gave `hull = 0, shield = 3` instead of `hull = 0, shield = 0`. Check stopping/death rules at the exact moment the statement specifies.

> [!watch] Swapping two values with `a = b; b = a;`
> On `a = 3, b = 8`, `a = b;` destroys `3` first, leaving `8, 8`. Save `int tmp = a;` (or call `swap(a, b)`).

> [!watch] Forgetting `cur = nxt;` at the end of the round
> Computing the perfect `nxt` array and forgetting `cur = nxt;` leaves `cur` stuck at round 0 forever!

> [!watch] Calling `i++` inside a `for (...; i++)` body carelessly
> Mixing header increments with body increments makes every branch jump `+1` or `+2` (or `+3` if a second `i++` runs). Whenever the step size varies, switch to a `while` loop with explicit `i += ...`.

### Check yourself

**The queue at closing time** Three counters start with 4, 0 and 0 customers. In one round each nonempty counter except the last sends one person to the next. Can anybody arrive at the last counter in round one?

<details class="answer">
<summary>Show the reasoning</summary>

No. The middle counter started empty. The correct state is 3, 1, 0. A left-to-right update produces 3, 0, 1 because it lets the same person move twice. Both states still total four people. A check that the total stays constant would miss this bug.

</details>

**1. On** `[10, 0, 0]`**, what does one round of** `tanks.contest.cpp` **(right-to-left) print versus one round of** `tanks-bug.cpp` **(left-to-right)?**

<details class="answer">
<summary>Trace `i = 1` then `i = 0` vs `i = 0` then `i = 1`</summary>

Right-to-left prints `5, 5, 0` (exact match with the snapshot). Left-to-right prints `5, 3, 2` because tank `1` receives `5` from tank `0` and immediately forwards `5 / 2 = 2` to tank `2`.

</details>

**2. In** `tanks.trace.md`**, why was the total water equal to** `10` **in** *both* **the wrong and right columns — and what does that teach about sanity checks?**

<details class="answer">
<summary>Conservation catches lost water, not early movement</summary>

Both versions move `send` out of one tank and add the exact same `send` to another, so total water is always `10`. Conservation checks catch typos like forgetting `-= send`, yet **cannot** catch update-order bugs — you still need a small hand trace!

</details>

**3. Suppose a simulation says** `a = 3, b = 8`**, and runs** `a = b; b = a;`**. What are** `a` **and** `b` **after those two lines?**

<details class="answer">
<summary>Line 1 overwrites `3` before line 2 reads `a`</summary>

Both are `8` (`bad=8,8`). Use `int tmp = a; a = b; b = tmp;` (or `swap(a, b)`) to get `8, 3`.

</details>

**4. In** `station.teach.cpp`**, why did tick 3 (**`hit = 10`**,** `hull = 6`**,** `shield = 3`**) produce** `survived = 2, hull = 0, shield = 0` **instead of** `shield = 3`**?**

<details class="answer">
<summary>Look where `if (hull <= 0) break;` sits relative to regen</summary>

Shield absorbs `3` (`0` left), hull takes `10 - 3 = 7` (`6 - 7 = -1 <= 0`), so step 2 clamps `hull = 0` and breaks out of the loop **before** step 3 (`regen`) or `survived = t;` can execute.

</details>

**5. Why is** `vector<long long> nxt = cur;` **safer than** `vector<long long> nxt(n, 0);` **for the water-tanks loop?**

<details class="answer">
<summary>Look at the last tank `cur[n - 1]` and what stays behind in `cur[i]`</summary>

Each tank starts round `r + 1` holding whatever it already had, and only *changes* (`-= send` and `+= send`) are applied. Starting `nxt = cur` preserves every tank's untouched amount automatically — including `n = 1` and the last tank!

</details>

**6. In** `skip-bug.cpp`**, if we change** `if (s[i] == s[i + 1])` **to also skip an unmatched** `'Z'` **with** `i += 2;`**, what happens in the** `for` **loop vs the** `while` **loop?**

<details class="answer">
<summary>Add the header's `i++` onto the body's `i += 2`</summary>

In the `for` loop, `i += 2` inside the body **plus** `i++` in the header jumps by `3`, skipping an extra character! In the `while` loop, there is no hidden header increment, so `i += 2` jumps by exactly `2`.

</details>

### Change one thing

Suppose water flows **both ways simultaneously** in Example 1. Each round, every tank `i` sends `floor(cur[i] / 4)` to `i - 1` (if `i > 0`) **and** `floor(cur[i] / 4)` to `i + 1` (if `i + 1 < n`). Can you still fix it by reversing the loop?

No! Dependencies now point both left and right. Reversing the loop merely flips which neighbour gets corrupted. The snapshot `nxt = cur;` handles it cleanly in three lines: compute `share = cur[i] / 4;`, adjust `nxt[i - 1]` when `i > 0`, and adjust `nxt[i + 1]` when `i + 1 < n`. Tested on `[16, 0, 16]`, tank `0` sends `4` right and tank `2` sends `4` left. Tank `1` sends `0`. Output: `12 8 12` (`sum = 32`).
