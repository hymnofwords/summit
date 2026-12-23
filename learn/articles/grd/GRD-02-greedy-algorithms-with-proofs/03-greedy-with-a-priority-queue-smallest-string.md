---
id: GRD-02.03
title: "Greedy with a priority queue, and the smallest string in dictionary order"
level: L3
hard: false
prereqs: [GRD-02.02]
cues: ["greedy with a priority queue", "keep the best so far", "drop the cheapest when over capacity", "unit jobs with deadlines and profits", "min-heap of chosen profits", "latest free slot", "smallest string in dictionary order", "delete k digits for the smallest number", "monotonic stack greedy", "merge two strings to the smallest", "compare the remaining text", "lexicographically smallest", "repair after each step"]
---

> [!story] The corkboard at the school fair
> The school fair has a stall that can run one activity per hour. The organiser has a pile of flyers for activities. Each flyer shows how much the activity earns and the last hour by which it must run. She goes through the flyers **in order of last hour** and pins each on a corkboard. The board has one hole for each hour up to the current last hour. When she pins a flyer and the board holds more flyers than there are holes, she takes down the flyer that earns the least, whichever one it is. At the end, the flyers on the board are the plan.
>
> She never tries all combinations. She takes everything tentatively and repairs the plan by throwing out the weakest item whenever it breaks the limit.

A **priority queue** (a heap, [[DS-04.01]]) is the tool for "throw out the weakest item": it gives the smallest element in `O(log n)`. The pattern "add the new candidate, and while the set is too big or invalid, remove the worst" appears in many greedy solutions ([[book:CPH:70|(CPH ch. 6)]], [[book:CP4-1:185|(CP4 §3.4)]]). The second half of this section is about another family: building the **smallest string in dictionary order** one character at a time.

### The picture: a board that gets one hole per hour

> [!picture] Keep the best set, drop the cheapest when it is too full
> Flyers arrive in order of their last hour. By the time we reach the flyer with last hour `d`, the board has `d` holes. Every flyer on it must run in one of the first `d` hours, because every flyer already on it has a last hour at most `d`. If there are more than `d` flyers, one cannot be kept, and the best one to remove is the cheapest. The cheapest flyer on a board that is too full is never needed again: the board already holds `d` better ones.
>
> | At the fair | In C++ |
> |---|---|
> | a flyer with a pay and a last hour | a pair `(due, pay)` |
> | going through flyers by last hour | sort the pairs by `due` |
> | the corkboard | a min-heap `priority_queue<ll, vector<ll>, greater<ll>>` of pays |
> | holes up to hour `d` | the limit `d` on the size of the heap |
> | pinning a flyer | `chosen.push(pay)` |
> | board too full | `chosen.size() > d` |
> | take down the cheapest | `chosen.pop()` |
> | the plan at the end | the contents of the heap; the total is their sum |

![A corkboard with three pin holes. Four flyers with pay 5, 20, 30 and 40 are on it. The flyer with pay 5 is taken down.](img/corkboard.svg)

### The idea in plain words

**The problem.** There are `n` jobs, each taking one time slot, with positive integer deadlines and positive pay. Job `i` pays `p_i` if it runs in one of the slots `1, 2, ..., d_i`. Each slot holds one job. Choose the jobs and their slots to get the largest total pay.

**First, which sets can be scheduled?** A set of jobs fits if and only if, for every `d`, at most `d` of its jobs have a due slot of `d` or less. (If this holds, run the jobs in order of due slot, one per slot: the `k`-th job in that order has a due slot of at least `k`.) So feasibility is about counts of jobs with small deadlines.

**The method.**
1. Sort the jobs by due slot, earliest first.
2. Keep a min-heap of the pays of the jobs chosen so far.
3. For each job in order: push its pay. If the heap now holds more than `d` jobs, pop the smallest pay.
4. The sum of the heap is the answer.

