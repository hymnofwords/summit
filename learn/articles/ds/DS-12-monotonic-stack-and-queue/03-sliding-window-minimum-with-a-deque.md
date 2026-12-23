---
id: DS-12.03
title: "Sliding-window minimum with a deque"
level: L5
hard: false
prereqs: [DS-12.02]
cues: ["sliding-window minimum with a deque"]
---

> [!story]
> A weather monitor must report the lowest temperature in every consecutive block of seven readings. With a small window you can scan all seven values, but if the window length grows to a hundred thousand and the stream has two hundred thousand entries, repeated scans are costly. Adjacent windows share nearly everything. We want to keep only the temperatures that could become the minimum before they expire.

### The picture

> [!picture] A line of candidates with expiry dates
> Each temperature arrives with a time stamp. If a later reading is no higher than an earlier reading, the earlier one cannot win while both remain in the same window, and it will expire first. Remove it from the back of the candidate line. At the front, remove candidates whose time stamp lies outside the current window.
>
> | In the situation | In the method |
> |---|---|
> | time stamp | array index |
> | candidate line | double-ended queue of indices |
> | newer colder reading | dominates warmer or equal older reading |
> | expired reading | index left of the window |

![A deque stores candidate minima in increasing value order and increasing index order; expired candidates leave the front.](img/03.svg)

### The idea in plain words

For a moving fixed-width window, keep indices in a deque. The candidate values are strictly increasing from front to back, so the front is the smallest. When a new value arrives, remove older candidates from the back if their values are at least the new value. When the window advances, remove any expired candidate from the front. Then append the new index.

The removal reasons are different. Back removal discards a dominated candidate that cannot be a future minimum. Front removal discards an index that lies outside the current interval.

### A tiny example by hand

Read values [4,2,2,5,1,3], with window size three.

| Right index i | Value | Deque after expiry and dominance | First full window minimum |
|---:|---:|---|---:|
| 0 | 4 | 0 | - |
| 1 | 2 | 1 | - |
| 2 | 2 | 2 | 2 |
| 3 | 5 | 2,3 | 2 |
| 4 | 1 | 4 | 1 |
| 5 | 3 | 4,5 | 1 |

The results are 2,2,1,1.

> [!pause] Why is the old index one removed when index two also has value two?
> The later equal reading remains within future windows for longer.

Either one gives the same minimum value when both are present, but index two expires later. Keeping only the newer equal candidate preserves the correct value and saves an unnecessary candidate. If the task asks for the earliest index attaining the minimum, this tie policy must change: pop only strictly greater values so the earlier equal index survives until it expires.

### The precise version

For a window of length k>=1, after processing index i the live window is [max(0,i-k+1),i+1). Once i+1>=k it is a full window. Store candidate indices in a deque.

First expire while the front index is at most i-k. Next remove from the back while the candidate value is at least a[i]. Append i. When the first full window forms, append a[front] to the result. Continue for every later index.

{{code: DS-12/mono.hpp region=window}}

The function expects 1<=k<=n. If a caller must handle an invalid k, check it before invoking the routine. A maximum version uses the reversed value comparison, so the deque contains decreasing values and the front is the largest.

{{code: DS-12/mono.hpp region=neighbours}}

The monotonic stack from [[DS-12.01]] removes dominated candidates from one end. The deque adds the ability to remove expired indices from the other end, which is what a sliding window needs.

### Why it works

We maintain two ordered properties. First, the deque contains indices in increasing order because indices arrive from left to right and are appended at the back. Removing from either end preserves this order. Second, the values are strictly increasing from front to back. Before appending a new index, removing all back values at least as large leaves either an empty deque or a last candidate smaller than the new value.

Prove expiry removal. At iteration i the earliest allowed index is i-k+1. Any index at most i-k lies outside the current window. Because stored indices increase from front to back, all expired indices form a prefix of the deque. Removing that prefix leaves only live candidates. Once removed due to expiry, an index will never reenter a future right-moving window.

