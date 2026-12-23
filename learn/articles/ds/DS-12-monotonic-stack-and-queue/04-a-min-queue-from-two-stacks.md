---
id: DS-12.04
title: "A min-queue from two stacks"
level: L5
hard: false
prereqs: [DS-12.03]
cues: ["a min-queue from two stacks"]
---

> [!story]
> A service queue receives and removes requests in first-in, first-out order. Every request has a priority score, and a monitor asks for the minimum priority currently waiting. A basic queue provides the next request but cannot find the minimum without scanning it. We want push, pop and minimum operations while preserving the full queue, even when a value that is not currently a minimum must later be returned by a pop.

### The picture

> [!picture] Two piles for a service line
> New requests arrive on an incoming pile. When you need to serve the oldest request and the outgoing pile is empty, move the whole incoming pile onto the outgoing pile. The order reverses, placing the oldest request on top. Equip each pile with a note recording the smallest value in that pile at each depth.
>
> | In the situation | In the method |
> |---|---|
> | incoming pile | stack for new arrivals |
> | outgoing pile | stack with oldest item on top |
> | minimum note at each depth | prefix minimum of stack |
> | reversal when outgoing empty | transfer of queue order |

![Incoming stack and outgoing stack preserve FIFO order through a transfer; each stack stores a minimum alongside every entry.](img/04.svg)

### The idea in plain words

A minimum stack stores, with each pushed item, the minimum of all values from the bottom through that item. Reading the top note gives the minimum. When the top is popped, the previous note becomes valid again.

Two minimum stacks implement a minimum queue. Push new items onto the incoming stack. To pop, transfer everything to the outgoing stack only when it is empty. Pop from the outgoing stack. The overall minimum is the smaller of the minima of the two nonempty stacks.

### A tiny example by hand

Push values 5,2,7 in that order.

| Action | In stack bottom to top | Out stack bottom to top | Queue order | Minimum |
|---|---|---|---|---:|
| push 5 | 5 | empty | 5 | 5 |
| push 2 | 5,2 | empty | 5,2 | 2 |
| push 7 | 5,2,7 | empty | 5,2,7 | 2 |
| transfer | empty | 7,2,5 | 5,2,7 | 2 |
| pop | empty | 7,2 | 2,7 | 2 |
| push 1 | 1 | 7,2 | 2,7,1 | 1 |
| pop | 1 | 7 | 7,1 | 1 |

> [!pause] Which item is removed next after pushing one?
> The minimum is one but the queue's pop operation serves its oldest item.

The next item removed is two. A minimum queue must preserve normal FIFO removal, not turn into a priority queue. Its minimum is a separate observation of all currently stored items.

For the incoming stack [5,2,7], the stored prefix-minimum notes are [5,2,2]. If seven were popped from that stack, the remaining top note would still give two. If two were popped next, the new top note would give five.

### The precise version

Define a stack entry as a pair of its actual value and the minimum at this stack depth. To push x, compute min(x,oldTopMinimum) if the stack is nonempty. Otherwise its minimum is x. Append the pair. To pop, read and remove the last entry's value. Min reads its second component.

For a minimum queue, keep two such stacks. Push into in. On pop, if out is empty, repeatedly pop from in and push the returned value to out until in is empty. Then pop out. For min, handle empty stacks and return the smaller available minimum. If both are empty, no minimum exists.

{{code: DS-12/mono.hpp region=minqueue}}

The public queue methods throw an error for pop or min on an empty queue. The underlying MinStack requires nonempty checks from its caller before pop or min. Store each actual value in its entry because a normal queue may need to return items even after they stop being minimum candidates.

The related monotonic deque routine is shown here for comparison.

{{code: DS-12/mono.hpp region=window}}

That algorithm discards dominated candidates and depends on being able to manage the values by index as a moving window. It is not a full queue of all actual items. A two-stack minimum queue deliberately retains every queued value while supporting minimum efficiently.

### Why it works

