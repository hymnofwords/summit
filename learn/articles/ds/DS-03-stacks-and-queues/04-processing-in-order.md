---
id: DS-03.04
title: "Processing in order"
level: L2
hard: false
prereqs: [DS-03.03]
cues: ["processing in order", "first come first served", "queue simulation", "single server", "round robin", "time slice", "back of the line", "process by layers", "fewest steps with a queue", "breadth first idea", "deque for both ends", "events in order of arrival", "waiting time", "who is next", "simulate a line"]
---

### Oldest first

The stack's job is "deal with the newest unfinished thing". The queue's job is the opposite: **deal with whatever has waited longest**. Any statement that says *first come, first served*, *in order of arrival*, *take turns* or *process the events in the order given* is describing a queue.

Queues solve three kinds of problem, and this section gives one small example of each:

1. **Serving a line.** Customers arrive, wait, get served, and leave. You are asked when each one finishes or how long each one waited.
2. **Taking turns.** Several jobs share one worker. Each gets a short turn, and if it is not done, it goes to the **back of the line**. This is called **round robin**.
3. **Exploring by layers.** Start from one situation. Everything you can reach in one step goes in the queue, then everything reachable in two steps, and so on. Because a queue serves the oldest first, the layers come out in order, so the first time you reach something is the **fewest** steps. This is the idea of breadth-first search, which comes back in the graph articles ([[GR-02]]).

The deque (a queue that works at both ends) completes the picture, for problems where items are added at the front *and* at the back.

> [!picture]
> **Everyday picture: the ticket counter at a deli.** You take a numbered ticket as you arrive. The screen shows which number is being served. The person with the lowest number is served next, whoever is standing nearest. Tickets are served in the order they were handed out, and a new ticket always goes to the end. For round robin, imagine a counter that serves each person for one minute at most, and then sends them to the back of the line if they still want more.
>
> | At the deli | In the program |
> |---|---|
> | taking a ticket | `push(customer)` |
> | the line of tickets | the queue |
> | the lowest number is served | `front()` then `pop()` |
> | a customer who is done leaves | the item is not pushed back |
> | a customer with more to buy rejoins | `push` the same customer again at the back |
> | the counter sits idle until someone arrives | the clock jumps to the next arrival time |
> | a ticket number never repeats | each item is in the queue at most once at a time |

![A line of tickets 41 to 45 in front of a counter with 41 being served, and below it a round robin line A, B, C in which A gets a turn and then joins the back of the line again.](img/deli.svg)

### The idea in plain words

**Serving a line.** Customers come with an arrival time and a service time, sorted by arrival. One till serves one customer at a time, in the order they arrived. When does each one finish?

The queue holds the customers who have arrived and are still waiting. The clock `now` is the time the till becomes free.

1. If nobody is waiting, the till is idle: jump `now` forward to the next arrival.
2. Everybody who has arrived by `now` joins the queue.
3. Take the front customer. They finish at `now + service time`. Set `now` to that.
4. Repeat.

For arrival times `0 1 2 10 11` and service times `4 2 3 1 5`, customer 1 finishes at 4. Customers 2 and 3 arrived during that time and wait: customer 2 is served from 4 to 6, customer 3 from 6 to 9. The till is then idle until time 10, when customer 4 arrives; they finish at 11, when customer 5, who arrived at 11, starts and ends at 16. The waiting times (time between arriving and starting) are 0, 3, 4, 0, 0.

There is also a one-line formula: customer `i` starts at `max(arrival_i, finish of customer i − 1)`, because the till cannot start before they arrive or before it is free. It gives the same answers, and the demo uses it as a second opinion. The queue version is worth knowing because it **generalises**: with two tills, priorities, or breaks, the formula breaks and the queue simulation still works.

**Round robin.** Each job has an amount of work left. The worker gives each job at most `slice` units of time. If the job still has work left, it goes to the back of the queue.

