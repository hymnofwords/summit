---
id: DS-03.05
title: "Nearest smaller element (monotonic stack preview)"
level: L2
hard: false
prereqs: [DS-03.04]
cues: ["nearest smaller element (monotonic stack preview)", "next greater element", "next greater to the right", "nearest smaller", "monotonic stack", "stack of waiting positions", "pop while smaller", "amortised linear time", "each element pushed and popped once", "stock span", "price span", "largest rectangle in a histogram", "first bigger value to the right", "forget the hidden ones", "invariant: values never increase"]
---

### Who can see the next tall one?

You have a row of numbers, and for each one you want to know **the first larger number to its right**. A direct answer looks right of every position until it finds a bigger value: for each of `n` positions that can take `n` steps, which is `n²` in total, and too slow for `n = 2·10^5`.

A stack answers all positions in one pass. The idea is to remember only the positions that are **still waiting** for a bigger value, and to throw away the ones that have found it.

This pattern is called a **monotonic stack**, because the values on the stack keep one direction (never rising, in this version). It is one of the most useful tricks in contests, and the full topic has its own article ([[DS-12]]). Here we meet it as a preview, with the three standard faces it wears:

1. **Next greater element**: for each position, the first strictly larger value to its right.
2. **Price span**: for each day, how many days in a row, ending today, had a price at most today's.
3. **Largest rectangle under a skyline of bars**: a bigger problem where the same stack finds, for each bar, how far it can stretch left and right.

Each of them is the same scan with a different question asked at the moment of a pop.

> [!picture]
> **Everyday picture: people in a queue looking ahead.** People stand in a line facing the same way, and each looks at the people ahead. A person is **hidden** behind someone taller. If you stand behind a taller person, nobody further back can ever see you, so you can be forgotten. The people who can still be seen from the back form a staircase of heights going **down** as you go from the front to the back of the line (the front is the oldest). When a new tall person walks to the back, they hide all the shorter people who stand in front of them from the back's point of view, and those people drop off the staircase.
>
> | In the line | In the algorithm |
> |---|---|
> | people standing in a row | the array, read left to right |
> | the people still visible from the back | the stack |
> | a staircase of heights | stack values never increase from bottom to top |
> | a new arrival is taller than the person in front | pop that person: they found their next greater element |
> | a person hidden behind a taller one | popped and forgotten, never looked at again |
> | the new arrival then stands in line | push the new position |
> | someone at the end who nobody taller joins | positions left on the stack: no greater value to their right |

![Eight bars with heights 3 1 4 1 5 9 2 6 and their positions, with the tallest bar 9 and the last bar 6 drawn in a brighter colour, to show which bars have no taller bar to their right.](img/looking.svg)

### The idea in plain words

**Next greater element.** Scan from the left. Keep a stack of **positions** that have not yet found a greater value to their right. For each new position `i`:

1. While the stack is not empty and the value at the top is **less than** `a[i]`, then `a[i]` is the first greater value to the right of that top position. Record `next[top] = i` and pop it.
2. Push `i`.

When the scan finishes, the positions still on the stack have no greater value to their right (`next = n`).

Let us run it on `3 1 4 1 5 9 2 6`:

| `i` | value | pops (position gets `next = i`) | stack after (positions) |
|---:|---:|---|---|
| 0 | 3 | none | 0 |
| 1 | 1 | none (3 is not less than 1) | 0 1 |
| 2 | 4 | pop 1 (value 1), pop 0 (value 3) | 2 |
| 3 | 1 | none | 2 3 |
| 4 | 5 | pop 3 (value 1), pop 2 (value 4) | 4 |
| 5 | 9 | pop 4 (value 5) | 5 |
| 6 | 2 | none | 5 6 |
| 7 | 6 | pop 6 (value 2) | 5 7 |

So the answers are `next = 2, 2, 4, 4, 5, 8, 7, 8` (with 8 meaning "none"). Positions 5 (value 9) and 7 (value 6) stay on the stack: nobody greater follows them.

**The invariant.** At every moment the values on the stack **never increase** from bottom to top: `a[s_0] ≥ a[s_1] ≥ …`. Why? We pop everything smaller than the new value before pushing it, so whatever stays below the new value is at least as large. This invariant is the reason the answer is correct: when `a[i]` pops position `p`, every position between `p` and `i` was already popped earlier or is above `p` in the stack and also smaller than `a[i]`. So none of the positions between `p` and `i` holds a value greater than `a[p]`, and `i` is the first one that does.

