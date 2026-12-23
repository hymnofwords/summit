---
id: DS-12.02
title: "Largest rectangle in a histogram and in a grid"
level: L5
hard: false
prereqs: [DS-12.01]
cues: ["largest rectangle in a histogram and in a grid"]
---

> [!story]
> A builder lists the heights of adjacent unit-width columns. She needs to place the largest rectangular display that fits beneath the skyline. She could choose every starting and ending column and inspect the smallest height within, which is quadratic even if she keeps a running minimum. A monotonic stack can find all relevant limiting heights without examining every interval.

### The picture

> [!picture] Sliding a roof under a row of pillars
> Choose a pillar as the height of the roof. Slide the roof left and right until the next pillar would be shorter. The nearest lower pillars mark the maximum width of a continuous beam at that height. All smaller widths at the same height yield no larger area.
>
> | In the situation | In the method |
> |---|---|
> | pillar height | histogram bar |
> | roof height | minimum height of covered interval |
> | shorter blocker | nearest strictly smaller boundary |
> | roof area | height times allowed width |

![For heights 2,1,5,6,2,3, the best rectangle spans the bars of heights five and six at height five.](img/02.svg)

### The idea in plain words

Every feasible rectangle spanning histogram bars has height at most the shortest bar that it crosses. An optimal rectangle can be raised to that shortest bar's height. For each bar height, determine how far a rectangle at that height can extend before encountering a smaller bar. Multiply the allowed width by that height and take the maximum.

A one-pass monotonic stack can compute these areas when a bar ceases to be extendable. At the end, flush the remaining candidates.

### A tiny example by hand

Use heights [2,1,5,6,2,3]. Store bar indices in a stack with strictly increasing heights; pop when the incoming height is less than or equal to the top height. When popping a bar j, the current index i is a right blocker or an equal-height replacement, and the remaining stack top is the left boundary after removing j.

| Incoming i | Height | Popped bar | Candidate width | Area |
|---:|---:|---|---:|---:|
| 1 | 1 | 0 (height 2) | 1 | 2 |
| 4 | 2 | 3 (height 6) | 1 | 6 |
| 4 | 2 | 2 (height 5) | 2 | 10 |
| end 6 | virtual flush | 5 (height 3) | 1 | 3 |
| end 6 | virtual flush | 4 (height 2) | 4 | 8 |
| end 6 | virtual flush | 1 (height 1) | 6 | 6 |

The largest candidate area is ten, from bars two and three with heights five and six.

> [!pause] Why is the width for bar two equal to two?
> At that moment, the left remaining stack top is index one, and current right boundary is index four. Both excluded boundaries are shorter than five.

The rectangle covers indices two and three. Its width is 4-1-1=2.

### The precise version

Keep a stack of indices. Scan i from zero through n inclusive. Treat i=n as a special flush step, not an actual array element. While the stack is nonempty and either i=n or h[top]>=h[i], pop an index j. Let left be the stack's new top, or -1 if the stack is empty. Width=i-left-1. Multiply h[j] by that width and update the largest area. If i<n, push i.

{{code: DS-12/mono.hpp region=histogram}}

The histogram function assumes nonnegative heights, unit-width bars, and a maximum possible area representable in signed 64 bits. For an empty histogram the answer is zero. Short-circuit evaluation ensures the condition i==n prevents reading h[n] during the flush.

The choice to pop equal heights is deliberate. When a new bar has the same height as the popped bar, the older one might produce an interval that is shorter than its maximum future span. The new equal-height bar inherits the earlier left boundary and can represent a rectangle of that height extending farther into the future. The proof must handle this replacement carefully.

### Why it works

First, any rectangle covering at least one bar can have height at most the minimum height of those bars. Raising it to their minimum cannot decrease area. Thus some optimal rectangle uses the height of one of its included bars.

If a bar of height h is chosen as the limiting height, any adjacent bar of height at least h can be included without reducing height. The greatest possible span extends until a smaller height or the boundary occurs. Therefore finding one maximal span for every relevant limiting height suffices.

The stack holds indices with strictly increasing heights. When we pop j at current index i, the remaining stack top, if any, has height strictly less than h[j]. It represents a boundary that prevents extending a height-h[j] rectangle farther left. All bars between that left boundary and j have height at least h[j]. This follows from the stack's nearest-smaller invariant: earlier bars that were removed when j was pushed could not be smaller blockers.