For the minimum stack, the invariant is that each entry at depth d stores the minimum of all actual values from the bottom through that depth. It holds at the first push, where the single element is itself the minimum. For a new push, the minimum of the old stack and x is the minimum of the new stack, so the stored new note is correct. Earlier notes remain valid for their own prefixes. On a pop, the previous top becomes the entire remaining stack, whose stored note is already its minimum. Thus push, pop and minimum satisfy their contracts.

For the queue, let its logical order be the outgoing stack from top to bottom, followed by the incoming stack from bottom to top. That order corresponds to oldest-to-newest elements. It is empty at initialisation. Pushing x onto the incoming stack appends x to the logical order, preserving FIFO semantics.

If the outgoing stack is nonempty, its top is the oldest queued value, so popping it removes exactly the required item. If the outgoing stack is empty, every queued item is in the incoming stack, listed from oldest on bottom to newest on top. Transferring by repeatedly popping in and pushing out reverses their order: the newest lands at the bottom of out and the oldest at the top. The logical queue order is unchanged by the transfer. Popping from out now removes the oldest item.

Each minimum stack maintains the minimum of its own values regardless of the order in which they were pushed. All queue values are partitioned between the two stacks. Therefore the minimum of the whole queue equals the smaller of the two stack minima, ignoring an empty stack. This establishes correctness of all operations.

There is an amortised complexity proof as well. Each element is pushed into in once. A transfer can move it into out at most once, since elements never return to in. Eventually it may be popped from out once. Thus each element causes only a bounded number of stack operations over its entire lifetime. Individual pops can trigger many moves, but the total moves over a sequence are proportional to the number of inserted elements.

### What it costs

A minimum stack's push, pop and min each take O(1) time, ignoring occasional vector reallocation, which has amortised constant insertion cost. A minimum queue push and min also take amortised O(1). Pop can cost O(n) in the worst case for one operation if out is empty and in contains n items. Over q queue operations, the total transfer work is O(q), so pop takes O(1) amortised time.

The two stacks collectively contain exactly the queued values. Each entry stores two 64-bit quantities, actual value and cumulative minimum, so space is O(m) for current queue length m. Underlying vector capacity can remain allocated even after entries are removed. If memory is tight, consider the expected maximum queue length when allocating.

For a fixed sliding window, a monotonic deque often needs fewer entries because it can safely discard dominated candidates. A minimum queue keeps every item and provides full FIFO behaviour. Both support minimum in amortised constant time in their proper setting. Choose the structure according to the operations requested.

### Example problem E1: Streaming window minima

Read temperatures [6,4,7,3,5] with fixed window length three. Push six, four, seven. The minimum queue reports four. Pop the oldest six, transferring from in to out as needed. Push three; current queue order becomes 4,7,3 and minimum is three. Pop four. Push five; queue becomes 7,3,5, minimum three. The sequence of reported minima is 4,3,3.

This matches a monotonic deque. The difference is internal: the queue never loses a value early. The value seven remains until it actually leaves FIFO order even though a newer smaller three exists. If the task also asks to print every expired value, the full minimum queue naturally provides it.

### Example problem E2: Processing tasks with repeated minima

Push requests with scores 2,2,8. The minimum is two. Pop the first two; the minimum must still be two because the second occurrence remains. Pop that occurrence; the minimum becomes eight. A minimum queue handles duplicate values without a special tie rule because it stores every occurrence separately.

A possible faulty implementation keeps only one global minimum value and resets it to a huge sentinel whenever the popped value equals that minimum. In this example that reset would forget the second two. The per-stack minimum notes avoid the problem by describing all values at each stack depth rather than only the most recent minimum occurrence.

If a task asks for maximum instead of minimum, keep cumulative maxima in each stack and combine using max. More generally, associative aggregate operations such as sum or gcd can be maintained within a two-stack queue. If the aggregate is order-sensitive, the direction of combination matters: in represents bottom-to-top queue order, out represents top-to-bottom queue order. The min operation is commutative, so this subtlety is hidden in our example.

### Example problem E3: When arbitrary deletion is requested

