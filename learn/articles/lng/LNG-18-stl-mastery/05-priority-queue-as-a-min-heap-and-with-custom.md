---
id: LNG-18.05
title: "Priority_queue as a min-heap and with custom comparators"
level: L3
hard: false
prereqs: [LNG-18.04]
cues: ["priority_queue as a min-heap", "greater<int> in priority_queue", "priority_queue of pairs", "custom comparator for priority_queue", "comparator struct", "lambda comparator with decltype", "strict weak ordering", "comparison with <= crashes sort", "break ties in a heap", "earliest deadline first", "shortest job first", "lazy deletion in a heap", "the top is the largest by default", "priority_queue has no decrease-key", "heap of tuples"]
---

> [!story] The kitchen order rail
> A restaurant kitchen has a rail above the pass where order tickets hang. The chef takes the next ticket by one rule written on the wall: "Highest priority first. If two tickets have the same priority, the one that came in earlier goes first."
>
> Five tickets hang on the rail: **print** (priority 2), **backup** (5), **email** (5), **tidy** (1) and **alarm** (5). The chef does not sort the whole rail each time a new ticket comes. He only needs to know which one to take **now**. Taken in order, the tickets go: backup, email, alarm, print, tidy. Three tickets share priority 5, and the arrival times (1, 2, 4) sort them out.
>
> A `priority_queue` is the rail. You push tickets in any order, and `top()` shows the one the rule says is first. The rule is the only thing you have to write, and it is where nearly all the mistakes in contest code come from.

A heap answers one question quickly: "which item is first right now?". It does not keep the other items in order, and it cannot find or remove an item from the middle. If you need only the front, it is faster and lighter than a `set`. This section covers the three things that matter in contests: turning the default max-heap into a min-heap, putting several fields in the key, and writing a comparator that the library will accept.

### The picture: the order rail

> [!picture] The order rail
> A chef works from a rail of tickets. The rule on the wall says which ticket is first. A new ticket can be hung at any time. The chef always takes the first by the rule. He never reads the whole rail to do it. If the rule is unclear (two tickets that the rule cannot tell apart), he may take either, and different days give different results. If the rule contradicts itself (A comes before B and B comes before A), he gets confused and the kitchen stops.
>
> | In the kitchen | In C++ |
> |---|---|
> | the rail of tickets | `priority_queue<T, vector<T>, Cmp>` |
> | hang a ticket | `pq.push(t)`, O(log n) |
> | the first ticket by the rule | `pq.top()`, O(1) |
> | take it off the rail | `pq.pop()`, O(log n) |
> | the rule on the wall | the comparator `Cmp` |
> | "break ties by arrival" | more fields in the comparison |
> | a rule that contradicts itself | a comparator that is not a strict order |

![Five order tickets with priorities 5, 5, 5, 2 and 1. They are taken in the order backup, email, alarm, print, tidy; three share priority 5 and are ordered by arrival.](img/rail.svg)

### The idea in plain words

By default, `priority_queue<int>` is a **max-heap**: `top()` is the **largest** element. Most shortest-path and scheduling programs want the **smallest**. Two ways to get it:

1. Pass the third template argument `greater<int>`. The full type is `priority_queue<int, vector<int>, greater<int>>`.
2. Push the **negated** values (`-x`) into a max-heap and negate when you read. This is short, and it is fine for numbers. It is easy to forget one negation, and it does not work for structs.

For a type with several fields, the library needs a rule for "which comes first". A `pair` and a `tuple` have one built in: compare the first field, then the second, and so on. If you want the **smallest** pair on top, use `greater<>` again. For your own struct you write a **comparator**, a small function object with a method `operator()(a, b)`.

One sentence to remember: the comparator says **"a goes below b"**, that is, `cmp(a, b)` is true when a has **lower** priority than b. The heap puts the element that goes below nothing at the top. This is the opposite of what feels natural when you write a min-heap, and it is the reason `greater<int>` gives a **min**-heap: "a is below b when a is greater" puts the smallest on top.

### A tiny example by hand

The five tickets from the story were pushed in this order and then popped one by one, using a comparator that says "a goes below b when its priority is lower, or the priorities tie and a came later":

{{trace: LNG-18/heap-order.trace.md}}

