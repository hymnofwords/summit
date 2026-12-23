---
id: DS-12.05
title: "DP sped up by a monotonic queue"
level: L5
hard: false
prereqs: [DS-12.04]
cues: ["DP sped up by a monotonic queue"]
---

> [!story]
> A courier follows a row of checkpoints. They start at checkpoint zero and must finish at the last checkpoint. Each visited checkpoint adds its score; a jump may move forward between one and k positions. The goal is to maximise the total score. Dynamic programming can inspect every possible previous checkpoint, but when both n and k are large this takes O(nk) time. The preceding scores are exactly a moving maximum window, so a monotonic deque can eliminate that inner scan.

### The picture

> [!picture] A shortlist of launch points
> At each checkpoint you are allowed to jump from the preceding k checkpoints. Keep only the launch points that could offer the best accumulated score before they fall outside the permitted distance. A newer point with a higher or equal score will stay available longer and is at least as good for every future jump that can use the older one.
>
> | In the situation | In the method |
> |---|---|
> | launch point | previous DP state index |
> | accumulated score | dp[j] |
> | maximum jump length | window width k |
> | best available launch | front of decreasing deque |

![For current index i, the legal previous states are the preceding k indices; the deque front stores their maximum DP value.](img/05.svg)

### The idea in plain words

Write the ordinary dynamic-programming recurrence first. If it needs the best previously computed state among indices in a sliding interval, maintain that minimum or maximum with a monotonic deque. Compute the current state from the best legal predecessor, then insert it for later states.

The optimisation works only when a predecessor's comparison value is independent of the destination inside the allowed window. If a transition cost changes with both endpoints in a way that reverses candidate order, the simple dominance rule cannot be used.

### A tiny example by hand

Let checkpoint scores be [4,-2,5,-8,3,1] and maximum jump length k=2. Define dp[i] as the maximum score of a valid route starting at zero and ending exactly at i, including a[i]. The base is dp[0]=4. For i>0, use

dp[i] = a[i] + max of dp[j] over max(0,i-k)<=j<i.

| i | a[i] | Legal predecessor indices | Best previous score | dp[i] |
|---:|---:|---|---:|---:|
| 0 | 4 | base | - | 4 |
| 1 | -2 | 0 | 4 | 2 |
| 2 | 5 | 0,1 | 4 | 9 |
| 3 | -8 | 1,2 | 9 | 1 |
| 4 | 3 | 2,3 | 9 | 12 |
| 5 | 1 | 3,4 | 12 | 13 |

A valid optimal route visits indices 0,2,4,5, with scores 4+5+3+1=13.

> [!pause] Why does dp[3]=1 rather than zero?
> The state requires a route from index zero to index three. A negative checkpoint may be mandatory to end there.

We cannot restart the route freely or replace unfavourable scores by zero. The base state and predecessor interval describe the actual route constraint.

### The precise version

Maintain a deque of computed state indices with decreasing DP values. Start by computing dp[0] and appending index zero. For each next i, remove from the front indices less than i-k. The front now contains the best valid predecessor. Set dp[i]=a[i]+dp[front].

Then remove from the back any state whose DP value is less than or equal to dp[i]. Append index i. Return dp[n-1] after processing all states.

{{code: DS-12/mono.hpp region=dp}}

The example requires n>=1 and k>=1. Every checkpoint is reachable because a jump of one is always permitted. For i>0 the deque is therefore nonempty after expiry: at least index i-1 was added and has not expired. It might have removed older states, but was never itself dominated by any state with a future index before processing i. Hence accessing q.front() is valid under this contract.

If a problem has blocked positions or additional restrictions, some states may be unreachable. In that case handle an empty deque explicitly and insert only reachable states. Choose a sentinel safely if storing unreachable values, and avoid arithmetic on a sentinel that could overflow.

{{code: DS-12/mono.hpp region=window}}

The fixed-window minimum routine is the same pattern of expiry and dominance, but it operates on given input values. The DP version uses dynamically computed values. Processing order matters because the current state must not be inserted before finding its predecessor; doing so would allow a zero-length jump or an undefined self-reference.

### Why it works

First prove the recurrence. Any valid route ending at i>0 has some previous visited checkpoint j. Its jump must be between one and k, so j lies in [max(0,i-k),i). Removing the final checkpoint from the route gives a legal route ending at j. Its score is at most dp[j]. Therefore every route ending at i has score at most a[i] plus the maximum dp over legal predecessors.

Conversely, take a legal predecessor j that achieves the maximum. There exists an optimal route ending at j by the definition of dp[j]. Append checkpoint i. The jump is permitted, and the new route has score dp[j]+a[i], achieving the upper bound. This establishes the recurrence. Since all transitions come from earlier indices, computing states in increasing index order fills every predecessor before it is needed.

