---
id: DS-12.01
title: "Next greater or smaller element"
level: L5
hard: false
prereqs: [GR-03]
cues: ["next greater or smaller element"]
---

> [!story]
> A mountain survey records elevations along a trail. At every position a climber wants to know the nearest earlier point whose elevation is strictly lower. One method walks backwards from every point until finding a lower height. On a descending trail, each point may look through an entire prefix without finding anything. The total number of inspections can grow quadratically. A monotonic stack keeps only the earlier points that can still be useful.

### The picture

> [!picture] A row of people queuing by height
> A new person arrives. Older people who are at least as tall as the new arrival cannot be useful as the nearest shorter person for the new arrival. For any future person who is taller than one of those older people, the new arrival is no taller and is closer. Those older people can leave the record for good.
>
> | In the situation | In the method |
> |---|---|
> | people's heights | array values |
> | record of useful earlier people | stack of candidate indices |
> | removing an older taller person | pop a dominated index |
> | nearest surviving shorter person | top of stack |

![For previous strictly smaller queries, remove candidates at least as high as the new value, then read the nearest surviving index.](img/01.svg)

### The idea in plain words

A monotonic stack stores candidates in an order where their values increase or decrease. Processing a new value may make several older candidates irrelevant. Pop those that cannot answer the current query or any future query under the specified comparison. The stack top then supplies the nearest valid candidate, if one exists.

The important word is nearest. An older value might be smaller than the current value but farther from the target than a newer valid candidate. Store indices, not only values, so you can identify positions and later distances.

### A tiny example by hand

Consider heights [2,5,3,3,1,4]. Find the nearest previous strictly smaller element for each index.

| Index | Value | Removed indices | Answer index | Stack indices after push |
|---:|---:|---|---:|---|
| 0 | 2 | none | -1 | 0 |
| 1 | 5 | none | 0 | 0,1 |
| 2 | 3 | 1 | 0 | 0,2 |
| 3 | 3 | 2 | 0 | 0,3 |
| 4 | 1 | 3,0 | -1 | 4 |
| 5 | 4 | none | 4 | 4,5 |

> [!pause] Why must we remove the first three when processing the second three?
> The query asks for strictly smaller, not smaller or equal.

The older three is not a valid answer. It is also dominated for future searches: the newer three has the same value and is closer to every future position. Removing the older copy therefore preserves the intended nearest-strictly-smaller results.

### The precise version

Process indices in increasing order. Maintain a vector of earlier candidate indices with strictly increasing corresponding values. For current index i, while the stack is nonempty and a[top]>=a[i], pop top. If it is nonempty afterwards, the top is the nearest earlier index with strictly smaller value. Otherwise the answer is -1. Push i to become a candidate for future positions.

{{code: DS-12/mono.hpp region=neighbours}}

The same region demonstrates the next strictly greater query. Process indices from right to left, keeping candidate values strictly decreasing from the bottom of the stack to the top. While the top value is less than or equal to the current value, remove it. The surviving top is the nearest index to the right with strictly greater value, or -1.

Here are the four strict-neighbour choices.

| Request | Scan direction | Pop while |
|---|---|---|
| previous smaller | left to right | top >= current |
| previous greater | left to right | top <= current |
| next smaller | right to left | top >= current |
| next greater | right to left | top <= current |

For non-strict smaller-or-equal or greater-or-equal, change the pop condition so equal values can remain as valid answers. Do not choose a comparison merely to make the stack strictly ordered. It must match the problem's required inequality and tie handling.

### Why it works

We prove the previous strictly smaller method. Suppose an older index j is popped when processing a later index i, where a[j]>=a[i]. For the current query at i, j is not strictly smaller, so it cannot be the answer. For any future position t>i, there are two possibilities.

If a[j] is not strictly smaller than a[t], then j is not a valid candidate at t. If a[j]<a[t], then a[i]<=a[j]<a[t], so i is also a valid strictly smaller candidate. Because i is later than j and still before t, it is closer to t. Thus j can never be the nearest strictly smaller candidate for any future position. It is safe to discard permanently.

