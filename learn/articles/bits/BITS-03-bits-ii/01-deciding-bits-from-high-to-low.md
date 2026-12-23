---
id: BITS-03.01
title: "Deciding bits from high to low"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["deciding bits from high to low"]
---

> [!story]
> A systems engineer must assign k servers to a job. Each server supports a subset of features represented by a binary mask. The job benefits from features supported by every chosen server. A feature with a higher bit position is given more importance than all lower bits combined. Maximise the numeric value of the AND of the chosen masks. Enumerating every group of k servers can be enormous. We can construct the best mask one bit at a time.

### The picture

> [!picture] Building a key from left to right
> Imagine a key with slots for expensive permissions. The leftmost slot represents a permission worth more than all later permissions together. Try adding that permission. Keep it only if at least k servers can still provide all requested permissions. Then consider the next permission.
>
> | In the situation | In the method |
> |---|---|
> | permission slot | bit position |
> | permissions already required | candidate mask |
> | server accepting all permissions | (server & mask) equals mask |
> | having enough servers | feasibility predicate |

![At each bit, test whether at least k input masks contain every currently requested bit.](img/01.svg)

### The idea in plain words

Binary numbers are ordered primarily by their highest differing bit. For fixed-width nonnegative values, a one at position b outweighs every lower bit combined. Start with the highest position. Try turning it on while preserving the bits already chosen. If the candidate can still be achieved, keep it. Otherwise leave it zero. Continue downward.

The hard part is the feasibility test. It must answer whether a full legal solution exists that contains the requested bits. Checking a tempting local choice without considering all already required bits is insufficient.

### A tiny example by hand

Four servers have masks 13,11,10,7, represented in four bits.

| Server | Mask |
|---|---|
| A | 1101 |
| B | 1011 |
| C | 1010 |
| D | 0111 |

Choose k=2.

| Bit | Trial mask | Servers containing every requested feature | Decision |
|---|---|---|---|
| 3 | 1000 | A,B,C | Keep |
| 2 | 1100 | A | Reject |
| 1 | 1010 | B,C | Keep |
| 0 | 1011 | B | Reject |

> [!pause] Which two servers achieve the resulting mask?
> Look at the final accepted mask and count the common features.

B and C have AND equal to 1010, decimal ten. Could we choose A and D to gain the lower bits? Their AND is 0101, decimal five. Even if all three lower bits were one, dropping bit three would allow a value of at most seven. The high bit dominates.

### The precise version

Use an unsigned mask with a known width W. Maintain a variable answer, initially zero. For b from W-1 down to zero, create trial=answer OR (one shifted by b). Scan the input masks. A server x contains every requested bit exactly when (x AND trial)==trial.

If at least k masks satisfy the condition, update answer to trial. Otherwise leave it unchanged. At the end return answer.

{{code: BITS-03/bits.hpp region=greedy}}

The function assumes 1<=k<=n, 1<=width<=64 and every input mask lies within the declared width. Use an unsigned 64-bit one before shifting, so setting bit 63 is well-defined. A larger bit position would exceed the width of the word. Parenthesise bitwise comparisons, because the precedence of equality and bitwise operators can otherwise produce an unintended expression.

If the question also wants the selected servers, scan again and collect any k masks containing answer. We will prove below that this group's AND is exactly answer for the unconstrained problem, so there is no need to search for a particular group among the feasible servers.

### Why it works

For any two different nonnegative W-bit numbers, consider their highest differing bit b. Their higher bits agree. If one has a one at b and the other has zero, the difference from position b is at least 2^b before considering lower positions. The total possible contribution of lower positions is 1+2+...+2^(b-1)=2^b-1. Therefore the number with the one at b is larger, irrespective of its lower bits.

Define a mask M to be feasible if at least k of the input values contain every one in M. This is equivalent to the existence of k masks whose AND contains M. The forward direction follows by choosing any k of the matching values. The reverse direction follows because every mask in the chosen group must contain all bits shared by that group's AND.

At the start, mask zero is feasible. Consider processing a bit b after all higher decisions have been made. If the trial mask is feasible, there exists a legal selection whose AND includes the previously accepted bits and the new bit. Any solution with the same higher bits but zero at b is numerically smaller, no matter what lower bits it has. Hence setting the bit is optimal among solutions consistent with the already chosen higher values.

