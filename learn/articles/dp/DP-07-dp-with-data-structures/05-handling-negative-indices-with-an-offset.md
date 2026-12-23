---
id: DP-07.05
title: "Handling negative indices with an offset"
level: L5
hard: false
prereqs: [DP-07.04]
cues: ["dp state can be negative", "balance difference between two sides", "add an offset to make indices non-negative", "subset sum with negative numbers", "which direction to loop when the step is negative", "choose items with total exactly zero", "running total of plus and minus"]
---
> [!story] A recipe that must come out even
> A chef has n ingredients. Each adds or removes sweetness: honey is +3, lemon is −2. Each also has a taste score, which can be negative. The dish must have total sweetness exactly 0. Choose any set of ingredients to get the largest taste.
>
> A knapsack wants a table indexed by the total sweetness so far. But the total can be −50. A C++ array has no index −50. Reading `best[-50]` is undefined behaviour: it may print nonsense without crashing.

This is a small problem with a large trap. The trap is not only the missing indices. It also changes the direction you must scan the array, which was so automatic in [[DP-02.01]].

### The picture: a thermometer with a shifted zero

> [!picture] Renumbering the floors of a building
> A tower has three basement floors. The lift panel cannot print minus signs, so the builder renumbers: the lowest basement becomes floor 0, the ground floor becomes floor 3. Nothing about the building changes. Only the labels move, and every label moves by the same amount.
>
> | In the tower | In the program |
> |---|---|
> | the real floor, maybe negative | the total sweetness s |
> | the printed button | the index `s + offset` |
> | how many basements there are | `offset`, the size of the most negative total |
> | going up 3 floors | index + 3 |
> | the ground floor | index `offset`, where the empty set starts |
>
> The picture has limits. They are listed under "Where the picture breaks".

![Totals from −3 to 5 drawn above array indices 0 to 8, with total 0 at index 3.](img/05.svg)

### The idea in plain words

First find the smallest and largest totals that could ever appear. The smallest is what you get by taking every negative item. The largest takes every positive item. Make an array that long. Store total s at position `s + offset`, where the offset is minus the smallest total. Then every index is non-negative. Everything else is an ordinary knapsack, except for the direction of the loop.

### A tiny example by hand

The ingredients are (3, 4), (−2, 5), (−1, 1) and (2, −1), written as (sweetness, taste). The smallest possible total is −3 and the largest is 5, so the array has nine cells and the offset is 3. A dot means "this total cannot be made yet".

> [!pause] Predict
> After the first two ingredients, which totals can be made?
>
> <details class="answer">
> <summary>List the four subsets</summary>
>
> Nothing gives 0, honey gives 3, lemon gives −2, and both give 1.
>
> </details>

{{trace: DP-07/05.trace.md}}

The answer is in the column for total 0, the last row: 10. It uses honey, lemon and the −1 item: 3 − 2 − 1 = 0, taste 4 + 5 + 1 = 10.

### The precise version

Let `best[s]` be the largest taste among subsets of the ingredients seen so far with total sweetness s. Start with `best[0] = 0` and every other total unmakeable. Adding ingredient (a, t):

$$best_{new}[s] = \max\big(best[s],\; best[s - a] + t\big)$$

In words: either skip it, or take it on top of a set whose total was a smaller. With one array, the old value must still be there when you read it. That fixes the direction.

- If a ≥ 0, `best[s − a]` sits to the **left** of `best[s]`. Scan from **right to left**, so the left cell is still old.
- If a < 0, `best[s − a]` sits to the **right**. Scan from **left to right**.

```pseudo
for each ingredient (a, t):
    if a ≥ 0: for x from size−1 down to a:       best[x] ← max(best[x], best[x−a] + t)
    else:     for x from 0 up to size+a−1:       best[x] ← max(best[x], best[x−a] + t)
answer ← best[offset]
```

The index ranges keep `x − a` inside the array. For a ≥ 0 the smallest x is a. For a < 0 the largest x is size + a − 1.

### Why it works

**The reason in one breath:** the scan visits every cell before the cell it reads from is changed.

**The offset is only a relabelling.** `x = s + offset` turns totals into positions, and `x − a` is the position of total s − a.

**Proof of the direction rule.** Take a ≥ 0 and scan right to left. When we write cell x, we read cell x − a. That cell has index at most x. Cells below x are not yet written, so it is old. For a = 0 we read cell x itself, which is old too, so the max of x and x + t is right. Now take a < 0 and scan left to right. The read is at x − a, to the right of x, so not yet written.

**Why each item is used at most once.** Every read is from the old row, which never used the current item.

**Why the range is wide enough.** A subset's total lies between the sum of all negatives and the sum of all positives, since adding items moves the total monotonically within those limits.

**The "none" value.** An unmakeable total must never look good. We use a very negative number, `−2^60`. Adding taste to it keeps it very negative and cannot overflow.

### What it costs

The width is `highest − lowest + 1`. With n = 200 ingredients of size up to 1,000, the width is at most 400,001 cells. The time is n times the width, about 8·10^7 updates. That is fine. With sizes up to 10^9 the array would not fit: use a map or a different method. This method is **pseudo-polynomial**: its cost depends on the size of the numbers, not only on how many there are.

### The code

{{code: DP-07/05.cpp region=main}}

Notice three things. The range is computed **before** the array exists. The offset is added only where we touch the array: once at the start and once at the end. The loop picks its direction from the sign of the step. The program passed 1,000 random tests against all subsets, including all-positive, all-negative and zero-step inputs.

### A second tool: a map keeps only what exists

{{code: DP-07/05m.cpp region=snippet}}