1. Put all jobs in the queue in their original order.
2. Take the front job `j`. Let it run `min(slice, left[j])`. Add that to `now`.
3. If `left[j]` is now 0, record `finish[j] = now`. Otherwise push `j` at the back.

For jobs needing `5 3 8 2` units and a slice of 3:

| turn | job | runs | now | left after | result |
|---:|---:|---:|---:|---:|---|
| 1 | 1 | 3 | 3 | 2 | back of the line |
| 2 | 2 | 3 | 6 | 0 | done at 6 |
| 3 | 3 | 3 | 9 | 5 | back of the line |
| 4 | 4 | 2 | 11 | 0 | done at 11 |
| 5 | 1 | 2 | 13 | 0 | done at 13 |
| 6 | 3 | 3 | 16 | 2 | back of the line |
| 7 | 3 | 2 | 18 | 0 | done at 18 |

The queue is what makes the turns fair: nobody gets a second turn before everyone else has had one.

**Layers.** How many steps does it take to get from the number 1 to a target `t`, if one step is *add 1* and another is *double*? Start with 1 in the queue, at 0 steps. Take a value `v` from the front; its neighbours are `v + 1` and `2v`. If a neighbour has not been seen, record `steps = steps[v] + 1` and push it. The first time a value is reached, it is by the fewest steps.

Why the first visit is the best one: the queue holds values in non-decreasing order of steps. When a value is taken out, everything with fewer steps has already been taken out, and everything it produces has one more step than it has, which is at least as many as anything already waiting. So values arrive in order of steps, and the first arrival is the cheapest.

For 7 the fewest is 4 steps: `1 → 2 → 3 → 6 → 7`. For 100 it is 8.

Layers of this kind, where every move costs the same, are the first and simplest use of a queue for search. When moves have different costs you need a priority queue ([[DS-04]]).

**Both ends: the deque.** A train grows at the front and the back. Each new car goes to the front (`F`) or to the back (`B`). With cars `1 2 3 4 5` and the instructions `B B F F B` the train ends as `4 3 1 2 5`: car 1 starts the train, car 2 goes behind it, car 3 goes in front, car 4 goes in front of that, car 5 goes at the back. A deque does each in `O(1)`. A plain `vector` would need to shift everything for `F` (it costs `O(n)` each).

### The precise version

One till, customers in order of arrival, with a queue of the waiting ones:

{{code: DS-03/inorder.cpp region=single-till}}

Round robin with a time slice:

{{code: DS-03/inorder.cpp region=round-robin}}

Fewest steps by layers:

{{code: DS-03/inorder.cpp region=by-layers}}

And the deque at both ends:

{{code: DS-03/inorder.cpp region=both-ends}}

{{trace: DS-03/inorder.trace.md}}

The first table lists five customers with their arrival, service, finish and waiting times: `4, 6, 9, 11, 16` and waits `0, 3, 4, 0, 0`. The round robin table gives finish times `13, 6, 18, 11` for jobs needing `5 3 8 2`. The steps table shows that 7 needs 4 steps and 100 needs 8. Then the train `4 3 1 2 5` appears. The last line reports that each of the four helpers matched an independent method on 4000 random cases: the closed formula for the till, a repeated sweep for round robin, the formula "number of binary digits − 1 + number of ones − 1" for the steps, and a `vector` insert for the train.

### Example 1 · Reading the till simulation

Use the arrival times `0 1 2 10 11` and service times `4 2 3 1 5`.

| now | queue before serving | served | finishes |
|---:|---|---|---:|
| 0 | 1 | customer 1 | 4 |
| 4 | 2, 3 (both arrived by 4) | customer 2 | 6 |
| 6 | 3 | customer 3 | 9 |
| 9 | empty, so jump to 10 | | |
| 10 | 4 | customer 4 | 11 |
| 11 | 5 | customer 5 | 16 |

The jump from 9 to 10 is the idle moment: the line is empty and the till waits. Forgetting that jump is the most common mistake in this kind of simulation.

### Example 2 · Why take turns at all