**The intuition for throwing out the cheapest.** When we are at a job with due slot `d`, all jobs seen so far have due slots at most `d`. The jobs already in the heap form a feasible set. Add the new job: the counts for smaller deadlines are unchanged by it, and the count for the new largest deadline `d` is the heap size. If the size is at most `d`, the set is feasible and we keep everything. If it is `d + 1`, at least one job must go. Dropping any job leaves a set of size `d`, which is feasible; dropping the cheapest leaves the largest total. No plan can keep all `d + 1` of them, so at least one must be left out, and leaving out the cheapest loses the least. The next part makes this precise.

**The other classic way.** Process the jobs by pay, richest first, and give each the **latest free slot at or before its due slot**. If there is no free slot, skip it. A union-find structure over the slots finds "the latest free slot at or before `x`" quickly. This gives the same answer, and it is the second code version below.

**Smallest string in dictionary order.** The first differing character decides which string wins. At each step, choose the smallest character that still permits a full answer. If two choices give that character, the remaining options matter.

- **Delete exactly** `k` **characters to get the smallest string.** Scan the string once. Keep the chosen characters in a stack. When the new character is smaller than the top of the stack and we still may delete, pop the top: deleting a larger character in front of a smaller one makes the string smaller at that position. If deletions remain after the scan, remove that many characters from the end.
- **Merge two strings by repeatedly taking a front character.** At each step, take the front of the string whose **remaining text** is smaller. Comparing only the two front characters is not enough when they are equal. Compare the whole remaining texts, and put a character that is larger than any letter at the end of each string, so that a string that is a prefix of the other loses the tie correctly.

### A tiny example by hand

Six jobs `(due slot, pay)`: `(2,40) (1,15) (2,10) (3,30) (1,20) (3,5)`. Sorted by due slot: `(1,15) (1,20) (2,10) (2,40) (3,5) (3,30)`.

{{trace: GRD-02/jobs.trace.md}}

The first job fits the one hole. The second job has also due slot 1, so the board has two flyers and one hole: take down the cheapest (15). The third and fourth jobs have due slot 2: after the fourth, three flyers and two holes, so the cheapest (10) goes. The last two have due slot 3: after the last one, four flyers and three holes, so 5 goes. The kept pays are 20, 30 and 40, total 90: the slot 1 job pays 20, the slot 2 job pays 40, and the slot 3 job pays 30.

The string rule, on `1432219` with 3 deletions:

{{trace: GRD-02/digits.trace.md}}

The stack starts `1`, then `14`. The next character is `3`: it is smaller than the top `4`, so delete the `4` (2 deletions left) and push `3`. The next `2` is smaller than `3`: delete `3` (1 left). The second `2` is not smaller than the top `2`: push it. The `1` is smaller than the top `2`: delete it (0 left). The last `9` is pushed. The answer is `1219`.

### The precise version

**Jobs with deadlines: the heap.**

{{code: GRD-02/jobs.teach.cpp region=solve}}

The comparison `(ll)chosen.size() > d` mixes `size_t` and `long long` on purpose with a cast, because `d` can be as large as 10^9 and a plain comparison of signed and unsigned numbers is a trap.

**Smallest string after deleting** `k` **characters.**

{{code: GRD-02/snippets.cpp region=digits-stack}}

The loop pops while `k > 0` and the top is larger than the new character. After the loop, any deletions left over are taken from the **end**: the stack is non-decreasing, and removing the tail leaves the smallest prefix. For `12345` with `k = 2` the answer is `123`, and for `54321` it is `321`.

**Smallest merge of two strings.**

{{code: GRD-02/snippets.cpp region=merge-smallest}}

Both strings get a `'~'` at the end, a character that is larger than any letter. At each step the code compares the **remaining texts** with `compare`, takes the front of the smaller one, and moves on. For `JACK` and `DANIEL` the result is `DAJACKNIEL`, and for two copies of `ABACABA` it is `AABABACABACABA`.

### Why it works

**Part 1: richest first into any feasible set is optimal.** Sort the jobs by pay, largest first. Accept a job if the accepted set plus that job can still be scheduled. We show that the result `G` has the largest total, by an exchange argument. Let `O` be an optimal feasible set that shares as many jobs with `G` as possible, and suppose `O` differs from `G`. Take the highest-paid job `g` in `G` that is not in `O`.