The stack maintains indices in increasing order because we append the current index and only remove from the top. Their values are strictly increasing because before appending a[i], we remove every top value at least as large as it. After the removal loop, every remaining stack value is smaller than a[i]. The top has the largest index among them and is therefore the closest surviving valid candidate.

Could a valid earlier index absent from the stack be closer than the top? Such an index was previously popped because a newer index no larger than it made it irrelevant. If the newer index was also popped later, follow the chain of newer replacements. Each replacement has a value no greater and a larger index. For the current position, a valid discarded candidate therefore has another valid later representative until reaching a surviving candidate. Hence no discarded index can beat the current stack top. This completes the nearest-neighbour proof.

The right-to-left next-greater argument mirrors this one. A popped later index whose value is too small is dominated by the current index, which will be closer to any future position in the right-to-left traversal. The comparison is reversed to match the greater-than requirement.

### What it costs

Every index is pushed exactly once. Every index can be popped at most once, because after popping it never returns. The while loop may remove many elements on one iteration, but the total pop count over the complete traversal is at most n. Thus the full algorithm takes O(n) time. The stack can grow to n indices, requiring O(n) storage. The output vector also has n positions.

This is an amortised bound. It does not say every individual iteration has constant worst-case work. If the values increase for a long run and then drop below all previous values, a single insertion removes almost the entire stack. But those entries were each inserted earlier, so the total number of pushes and pops is still bounded by two n. The whole sequence has linear work.

For n=200,000, a backwards scan could inspect n(n-1)/2 earlier positions on a descending or suitably arranged input. The monotonic stack uses at most O(n) pushes and pops even for that input. This is why the structure is especially effective for nearest-neighbour questions.

### Tested input and output driver

{{code: DS-12/task01.cpp}}

### Example problem E1: Next greater temperature

Temperature readings are [18,21,19,23,23,20]. For each day, find the next day with strictly higher temperature. Scanning right to left gives:

| Day | Reading | Next greater day index |
|---:|---:|---:|
| 5 | 20 | -1 |
| 4 | 23 | -1 |
| 3 | 23 | -1 |
| 2 | 19 | 3 |
| 1 | 21 | 3 |
| 0 | 18 | 1 |

On day three, the later reading 23 is equal rather than strictly greater, so it is removed from the stack. On day two, the nearest later greater reading is day three, not the possibly equal day four. The strict comparison and scan direction both matter.

If the statement asks for the number of days until a warmer one, return answer[i]-i when a valid index exists, and the specified sentinel otherwise. Do not subtract i from -1 and treat that as a real waiting time.

### Example problem E2: Span left while prices are at most today's

A price chart has values [5,3,3,7,6]. For each index, count consecutive days ending at that day for which the price was at most the current day's price. This is the distance back to the nearest previous strictly greater value. If that index is j, the span is i-j; if none exists, the span is i+1.

Use a monotonic stack for previous greater. At the two equal prices three, equality belongs inside the span, so the older equal value must be popped. The spans are [1,1,2,4,1]. At price seven, all earlier prices are below it, giving span four. At the final price six, the previous seven is a blocker, so the span is one.

This illustrates how nearest-neighbour indices become range boundaries. The wording "at most" determines which values may be included in the span. The blocker must be strictly greater. Confusing the inequality would produce the wrong answer for duplicate prices.

### Example problem E3: Prepare boundaries for rectangles

Suppose heights are [2,1,5,6,2,3]. For every bar, find how far a rectangle of that bar's height can extend left and right without meeting a shorter bar. The desired blockers are nearest strictly smaller heights. Run one monotonic stack from the left and one from the right to find these boundaries. The width of the allowed span is right-left-1, where missing blockers are represented by virtual boundaries -1 and n.

For the bar of height five at index two, the previous strictly smaller is index one with height one, and the next strictly smaller is index four with height two. It can cover indices two and three, width two, area ten. The full largest-rectangle method appears in [[DS-12.02]].