**Why it is fast.** Every position is pushed exactly once and popped at most once. The `while` loop can pop many items in one step, but the total number of pops over the whole scan is at most `n`. So the whole scan is `O(n)`: some steps cost a lot, but most cost nothing, and the average is constant. This way of counting is called **amortised analysis** ([[CPX-02]]). The demo counts the pops: for 100,000 items the largest count it saw was 99,999.

**Price spans.** For each day, the span is the number of consecutive days ending today (today included) whose price is at most today's. For prices `100 80 60 70 60 75 85` the spans are `1 1 1 2 1 4 6`. The stack holds days whose price is greater than everything after them so far. On day `i`, pop every day with price `≤ today`: they cannot end a span any more. Then the top of the stack (if any) is the nearest earlier day with a **strictly greater** price, and the span is `i − top`. If the stack is empty, the span is `i + 1`: all days so far. This is the **previous** greater element, the mirror image of the first scan, and the code is almost the same.

**Largest rectangle under bars.** Bars of width 1 have heights `h[0 … n − 1]`. Which rectangle, sitting on the baseline, has the largest area? For each bar, the tallest rectangle that uses its full height spans from the first bar to its left that is lower, up to the first bar to its right that is lower. Its area is `height × width`. The stack finds both limits at once:

- When a bar is **popped** because a lower (or equal) bar `i` arrives, `i` is the first lower bar to its **right**.
- The bar now on top of the stack below it is the first lower bar to its **left**. If the stack is empty, there is none, and the stretch starts at 0.
- So the rectangle with the popped bar's height spans positions `top + 1` to `i − 1`, which is width `i − (top + 1)`.

A trick makes the loop simple: treat position `n` as a bar of height 0, so that at the end every bar still on the stack is popped. For bars `2 1 5 6 2 3` the bars 5 and 6 are popped when the 2 at position 4 arrives. The bar 6 has width 1 (area 6), and the bar 5 has width 2 (positions 2 and 3, area 10). The final answer is 10.

**Changing the question.** If you need the next **smaller** value, flip the comparison. If you need the **previous** one (to the left), either scan from the right with the same code, or read the new top of the stack at the moment you push, as the price spans do. With equal values, decide whether a tie counts, and use `<` or `<=` in the popping test accordingly.

### The precise version

The next strictly greater position for every element, with a count of pops:

{{code: DS-03/monotone.cpp region=next-greater}}

The price spans:

{{code: DS-03/monotone.cpp region=price-spans}}

The largest rectangle under a row of bars:

{{code: DS-03/monotone.cpp region=largest-rectangle}}

And the slow versions that follow the definitions directly, to check the fast ones against:

{{code: DS-03/monotone.cpp region=brute-versions}}

{{trace: DS-03/monotone.trace.md}}

The first table lists the next greater position of each of the eight values; for example position 0 (value 3) gets position 2 (value 4), and positions 5 and 7 get 8 (none). The next line gives the spans `1 1 1 2 1 4 6`. The third line gives the largest rectangle 10 for bars `2 1 5 6 2 3`. The last line says that the stack versions matched the slow definitions on 6000 random arrays with many ties, and that the number of pops never exceeded the array length.

### Example 1 · The price span, step by step

Prices `100 80 60 70 60 75 85`. The stack holds days; the table shows the stack after each day.

| day | price | pops (price ≤ today) | top after popping | span | stack after |
|---:|---:|---|---|---:|---|
| 0 | 100 | none | empty | 1 | 0 |
| 1 | 80 | none | day 0 | 1 | 0 1 |
| 2 | 60 | none | day 1 | 1 | 0 1 2 |
| 3 | 70 | day 2 | day 1 | 2 | 0 1 3 |
| 4 | 60 | none | day 3 | 1 | 0 1 3 4 |
| 5 | 75 | days 4, 3 | day 1 | 4 | 0 1 5 |
| 6 | 85 | days 5, 1 | day 0 | 6 | 0 6 |

On day 5 the stack top after popping is day 1 (price 80, larger than 75), so the span is `5 − 1 = 4`: days 2, 3, 4 and 5 all had prices at most 75. On day 6 the top is day 0 (price 100), so the span is `6 − 0 = 6`.

### Example 2 · Largest rectangle, step by step