All bars from j to i-1 have height at least h[j] as well; otherwise a smaller incoming bar would already have removed j. Therefore every bar of the interval (left,i) supports height h[j]. Its width is i-left-1. The computed area is feasible, so the algorithm never overestimates the true maximum.

Now prove that it does not miss the optimal area. Take a maximal feasible interval at height h that equals the minimum of its bars. Choose the rightmost occurrence j of height h inside that interval. Before j arrives, earlier equal-height candidates may appear, but processing j removes those of height h together with taller obstructing stack entries. The nearest strictly smaller index before the maximal interval remains the relevant left boundary, or -1. There is no later equal-height occurrence before the end of the maximal interval by choice of j. Every intervening height is greater than h, so j stays on the stack. When the right smaller blocker arrives, or the flush occurs at n, j is popped. Its remaining left boundary is the first smaller blocker to the left, and the current right boundary is the maximal interval's right endpoint. Thus its computed area equals the area of the maximal interval at height h. In particular an optimal interval is represented.

This proof explains why two different tie conventions can be correct. With a pop condition greater than or equal, older equal-height candidates are replaced by the newest. With a strictly-greater condition, equal heights stay on stack and an earlier occurrence can eventually represent the widest interval. Mixing boundary interpretations from different conventions may cause incorrect widths. Choose one convention and justify it consistently.

### What it costs

Every bar is pushed exactly once and popped exactly once by the end of the flush. Each operation takes constant time. Thus the histogram algorithm uses O(n) time, with O(n) auxiliary storage in the worst case. It can remove many candidates in one iteration, but the total removal work over the scan remains linear.

If n=200,000 and heights can reach one billion, an area may be 2*10^14. Store the height or width multiplication in a suitable wide type. Here h[j] is already I64, so its product with an int width is evaluated as I64. For larger domains, calculate an area bound before implementing.

The method extends to finding the largest all-one rectangle in a binary grid. For each row, maintain histogram heights equal to the number of consecutive ones ending at that row in each column. Update height[j] to height[j]+1 for a one, or zero for a zero. Run the histogram algorithm for that row. Each maximal all-one rectangle has a bottom row, and its column heights at that row are at least its height. Thus the best area over all row histograms equals the largest all-one rectangle. Complexity for R rows and C columns is O(RC) time and O(C) additional working storage besides the grid.

### Tested input and output driver

{{code: DS-12/task02.cpp}}

### Example problem E1: Equal heights

Take [2,2,2,2]. With the greater-or-equal pop rule, processing the second bar pops the first with width one and area two. Processing the third pops the second with width two and area four. The fourth produces width three and area six. During the flush, the final bar has no smaller left blocker, so width four and area eight. The maximum is correct.

A common bug is treating an equal-height bar as a permanent strictly smaller blocker. Then every equal bar might be limited to width one. Our algorithm preserves the left boundary through equal-height replacements. The trace shows that equality does not destroy the opportunity to represent wider rectangles.

If you use precomputed previous-smaller and next-smaller arrays instead of a one-pass stack, ensure both refer to strictly smaller heights for the span of an individual bar. Those boundaries allow every equal-height bar inside the same maximal span. Duplicate evaluation of an identical area is harmless when taking a maximum.

### Example problem E2: Rectangles in a binary grid

Take grid rows 1 0 1 1, then 1 1 1 1, then 0 1 1 1. The histogram after each row is:

| Bottom row | Heights | Best row-ending area |
|---|---|---:|
| 0 | 1,0,1,1 | 2 |
| 1 | 2,1,2,2 | 4 |
| 2 | 0,2,3,3 | 6 |

At the last row, columns one, two and three have heights at least two. A rectangle covering rows one and two and these three columns has area six. Columns two and three also have height three across all three rows, giving area six. Thus the largest area is six.

Notice the difference between this problem and counting rectangles with four one-valued corners from [[BITS-03.04]]. Here every cell inside the rectangle must be one. The histogram heights represent consecutive ones ending at the bottom row, so an interval of columns with a minimum height h guarantees the entire h by width rectangle is filled. Corner-only intersection counting would not establish that.

### Example problem E3: Non-unit column widths

Suppose each histogram column has positive width w[i] rather than width one. The nearest-smaller boundary proof still applies to adjacent columns, but width is no longer the number of bars. Precompute prefix sums of widths. When a bar j is popped with excluded left boundary left and right boundary i, the actual width is prefixWidth[i]-prefixWidth[left+1]. Multiply by h[j].