Look at the popped table. The three priority-5 tickets come out in arrival order 1, 2, 4, then `print` (priority 2), then `tidy` (priority 1). The comparator has two parts, and each part did one job: priority decides, then arrival breaks ties.

### The precise version

**A min-heap of numbers.** This function repeatedly takes the two smallest numbers, adds them, and puts the sum back. The cost of each merge is the sum, and the function returns the total. It shows `greater<int>` in use.

{{code: LNG-18/snippets.cpp region=pq-min}}

**Pairs.** A pair compares `first`, then `second`. For a shortest-path style heap, put the distance first and the node second, and use `greater` so the **smallest distance** is on top.

{{code: LNG-18/snippets.cpp region=pq-pair}}

Equal distances are ordered by the second field, so the smaller node index comes out first. If you do not want that, or if the second field has no `<`, use a struct.

**A struct with a comparator.** For tickets, the rule has two parts. The comparator below says: a goes below b if a has the lower priority; among equal priorities, a goes below b if a **arrived later**.

{{code: LNG-18/snippets.cpp region=pq-struct}}

**A lambda.** You can write the rule as a lambda, but then the template needs its **type**, which you get with `decltype`, and the object must be passed to the constructor.

{{code: LNG-18/snippets.cpp region=pq-lambda}}

The struct is shorter to use. The lambda keeps the rule next to the code that uses it, which some people prefer in a contest.

**The comparator is a strict weak ordering.** The library relies on four facts about your rule. Write `<` for "goes below".

- `cmp(a, a)` is **false**. Nothing goes below itself.
- If `cmp(a, b)` is true, `cmp(b, a)` is false.
- If `cmp(a, b)` and `cmp(b, c)`, then `cmp(a, c)`.
- If neither `cmp(a, b)` nor `cmp(b, a)`, call a and b equivalent. Equivalence is transitive.

The common bug is `<=` instead of `<`. It fails the first rule, because `a <= a` is true. A sort that gets such a rule can run past the end of the array or never finish. In a checking build, the library stops at once:

{{code: LNG-18/bad-cmp.run.md}}

The message says it directly: "comparison doesn't meet irreflexive requirements, assert(!(a < a))". The program only sorted 16 small numbers with `a <= b`. A release build might print "done", or it might crash, depending on the data, which makes the bug hard to see. The same rule holds for the comparator of a `priority_queue`, `set` and `map`.

**Removing an item from the middle.** A heap cannot do it. The usual trick is **lazy deletion**: do not remove the item, but note that it is dead, and throw it away when it reaches the top.

{{code: LNG-18/snippets.cpp region=pq-lazy}}

`dead[v]` counts how many copies of the value v have been "deleted" without leaving the heap. `smallestLive` pops the top while it is dead and reduces the counter, then reports the first live value. This works for numbers. For a shortest-path heap, the same idea appears as "skip an entry whose distance is larger than the best known".

### Why it works

A binary heap is a tree stored in an array, where each parent is **no lower** than its children (by the comparator). The top is always the top of the whole tree.

- **Push** puts the new item at the bottom and swaps it with its parent while the parent is lower. A tree with n items has about log₂ n levels, so a push takes at most that many swaps.
- **Pop** takes the top away, moves the last item to the top, and swaps it with its larger child while a child is higher. That is again at most log₂ n swaps.
- **Top** reads the first array cell.

A heap comparator must define a strict weak order. For example, using `>=` makes two equal priorities each rank below the other. That violates the algorithm’s precondition, so the behaviour is undefined. A program can appear to work on distinct keys and fail when ties arrive. For a min-heap of integers, use `greater<int>`, which returns false for equal values.

**Check on the tiny example.** `backup`, `email` and `alarm` all have priority 5. The comparator says `email` goes below `backup` (the same priority and a later arrival), and `alarm` goes below `email`. So the order backup, email, alarm is forced by the rule; nothing is left to chance. If the comparator checked priority only, the three tickets would be "equivalent", and the library would be free to give them in any order, which differs between machines.

### What it costs

| Operation | Time |
|---|---|
| `push` | O(log n) |
| `pop` | O(log n) |
| `top`, `empty`, `size` | O(1) |
| building from n items with the constructor `pq(first, last)` | O(n) |
| pushing n items one by one | O(n log n) |