A `std::map` accepts negative keys and stores only reachable totals. There is no offset and no direction to worry about, because it builds a new map for each item. The price is a logarithm and a larger constant. Reach for it when totals are sparse, for example weights of 10^9 with few items. It agreed with the array on every test.

### Example problem E1: the largest zero-sum team

**Statement.** Players have positive or negative net ratings. Choose the largest team whose ratings sum to 0.

**Reduction.** Give every player taste 1. Then "largest total taste" means "most players". The same program solves it.

**Worked instance.** Ratings 3, 3, −2, −2, −2, 5, −7. The program prints 6. One such team is 3, 3, 5, −2, −2, −7: the positives add to 11 and the negatives to −11.

**A change.** Want the number of zero-sum teams instead? Replace max with addition and the start value 0 with 1 at total 0, then take the answer modulo a prime. The loop direction stays exactly the same.

### A trace of the direction bug

Take the ingredients (−1, 7) and (2, 0), and process the first one. The range is from −1 to 2, so the offset is 1 and the array has four cells. Start: only total 0 can be made, with taste 0.

With the correct left-to-right scan for −1, cell for total −1 reads cell for total 0 and becomes 7. Cell for total 0 reads total 1, which is unmakeable, and stays 0.

With a wrong right-to-left scan, the cell for total 0 is computed before total 1, and nothing goes wrong yet. But suppose the items are (6, 30) and (−3, 6). The wrong scan updates total 3 from total 6 first, getting 36. Later it updates total 0 from total 3, which now already includes the −3 item. So it adds −3 twice and reaches total 0 with taste 42.

The lesson is general: **the scan order must never let a cell read something this same item has written.** When you are unsure, keep two arrays. It costs one extra copy and removes the question.

### Where the offset shows up elsewhere

- A **balance** between two piles: the difference can be negative, such as when you split cargo into left and right holds.
- **Brackets and walks**: a running total of +1 and −1. If it may dip below zero, offset it. If it may not, you do not need one.
- **Grid coordinates** relative to a start: a walk of up to n steps reaches −n to n on each axis, so offset by n.
- **Time differences** between two workers, the usual shape of "finish as close as possible" problems.

The method from the book, pick a safe constant larger than any possible magnitude, works too. Computing the true range is cheaper and documents your reasoning.

### Where the picture breaks

- **A tower has a fixed number of floors.** Your range depends on the input. Compute it per test case.
- **A lift can go anywhere.** Your scan must go in the direction that keeps old values unread.
- **A floor label is exact.** If totals are fractions or huge, an offset cannot make them into small indices.
- **Renumbering hides the meaning.** After the shift, index 0 is the most negative total, not "nothing". The empty set lives at `offset`.

### Mistakes and misconceptions

> [!watch] One scan direction for every sign
> With step −3 scanning right to left, the item is reused. Ingredients (6, 30) and (−3, 6) must answer 0. It prints 42, using the −3 item twice.

> [!watch] Wrong direction for positive steps
> Ingredients (−4, 20), (1, 7) must answer 0. Scanning left to right prints 48, because the +1 item is added four times.

> [!watch] Starting every total at 0
> An unmakeable total then looks like taste 0. Ingredients (−5, 0), (4, 5) print 5 instead of 0.

> [!watch] Putting the empty set at index 0
> Index 0 is the most negative total. With (−3, 4), (3, 5) this prints 5 instead of 9.

> [!watch] Reading the answer at index 0
> Index 0 belongs to the most negative total. With (−3, 4) and (3, 5) the total 0 is reached by taking both, with taste 9. At index 0 stands total −3, taste 4. Every access goes through `s + offset`, the last one too.

> [!watch] `LLONG_MIN` as "none"
> Adding a negative taste to it overflows. With (1, −5), (−1, −5) the answer is 0, but the program printed a huge number.

> [!watch] A range that is too narrow
> Using the largest single negative instead of the sum of negatives loses states. Ingredients (−2, 1), (−2, 1), (4, 1) print 0 instead of 3.

### Check yourself

**1. Find the offset.**
Steps are 4, −7, 2, −1. What are the width and offset?

<details class="answer">
<summary>Add the negatives, then the positives</summary>

Lowest −8 and highest 6, so the width is 15 and the offset is 8.

</details>

**2. Which direction?**
Step −5 in a single array.

<details class="answer">
<summary>Where is the cell you read?</summary>

A step of −5 reads from the right, `s + 5`. So scan from left to right, and the source is still old.

</details>

**3. Predict.**
All ingredients have positive sweetness and positive taste. What is the answer?

<details class="answer">
<summary>Which sets total zero?</summary>

0. Only the empty set has the total 0, since every ingredient raises the sweetness.

</details>

**4. Why can a step of 0 use either direction?**

<details class="answer">
<summary>It reads the cell it writes</summary>

Each cell depends only on itself, read before it is written.

</details>

**5. Estimate.**
n = 100 steps of size up to 10^6. Is the array method possible?

<details class="answer">
<summary>Width times n</summary>

The width reaches 2·10^8 and time 10^10. No. Use another method.

</details>

**6. Explain it back.**
Why is the table two-dimensional in thought but one-dimensional in code?

<details class="answer">
<summary>Which rows are needed?</summary>

Only the previous row is read, and scanning in the right direction lets one array serve as both.

</details>

### Change one thing

Require that the chosen sweetness lies between −2 and 2 instead of exactly 0. Nothing changes until the end: take the best over indices `offset − 2` to `offset + 2`, staying inside the array. Now forbid the running total from ever dipping below −5 as you add in order. That is no longer a set problem, because order matters. The offset still works, but you must block the forbidden cells after each item.

The next section asks whether a parameter is needed at all: [[DP-07.06]].