The stack comparison remains based on heights because the feasibility condition concerns the minimum height. The area objective changes with actual horizontal distance. Verify that the sum of widths and the product with height fit the chosen numeric type. A zero or negative width would require clarifying the geometry contract; the usual argument assumes positive widths so extending cannot reduce available area.

### Where the picture breaks

A roof could be supported by a complicated shape in a physical model. Our histogram task requires a contiguous interval of unit-width bars and a horizontal top at one height. The stack proof relies on the minimum height across that interval. For a grid, each height must count consecutive ones, not all ones in the column.

### Mistakes and misconceptions

> [!watch] Not emptying the stack at the end
> For `1 2 3` no bar is ever popped during the scan, and the best area stays 0. The answer is 4, two bars of height 2. Run one step further with a pretend bar of height 0, which pops everything.

> [!watch] Reading `h[n]` in the extra step
> The pretend bar does not exist in the array. `h[i] <= h[top]` for `i = n` reads outside. Write `i == n || h[i] <= h[top]`: the first half is true, and the second is not evaluated.

> [!watch] Counting a border as part of the width
> In `2 1 5 6 2 3` the bar 5 has the borders at 1 and 4. The width is `4 - 1 - 1 = 2`, and the area is 10. With `4 - 1 = 3` you get 15, but one of these three bars is only 1 or 2 high.

> [!watch] Treating an equal bar as a border on both sides
> For `2 2 2` every bar then has width 1, and the answer is 2 instead of 6. Equal bars carry the same rectangle. If equal bars pop each other, the last one gets the full width, and that is enough for the maximum.

> [!watch] The area in `int`
> 100,000 bars of height 10^9 give 10^14. The product overflows although both factors fit. Write `1LL * height * width`.

> [!watch] Not setting the height back at a zero
> A column of a grid reads 1, 1, 0, 1. In the last row its height is 1, because the 0 breaks the pillar. If you only add ones, you get 3, and the rectangle runs through a blocked cell. At a 0 set the height to 0.

> [!watch] Checking only the corners
> In a 3 by 3 grid with a hole in the middle all four corners are 1. By corners you would report 9, but the largest rectangle has 3 cells. Every cell must be 1. The heights make sure of that, row by row.

### Check yourself

What is the width between blockers at indices 1 and 4?

<details class="answer">
<summary>Exclude the blockers</summary>

4-1-1=2.

</details>

Why examine heights equal to a bar?

<details class="answer">
<summary>Raise the roof</summary>

A feasible rectangle can be raised to its minimum covered bar height without shrinking area.

</details>

What is the answer for [2,2,2]?

<details class="answer">
<summary>All equal</summary>

Six: height 2 times width 3, since all three bars carry it.

</details>

Why flush at n?

<details class="answer">
<summary>Remaining candidates</summary>

Bars that are still on the stack never met a smaller one. They reach to the end, and only a blocker behind the last place closes them. Without this, the rectangle of `1 2 3` is missed.

</details>

What does a grid height count?

<details class="answer">
<summary>Consecutive vertical ones</summary>

How many ones stand directly above each other, ending in the current row. So each row becomes a histogram, and every rectangle has its lower edge in one of them.

</details>

What is the grid algorithm's complexity?

<details class="answer">
<summary>One histogram per row</summary>

`O(RC)` time: for each of the `R` rows, each of the `C` bars is pushed and removed once. Only the heights and the stack are stored, `O(C)`.

</details>

### Change one thing

Change heights [2,1,5,6,2,3] by increasing index four from two to five. The interval [2,5) now contains heights 5,6,5, yielding area fifteen. The equal-height replacement must preserve the earlier span.

### Variants and extensions

The boundary technique also applies to quantities involving the minimum of a subarray, such as summing subarray minima. In those counting tasks, use asymmetric tie rules to assign each interval to exactly one occurrence of its minimum rather than counting it once per equal bar.

### Verified program outputs

These are real outputs of the finished program. Cover the last column and try a row yourself.

{{trace: DS-12/02.trace.md}}

### Quick recap

Every largest feasible rectangle is limited by a bar height. Pop candidates when a shorter or equal replacement arrives, use the surviving stack boundary to compute width, and flush the rest. For a grid, update column heights at every bottom row.