Prove dominance removal. Suppose an older index j is popped by a newer index i where a[j]>=a[i]. In every current or future window containing both j and i, the value at i is no larger. In any future window containing j, since the right boundary has already reached i and i appears later than j, the contiguous window must also contain i. Thus j cannot be needed as the minimum value of any such window. It may be discarded permanently. If i is later discarded by another newer, no-larger entry, that replacement gives the same argument. This replacement chain ensures every discarded live element has a surviving candidate no larger than it.

Consequently after each update the minimum among all live indices equals the minimum among remaining candidates. Their values increase, so the front is the minimum. The full-window check ensures only intervals of exactly k items are reported.

The proof uses a contiguous interval moving monotonically right and a fixed window length for the implementation. More generally it can support a variable-left-boundary scan if the left boundary never moves backwards. If previously expired indices can become live again, permanent removal would be unsafe and a different data structure is needed.

### What it costs

Each index is appended exactly once. It may be removed either from the front due to expiry, or from the back due to dominance, but cannot be removed twice. Therefore total deque operations are O(n). A particular insertion may remove many candidates, but the total removal count stays linear. The result has n-k+1 values. The deque itself contains at most k live candidates and uses O(k) storage, excluding the input and output.

For n=200,000 and k=100,000, naive scanning of every full window considers about ten billion values. The deque scans the input once and performs at most a linear number of insertions/removals. Actual timing still depends on data representation and the environment.

A balanced multiset data structure can also maintain a minimum while inserting and erasing one element per step. It supports general deletions and keeps all multiplicities, but usually costs O(log k) per update. A deque makes the stronger assumption of right-moving contiguous windows to obtain amortised constant work per advance.

### Example problem E1: Cheapest daily offer in recent history

Daily prices are [9,7,8,3,5,2,6]. Report the minimum for every four-day window.
The four windows are [9,7,8,3], [7,8,3,5], [8,3,5,2], [3,5,2,6]. Their minima are 3,3,2,2.

Trace the first four insertions. Index zero with value nine enters. The seven at index one dominates it. Index two with value eight is appended because it is larger than seven. The three at index three removes both eight and seven. The deque contains only index three, which correctly supplies the first window minimum.

At index four, value five is appended after three. At index five, value two dominates five and three, so index five becomes the only candidate. When index six with value six arrives, it cannot dominate two and stays behind it. The minimum remains two.

For a streaming input that prints minima as soon as each window ends, you need not retain the full array if each deque entry stores both index and value. The deque still needs enough storage for at most k entries. This can be important when the stream is long.

### Example problem E2: Keep two extrema for a sensor threshold

A sensor array may require the largest contiguous window such that maximum minus minimum is at most D. Maintain a minimum deque and maximum deque simultaneously. Extend the right endpoint; expire from the left while the extrema difference exceeds the threshold. With each valid window, update the longest length.

Both deques must remove expired indices using the actual current left boundary. They remove dominated entries using opposite value comparisons. The reason a sliding approach works here is that removing elements cannot increase maximum-minus-minimum. Thus shrinking a violating window can make it valid, and once it is valid, moving its left boundary backwards would only reintroduce elements that were rejected at the current or earlier right endpoint.

Consider readings [4,1,3,6,2] and threshold three. The first block [4,1,3] has min one and max four, difference three. Adding six produces difference five, so remove four then one until [3,6] remains valid with difference three. Adding two produces difference four, so shrink until the window [2] or another valid suffix remains. The maximum valid length observed is three.

This is a variable-width window, so do not use the fixed k function unchanged. Transfer its candidate maintenance rules to the moving boundary. Prove that the boundary never moves backwards and that the validity condition becomes no worse when shrinking.

### Example problem E3: Returning an index rather than a value