If the trial is infeasible, no selection can have every already accepted bit together with b. Dropping a higher accepted bit in order to get b would produce a strictly smaller number. Thus every optimal selection consistent with the higher decisions must have zero at b.

There is a subtle point: the feasibility test only asks for required one bits. It does not demand that previously rejected bits remain zero. But a rejected bit was rejected precisely because adding it to the previously required ones was infeasible. Adding further required bits can only make feasibility more restrictive. Any selection satisfying the final answer cannot unexpectedly contain an earlier rejected bit in its AND, because that would contradict the earlier infeasibility result.

Proceeding from high to low therefore fixes the lexicographically maximal feasible binary prefix. At the end answer is feasible. Every unaccepted bit is impossible together with its higher accepted ones, so an optimal AND equals answer. Any k matching input masks produce an AND containing answer; if it had an additional bit, that would contradict the maximality of answer. Their AND is exactly the required optimum.

### What it costs

There are W bit positions. For each, scan n masks and perform one containment comparison. The time is O(nW), with constant extra storage excluding the input. For 30-bit masks and n=200,000, this is six million containment comparisons. It is far smaller than considering every group of k masks.

W is the width of the useful value domain. If all input values are less than 2^20, higher positions are necessarily zero and can be skipped. In fixed C++ word sizes, one mask operation has constant cost. When masks have thousands of bits, a containment test must compare multiple machine words, changing the total work.

Do not blindly substitute an arbitrary feasibility function. A task might restrict which servers can be chosen together, impose a budget, or require a particular count by category. Then the test must solve those restrictions too. The bit-by-bit argument remains valid only when the predicate genuinely certifies existence of a legal solution.

### Tested input and output driver

{{code: BITS-03/task01.cpp}}

### Example problem E1: Maximise features under a budget

Suppose server A with mask 12 costs five units, B with mask 10 costs three units, C with mask 14 costs four units, and D with mask 6 costs one unit. We need exactly two servers costing at most seven units. The unrestricted greedy algorithm would first check counts. However, having two matching servers is insufficient if their costs are too high.

Modify feasibility: collect costs of servers that contain the trial mask. If there are fewer than two, reject. Otherwise add the two cheapest eligible costs, and accept when their sum is at most seven. This predicate is exact when costs are additive and there are no other restrictions.

Try bit three: servers A,B,C contain it, and costs three and four fit. Next try mask 1100: A and C cost nine, so reject. Try mask 1010: B and C cost seven, accept. Try mask 1011: neither server contains the lowest bit. Reject. The best answer is 10, achieved by B and C.

For k servers, maintaining a heap of the k cheapest eligible costs gives a feasibility cost of O(n log(k+1)). In some problems sorting servers once by cost allows you to scan eligible servers in sorted order, choosing the first k. Then each feasibility test costs O(n) after sorting.

### Example problem E2: Construct the least mask

A different task asks for the smallest nonnegative number x such that an available predicate P(x) holds, and suppose P is monotone in numeric x. For example x is a capacity sufficient to finish a fixed list of jobs. In this case you can binary search on x. A high-to-low bit construction of the largest number with P false is also possible. At a trial mask, maintain an invariant that the current prefix can still be extended to an infeasible capacity, then use the predicate to decide whether setting the current bit keeps it infeasible.

Do not confuse this numeric monotonicity with the containment monotonicity of the server example. P(M) for common permissions is downward-closed under clearing bits, but is not necessarily monotone in numeric order. With a single server of mask 10, mask 10 is feasible while numeric mask nine is infeasible. Mask eight is feasible while seven is not. A standard binary search over mask values cannot rely on a monotone true/false sequence.

This distinction is often the clue that high-to-low bit greedy is needed. The objective is numeric, but the feasibility condition is defined by inclusion of features. The greedy construction respects the numeric objective without assuming a stronger, unsupported monotonicity.

### Example problem E3: Minimising the maximum XOR distance

