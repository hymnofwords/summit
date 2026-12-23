---
id: GR-07.07
title: "Floyd's and Brent's cycle finding"
level: L5
hard: false
prereqs: [GR-07.06]
cues: ["Floyd's and Brent's cycle finding"]
---

> [!story]
> Two observers watch a deterministic machine repeatedly update its internal state. The machine has many possible states, but saving a log of every state would require too much memory. One observer moves slowly and the other twice as fast, or one keeps a fixed checkpoint while the other scans progressively longer stretches. Their meetings reveal the length of the eventual loop.

### The picture

> [!picture]
> The orbit consists of a tail of length μ followed by a cycle of length λ. Floyd compares two moving pointers with speeds one and two; Brent compares a moving pointer to a checkpoint, moving the checkpoint at powers of two.
>
> | In the situation | In the method |
> |---|---|
> | Initial machine state | x? |
> | Transition rule | f(x) |
> | Transient prefix | μ |
> | Repeating loop | λ |
> | Pointer collision | Equal states |
> | Doubling checkpoint interval | Brent power |

![A tail feeding a directed cycle with Floyd and Brent collision strategies.](img/07.svg)

### The idea in plain words

Suppose a function f maps each state to exactly one next state. Begin at x₀ and create x₁=f(x₀), x₂=f(x₁), and so on. When the reachable state set is finite, the sequence eventually enters a cycle.

Our task is to determine two values. The tail length μ is the smallest index at which the recurring cycle begins. The cycle length λ is the smallest positive number of transitions around that cycle. This means x_(μ+λ)=x_μ, and for every later index the sequence repeats with the same period.

An obvious solution stores the first index of each state. When a state repeats, its recorded index is μ and the current index minus that value is λ. This is a good independent oracle and may be the simplest solution when memory is ample.

However, the state set might contain billions of possible values. We may be able to compute f without enumerating the graph, and our memory limit might forbid storing visited states. Floyd's and Brent's algorithms solve cycle finding using only a constant number of stored states and counters. Their running time is linear in the number of states on the reachable tail and cycle.

The algorithms do not require arithmetic properties of states. They only require applying a deterministic function and comparing two states for exact equality. If the states are large vectors, storing a constant number of whole vectors is constant in the number of visited states but still proportional to the size of a vector.

### A tiny example by hand

Use the orbit 0→1→2→3→4→2. The tail is 0,1 and the cycle is 2,3,4, so μ=2 and λ=3.

Floyd starts slow one step ahead at 1 and fast two steps ahead at 2. Repeatedly advance slow one transition and fast two transitions.

| Number of slow steps | Slow | Fast |
|---|---:|---:|
| 1 | 1 | 2 |
| 2 | 2 | 4 |
| 3 | 3 | 3 |

They meet at vertex 3. The meeting point lies on the cycle, but it is not the cycle entry 2. Reset slow to 0, keep fast at 3, then advance both one step at a time.

| Steps after reset | Slow | Fast |
|---|---:|---:|
| 0 | 0 | 3 |
| 1 | 1 | 4 |
| 2 | 2 | 2 |

The second meeting occurs at vertex 2, exactly μ=2 steps after the reset. To measure λ, keep one pointer at 2 and advance the other around the cycle until it returns: 2→3→4→2 takes three steps.

> [!pause]
> Why start the two pointers at f(x₀) and f(f(x₀)) instead of immediately checking whether they are equal at x₀?

At x₀ they are equal before any move, which supplies no information about a cycle. Starting at the first and second successors guarantees that the compared indices differ by a positive amount.

Brent instead keeps an anchor and a moving pointer. Initially anchor=0 and runner=1, with power=1 and length=1. If they differ and the current window has length equal to power, move the anchor to the runner, double power and reset length to zero before moving the runner further.

On this orbit, the anchor shifts from 0 to 1, then from 1 to 3. The runner subsequently visits 4,2,3 and matches that anchor after three steps. The period is three. To find the tail length, start two pointers at 0, advance the second by three, and then advance both together until they meet at 2 after two further steps.

### The precise version

Floyd has three phases. In the first, initialise a=f(x₀) and b=f(f(x₀)). While their states differ, set a=f(a) and b=f(f(b)). When they meet, record the meeting state implicitly by keeping b. The second phase resets a=x₀ and advances both pointers in sync, incrementing μ until they match. At this point both are at the cycle entry. The third phase fixes a at that entry, sets b=f(a) and λ=1, then advances b until it returns to a, counting the transitions.

Brent's first phase directly determines λ. Maintain power, the maximum length of the current search window, and λ, the distance already advanced from its anchor. Initialise power=λ=1, anchor=x₀ and runner=f(x₀). At the beginning of every iteration, check whether anchor equals runner. If it does, the current λ is a positive period. Otherwise, when power==λ, set anchor=runner, double power and set λ=0. Advance runner once and increment λ. Continue until the pointers match.

The anchor indices are 0,1,3,7,... because each window is twice as long as the previous one. Eventually the anchor is on the cycle and the window is at least as long as λ. The first return to that anchor is exactly one full cycle. This is why Brent can calculate the cycle length without a separate loop around the entry.

