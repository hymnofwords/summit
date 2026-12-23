---
id: GRD-03.01
title: "Exchange arguments"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["exchange argument", "interval scheduling", "earliest end first", "proof of greedy", "stays ahead"]
---

> [!story] The one meeting room
> A clerk manages one meeting room. Requests arrive with a start and an end, and many of them overlap. The clerk wants to accept as many as possible.
>
> Three rules sound reasonable: take the meeting that starts first, take the shortest, take the one that ends first. Each looks fine on a small example. Two of them are wrong. A greedy program is short, runs fast and prints a number in every case, so a wrong rule is not noticed until a judge says so.

This lesson is about the step between "sounds reasonable" and "is right": a proof technique that also shows you where wrong rules break.

### The picture: editing a rival's plan

> [!picture] Turn their plan into yours, one swap at a time
> A colleague claims to have a better plan. You do not argue. You change one meeting in the colleague's plan at a time, never making it worse, until it is your plan.
>
> | In the office | In the proof |
> |---|---|
> | the colleague's plan | any optimal solution `O` |
> | the clerk's plan | the greedy solution `G` |
> | the first meeting in which they differ | the first difference |
> | replacing that meeting | the exchange |
> | "you still have as many meetings" | the solution stays optimal |
> | the plans are equal now | greedy is optimal |

