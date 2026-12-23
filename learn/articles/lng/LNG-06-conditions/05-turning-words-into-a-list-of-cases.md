---
id: LNG-06.05
title: "Turning words into a list of cases"
level: L1
hard: false
prereqs: ["LNG-06.04"]
cues: ["word problem to cases", "case analysis", "complete and exclusive cases", "exhaustive and disjoint", "cut points on a number line", "truth table of cases", "independent rules vs mutually exclusive", "final else hides forgotten case", "assert(false) in else", "table or formula instead of cases", "rock paper scissors modulo 3"]
---

> [!story] Paying twice for delivery
> An online shop states its delivery rules in three sentences:
> *"Standard delivery costs 495 cents. Orders of 5000 cents or more get free standard delivery, and club members get free standard delivery from 3000 cents upwards. Express delivery adds 800 cents onto the standard delivery fee."*
> A club member places a 4000-cent order and ticks express delivery (`4000 1 1`). Their standard delivery is free, so adding 800 cents for express should cost `800`. Yet the shop's new checkout program asks for `1295`. Read the code below and spot the flaw in how the sentences were turned into branches.
>
> {{code: LNG-06/delivery-bug.cpp region=bug}}

{{trace: LNG-06/delivery-bug.run.md}}

The author put `if (express == 1)` at the top of one `else if` chain. Once `express == 1` matched, the chain charged `495 + 800` and skipped every question about free standard delivery below it! Express delivery is **not** an alternative to the standard fee rules. It is a second, independent surcharge added on top of whatever the standard fee turned out to be.

Most wrong answers on `if` problems do not come from forgetting C++ syntax. They come from translating English paragraphs straight into `else if` lines while reading. That habit leaves overlaps, gaps, or tangled axes behind. This section gives you a four-step paper routine. It turns messy prose into a clean, leak-proof set of cases before you type a single `if`.

### The picture

> [!picture] Sorting laundry into labelled baskets
> Imagine tipping a pile of clothes onto a table in front of a row of labelled laundry baskets. A good set of labels puts **every** garment into **at least one** basket, so nothing is left on the floor. It also puts every garment into **at most one** basket, so no shirt fits two labels at once. Watch out for an unlabelled "everything else" basket at the end of the row. Suppose you forgot to set out a basket for woollens. Every wool jumper will land in "everything else" without making a sound.
>
> | Laundry baskets | Case analysis in a program |
> |---|---|
> | Every garment in the pile | Every valid input allowed by the problem statement |
> | The label taped to each basket | The condition guarding one case |
> | Nothing left stranded on the floor | **Complete** (exhaustive): every valid input matches at least one case |
> | No garment claimed by two conflicting baskets | **Exclusive** (disjoint): no input matches two cases with different answers |
> | An "everything else" basket at the end | A bare trailing `else` that catches whatever earlier tests missed |
> | Sorting by wash temperature, then adding spin speed separately | Factoring two independent rules into two separate `if` statements |

When your baskets are both **complete** and **exclusive**, every valid input lands in **one and only one** basket. Your code cannot miss an input, and the order of non-overlapping baskets cannot change the answer.

### Four steps from English words to cases

Take five quiet seconds with a pen before touching the keyboard. Walk through the shop statement from the story using four steps.

#### Step 1 · Mark every cut point on a number line

Scan the statement for every number where a rule changes. In the delivery rules, `total` changes behaviour at `3000` cents and at `5000` cents. Two cut points split the number line into **three** intervals. Check the exact English words at both cut points so neither boundary falls into a crack:
- *"from 3000 cents upwards"* includes `3000` (`total >= 3000`).
- *"5000 cents or more"* includes `5000` (`total >= 5000`).

So the three bands are `0..2999` (under 3000), `3000..4999`, and `5000` or more. Every non-negative integer belongs to one of those three bands.

#### Step 2 · List the other choices and draw the grid

Besides `total` (3 bands), the input has `member` (2 choices: no or yes) and `express` (2 choices: standard or express). Multiply the choices across axes: $3 \times 2 \times 2 = 12$ cells in all. Fill all 12 cells directly from the statement's sentences:

![A number line with cut points at 3000 and 5000 cents. Under it a table: member or not, standard or express, for each band. The cell for a member with 4000 cents and express delivery shows 800.](img/cases.svg)