Now prove that the deque maintains the correct maximum. Candidate indices are in increasing order and have strictly decreasing DP values from front to back. Before computing i, remove indices smaller than i-k. They can no longer be legal predecessors at any later checkpoint because the left boundary keeps increasing.

When a new state t is inserted, any older candidate j with dp[j]<=dp[t] can be removed. For a later checkpoint i>t, if j is a legal predecessor, then t is also legal: it is more recent, remains strictly earlier than i, and its jump distance is smaller. The transition adds the same destination value a[i] to either predecessor's score. Since dp[t]>=dp[j], choosing t gives at least as good a result. Thus j can never be required as the best scoring predecessor again.

The remaining deque is ordered decreasingly by DP value, so its front gives the maximum among undominated legal states. Every discarded live state has a later replacement with at least as high a value. Therefore the front equals the maximum needed by the recurrence. Computing dp[i] with this value is correct. Inserting it restores the order and dominance invariants for the next iteration.

By induction on i, the optimised DP uses exactly the same recurrence value as the O(nk) direct computation. It returns the correct best score at the last checkpoint.

### What it costs

The direct recurrence tests up to k predecessors for each of n states, taking O(nk) time and O(n) storage. With the deque, each state is appended once and removed at most once. The total transition-maintenance work is O(n). The dp array uses O(n) storage; the live deque has at most k+1 indices during insertion and at most k relevant predecessor candidates before the next computation.

If the output only needs the score at the end, the deque could store pairs of index and dp value so the full dp array is unnecessary. If reconstructing the route, store the chosen predecessor for each state. At computation time, the deque front is the index of one optimal predecessor; record it before popping any candidates during insertion. Then follow those recorded indices backwards from n-1 to zero. They strictly decrease, so reconstruction terminates.

With n=200,000 and score magnitudes at most one billion, the absolute value of any route score is at most 2*10^14 because it visits at most n checkpoints. Use signed 64-bit states. If some states are represented by negative infinity, avoid adding a[i] to an unreachable sentinel. In the fully reachable example this special-case arithmetic is unnecessary.

### Example problem E1: Minimum energy with limited step length

Suppose every checkpoint instead has a nonnegative energy cost and the courier wants to minimise total cost. The recurrence becomes dp[i]=cost[i]+min of dp[j] over the same legal predecessor range. Reverse the deque's comparison to keep increasing DP values. Expire old indices with the same condition.

For costs [4,6,2,8,1] and k=2, the states are dp[0]=4; dp[1]=10; dp[2]=6; dp[3]=14 because its predecessors have costs ten and six; dp[4]=7 because predecessors have costs six and fourteen. The best route visits 0,2,4 for cost seven.

The dominance argument also reverses. A newer state with a smaller or equal total cost is at least as good for every future checkpoint where the older state remains legal. Therefore discard older larger values. Nothing in the method depends on choosing maximum specifically.

### Example problem E2: Subarray sums with length bounds

Find the maximum sum of a contiguous subarray whose length is between L and R inclusive. Let p[i] be the prefix sum of the first i values. A subarray ending at boundary i and starting at boundary j has length i-j and sum p[i]-p[j]. Valid starts lie in [i-R,i-L], clipped to nonnegative boundaries.

For every end i>=L, insert start boundary i-L when it becomes eligible. Remove start indices less than i-R. Keep a deque of increasing prefix sums, popping older candidates whose prefix sums are at least the new one. The smallest valid prefix at the front maximises p[i]-p[j]. Examine all eligible end boundaries.

For array [3,-5,4,2,-1], L=2,R=3, prefix values are [0,3,-2,2,4,3]. At end i=4, eligible starts are one and two. Their prefix sums are three and -2. Choose j=2 to obtain p[4]-p[2]=4-(-2)=6. The subarray [4,2] has sum six. Checking earlier and later end boundaries gives six as the maximum.

The same monotonic principle applies although this example is phrased as prefix-sum optimisation rather than a DP transition. Candidate value p[j] is fixed, and the validity interval moves right. The destination-specific term p[i] is common to all candidate starts, so minimising p[j] is the correct comparison.

### Example problem E3: A transition that needs something more

Suppose jump cost depends quadratically on its length, giving dp[i] = max of dp[j]-(i-j)^2 over legal j, plus a[i]. Two predecessor scores are no longer comparable solely by dp[j]. An older state with a larger dp value might be worse for a nearby destination but better for a different destination. The distance-dependent term can alter their ordering.