Laaksonen measured `priority_queue` against `multiset` for 16 million operations: about 6 s against about 31 s, a factor of five [[book:GCP:82|(p. 68)]]. That is the price of keeping every item in order when you need only the front. A heap also uses less memory: it is a single `vector`, so there is no pointer per item.

### Example problem E1: the shortest job first

> **Problem.** One worker handles n jobs. Job i arrives at time `arrive[i]` and needs `dur[i]` time units. Whenever the worker is free, he starts the waiting job with the **shortest** duration (ties: earlier arrival, then smaller number). If nothing is waiting, he idles until the next job arrives. Print `id finish` for each job, in the order they are completed.
>
> Limits: n up to 2·10^5, times up to 10^9. Finish times can exceed 32 bits.

**Plan.**
1. Sort the jobs by arrival time.
2. Keep a clock `now` and a heap of the jobs that have arrived and are waiting.
3. If the heap is empty and the next job has not arrived, jump the clock to its arrival.
4. Push every job with `arrive <= now`.
5. Pop the best job, advance the clock by its duration, and print the job number and the new time.
6. Repeat n times.

The heap must put the **shortest** job on top, and break ties by arrival and then by number. This is the comparator in the picture: it says "a goes below b" when a has the **longer** duration.

{{code: LNG-18/shortestfirst.teach.cpp region=solve}}

`LongerFirst` is written as a struct. The first line compares durations and returns `a.dur > b.dur`: the longer job goes below. Only when the durations are equal does it look at arrival, and only when those are equal does it look at the id. All three tests use `>`, and none uses `>=`, so `cmp(a, a)` is false. Using `now` as a `long long` is needed, because 2·10^5 jobs of 10^9 each add up to 2·10^14.

The program was checked against a brute-force program that scans all waiting jobs for the best one each time, on 1,000 random small instances and 8 hand-made ones. The hand-made ones include one job, a job arriving after a long idle gap, two identical jobs (the tie rule), and a long job that is already running when a short one arrives (the worker does not stop).

**Cost.** Each job is pushed once and popped once, so O(n log n): about 2·10^5 × 18 × 2 = 7 million steps, plus the sort.

**Contest version.** A tuple of (duration, arrival, id) under `greater<>` gives exactly the same rule with no struct, because a tuple compares field by field.

{{code: LNG-18/shortestfirst.contest.cpp region=snippet}}

Both versions passed the same tests. Use the struct when a field has no natural order or when the rule is not "all fields ascending". Use the tuple when it is.

### Where the picture breaks

- **A chef can look at the whole rail.** A `priority_queue` shows only the top. It has no `begin()`, no `find`, no `erase`. If you need to peek at the second ticket or cancel a ticket, use a `set` of keys instead, which can do both at the price of a factor five.
- **A kitchen rule is read by people.** The library reads it by calling it on pairs of items. A rule that contradicts itself is not noticed in a release build, and the result is a wrong answer or a crash later.
- **A ticket does not change once it is on the rail.** A heap item does not change either. To change the priority of an item, push a new copy and mark the old one stale (lazy deletion).
- **Order of equal tickets.** When the rule says two tickets are equal, the kitchen takes them in any order. A heap is not **stable**: equal items come out in an order that you cannot predict. If it matters, add a field (such as an arrival number) to the rule.

### Mistakes and misconceptions

> [!watch] Expecting a min-heap by default
> `priority_queue<int>` gives the largest first. For the smallest, use `priority_queue<int, vector<int>, greater<int>>`. Smallest test: push 1 and 2; `top()` is 2 in the default heap.

> [!watch] Reading the comparator the wrong way round
> The comparator says "a goes below b". To put the **smallest** on top, "a goes below b" must hold when a is **larger**: `a > b`, which is what `greater` does. If your heap gives the wrong end, you wrote `<` where you meant `>`.

> [!watch] Using <= or >= in a comparator
> `return a.x <= b.x;` makes `cmp(a, a)` true, and the library may crash or loop on equal items. Use `<` and `>` only. The run above shows the library's own message.

> [!watch] Calling top or pop on an empty heap
> `pq.top()` on an empty queue is undefined behaviour. Check `!pq.empty()` first, as the lazy-deletion function does.

> [!watch] Overflowing a negated key
> Negating a value to get a min-heap fails for the most negative `int`. Use `greater` instead, or use a wider type.