Why not serve the jobs one after another in their original order? Because round robin has a different goal: nobody waits long for a first turn, and short jobs leave early. In the example, job 4 needs only 2 units and finishes at time 11. Served one after another, it would have to wait for the other three jobs and finish at `5 + 3 + 8 + 2 = 18`. The queue gives the short job a chance to leave early without the program knowing which jobs are short.

Another point: the number of turns is at most `(sum of all work) / 1` in the worst case, so for a slice of 1 and total work `W` the simulation has `W` steps. If `W` is huge, simulate it by rounds instead, or use arithmetic ([[ADH-02]]).

### Example 3 · The deque and the layers together

A grid or a map is explored by layers with a queue, but if some moves cost 0 and others cost 1, a **deque** does it: a cost-0 neighbour goes to the **front**, a cost-1 neighbour goes to the back, so the front of the deque always holds the cheapest unfinished place. This "0-1 search" is an example of a problem where a deque is the right structure. The idea is only previewed here; the graph articles use it ([[GR-03]]).

> [!why]
> **Why a queue gives fairness and shortest layers.** A queue never lets a newcomer overtake someone who arrived earlier. That one rule is exactly "first come, first served", and it also keeps layers apart: all the values reached in `k` steps are put in the queue before any value reached in `k + 1` steps, and they come out in the same order. Fairness and layering are the same property seen from two sides. If you replace the queue with a stack, the same code explores *deeply* instead of *by layers*, and the first value found is no longer the one with the fewest steps.

### What it costs

| Task | Time | Memory |
|---|---|---|
| serve `n` customers with a queue | `O(n)` | `O(n)` |
| round robin, total work `W`, slice `s` | `O(W / s + n)` turns | `O(n)` |
| fewest steps to `t` | `O(t)` | `O(t)` |
| deque, `n` operations | `O(n)` | `O(n)` |

Times and finish times can be large (a customer who takes `10^9` after 10^5 others): use `long long`.

### Where the picture breaks

- **People at a deli leave.** A customer may give up and walk away from the middle of the line. A queue cannot remove from the middle in `O(1)`. If that is part of the problem, mark the item as "cancelled" and skip it when it reaches the front.
- **A deli has one counter.** Real systems have several servers, and then "who is free first" is answered by a priority queue of finish times ([[DS-04]]).
- **Tickets are in order.** The simulation needs the customers sorted by arrival. If they come in another order, sort first ([[LNG-15]]).
- **A round robin turn takes real time.** In a program the time is a plain number, and a turn of 3 units costs nothing to simulate. If the slice is tiny and the work is huge, the number of turns is huge, and the simulation is too slow.
- **A layer in the picture has the same cost for each step.** Layers by queue only work when every step costs the same. With different costs the first arrival at a value is not always the cheapest.

### Common mistakes

> [!watch]
> **Forgetting the idle jump.** Symptom: waiting times come out negative or too small after a gap in the arrivals. Cause: `now` was not moved to the next arrival when the queue was empty. Fix: if the queue is empty, set `now = max(now, arrival of the next customer)` before serving.

> [!watch]
> **Adding customers to the queue too late.** Symptom: a customer who arrived during a long service is served out of order. Cause: arrivals were pushed only at the start of each step, using the time before the service. Fix: push everybody with arrival `≤ now` after updating `now`, before taking the next front.

> [!watch]
> **Putting a finished job back.** Symptom: an infinite loop in round robin. Cause: the job was pushed back even when its work was 0. Fix: push back only if `left > 0`.

> [!watch]
> **Marking a value as seen too late in the layers.** Symptom: the program is slow or runs out of memory because the same value enters the queue many times. Cause: the "seen" mark was set when the value was taken out, not when it was pushed. Fix: set it at the moment of pushing.

> [!watch]
> **Using a vector's** `erase(begin())` **as the pop.** Symptom: a time limit exceeded for `10^5` items. Cause: each erase shifts every other item. Fix: use `std::queue` or `std::deque`.