- `O` plus `g` is not feasible. If it were, it would pay more than `O`, and `O` is optimal.
- So some threshold `t` is violated: `O` plus `g` has `t + 1` jobs due by `t`. Take the smallest such `t`. The set `G` is feasible, so it has at most `t` jobs due by `t`. So one of those `t + 1` jobs is not in `G`. It is not `g`. Call it `y`: it belongs to `O`, not to `G`, and it is due by `t`.
- `y` pays no more than `g`. Suppose `y` paid more. Greedy looked at `y` before `g`, and every job that greedy had accepted by then pays more than `g`, so it is in `O` (since `g` was the highest-paid job of `G` outside `O`). Then the accepted set plus `y` was part of `O`, and so feasible, and greedy would have accepted `y`. It did not. So `y` pays no more than `g`.
- Replace `y` by `g` in `O`. Every threshold that `g` pushes over the limit is at least `t`, and removing `y` (due by `t`) lowers every count from `t` upward by one. So the new set is feasible, pays at least as much, and shares one more job with `G`.

This contradicts the choice of `O`. So `O = G`, and richest-first is optimal. This is the method with union-find.

**Part 2. Why the heap can discard a job permanently.** Keep this invariant after each removal. Some optimal schedule uses none of the jobs discarded so far. At the first removal this is true before we discard anything. Suppose the heap now contains `d + 1` jobs due by slot `d`. Let `x` be the cheapest. Take an optimum that avoids all earlier discards. If it omits `x`, we are done. Otherwise it must omit another heap job `y`, since only `d` slots are available. Replace `x` with `y`. Pay cannot fall. For any deadline below `d`, the new schedule’s jobs due that early form a subset of the previously feasible heap, since the new arrival and all unseen jobs are due at `d` or later. For deadlines at least `d`, the swap leaves the counts unchanged. So the new schedule is feasible and still optimal. At the end the remaining heap is feasible and contains an optimum. With positive pay it must itself be optimal.

**The deletion rule.** With `k` deletions left and at least one character to keep, the first survivor must lie among the first `k + 1` characters. Choose the smallest one there. If it appears twice, its earlier occurrence leaves every continuation available to the later one. The stack implements this choice by popping larger predecessors while deletions remain. Equal characters stay, preserving the earlier choice. Repeat the argument for the remaining suffix. If the stack never spends the full budget, its remaining characters are non-decreasing, so trim the tail.

**The merge rule.** Suppose A has the smaller remaining text after adding the high sentinel. If the fronts differ, take A’s smaller front. If they tie, consider a best merge starting from B. While both strings are inside their common prefix, swapping the labels A and B on the choices leaves every emitted letter unchanged. If the counts taken from A and B become equal, swap those labels up to that point and continue from the identical state. Otherwise B stays ahead. If B emits the first differing letter, switching the labels through that step would emit A’s smaller letter instead, contradicting optimality. If B ends at the common prefix, A can catch up through that prefix and the counts become equal. Thus some best merge starts with A. Apply the same argument after each choice.

**Check on the tiny example.** The kept jobs 20, 30 and 40 are feasible (slots 1, 3 and 2). The test against a brute force that tries every subset confirms the total of 90, and agrees on every small random input.

### What it costs

| Step | Cost |
|---|---|
| sort the jobs by due slot | `O(n log n)` |
| each push and pop on the heap | `O(log n)`, at most `n` of each |
| the other method: sort by pay, union-find over slots | `O(n log n)` plus nearly constant per find |
| string deletion with a stack | `O(n)` |
| string deletion by repeated scans | `O(n k)` |
| merging by comparing remaining texts | `O(n²)` worst case for total length `n`. For long strings, precompute suffix ranks with suitable end markers. |

### Example problem E1: the stall rota

> **Problem.** A stall can run one activity per hour, in hours `1, 2, 3, ...`. There are `n` activities. Activity `i` earns `p_i` and must run in some hour from 1 to `d_i`. Each hour holds at most one activity. Print the largest total that can be earned.
>
> Limits: n up to 2·10^5, 1 ≤ d_i ≤ 10^9, 1 ≤ p_i ≤ 10^9.