Suppose a task wants the earliest occurrence of the minimum in each window. In [2,2,3] with k three, both the first and second entries attain the minimum. Our displayed routine removes equal older candidates, so it would return the second index if modified to output the front index.

To choose the earliest, keep equal old minima by popping only values strictly greater than the new one. The deque values become nondecreasing rather than strictly increasing. Front expiry still removes entries before the current boundary. As a result the earliest surviving equal minimum is at the front.

The value-only routine and earliest-index routine are both correct for their respective contracts. A duplicate-heavy test such as [2,2,2] is necessary to distinguish them.

### Where the picture breaks

The candidate line hides all readings that are no longer useful for minima. It cannot recover arbitrary individual readings or support a window moving backwards. The dominance proof uses the later reading's longer remaining lifetime, which depends on the right-moving contiguous window.

### Mistakes and misconceptions

> [!watch] Removing old indices too late
> Take `1 5 6 7` with width 3. At `i = 3` the window is `5 6 7`. If you read the front before removing index 0, you report 1. Remove everything `<= i - k` first, then read.

> [!watch] Removing old indices at the back
> The oldest index is always at the front, because indices are added at the back. If you pop the back for age, you throw away the newest value, and the expired one keeps answering.

> [!watch] Removing larger values at the front
> A new small value beats those that came just before it, and they stand at the **back**. If you pop from the front instead, you lose the current minimum. In `4 2 2` it would be the 2 that still counts.

> [!watch] Storing only the values
> With `2 2 5` and width 2 the first 2 leaves the window. If the deque holds only values, you cannot tell whether the front 2 is the one that left or the one that is still inside. Store indices.

> [!watch] Reporting before the window is full
> With `k = 3` the first full window ends at `i = 2`. If you print at every step, you get `n` numbers instead of `n - k + 1`. Print only from `i >= k - 1` on.

> [!watch] Removing equal values although the first index is wanted
> The window `2 2`: with `>=` the older 2 is removed when the newer one comes. The minimum is right, but its index is 1 and not 0. If the earliest index is asked, remove only values that are **strictly** larger.

> [!watch] Using `i - k` when the left end moves on its own
> In a two-pointer method the left end jumps by different amounts. The rule "remove `i - k`" then removes too much or too little. Remove while `front < left`, with the real left end.

### Check yourself

Which deque end gives the minimum?

<details class="answer">
<summary>Value order</summary>

The front. From there the values only rise towards the back.

</details>

Why can an older larger value be removed permanently?

<details class="answer">
<summary>Later smaller dominates</summary>

Every later live window containing the older index also contains the newer one.

</details>

How many full windows have length k in n items?

<details class="answer">
<summary>Count ending positions</summary>

`n - k + 1`: the first window ends at index `k - 1`, the last at `n - 1`.

</details>

When i=5,k=3, which indices are expired?

<details class="answer">
<summary>Compute left boundary</summary>

All indices up to 2. The window of length 3 ending at 5 contains 3, 4 and 5, so everything `<= i − k` has expired.

</details>

What is the total pop count?

<details class="answer">
<summary>At most once per index</summary>

At most `n`. Each index enters once, and leaves at the front or at the back.

</details>

How to get a maximum deque?

<details class="answer">
<summary>Reverse the value rule</summary>

Remove values at the back that are smaller than or equal to the new one. The values in the deque then fall from front to back, and the largest stands in front.

</details>

### Change one thing

Change the sample's window size from three to two. The full minima become 2,2,2,1,1. The same algorithm changes only expiry and the full-window condition.

### Variants and extensions

Monotonic deques also optimise dynamic programmes when the best predecessor lies in a moving index interval. See [[DS-12.05]] for the recurrence-based argument.

### Verified program outputs

These are real outputs of the finished program. Cover the last column and try a row yourself.

{{trace: DS-12/03.trace.md}}

### Quick recap

Store ordered candidate indices in a deque. Expire old indices from the front and discard dominated candidates from the back. Return the front value for each complete window in linear total time.