Here is the same 12-cell grid printed by a trace program, arranged as 6 rows $\times$ 2 columns:

{{trace: LNG-06/delivery.trace.md}}

Look at the fourth row (`3000 to 4999`, `member = yes`): standard is `0`, and express is `800`. The story's bug (`1295`) stands out immediately on paper.

#### Step 3 · Check complete and exclusive

Ask two questions about your grid:
1. **Is it complete?** Pick any valid `(total, member, express)`. Its `total` lies in one of the three bands, `member` is `0` or `1`, and `express` is `0` or `1`. None of the 12 cells is blank. What if someone wrote `total < 3000` and `total > 3000`? Then `total == 3000` would have nowhere to go — an incomplete split!
2. **Is it exclusive, or do overlapping rules agree?** A club member spending `6000` cents qualifies for free standard delivery **twice**. One rule is *"5000 cents or more"*. The other is *"club members from 3000 cents upwards"*. Check whether those two rules conflict. Both give standard fee `0`, so the overlap is harmless. What if two English rules overlap and give **different** numbers, like the cinema discounts in [[LNG-06.06]]? Then the statement must tell you which rule wins — usually *"the customer pays the lowest applicable price"*.

#### Step 4 · Factor independent questions before coding

You *could* write a 12-branch `if / else if` chain. In fact, `delivery.brute.cpp` stores the exact $3 \times 2 \times 2$ lookup table to test against. Before doing that, look across the columns of `delivery.trace.md`.

In **every single row**, the `Express` number equals `Standard + 800`. That proves the problem is really **two independent questions** in sequence:
1. Is standard delivery free (`total >= 5000 || (member == 1 && total >= 3000)`), costing `0`, or paid, costing `495`?
2. Did the customer ask for express (`express == 1`), adding `800`?

### Example 1 · The delivery fee

**The task.** Read three integers `total` (`0 <= total <= 10^7`, in cents), `member` (`0` or `1`), and `express` (`0` or `1`). Print the delivery fee in cents under the shop's three sentences from the story.

Two separate `if` statements — not an `else if` between them — express the two independent questions directly:

{{code: LNG-06/delivery.teach.cpp region=delivery}}