> [!watch]
> **Using** `int` **for times.** Symptom: negative finish times on large inputs. Cause: the sum of service times passed `2·10^9`. Fix: `long long` for every time.

> [!watch] **Asking for the size while the queue changes.** Symptom: levels in a layer-by-layer search are mixed. Cause: `for (int i = 0; i < q.size(); ++i)` pops and pushes inside, so the limit moves. Fix: store it first: `int k = q.size();`, and then handle exactly `k` items. These are the items of one layer.


### Check yourself

1. **Q1:** One till. Customers arrive at times `0 0 5` and need `3 3 1`. When does each finish?

<details class="answer">
<summary>Show answer</summary>

Customer 1: 0 to 3. Customer 2: 3 to 6. Customer 3 arrived at 5, the till is busy until 6, so they start at 6 and finish at 7. The finish times are 3, 6 and 7.

</details>

2. **Q2:** Round robin with slice 2 on jobs needing `3 1 4`. When does each finish?

<details class="answer">
<summary>Show answer</summary>

Job 1 runs 2 (now 2, left 1, back). Job 2 runs 1 (now 3, done at 3). Job 3 runs 2 (now 5, left 2, back). Job 1 runs 1 (now 6, done at 6). Job 3 runs 2 (now 8, done at 8). Finish times: 6, 3, 8.

</details>

3. **Q3:** What is the fewest number of steps from 1 to 6, using "add 1" and "double"?

<details class="answer">
<summary>Show answer</summary>

Three steps suffice via `1 → 2 → 3 → 6`. To see why two cannot work, either first move gives 2. From 2 the second move can only reach 3 or 4. So 6 first appears at distance 3.

</details>

4. **Q4:** What would the train be for the instructions `F F B` and cars `1 2 3`?

<details class="answer">
<summary>Show answer</summary>

Car 1 starts it, car 2 goes to the front, and car 3 goes to the back: `2 1 3`.

</details>

5. **Q5:** Why does the first visit to a value in the layers search give the fewest steps?

<details class="answer">
<summary>Show answer</summary>

The queue releases values in order of steps used. When a value is first reached, every value with fewer steps has already been processed, so no cheaper route can appear later.

</details>

6. **Q6:** Five children stand in a circle, and every second one leaves: 2, 4, … Who is left last? How do you play this with a queue?

<details class="answer">
<summary>Answer</summary>

Child 3. Move the front child to the back, then remove the next front child, and repeat until one is left. They leave in the order 2, 4, 1, 5.

</details>

### Variants and extensions

- **Several servers.** Keep a priority queue of the times at which each server becomes free ([[DS-04]]).
- **Breadth-first search.** The layers idea on a graph or grid is the standard shortest-path method for equal costs ([[GR-02]], [[GR-03]]).
- **Queues in simulations.** Many simulation problems are "process the events in the order given" ([[ADH-02]]).
- **Two stacks for a queue.** A queue can be built from two stacks, which is useful when you also need a minimum ([[DS-03.06]]).
- **A fixed-size window.** A queue that never holds more than `k` items is the window of the sliding-window problems ([[SRC-02]], [[DS-12]]).
- **Ring buffers.** When memory is tight and the queue has a known maximum length, the ring of [[DS-03.01]] avoids all allocation.

### What to practise next

- **Drill 1:** by hand, run the till simulation for arrivals `0 2 3` and services `5 1 1`, writing `now` and the queue at every step.
- **Drill 2:** write the round robin and test it against the "sweep over the jobs again and again" version on random inputs ([[CON-03.07]]).
- **Drill 3:** add a second till, so that the next customer goes to whichever till is free first.

### Quick recap

- A queue serves the item that has waited longest: first come, first served.
- Serving a line: push the arrivals up to `now`, jump the clock when nobody waits, serve the front.
- Round robin: run the front job for at most one slice, and push it to the back if it is not done.
- Layers: push neighbours when first seen; the first visit is the fewest steps because the queue keeps layers in order.
- A deque handles growth at both ends in `O(1)`.
- Use `long long` for times, and never erase from the front of a vector.