For finding μ after Brent's first phase, set a=b=x₀, advance b by λ transitions, then move a and b together until their states match. Count simultaneous advances as μ. This is the same alignment principle used by Floyd's reset phase.

The implementations return a pair (μ,λ), both nonnegative counters with λ positive. They assume every evaluated state has a well-defined successor, the reachable sequence is eventually periodic, and counters will fit in the chosen integer type. In Brent, power doubles, so the largest relevant search window must also fit.

### Why it works

In the first Floyd phase, after t slow transitions we compare x_t and x_(2t). No tail state can equal a later state: if x_i=x_j for i<j and i<μ, the cycle would start no later than i, contradicting minimality of μ. Consequently the first positive meeting occurs on the cycle, with t≥μ.

Once t≥μ, both compared states lie on the cycle. They are equal exactly when their index difference t is divisible by λ. There is always a positive multiple of λ at or beyond μ, and some such multiple is at most μ+λ. Thus the first phase terminates after O(μ+λ) slow steps.

Let t be the meeting time. We know λ divides t. The fast pointer's current state equals x_t. Resetting the other pointer to x₀, after r synchronized advances they compare x_r and x_(t+r). For r<μ, x_r is a tail state and cannot occur at the later index. At r=μ both indices are in the cycle, and the difference t is a multiple of λ, so they are equal. Their first new meeting is therefore exactly at r=μ and at the cycle entry.

Once the cycle entry is known, the first positive return to it is by definition λ. The third phase counts that return directly.

For Brent's first phase, within a window λ counts the exact distance between the runner's sequence index and the anchor's. A positive meeting cannot happen when the anchor is still on the tail, because tail states never repeat. When the anchor is on the cycle, a meeting occurs precisely at positive multiples of the true cycle period. The runner advances one transition at a time, so the first possible meeting in a sufficiently long window has distance equal to the true λ.

Doubling ensures that eventually we start a window whose anchor index is at least μ and whose power is at least λ. Both conditions hold after O(log(μ+λ)) checkpoint changes. The total length of all windows up to this point is a geometric sum O(μ+λ), and the meeting is found within another λ transitions. Thus the first phase is linear in the orbit length.

For Brent's second phase, the pointers begin at indices 0 and λ of the same orbit. They compare x_r and x_(r+λ) after r joint transitions. Before μ a tail state cannot equal a later state. At μ the indices differ by the exact cycle period, so they coincide. Counting advances gives the correct μ.

### What it costs

Both methods use O(1) stored states and counters, apart from the storage and work required to evaluate f. Both take O(μ+λ) function evaluations under the assumption that a state comparison and one function evaluation have constant cost.

Floyd's first loop evaluates f three times per iteration: once for slow and twice for fast. Brent's first phase evaluates f once per runner step and shifts its anchor by assignment at window boundaries. This can make Brent attractive when function evaluations are expensive, although the precise total depends on the orbit and later phase costs. Both are asymptotically linear.

If f operates on a large vector or involves an expensive arithmetic operation, include that cost in the complexity. For a vector of length p, comparing two states can require O(p) time. The graph need not be stored as an adjacency list; the algorithms can operate on an implicit function as long as it can be evaluated safely and deterministically.

For all-vertex preprocessing of an explicit graph of size n, running either constant-memory algorithm separately from every vertex may be quadratic. The indegree-peeling method from lesson 5 shares the work and is more efficient for that objective.

### C++20 code

The reference implements both algorithms as templates taking a callable f and an initial state x. It uses equality comparisons rather than requiring integer vertex IDs.

{{code: GR-07/components.hpp region=cycle_finding}}

The loops check equality before advancing as needed. A self-loop is handled correctly: f(x)==x, so both algorithms find μ=0 and λ=1. A cycle beginning at the initial state also gives μ=0 because the reset pointers align immediately.

The following explicit-graph method computes all tail lengths and cycle lengths at once. It is valuable as a reference for testing the single-orbit algorithms.

{{code: GR-07/components.hpp region=functional}}

A finite deterministic orbit could involve a state domain too large for an explicit graph. In that case the peeling code is unavailable, while the function-based cycle algorithms are still applicable if actual execution reaches the repeat within the time limit.

### Example problem E1

**Repeating register.** A register holds a number in 0 through M-1. Its update rule is f(x)=(a·x+b) mod M. Given a,b,M and initial x, find the transient length and the period without storing every state.

The reachable state set is finite, so both Floyd and Brent apply. Pass a function implementing the update rule to either routine. Use a sufficiently wide intermediate type or a safe modular multiplication method if a·x+b could overflow the integer type. Even when the final value fits in the modulus range, the multiplication may not fit before the reduction.

For example, choose M=12, a=2, b=1, x₀=0. The orbit is 0,1,3,7,3,7,... because 2·7+1=15 and 15 mod 12=3. The first repeated state is 3, initially reached at index two. The cycle contains 3 and 7, so μ=2 and λ=2.