![The rival's first meeting is replaced by the one that ends earliest; nothing after it is disturbed](img/exchange.svg)

### The idea in plain words

An **exchange argument** shows that some optimal solution contains the greedy choice. You take any optimal solution. If it does not contain the greedy choice, you swap something out and the greedy choice in, and show two things: the result is still allowed, and it is not worse. After that, what remains is a smaller problem of the same kind.

### A tiny example by hand

The meetings are `[0, 10)`, `[1, 2)` and `[3, 4)`. The notation `[1, 2)` means that the end does not count, so a meeting may start at the moment another ends.

> [!pause] Predict first
> How many meetings does each of the three rules accept?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Earliest start takes `[0, 10)`, and nothing else fits: 1. Shortest first takes `[1, 2)` and `[3, 4)`: 2. Earliest end does the same: 2. So one rule has failed already.
>
> </details>

{{trace: GRD-03/exchange.trace.md}}

Now a test for "shortest first": `[0, 5)`, `[4, 6)`, `[5, 10)`. The shortest is `[4, 6)`, and it blocks both others. The result is 1. Earliest end takes `[0, 5)` and `[5, 10)`: 2.

Only "earliest end first" is still alive. Surviving two tests is not a proof, so let us prove it.

### The precise version

The rule: sort by end. Go through the meetings and accept each one that starts no earlier than the end of the last accepted one.

{{code: GRD-03/exchange.teach.cpp region=solve}}

The variable `free` is the time from which the room is free. It begins at the smallest `int`, so the first meeting is always accepted.

**The recipe for an exchange proof:**

1. State the greedy rule so exactly that two people would make the same choice, including ties.
2. Take any optimal solution `O`. Look at the greedy algorithm's **first** choice `g`.
3. If `g` is in `O`, nothing needs to be done. Otherwise name the element `x` of `O` that `g` will replace.
4. Show that `O − x + g` is allowed. This is where the rule's special property is used.
5. Show that it is not worse.
6. Say why the rest is a smaller problem of the same kind, and repeat.

### Why it works

**In one breath.** The meeting that ends first leaves the most room for everything after it, so putting it first can never hurt.

**In more detail.** Let `g` be the meeting with the earliest end, and let `O` be an optimal plan in order of time. Let `x` be the first meeting of `O`. If `x = g`, there is nothing to do. Otherwise replace `x` by `g`.

*Allowed?* Every other meeting in `O` starts at or after the end of `x`. As `g` ends no later than `x`, they all start after `g` ends as well. So there is no overlap.

*Not worse?* One meeting out, one in. The number is the same.

So some optimal plan starts with `g`. The rest of it is an optimal plan for the meetings that start after `g` ends. Otherwise a better plan for these would improve the whole. That is the same problem with fewer meetings, and the same argument applies until nothing is left.

**Where the other rules break.** Try the proof with "shortest first". Replace `x` by the shortest meeting `g`. Now `g` may **overlap two** meetings of `O`. Taking both out and one in makes the plan worse. The failing step of the proof is exactly the counterexample `[0, 5)`, `[4, 6)`, `[5, 10)`.

**Check on the tiny example.** `O` could be `[1, 2)`, `[3, 4)`, which equals the greedy plan. ✓

### A second proof style: staying ahead

Instead of editing a plan, compare step by step. Claim: after `k` accepted meetings, the greedy plan's last end is no later than that of any other plan after `k` meetings.

For `k = 1` it holds by the rule. If it holds for `k`, then the rival's next meeting starts after the rival's `k`-th end, so also after ours. We could have accepted it. We accepted the one that ends first, so our end is again no later. If the rival had one meeting more than we do, we could still have accepted it, but we stopped because nothing was left. So no rival has more.

Use this style when progress has a natural measure: the time reached, the distance covered, the number of items used.

### Example problem E1: the meeting room

> **Problem.** Given `n` intervals `[l, r)`, print the largest number of intervals that do not overlap.
>
> Limits in the local tests: `n ≤ 10`. The method works for `n = 10^6`.
>
> Example: `[0,10) [1,2) [3,4)` gives `2`.

**From first reading to a plan.** All meetings count the same, and there is one room. That is the exact setting of the proof. The words "touching is fine" decide between `>=` and `>` in the code.

**Testing.** The comparison goes through all subsets. The cases include meetings that touch, equal meetings, and one long meeting around many short ones.

{{code: GRD-03/exchange.contest.cpp region=snippet}}

### A harder exchange: jobs with deadlines

Now each job `i` needs `t_i` minutes and should be finished by `d_i`. All jobs must be done, one after another. A job that ends at time `f` is late by `max(0, f − d_i)`. Make the **largest** lateness as small as possible.

The rule is: earliest deadline first, regardless of the lengths. Kleinberg and Tardos prove it with swaps of neighbours [[book:KT:151|(section 4.2)]].

**The exchange.** Suppose a schedule has two neighbouring jobs, first `a` and then `b`, with `d_a > d_b`. Swap them. Only these two change. `b` ends earlier now, so it is less late. `a` ends at the time `f` at which `b` ended before. Its lateness is now `f − d_a`, which is less than `f − d_b`, the old lateness of `b`. So the largest lateness has not grown. A schedule without such pairs is ordered by deadline.

**Two wrong rules.** Take jobs of 1 minute with deadline 100 and of 10 minutes with deadline 10. "Shortest first" ends the long one at 11, late by 1. By deadline, nothing is late. For the rule "smallest slack `d − t` first", take `(t, d) = (1, 2)` and `(10, 10)`. The slacks are 1 and 0, so the long job goes first, and the short one ends at 11: late by 9. By deadline it is only 1.

### An exchange that changes the future: caching

A cache holds `k` pages. When a page is requested that is not there, it is a **miss**: the page is loaded and another one must go. You know all requests in advance. Which page should go?

Evict the page whose **next request lies furthest in the future**. For `k = 2` and the requests `1 2 3 1 2`, starting with an empty cache:

- Furthest in future: load 1, load 2. At 3, page 1 is needed next and page 2 later, so evict 2. Page 1 is a hit. Page 2 is a miss. Total: 4 misses.
- "Least recently used" evicts 1 at the third request, then 2, and misses all 5.

The exchange here is more delicate. Let `S` be an optimal plan that agrees with the rule up to some request and then evicts `f` where the rule evicts `e`. Build a plan `S'` that evicts `e` and otherwise copies `S`. The two caches differ in one page only: `S` holds `e`, `S'` holds `f`. Because `e` is needed **later** than `f`, something happens before the next request of `e`: either `f` is requested, and then `S` has a miss while `S'` has none, or `S` evicts `e`, and `S'` evicts `f`, and the caches are equal again. If `S` loads `f` and evicts some other page, `S'` uses that moment to load `e` and becomes equal too. In no case does `S'` have more misses. CLRS treats this as offline caching [[book:CLRS:581|(section 15.4)]].

A real cache does not know the future. The value of this rule is as a yardstick: no practical strategy can have fewer misses.

> [!pause] Quick check
> With `k = 1`, does the choice of rule matter?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. Only one page is there, so it has to go. All strategies have a miss at each request that differs from the one before.
>
> </details>

### Where the picture breaks

> [!picture] Where the clerk's rule stops working
> The proof used "each meeting counts 1" and "there is one room".
>
> | The picture suggests | What is true |
> |---|---|
> | an important meeting is just another meeting | with values, a long valuable meeting can beat two short ones: use DP |
> | a second room changes nothing | use the rule "give it to the room that became free last", or a heap |
> | meetings can be moved a little | with movable starts the proof fails, and the problem is hard in general |
> | covering the day is the same task | the fewest intervals that **cover** a range need another rule: the longest reach |

### Mistakes and misconceptions

> [!watch] Calling a few passed tests a proof
> "Shortest first" passes the first example and fails on `[0,5) [4,6) [5,10)`. Compare a new rule with all subsets on thousands of tiny random cases **before** you try to prove it.

> [!watch] Sorting by the start
> For `[0,10) [1,2) [3,4)` it gives 1 instead of 2. The early start says nothing about how long the room is blocked.

> [!watch] Using `>` where touching is allowed
> With `l > free`, the meetings `[0, 5)` and `[5, 10)` give 1 instead of 2. Read the statement: is the end included?

> [!watch] Using the rule for meetings with values
> `[0, 10)` with value 100 and `[1, 2)`, `[3, 4)` with value 1 each: the rule earns 2, the best is 100. The exchange fails at "not worse", because the swapped meetings are not equal any more.

> [!watch] Showing only that the exchange is allowed
> You prove that the greedy event fits into the best plan in place of the first one. But if events have values, 9 is exchanged for 2, and the plan is worse. An exchange needs both: the plan stays **valid**, and it does not get **worse**.

> [!watch] Forgetting ties
> If two meetings end at the same time, does it matter which one comes first? Here it does not: the proof needs only "ends no later". In other problems the order of ties decides, so check the proof with equal keys.

> [!watch] Comparing with one particular optimal solution
> "The optimal plan must contain the shortest meeting, because…" is not a proof when there are several optimal plans. Start from **any** optimal plan and transform it.

### Check yourself

**1. Compute by hand.** `[1,4) [3,5) [0,6) [5,7) [6,10) [8,11)`: which meetings does the rule take?

<details class="answer">
<summary>Answer</summary>

`[1,4)`, then `[5,7)`, then `[8,11)`: 3 meetings. `[3,5)` overlaps the first, `[0,6)` too, and `[6,10)` overlaps `[5,7)`.

</details>

**2. Predict.** All meetings are identical. What is the answer?

<details class="answer">
<summary>Answer</summary>

1. After the first one is accepted, all others start before it ends.

</details>

**3. True or false.** If greedy and brute force agree on 1,000 random cases with `n ≤ 8`, the rule is proved.

<details class="answer">
<summary>Answer</summary>

False. It is good evidence, and it is worth doing. Rare structures may need more elements than the test had, so the proof is still needed.

</details>

**4. Find the bug.** A learner proves: "Replace the first meeting of `O` by `g`. The number stays the same. So greedy is optimal."

<details class="answer">
<summary>Answer</summary>

Two steps are missing: that the new plan has no overlap, and that the rest is again the same problem.

</details>

**5. Compute by hand.** Jobs `(t, d)`: `(2, 3)`, `(1, 1)`, `(4, 9)`. What is the best largest lateness?

<details class="answer">
<summary>Answer</summary>

0. In order of the deadlines they end at 1, 3 and 7, each on time.

</details>

**6. What changes if.** you want to **remove** as few meetings as possible, so that no two of the rest overlap?

<details class="answer">
<summary>Answer</summary>

It is the same problem from the other side: `n` minus the largest number of accepted meetings.

</details>

**7. Explain it back.** What does the failing step of an exchange proof tell you?

<details class="answer">
<summary>Answer</summary>

It describes a situation in which the greedy choice hurts. Build the smallest input with that situation, and you have a counterexample.

</details>

### Change one thing

There are `m` equal rooms, and **all** meetings must take place. How many rooms are needed? Predict the rule.

Sort by start and keep the end times of the used rooms in a heap. If the earliest end is no later than the new start, reuse that room. Otherwise open a new one. The number equals the largest number of meetings at the same moment, because a new room is opened only when all others are busy.

### Quick recap

- Greedy rules need a proof; most reasonable-sounding rules are wrong.
- Exchange: take any optimum, put the greedy choice in, show "allowed" and "not worse".
- Staying ahead: show that greedy is never behind after each step.
- The failing step of a proof is the recipe for a counterexample.
- Test against brute force before you prove.