On `4000 1 1` (the member order that broke the story's code):

{{trace: LNG-06/delivery.run.md}}

Notice the brackets inside `total >= 5000 || (member == 1 && total >= 3000)`. `&&` binds tighter than `||` anyway ([[LNG-05.03]]). Even so, writing those brackets makes the two paths to free standard delivery jump off the page. That habit also protects you when a condition has `||` inside `&&`. Take `(voucher == 1 || member == 1) && total >= 3000`. Dropping the brackets there changes `voucher = 1, member = 0, total = 1200` from `1` to `0`!

> [!why] Why the two-question program agrees with all 12 cells of the table
> Check each of the six rows of `delivery.trace.md`:
>
> - **Rows 1, 2 and 3** (`total < 3000` with any `member`, or `3000 <= total < 5000` with `member == 0`): `total >= 5000` is false, and `member == 1 && total >= 3000` is false. The first `if` sets `cost = 495`. The second `if` adds `0` for standard (`495`) and `800` for express (`1295`). That matches all six cells in rows 1–3.
> - **Rows 4, 5 and 6** (`3000 <= total < 5000` with `member == 1`, or `total >= 5000` with any `member`): at least one side of `||` is true. The first `if` sets `cost = 0`. The second `if` adds `0` for standard (`0`) and `800` for express (`800`). That matches all six cells in rows 4–6.
>
> All 12 cells match. Both `delivery.teach.cpp` and the one-line contest version below passed 1,000 random orders and 9 boundary orders against the explicit 12-cell table.

In contest code, a `bool` variable names the first decision and arithmetic combines both answers on one line:

{{code: LNG-06/delivery.contest.cpp region=delivery}}

### How a final `else` hides a forgotten case

Look at this two-line comparison of two scores `a` and `b`:

`if (a > b) cout << "first\n"; else cout << "second\n";`

Test it on `(5, 2)` and `(2, 5)`: it prints `first` and `second`. Now give it a tie, `(4, 4)`. Because `4 > 4` is false, execution falls silently into `else` and awards the win to `"second"`!

A bare `else` means **"every valid input that did not match above."** That is safe **only** after you prove two things on paper. First, count how many cases exist in total. Second, check that the earlier branches account for every other case.

During local testing, suppose you believe three cases `C1`, `C2` and `C3` cover everything. Write the third condition out explicitly too, and put `assert(false);` inside the final `else`:
- If `C1`, `C2` and `C3` really are complete, `assert(false);` never fires.
- If a fourth case was hiding in the statement, your first test on it aborts loudly with a line number. It will never print `C3`'s answer in disguise.

Sometimes counting from the **opposite** side slashes the number of cases too. Recall checking whether two closed intervals `[l1, r1]` and `[l2, r2]` share at least one point ([[LNG-05.07]]). Directly listing ways two intervals can overlap takes four cases: left overlap, right overlap, first inside second, and second inside first. Listing how they can **miss** each other takes only two. Either the first ends before the second starts (`r1 < l2`), or the second ends before the first starts (`r2 < l1`). Negating `(r1 < l2 || r2 < l1)` covers all four overlap shapes. It handles boundary touches like `[1, 5]` and `[5, 9]` automatically.

### Example 2 · Rock, paper, scissors

**The task.** Read two characters `a` and `b`, each `'R'` (rock), `'P'` (paper) or `'S'` (scissors). Rock beats scissors, scissors beats paper, and paper beats rock. Print `first` if the first player wins, `second` if the second player wins, or `draw` if both chose the same sign.

Count the grid first. Each player has 3 signs, so there are $3 \times 3 = 9$ possible input pairs. Nine pairs is small enough to check every one:
- **Draws:** `RR`, `PP`, `SS` — **3 pairs**, all caught by `a == b`.
- **First player wins:** `RS`, `SP`, `PR` — **3 pairs**, listed with `||` and `&&`.
- **What remains?** Both `a` and `b` are guaranteed to be `'R'`, `'P'` or `'S'`. That leaves $9 - 3 - 3 = 3$ pairs (`RP`, `PS`, `SR`). Every one of those 3 is a win for the second player. Here `else` is **provably** safe!

{{code: LNG-06/rps.teach.cpp region=rps}}

Now look for structure in that cycle. Number the three signs in the order where **each sign beats the one right before it**:
- `'R'` $\to 0$
- `'P'` $\to 1$ (paper beats rock: $1$ beats $0$)
- `'S'` $\to 2$ (scissors beats paper: $2$ beats $1$; and wrapping around the circle of 3, rock $0$ beats scissors $2$!)

> [!pause] Check the cyclic difference
> With `R = 0, P = 1, S = 2`, compute `(x - y + 3) % 3` for `R` vs `S` (`x = 0, y = 2`) and for `R` vs `P` (`x = 0, y = 1`). Why is `+ 3` inside the brackets necessary in C++?

Here are all 9 pairs and the value of `(x - y + 3) % 3` on each:

{{trace: LNG-06/rps.trace.md}}

And here is the contest version built from that table:

{{code: LNG-06/rps.contest.cpp region=rps}}

> [!why] Why `(x - y + 3) % 3` separates all nine pairs cleanly
> Around the 3-step cycle $0 \to 1 \to 2 \to 0$, player 1's sign `x` is either 0, 1 or 2 steps ahead of player 2's sign `y`:
>
> - **0 steps ahead (**`x == y`**):** `x - y = 0`, so `(0 + 3) % 3 = 0` on all 3 draws.
> - **1 step ahead (player 1 picked the sign that beats** `y`**):** for `(P, R)` and `(S, P)`, `x - y = 1`, giving `(1 + 3) % 3 = 1`. For `(R, S)`, `x - y = 0 - 2 = -2`, and `(-2 + 3) % 3 = 1` as well!
> - **2 steps ahead (player 2 is 1 step ahead of player 1, so player 2 wins):** `x - y` is either `2` (for `(S, R)`, giving `5 % 3 = 2`) or `-1` (for `(R, P)` and `(P, S)`, giving `2 % 3 = 2`).
>
> Adding `+ 3` shifts the minimum difference `-2` up to `+1` before `% 3` runs. Without `+ 3`, C++'s `%` keeps the negative sign of `x - y` ([[LNG-05.02]]), returning `-1` and `-2` instead of `2` and `1`! Both `rps.teach.cpp` and `rps.contest.cpp` matched on all 9 possible pairs and 1,000 random games.

Notice what happens if a game grows from 3 signs to 5 or 7 signs arranged in a circle. The `if` list balloons to 10 or 21 pairs. Meanwhile, `(x - y + k) % k` stays three lines long.

### What it costs

At run time, looking up a $3 \times 2 \times 2$ array, running two `if`s, or computing `(x - y + 3) % 3` all take a few nanoseconds. Memory is negligible too.

The real saving is **human error rate**. Twelve copy-pasted branches give you twelve places to mistype `495` or `<`. Drawing the cut points and table on paper takes thirty seconds. It exposes gaps and hidden axes before you start typing, and it hands you a ready-made list of test inputs for [[LNG-06.06]].

### Where the picture breaks

- **Physical clothes cannot sit in two laundry baskets at once; two English rules often overlap.** A 6000-cent member order satisfies both free-delivery rules. A 70-year-old student satisfies both discount rules. You must check whether overlapping rules agree, or which priority rule breaks the tie.
- **If a sock misses every basket, you see it lying on the floor.** In C++, an uninitialised variable on a missed path holds garbage. Worse still, a trailing `else` sweeps a forgotten case into the wrong basket with zero visible mess.
- **Not every classification belongs in one row of baskets.** Independent features (standard fee vs express surcharge) are cleaner as two separate passes than as $m \times n$ combined baskets.

### Seven small failures

> [!watch] Putting independent rules into one `else if` chain
> In `delivery-bug.cpp`, `if (express == 1)` sat in the same `else if` chain as the free-standard checks, charging `1295` instead of `800` on `4000 1 1`. Ask independent questions in separate `if` statements.

> [!watch] Leaving a crack right at a cut point
> Writing `if (total < 3000)` and `else if (total > 3000)` left `total == 3000` unmatched (`-1`). Always check every cut point (`3000`, `5000`) to make sure one side uses `<=` or `>=`.

> [!watch] Letting a trailing `else` swallow a forgotten case
> `a > b ? "first" : "second"` called the tie `(4, 4)` `"second"`. Count all possible cases before trusting `else`, and use `else { assert(false); }` locally when earlier `else if` branches are supposed to be exhaustive.

> [!watch] Forgetting `+ 3` before `% 3` in cyclic differences
> `(x - y) % 3` in C++ gave `-1` on `(R, P)` and `-2` on `(R, S)`, missing both `d == 1` and `d == 2`. Add the modulus before taking `%`: `(x - y + 3) % 3`.

> [!watch] Numbering cyclic signs in the wrong direction
> Numbering `R = 0, S = 1, P = 2` reverses the "beats" arrows (`0` beats `1` instead of `1` beats `0`), swapping `"first"` and `"second"` unless you also flip the difference to `(y - x + 3) % 3`. Check one pair like `(R, S)` by hand every time!

> [!watch] Misbracketing `||` inside `&&` when translating English "or ... and ..."
> *"Free if you have a voucher, or are a member spending at least 3000"* means `voucher == 1 || (member == 1 && total >= 3000)`. Writing `(voucher == 1 || member == 1) && total >= 3000` denied free delivery (`0` instead of `1`) to a voucher holder spending `1200`.

> [!watch] Listing overlap cases by hand and missing containment
> Checking interval overlap with only `(l1 <= l2 && l2 <= r1) || (l1 <= r2 && r2 <= r1)` misses `[2, 8]` vs `[3, 6]` when `[2, 8]` is second (`l1 = 3, r1 = 6, l2 = 2, r2 = 8`), because neither endpoint of `[2, 8]` lies inside `[3, 6]`! Negate the two non-overlap cases instead: `!(r1 < l2 || r2 < l1)`.

### Check yourself

**Which test catches the missing brackets?** A shop wants express orders from either club members or staff to use a priority queue. A programmer writes `express && member || staff`. Can you find a customer who jumps the queue by mistake?

<details class="answer">
<summary>Show the reasoning</summary>

Try a staff member who chose standard delivery. With `express` false and `staff` true, the final OR admits them regardless of the delivery choice. Write `express && (member || staff)`. The two conditions agree on every express order, so testing express orders alone cannot catch this mistake.

</details>

**1. Using** `delivery.teach.cpp`**, what is the delivery fee for** `2999 1 0`**,** `3000 1 0`**,** `3000 0 1`**, and** `5000 0 1`**?**

<details class="answer">
<summary>Check standard fee first, then add 800 if `express == 1`</summary>

`495`, `0`, `1295`, and `800`. At `2999`, even a member pays `495` (`+ 0`). At `3000`, a member gets free standard (`0 + 0 = 0`), while a non-member pays `495` plus `800` for express (`1295`). At `5000`, anyone gets free standard, plus `800` for express (`800`).

</details>

**2. A statement has four cut points on an integer** `x` **(**`0`**,** `10`**,** `50`**, and** `100`**), plus two independent yes/no flags** `vip` **and** `rush`**. How many intervals of** `x` **and how many cells in the full case grid do those create?**

<details class="answer">
<summary>$k$ cut points split a line into $k + 1$ intervals</summary>

**5** intervals of `x` (below `0`, `0..9`, `10..49`, `50..99`, `100` and above) and $5 \times 2 \times 2 = \mathbf{20}$ cells in the full grid.

</details>

**3. Suppose someone numbers Rock, Paper, Scissors as** `R = 0, S = 1, P = 2` **(where each sign loses to the one before it). Which formula gives** `0` **for draw,** `1` **for first wins, and** `2` **for second wins?**

<details class="answer">
<summary>Test `a = 'R' (0), b = 'S' (1)` — player 1 must get `1`</summary>

`(y - x + 3) % 3`. With `R = 0` and `S = 1`, player 1 (`R`) wins, and `(1 - 0 + 3) % 3 = 1`; with `S = 1` and `R = 0`, player 2 wins, and `(0 - 1 + 3) % 3 = 2`. Verified across all 9 pairs!

</details>

**4. Using the complement test** `!(r1 < l2 || r2 < l1)`**, do the closed intervals** `[1, 5]` **and** `[6, 9]` **overlap? What about** `[1, 5]` **and** `[5, 9]`**, or** `[3, 6]` **and** `[2, 8]`**?**

<details class="answer">
<summary>Check whether either interval lies strictly to the left of the other</summary>

`[1, 5]` and `[6, 9]` are **apart** (`5 < 6` is true). `[1, 5]` and `[5, 9]` **overlap** at point `5` (`5 < 5` and `9 < 1` are both false). `[3, 6]` and `[2, 8]` **overlap** (`6 < 2` and `8 < 3` are both false).

</details>

**5. You classify a positive integer** `n` **into three baskets:** `if (n % 6 == 0)` **"six",** `else if (n % 2 == 0)` **"two",** `else if (n % 3 == 0)` **"three"**. **Is this list complete on** `n >= 1`**? If not, give the smallest input it misses.**

<details class="answer">
<summary>Try `n = 1`</summary>

Not complete! `n = 1` (and `5, 7, 11, ...` — every integer divisible by neither 2 nor 3) matches none of the three conditions. Adding an `else` basket for `"neither"` makes all four baskets complete and exclusive.

</details>

**6. A shop gives a discount when** *"the customer is a student, or is aged 65 or over and visits on a Tuesday (`day == 2`)."* **Write the exact C++ condition with clear brackets.**

<details class="answer">
<summary>Group the two words joined by "and" together</summary>

`student == 1 || (age >= 65 && day == 2)`. A student gets the discount on every day, whereas a non-student senior needs `day == 2` as well.

</details>

### Change one thing

The shop adds a fourth sentence to Example 1: *"Club members spending 5000 cents or more pay half price (400 cents instead of 800) for express delivery."* Does the two-question structure still work?

Yes! The standard-fee question (`cost = 0` or `495`) does not change at all. Only the express step grows a two-way value choice inside `if (express == 1)`: `cost += (member == 1 && total >= 5000) ? 400 : 800;`. Looking at `delivery.trace.md`, only one of the twelve cells changes (bottom row, `5000 or more` + `member = yes` + `Express` drops from `800` to `400`). Tested on `(4000, 1, 1)`, `(5000, 1, 1)`, `(5000, 0, 1)` and `(5000, 1, 0)`, the updated code printed `800`, `400`, `800` and `0`.