**Plan.**
1. Sort by due hour.
2. Push the pay of each activity into a min-heap.
3. If the heap holds more than `d` activities, pop the smallest.
4. Add up what is left.

{{code: GRD-02/jobs.teach.cpp region=solve}}

The total is up to `2·10^5 · 10^9 = 2·10^14`, so the sum uses `long long`.

The program was checked against a brute-force program that tries every subset of the jobs and tests whether the subset is feasible by sorting its due hours and checking that the `k`-th earliest is at least `k`. The random inputs have 1 to 10 jobs, in three kinds: due hours 1 to 3 and pays 1 to 9 (many clashes), due hours 1 to 6 and pays 1 to 9, and due hours and pays up to 10^9. 1,000 random inputs and 6 hand-made inputs agreed. The hand-made ones cover a single job, three jobs all due in hour 1, four jobs due in hour 2, three jobs of 10^9 due at 10^9, four jobs due in hours 1 to 4 that all fit, and five jobs where one hour-1 job pays far more than the others.

The smallest-string half was tested in the same way. A second program deletes exactly `k` characters with the stack, and was checked against a brute force that tries every set of characters to keep, on strings of up to 12 digits over alphabets of 2, 4 and 10 symbols, with 8 hand-made cases (including leading zeros: `10200` with one deletion gives `0200`).

**Cost.** `O(n log n)` time, `O(n)` memory.

**Contest version.** The second method: richest first, into the latest free slot, with union-find over the slots.

{{code: GRD-02/jobs.contest.cpp region=snippet}}

`parent_[s]` points to the latest free slot at or before `s` (0 means none). The due hour is cut to `n`, since more than `n` slots are never needed. When a slot is used, it is linked to the slot before it. It passed the same tests.

### Where the picture breaks

- **The board has one hole per hour only because the jobs are sorted by due slot.** If a job needs more than one slot, or the slots are not interchangeable, "the count of jobs due by `d` is at most `d`" is no longer the feasibility test, and the heap method breaks.
- **A flyer cannot come back.** The method never reconsiders a dropped job, and the proof says it never needs to. In problems with a cost of reinstating a choice (a "regret" problem), the heap holds more information ([[GRD-03.02]]).
- **Strings are not numbers.** The deletion rule gives the smallest string of the same length. For numbers with leading zeros the string `0200` is smaller than `200`, but the value is the same. Read the statement for what is printed.
- **A stack removes only from the end.** The deletion trick keeps the order of the remaining characters. If the problem lets you **rearrange** characters, the answer is the sorted string, not the stack result.

### Mistakes and misconceptions

> [!watch] Throwing out the best job
> The calendar is full, and one job must go. `priority_queue<ll>` has the **largest** pay on top, so you lose 50 instead of 10. Use a heap with the smallest on top: `priority_queue<ll, vector<ll>, greater<ll>>`.

> [!watch] Checking the heap size against the number of jobs instead of the due slot
> The limit is `d`, the current due slot, not `n` and not the number of jobs seen. A heap of the wrong limit keeps too many jobs.

> [!watch] Sorting by pay for the heap method
> The heap method asks at each job: "do the jobs chosen so far fit up to **this** deadline?" That makes sense only with rising deadlines. Sorted by pay, it accepts sets that do not fit. By pay you sort in the union-find method.

> [!watch] Forgetting the leftover deletions
> After the scan, if `k > 0`, remove `k` characters from the end. Without it the answer is too long on inputs like `12345`.

> [!watch] Comparing only the front characters when merging
> With fronts `B` and `B`, the rule must look further. The sentinel and a comparison of the whole remainders handle the tie.

> [!watch] Letting one string run out
> When one string is empty, the other is appended whole. The sentinel makes this happen by itself, but a hand-written version must handle it.

> [!watch] Counting the heap size with an unsigned type
> A deadline of zero compares correctly with an unsigned size. A negative deadline can instead convert to a huge unsigned value. In a variant that allows nonpositive deadlines, skip those jobs before pushing because they have no available slot.

### Check yourself

**1. Predict.**
Jobs `(due, pay)`: `(1, 8)`, `(1, 5)`, `(2, 7)`. What does the heap method keep, and what is the total?