Bars `2 1 5 6 2 3`, with the extra bar of height 0 at position 6.

1. Bar 0 (height 2): push. Stack `[0]`.
2. Bar 1 (height 1): the top (height 2) is `≥ 1`, so pop it. The stack is empty, so the stretch starts at 0. Area `2 × (1 − 0) = 2`. Push 1.
3. Bars 2 and 3 (heights 5, 6): nothing lower on top; push both. Stack `[1, 2, 3]`.
4. Bar 4 (height 2): pop bar 3 (height 6), left limit is `2 + 1 = 3`, area `6 × (4 − 3) = 6`. Pop bar 2 (height 5), left limit is `1 + 1 = 2`, area `5 × (4 − 2) = 10`. The bar 1 (height 1) is lower, so stop. Push 4.
5. Bar 5 (height 3): push. Stack `[1, 4, 5]`.
6. The final height-0 bar pops everything: bar 5 gives `3 × 1 = 3`, bar 4 gives `2 × (6 − 2) = 8`, bar 1 gives `1 × 6 = 6`.

The largest area seen is 10.

### Example 3 · Ties

With values `2 2 3`, the first greater element of the first 2 is the 3, not the second 2, because the second 2 is **not strictly greater**. The test `a[top] < a[i]` pops only strictly smaller values, so equal values stay on the stack, and the first 2 waits for the 3. With the test `a[top] <= a[i]` the first 2 would be popped by the second 2, which answers a different question ("the next value at least as large"). Decide which question the statement asks before you write the comparison.

> [!why]
> **Why throwing positions away is safe.** Once a bigger value `a[i]` has arrived, every smaller value standing before it is hidden: for any later position, if a smaller value to the left would have been the answer, then `a[i]` would have been a bigger-or-equal value that is closer. So the hidden ones can never be the nearest answer for a later position. The stack keeps exactly the positions that are still candidates, and the monotone order makes the next candidate the one on top. This "keep only the candidates, in order" idea is the heart of the whole family of monotonic stack and queue techniques.

### What it costs

| Task | Time | Memory |
|---|---|---|
| next greater for all positions | `O(n)` | `O(n)` |
| price spans | `O(n)` | `O(n)` |
| largest rectangle | `O(n)` | `O(n)` |
| the slow versions (tests only) | `O(n²)` | `O(n)` |

Heights can be as large as `10^9` and widths up to `2·10^5`, so an area can reach `2·10^14`: use `long long` for the area. Positions fit in an `int`.

### Where the picture breaks

- **People see in one direction.** The line has a fixed front and back. For the nearest greater value on **both** sides you run the scan twice, or use the popped bar's neighbour on the stack for the other side.
- **Visibility is about height only.** In the picture a taller person hides everyone shorter. With ties, whether an equal person hides you depends on the exact question: one strict comparison, one not.
- **Nobody is forgotten for ever in the real queue.** Once a position is popped, the algorithm never looks at it again. That is only valid because the question is about the *nearest* greater value. A question that depends on all earlier values, such as "how many larger values are to the right", needs another tool ([[DS-07]]).
- **The staircase is made of values.** The stack holds positions, but the order is by value. Keep the positions: you need them to answer, and values can be looked up from them.
- **A taller person does not remove the shorter ones for free.** The popped ones still need their answer written down at the moment they are popped. Forgetting to record it is a common bug.

### Common mistakes

> [!watch]
> **Pushing values and then losing the positions.** Symptom: you know the value of the next greater element but not where it is. Cause: the stack stored values. Fix: store positions, and read values from the array.

> [!watch]
> **The wrong comparison on ties.** Symptom: wrong answers on arrays with equal values, right on distinct ones. Cause: `<` and `<=` swapped between "strictly greater" and "at least as large". Fix: write the question in words, and test `2 2 3` and `3 3`.

> [!watch]
> **Not recording the answer at the pop.** Symptom: all answers stay at their default. Cause: the positions are popped but nobody writes `next[top] = i`. Fix: record inside the `while` loop, before the pop.

> [!watch]
> **Forgetting the positions left at the end.** Symptom: wrong answer for values with nothing greater after them. Cause: the default was not set. Fix: initialise `next[i] = n` for all `i`, or process the leftovers after the loop.

> [!watch]
> **A nested loop that is secretly** `O(n²)`. Symptom: time limit exceeded on a sorted input. Cause: the stack is not popped, or elements are re-pushed. Fix: check that each position is pushed once, and popped at most once.