Verify the algorithm on small moduli by storing first occurrence indices and advancing until a repeated state appears. If the repeat occurs at step t with earlier index i, the oracle returns (i,t-i). Test a constant function, a permutation with one long cycle, a chain ending in a self-loop, and a function where the initial state is already on a cycle.

A related application is finding whether a singly linked list contains a cycle. If a next pointer can become null, handle null termination before advancing the fast pointer twice. A null-terminated list does not satisfy the total-function assumption of our finite orbit setup. For a cyclic list, the same Floyd alignment identifies the first node of the cycle and counting its return determines its length.

### Where the picture breaks

The two-observer image relies on a deterministic, repeatable update rule and exact state equality. If a transition uses fresh randomness, external time or hidden mutable state, comparing only the visible value may fail to identify the true system state. A nonperiodic infinite orbit also offers no termination guarantee.

### Mistakes and misconceptions

> [!watch] Comparing before the first move
> Tortoise and hare both start at `x₀`. A loop `while (slow != fast)` ends at once and reports a meeting after 0 steps. Move first, `slow = f(x)`, `fast = f(f(x))`, and compare afterwards, or use a `do … while` loop.

> [!watch] Taking the first meeting for the entry
> The slow and the fast one meet somewhere **on** the ring, often not at its beginning. Put one of them back to the start, and let both take single steps. Where they meet now, the ring begins.

> [!watch] Printing the meeting step as the tail length
> On `0→1→2→3→4→2` they meet after 3 steps, but the tail has length 2. The meeting step is a multiple of the cycle length (here 3), nothing more. The tail length comes from the second phase: reset one pointer to the start and count single steps until they meet.

> [!watch] Keeping the step counter after moving the anchor
> In Brent's method the anchor jumps to the runner after 1, 2, 4, … steps. The counter must restart at 0. Otherwise it also counts steps from before the move, and on the cycle 2, 3, 4 you would report a length above 3. The cycle length is the distance from the **current** anchor.

> [!watch] Comparing with a tolerance
> For `f(x) = x/2`, the values 1, 0.5, 0.25, … soon differ by less than `1e-9`, and a comparison with a tolerance reports a cycle where none was shown. The proof uses that equal states have equal futures; "nearly equal" gives no such promise. Work with integers and compare the whole state.

> [!watch] Following a missing link
> In the list `a→b→null`, the hare stands on `b` after one step and asks for `b->next->next`. That reads through a null pointer and crashes. Test `fast && fast->next` before each double step. If the test fails, the list ends, so it has no cycle.

> [!watch] Reading "constant memory" as "fast"
> A function on 64-bit numbers may run for billions of steps before it repeats. The method then keeps only two values, but still calls `f` a few times for each of the `μ + λ` states. With random behaviour on `N` states expect about `√N` steps: fine for `N = 10^12`, hopeless for `10^24`.

### Check yourself

Why must Floyd's first positive meeting occur on the cycle?

<details class="answer">
<summary>Can a tail state repeat?</summary>

No. Equality of two different sequence indices implies repetition, which cannot begin before μ.

</details>

What index difference exists after t slow jumps?

<details class="answer">
<summary>Compare t and 2t.</summary>

After `t` steps the fast one is `t` ahead. They stand at the same vertex only if this lead is a whole number of rounds, that is, divisible by the cycle length `λ`.

</details>

Why reset one pointer to the initial state?

<details class="answer">
<summary>Use the multiple-of-period difference.</summary>

The meeting point is a multiple of `λ` steps away from the start. If both now take single steps, they are always this far apart, and so they meet at the first vertex of the cycle, after `μ` steps.

</details>

What does Brent's power variable represent?

<details class="answer">
<summary>Think of current window.</summary>

How many steps the runner may take before the anchor is moved to it. It doubles each time, so at some point it is at least as long as the cycle.

</details>

Why does Brent's first match give λ directly?

<details class="answer">
<summary>Runner advances one at a time.</summary>

The anchor stands on the cycle, and the runner takes single steps. The first return to it therefore needs exactly one round, which is `λ` steps.

</details>

When is indegree peeling better than repeated Floyd runs?

<details class="answer">
<summary>How many starts are queried?</summary>

When metadata is needed for every vertex of an explicit functional graph.

</details>

### Change one thing

Suppose only the period is required. Brent can return its first-phase λ immediately, avoiding the alignment phase that finds μ. Floyd may still count a loop starting from its first meeting point, because the meeting is on the cycle even when it is not the entry.

### Variants and extensions

The same orbit-alignment ideas apply to linked-list cycle entry and modular recurrence periods. They are also related to algorithms for finding collisions in implicit deterministic sequences, including number-theoretic applications. Be careful about the exact state definition: if a transition depends on two previous values, the state must include both values before applying a cycle-finding algorithm.

{{trace: GR-07/07.trace.md}}

### Quick recap

Floyd compares offsets t and 2t, resets one pointer to locate μ, and measures the cycle to obtain λ. Brent uses checkpoints of doubling window length, obtaining λ from the first return and locating μ with pointers separated by that period. Both require deterministic transitions, exact equality and O(μ+λ) work with constant extra state storage.