Given a set of nonnegative masks, choose x that minimises the maximum of x XOR a_i. High-to-low reasoning is still useful, but the simple AND predicate does not apply. At a bit where the input values contain both zero and one among candidates that currently determine the worst distance, either choice for x forces some candidate's XOR to have that bit set. The lower bits of those candidates then matter. This leads to a recursive split of the candidate set by bit. At positions where all relevant values agree, matching that bit can avoid an unnecessary high-bit contribution.

The lesson is about deriving a valid predicate or recurrence for the actual problem. Greedy numeric significance provides a powerful ordering argument. It does not supply a complete algorithm for every bitwise objective automatically.

### Where the picture breaks

Real permissions might interact in ways that make their utility nonlinear. Here the objective is exactly the numeric mask, so a higher bit outweighs all lower bits. If the problem assigns arbitrary feature values or asks for the number of supported bits, the high-to-low proof does not follow.

### Mistakes and misconceptions

> [!watch] Counting each bit independently
> Servers 110 and 101 and 011 have each bit on twice. No two share every bit. Check the complete trial mask.

> [!watch] Shifting a signed 1 to the top
> `1 << 31` does not fit in a signed `int` and usually becomes -2147483648. The trial mask is then negative, and "larger is better" fails. Use `1u << b`, or `1ULL << b` for 64 bits.

> [!watch] Writing `&&` in place of `&`
> For the server 1101 and the trial 1010 the bitwise AND gives 1000, which is not the trial, so the server fails. `&&` asks only "are both different from 0?" and says yes. The test is `(a & trial) == trial`, with the brackets.

> [!watch] Accepting a mask that a single server has
> In the example `1100` is contained in server A alone. For `k = 2` that is not enough, and the bit must be dropped. If you test "is there one?", you get 13 instead of 10. Count the servers and compare with `k`.

> [!watch] Searching for the best value by halving
> The mask 10 is contained in two servers, but 6, a smaller number, only in one. So "possible" does not hold for all smaller numbers, and a binary search over values goes wrong. Decide bit by bit from the top instead.

> [!watch] Using the same order for "most bits"
> Two servers have 1000 and two have 0111. For the largest **number** the greedy rightly takes 8. For the largest **count** of common features the answer would be 0111 with three. A high bit outweighs all lower ones in value, not in number.

> [!watch] Leaving a condition out of the test
> Suppose that server B and server C may not be used together. The trial 1010 is contained in both, so the count says 2, and yet the choice is forbidden. The greedy from the top stays right only if the test answers the **complete** question.

### Check yourself

Why does a high bit dominate every lower bit?

<details class="answer">
<summary>Sum the powers</summary>

All lower bits together are only `2^b - 1`, less than `2^b`. So no gain below can make up for the lost bit.

</details>

Which masks contain trial 1010 among 1011,1101,1010?

<details class="answer">
<summary>Check both ones</summary>

1011 and 1010. In 1101 the second bit from the right is missing.

</details>

What is the result if k=n?

<details class="answer">
<summary>All servers required</summary>

The AND of all masks, since every server must take part.

</details>

What is the result if k=1?

<details class="answer">
<summary>Choose one</summary>

The largest single mask: one server is enough, and it keeps all its own bits.

</details>

Why can rejected high bits not appear later?

<details class="answer">
<summary>Feasibility only tightens</summary>

Future accepted bits add requirements, so an earlier impossible conjunction stays impossible.

</details>

Does this predicate allow binary search over integers?

<details class="answer">
<summary>Containment versus numeric order</summary>

Generally no. A smaller number may ask for quite different bits: 8 can be reachable although 7 is not.

</details>

### Change one thing

Change the original example to k=3. Bit three fits A,B,C. Bit two with it fits only A. Bit one with it fits B,C, not three masks. Bit zero with bit three fits A,B only. Return 1000, decimal eight.

### Variants and extensions

For a maximum subset XOR under different constraints, linear bases or binary tries may be appropriate. For a required AND mask with additive costs, maintain a correct selection feasibility test. The high-bit argument proves the ordering of decisions once feasibility is established.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: BITS-03/01.trace.md}}

### Quick recap

Try each bit from high to low and retain it only if the complete requested mask remains feasible. A higher numeric bit outranks every lower bit combined. Prove the existence test for the actual restrictions.