> [!watch]
> **Area in an** `int`. Symptom: negative or small answers on the largest rectangle. Cause: `height × width` passed `2·10^9`. Fix: use `long long` for the product.

> [!watch] **Scanning in the wrong direction for "previous".** Symptom: you get the next smaller element where the previous one was asked for. Cause: both questions use the same stack, but the answer is read at different moments. Fix: "previous smaller" is what lies on the stack **after** popping, just before you push. "Next smaller" is the element that **causes** the pop.


### Check yourself

1. **Q1:** For `5 3 4 1 6`, what is the position (0-based) of the next greater value of each element?

<details class="answer">
<summary>Show answer</summary>

`4 2 4 4 5`. Position 0 (value 5) waits for 6 at position 4; position 1 (value 3) is passed by 4 at position 2; position 2 (value 4) waits for 6 at position 4; position 3 (value 1) is passed by 6 at position 4; position 4 has none, shown as 5.

</details>

2. **Q2:** What does the stack hold after processing `4 7 5 3` with the next-greater scan?

<details class="answer">
<summary>Show answer</summary>

Positions `1 2 3`, with values 7, 5, 3. The 7 popped the 4. The 5 and the 3 are smaller than the top, so they are pushed and nothing is popped.

</details>

3. **Q3:** The prices are `10 20 20`. What are the spans, with "price at most today's"?

<details class="answer">
<summary>Show answer</summary>

The spans are `1 2 3`. The first 20 covers itself and the preceding 10. The second 20 also covers the equal price immediately before it, so its span reaches all the way back to day one. Stopping at equality would incorrectly give the last day a span of 1.

</details>

4. **Q4:** What is the largest rectangle under bars `3 3 3`?

<details class="answer">
<summary>Show answer</summary>

9: height 3 and width 3. Each equal bar pops the one before it, so the stretch keeps growing. The final pop sees an empty stack, so its stretch starts at 0 and the area is `3 × 3 = 9`.

</details>

5. **Q5:** Why does the whole scan cost `O(n)` although the `while` loop can pop many items at once?

<details class="answer">
<summary>Show answer</summary>

Each position is pushed once and popped at most once. The pops add up to at most `n` over the whole scan, so the average cost per position is constant.

</details>

6. **Q6:** For `2 6 3 5`, what is the previous smaller value of each element?

<details class="answer">
<summary>Answer</summary>

None, 2, 2, 3. Before 3 is pushed, 6 is popped because it is not smaller, and 2 lies on top. For 5, the 3 lies on top.

</details>

### Variants and extensions

- **Next smaller, previous greater, previous smaller.** Flip the comparison or the scan direction. All four use the same loop.
- **Both sides at once.** Computing the nearest smaller value on the left and on the right gives, for each element, the stretch where it is the minimum. Summing over those stretches counts or adds up the minima of all subarrays.
- **Circular arrays.** Scan twice round the array to find the next greater in a ring.
- **The window version.** A queue that keeps its values in order (a deque) gives the minimum of a sliding window ([[DS-12]], [[SRC-02]]).
- **Amortised analysis.** The "each item is pushed once and popped once" argument is the standard way to prove a loop in a loop is linear ([[CPX-02]]).
- **Next step.** The full monotonic stack and queue topic goes further with the histogram in a grid and with speeding up dynamic programming ([[DS-12.01]], [[DS-12.02]]).

### What to practise next

- **Drill 1:** by hand, run the next-greater scan on `2 7 4 3 5` and write the stack after each position.
- **Drill 2:** write the three stack functions and the slow versions, and compare them on random arrays with many ties ([[CON-03.07]]).
- **Drill 3:** change the next-greater code to find the next smaller value, and then the previous smaller value, and test all four variants against slow loops.

### Quick recap

- A monotonic stack holds positions still waiting for an answer, with values that never increase from bottom to top.
- For each new value, pop everything smaller than it. Each popped position has found its next greater element.
- Each position is pushed once and popped at most once, so the scan is `O(n)`.
- Price span: pop prices at most today's; the new top is the previous strictly greater day.
- Largest rectangle: when a lower bar pops a bar, the new top is the first lower bar on the left, so the width is known. Add a bar of height 0 at the end.
- Store positions, not values. Decide on ties before choosing `<` or `<=`.