<details class="answer">
<summary>Show answer</summary>

After `(1,8)`: heap `{8}`, size 1 ≤ 1. After `(1,5)`: heap `{5, 8}`, size 2 > 1, pop 5 → `{8}`. After `(2,7)`: heap `{7, 8}`, size 2 ≤ 2. The total is 15.

</details>

**2. Find the bug.**
A solution uses `priority_queue<ll> chosen;` (a max-heap) in the same loop. What does it do wrong?

<details class="answer">
<summary>Show answer</summary>

It pops the **largest** pay when the board is too full, so it throws away the best job and keeps the cheap ones. It needs `greater<ll>` to make a min-heap.

</details>

**3. Feasible?**
Can these jobs all run: due slots 2, 2, 3, 3, 3? Which `d` breaks the rule if not?

<details class="answer">
<summary>Show answer</summary>

No. Three jobs are due by slot 2 or earlier? Only two (slots 2, 2), which is fine for `d = 2`. For `d = 3` there are five jobs and only three slots, so the rule `count(due ≤ d) ≤ d` fails at `d = 3`.

</details>

**4. Delete digits.**
Delete 2 digits from `3 2 5 1 4` to make the smallest string. What do you get?

<details class="answer">
<summary>Show answer</summary>

The stack: push 3; 2 < 3, pop 3 (k = 1), push 2; push 5; 1 < 5, pop 5 (k = 0), push 1; push 4. Result `2 1 4`, that is `214`.

</details>

**5. Merge.**
Merge `ba` and `b` into the smallest string by taking front characters. What is the result, and why does comparing fronts alone fail?

<details class="answer">
<summary>Show answer</summary>

The remainders are `ba~` and `b~`. Compare: `ba~` is smaller than `b~` since `a < ~`. Take `b` from the first string, then `a`, then `b`: the result is `bab`. Fronts alone are equal (`b` and `b`), so they cannot decide; taking from the shorter string first gives `bba`, which is larger.

</details>

**6. A trap.**
A statement says you may **reorder** the remaining characters after deleting `k`. Is the stack method still right?

<details class="answer">
<summary>Show answer</summary>

No. When the order may change, delete the `k` largest characters and sort what is left. The stack method keeps the original order.

</details>

### Variants and extensions

- **Maximise the number of jobs, not the pay, when jobs have durations.** Go by due date and keep a max-heap of durations. When the total time passes the deadline, remove the **longest** job so far. The proof is the same shape as above.
- **The largest string.** Reverse the comparisons in the stack rule. For the number problem "delete `k` digits to get the **largest** number", pop while the top is smaller.
- **Heap greedy for streams.** "Keep the best `k` of a stream" is the heap of size `k` from [[DS-04.01]].
- **Smallest string with a rule on the letters.** If each letter must appear at least once, the stack rule needs a count of letters left to come. [[GRD-03.08]] treats greedy on strings in depth.
- **Scheduling with several machines.** Hold the next free time of each machine in a heap, and give each job to the machine that frees first.

### What to practise next

- **Drill 1:** run the heap method and the union-find method on the same random inputs and compare their totals. Then break one of them on purpose and let the other find the failing input.
- **Drill 2:** delete `k` digits to get the **largest** number, and test against a brute force on strings of up to 10 digits.
- **Drill 3:** merge two strings with a hand-written function that only compares front characters, and find the smallest pair of strings where it differs from the remaining-text rule.

### Quick recap

- "Add the new candidate, and drop the worst while the set is invalid" is a greedy pattern, and a min-heap makes the drop `O(log n)`.
- For unit jobs with due slots and pays, process by due slot and keep the heap at most `d` large. Or take the richest first into the latest free slot.
- The proof: the heap always holds the best feasible set of the jobs seen so far, and a dropped job is never needed.
- Smallest string by deletion: pop while the top is larger than the new character and deletions remain, then cut the tail.
- Smallest merge: take from the string whose remaining text is smaller, with a sentinel larger than any letter.
- A string comparison is decided at the first difference, so the earliest positions deserve the greedy attention.