> [!watch] Hoping for decrease-key
> There is no function to change the priority of an element in a `priority_queue`. Push a new copy, and skip the old one when it surfaces (lazy deletion).

> [!watch] A comparator that ignores a field
> If two items with different ids compare as equal, the heap may return them in any order, and the output may differ between machines. Add the field to the rule if the order of the output matters.

### Check yourself

**1. Predict the output.**
`priority_queue<int, vector<int>, greater<int>> pq; pq.push(5); pq.push(1); pq.push(3);` What do three `top(); pop();` calls print?

<details class="answer">
<summary>Show answer</summary>

1, then 3, then 5. `greater<int>` puts the smallest on top.

</details>

**2. Find the bug.**
A student writes `priority_queue<pair<int,int>> pq;` and pushes `{dist, node}` for a shortest-path search. The search finds the longest paths first. What is the fix?

<details class="answer">
<summary>Show answer</summary>

The default is a max-heap, so the largest distance is on top. Use `priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;`, or push `{-dist, node}` and negate on reading.

</details>

**3. Is it a valid comparator?**
A student writes `return a.cost <= b.cost;`. Which of the four rules does it break, and what can happen?

<details class="answer">
<summary>Show answer</summary>

It breaks the first rule: `cmp(a, a)` is true. A sort or a heap that gets two equal costs can read past the end of the array, loop, or crash. A checking build stops with "comparison doesn't meet irreflexive requirements". Fix: use `<`.

</details>

**4. Complexity.**
A program pushes 10^6 numbers into a `priority_queue` one by one, then pops them all. Roughly how many steps is that, and what is faster for the push part?

<details class="answer">
<summary>Show answer</summary>

About 10^6 × 20 for the pushes and 10^6 × 20 for the pops, around 4·10^7 steps. Building the queue from a whole vector with `priority_queue<int> pq(v.begin(), v.end());` costs O(n) instead of O(n log n) for the push part.

</details>

**5. Write the comparator.**
Items have fields `(deadline, cost)`. You want the item with the **earliest** deadline on top and, among equal deadlines, the **cheapest**. Write the comparator.

<details class="answer">
<summary>Show answer</summary>

Write a struct `Cmp` whose `operator()(const Item& a, const Item& b) const` first tests `if (a.deadline != b.deadline) return a.deadline > b.deadline;` and then returns `a.cost > b.cost;`.
Each `>` says "a goes below b when a is later (or dearer)", so the earliest and cheapest is on top.

</details>

**6. Lazy deletion.**
After `smallestLive` returns 4 and the program marks 4 as dead once (`dead[4] = 1`) without popping, what does the next call return if the heap holds 4, 4, 9?

<details class="answer">
<summary>Show answer</summary>

It returns 4. The top 4 is dead, so it is popped and the counter drops to 0. The next top is the other 4, which is live, so the function returns 4. Lazy deletion removes as many copies as are marked.

</details>

### Variants and extensions

- **Max-heap by key, min-heap by tie.** Mix directions in one comparator, as the kitchen rule does.
- `pq(first, last)` builds a heap in O(n).
- **Heaps for Dijkstra.** The same `greater` pair heap drives shortest-path search. Graph algorithms appear later in the ladder, and this section is where you learn the container.
- **Two heaps for a median.** A max-heap of the lower half and a min-heap of the upper half give a running median in O(log n) per number.
- **Writing your own heap** is a topic in [[DS-04]]. The library one is enough for nearly every contest.

### What to practise next

- **Drill 1:** write the min-heap of ints, the min-heap of pairs, and the struct comparator from memory, and test each with three equal items.
- **Drill 2:** change `LongerFirst` so the **longest** job runs first, and check the result by hand on two jobs.
- **Drill 3:** run `bad-cmp` with and without `-D_GLIBCXX_DEBUG` and write down the difference.

### Quick recap

- `priority_queue<T>` gives the largest first. `greater<T>` as the third argument gives the smallest first.
- A pair or a tuple compares field by field, so `greater<>` on it gives (smallest first, then smallest second).
- A comparator says "a goes below b". It must be a strict weak ordering: use `<` or `>` and never `<=` or `>=`.
- A lambda comparator needs `decltype` in the template and the lambda in the constructor.
- There is no erase or decrease-key. Use lazy deletion: mark and skip.
- `push` and `pop` are O(log n), `top` is O(1), and building from a range is O(n).