A task queries the minimum of a collection and can delete an arbitrary specified element rather than only the oldest. A two-stack minimum queue does not support that deletion efficiently because the item might be buried inside either stack. Its correctness and amortised proof are tied to FIFO order.

An ordered multiset or suitable indexed tree may be better. A min-heap with delayed deletions may also work when deletion rules and duplicate identities are handled carefully. Again, the right choice is determined by the queue/collection operations, not by which code was most recently learned.

### Where the picture breaks

Two piles allow items to be served in the correct order only because the incoming stack is transferred when the outgoing stack is empty. Moving items onto a nonempty outgoing stack would put newer requests ahead of older ones. The structure supports FIFO pop, not arbitrary removal.

### Mistakes and misconceptions

> [!watch] Moving everything at each pop
> If you carry all items over and back for every pop, `n` pops cost `n²`. Move only when the outgoing stack is empty. Then each item is pushed twice and popped twice in its whole life.

> [!watch] Moving while the outgoing stack still holds items
> Out holds 5, the oldest. Now 7 is moved on top of it, and the next pop returns 7 before 5. The queue is out of order. Move only onto an empty stack.

> [!watch] One minimum per stack
> Push 5, then 2, and note "minimum 2". After popping 2 you need the 5 again, but the note is overwritten. Give each entry its own note, the minimum of everything up to it. The entry below still knows its own.

> [!watch] Popping the minimum
> The queue holds 5, 2, 7, and the minimum is 2. A pop removes the **5**, the oldest one. If you remove the 2, you have built a priority queue. Here you may ask for the minimum, but not take it out.

> [!watch] Merging equal values
> The queue holds 2, 2. After one pop the minimum is still 2. If you stored equal values only once, the queue would now be empty. Each item keeps its own entry.

> [!watch] Reading the minimum of an empty stack
> Often one of the stacks is empty, for example right after a transfer. Its top note does not exist. Use "infinity" for an empty stack, then `min` of both gives the right value. If both are empty, there is no minimum at all.

> [!watch] Promising constant time for each call
> After 100,000 insertions the first removal moves all of them. This single call takes 100,000 steps, the following ones take one each. "Constant" holds only on average over all calls. In a game loop with a time limit per step that matters.

### Check yourself

Why record the minimum at each stack depth?

<details class="answer">
<summary>Restore old aggregate</summary>

When the top is removed, the element below becomes the top. The minimum of everything up to there was stored with it, so nothing has to be searched.

</details>

When do we transfer in to out?

<details class="answer">
<summary>Outgoing empty</summary>

Only when pop needs an element and the outgoing stack is empty.

</details>

Why is the next out top the oldest?

<details class="answer">
<summary>Reverse order</summary>

The oldest incoming element was at the bottom, so it is transferred last and becomes the top.

</details>

How is the queue minimum calculated?

<details class="answer">
<summary>Two partitions</summary>

The smaller of the two top notes. An empty stack counts as infinity.

</details>

Can a single pop move all current values?

<details class="answer">
<summary>Amortised bound</summary>

Yes. Each value is transferred at most once over the sequence.

</details>

Does this support removing an arbitrary interior value?

<details class="answer">
<summary>FIFO restriction</summary>

No. The two stacks only allow removal at the front. For any element you need, for example, a `multiset`, with `log n` per operation.

</details>

### Change one thing

After the sample pushes 5,2,7 and pops five, push another two. The queue is 2,7,2. Pop the first two: the minimum remains two because the final two is still present in the incoming stack.

### Variants and extensions

A two-stack aggregate queue can support other associative operations by preserving the correct direction of each stack's summaries. For minimum and maximum, commutativity makes the combination straightforward.

### Verified program outputs

These are real outputs of the finished program. Cover the last column and try a row yourself.

{{trace: DS-12/04.trace.md}}

### Quick recap

Store a prefix minimum per stack entry. Reverse incoming items into the outgoing stack only when required. FIFO order is preserved and the whole minimum combines the two stack minima in amortised constant time.