Expand the square: dp[j]-(i-j)^2 = -i^2 + 2ij + dp[j]-j^2. Now each predecessor j defines a line as a function of destination i, with slope 2j and intercept dp[j]-j^2. Maximising over lines suggests a convex hull trick or another line-query structure, with additional care for expiration of candidates. Those methods appear in [[DP-08]] (later idea). A plain deque ordered by dp alone would discard candidates without a valid dominance proof.

This is the key boundary of monotonic-queue optimisation. Derive the exact candidate value that can be compared independently of the destination. If that comparison cannot be made consistently, look for a different structure rather than forcing the deque.

### Where the picture breaks

The shortlist assumes the value ordering of two candidates stays the same for every destination where both are legal. If a destination-specific transition weight depends on the predecessor index, a newer state with a better raw DP score might be worse after adding that cost. The dominance rule must compare the actual transition values.

### Mistakes and misconceptions

> [!watch] Inserting the current state before asking
> `dp[1]` is still 0 when you push index 1. For the scores `-5 -3` the route from the start gives -8. But the query sees the 0 of index 1 itself and computes -3. First ask, then compute, then insert.

> [!watch] Throwing out a candidate too early
> With `k = 3` you may jump from 2 to 5. If indices `<= i − k` are removed, 2 is missing at `i = 5`, and the costs become too large. Remove only what is **smaller** than `i − k`.

> [!watch] A deque for the minimum in a maximum task
> For `4 -2 5` and `k = 2` the best predecessor of index 2 has the value 4, so `dp[2] = 9`. A deque that keeps the smallest value in front offers 2, and you get 7. For a maximum the values must **fall** from front to back.

> [!watch] Starting again at 0 without permission
> For the scores `-5 3` the route must begin at the first checkpoint, so the result is -2. The idea "a negative beginning is thrown away" comes from the largest block sum, and gives 3. Here every route starts at index 0.

> [!watch] Reading the front of an empty deque
> If some checkpoints are blocked, there may be no legal predecessor within `k`. The deque is empty, and `front()` reads old data. Then `dp[i]` is "unreachable", and it must not be inserted either.

> [!watch] Scores in `int`
> 100,000 checkpoints of 10^9 add up to 10^14. The first sums look right, then the sign flips, and the maximum chooses wrongly from there on. Use `long long` for `dp`.

> [!watch] Dropping states when the cost depends on the goal
> The deque removes an older state if a newer one is at least as good. If a jump costs `(i - j)²`, the newer one is better now, but which one is better may change with `i`. The rule needs a cost in which `j` and `i` can be separated.

### Check yourself

What does dp[i] represent?

<details class="answer">
<summary>Ending condition</summary>

The best sum of an allowed route that starts at 0 and ends exactly at `i`. The value of field `i` is already in it.

</details>

What is the legal predecessor interval?

<details class="answer">
<summary>Jump bound</summary>

From `max(0, i − k)` to `i − 1`. A jump is at least 1 and at most `k` fields long, and there is nothing before field 0.

</details>

Why can a newer higher DP state dominate an older one?

<details class="answer">
<summary>Same transition contribution</summary>

It stays in the window longer and is at least as good. Whatever goal the older one could still serve, the newer one can serve equally well or better.

</details>

What is the optimised total time?

<details class="answer">
<summary>Each state enters and leaves once</summary>

`O(n)`: each index is pushed once and popped at most once.

</details>

How do you reconstruct one route?

<details class="answer">
<summary>Record predecessor</summary>

Save the front index used at each state and follow those indices backwards.

</details>

Can a plain deque optimise every recurrence over a moving interval?

<details class="answer">
<summary>Check candidate order</summary>

No. It needs that the comparison of two candidates does not depend on the goal. With a cost such as `(i − j)²` the better one can change with `i`; then you need lines or divide and conquer.

</details>

### Change one thing

Change the sample's maximum jump length from two to one. The only legal route visits every checkpoint in order, so its score is 4-2+5-8+3+1=3. The deque always contains the single immediate predecessor at computation time.

### Variants and extensions

Monotonic-queue DP works for many min/max recurrences over monotone predecessor intervals. A similar argument can apply after algebraically rewriting a transition into a destination term plus a predecessor term. If that separation fails, study other DP optimisations rather than assuming a deque suffices.

### Verified program outputs

These are real outputs of the finished program. Cover the last column and try a row yourself.

{{trace: DS-12/05.trace.md}}

### Quick recap

Write and prove the transition first. Expire predecessors outside the legal interval, maintain a monotone deque of independently comparable scores, query before insertion, and use the front to evaluate each state in linear total time.