The nearest-neighbour proof gives the boundary computation. The area proof additionally needs to show that examining each potential limiting height covers every possible rectangle. This is an example of how a data structure can solve one component of a larger argument.

### Where the picture breaks

A queue of people may allow some people to pass or change height. Here the input is fixed, and the newer index remains closer to every future query in the chosen scan direction. With arbitrary updates or queries in unrelated order, a discarded candidate might become relevant again. The monotonic stack relies on the one-way scan and the stated dominance condition.

### Mistakes and misconceptions

> [!watch] Storing values instead of indices
> For `[2, 5, 3, 3, 1, 4]` the answer at index 3 is "index 0". If the stack holds only the value 2, you know what is smaller, but not where, and with equal values you cannot tell which one. Store the index, and read the value from the array.

> [!watch] Popping only larger values when you look for strictly smaller
> At index 3 the current value is 3, and the top is the other 3 at index 2. With `while (h[top] > x)` it stays, and you report index 2, although 3 is not smaller than 3. Pop while `h[top] >= x`; the answer is index 0.

> [!watch] Going in the wrong direction
> From left to right with "what lies on the stack" you get the **previous** larger element. The task asks for the next one. Either go from right to left, or keep the open indices on the stack and answer them when a larger value arrives.

> [!watch] Reading the top of an empty stack
> At index 4 the value 1 removes everything. Nothing smaller stands to its left, and `st.top()` on an empty stack crashes or returns old data. Test `st.empty()`, and write -1.

> [!watch] Calling every step constant
> For `1 2 3 4 5 0` the last step pops five entries. A single step can cost `n`. The promise is about the sum: each index is pushed once and popped at most once, so all steps together cost at most `2n`.

> [!watch] Looking at the top without popping
> At index 2 the value is 3 and the top is 5. If you only look, you say "5 is not smaller, so there is none". The 2 below it is the answer. Remove 5: whoever comes later finds 3 closer and smaller.

> [!watch] Using -1 as a place in the array
> The answer -1 means "nobody". In a width such as `i - left - 1` it works well, because the border stands just before the array. But `h[-1]` is foreign memory. Test for -1 before you read a value.

### Check yourself

Nearest previous smaller for current 3 after 2,5?

<details class="answer">
<summary>Remove taller five</summary>

The index of the 2. The 5 is popped, since it is not smaller than 3.

</details>

What condition makes a popped previous-smaller candidate permanently irrelevant?

<details class="answer">
<summary>Newer no larger value</summary>

If the old value is >= the new value, any future valid query for the old one can use the newer, closer one.

</details>

How do we handle equals for previous smaller-or-equal?

<details class="answer">
<summary>Allow equality</summary>

Pop only values strictly greater than the current value.

</details>

Maximum total number of pops?

<details class="answer">
<summary>Each entry leaves once</summary>

At most `n`, since each index is pushed only once and cannot be popped more often than that.

</details>

Why store indices?

<details class="answer">
<summary>Position information</summary>

From an index you get the value, but not the other way round. Distances and widths need positions, and with equal values only the index says which one is meant.

</details>

How to compute next strictly smaller with the table?

<details class="answer">
<summary>Scan from the other side</summary>

Go from right to left and remove from the stack all values that are larger or equal. What is then on top is the nearest strictly smaller one on the right.

</details>

### Change one thing

Change the duplicate three in the sample [2,5,3,3,1,4] to a query for previous smaller-or-equal. The answer for the second three becomes index two, so equal values stay on the stack under the modified comparison.

### Variants and extensions

Some algorithms scan left to right while storing unresolved indices whose next greater value has not yet arrived. A new larger value resolves the popped indices, assigning their answers as it removes them. Derive the invariant for that direction before changing the code.

### Verified program outputs

These are real outputs of the finished program. Cover the last column and try a row yourself.

{{trace: DS-12/01.trace.md}}

### Quick recap

A monotonic stack discards permanently dominated candidates. Direction chooses previous or next, and the comparison chooses smaller/greater and strictness. Each index enters the stack once and leaves at most once.
