---
id: LNG-16.06
title: "Recursion to loop"
level: L1
hard: false
prereqs: [LNG-16.05, LNG-10.02]
cues: ["recursion to loop", "iteration", "tail recursion", "explicit stack", "accumulator", "bottom-up", "bitmask loop", "own stack", "depth without recursion", "convert recursion", "iterative DFS"]
---

### When the shelf is too short

The last section ended with a problem: a recursion that needs a million levels cannot run, because the stack is too small. The idea behind the recursion may be perfectly good. What fails is the machinery that carries it out. The remedy is to carry it out yourself: replace the **call stack** by a loop and, where needed, a stack of your own.

Nearly every recursion can be turned into a loop. Some turn out easily. Others need a little care. This section shows four conversions, from the easiest to the most general, and how to test that the loop does the same as the recursion.

> [!picture]
> **Everyday picture: doing your own filing instead of asking an assistant.** An assistant keeps track of your unfinished jobs by themselves. When you hand over a job, they note where they left off, start the new one, and return to the old one later. That is recursion: the machine does the remembering. You can instead keep your own to-do list. You take the top item, do it, and write down any new items it creates. The list is a pile that you control, as large as your desk. The result is the same, and nobody runs out of assistant.
>
> | With an assistant | With your own list |
> |---|---|
> | The assistant remembers what is pending | you keep a `vector` of what is pending |
> | A new job is handed over | `push_back` the new item |
> | The job is finished, the assistant resumes | `back()`, then `pop_back()` |
> | The assistant's memory is small | the call stack is limited, 2 MB here |
> | Your own list is large | a `vector` lives on the heap and can hold millions |
> | Jobs with nothing pending after them | tail recursion: no list needed at all |

![Left, active calls go(0), go(1), go(3). Right, pending visits 2, 4, 3 with 3 next because the children were pushed in reverse.](img/loop.svg)

### The idea in plain words

A recursive function takes some parameters, does some work, and calls itself with new parameters. A loop can do this by itself if you keep the parameters in variables and **overwrite them** instead of making a new call. When the recursion has more to do *after* the call returns, you also need to remember what is pending, and that is the job of the explicit stack.

There are four cases, and they are listed in order of effort:

1. **Tail recursion:** nothing happens after the call. A loop with updated variables does the job.
2. **A recursion with an accumulator or a table:** compute the small values first, in a loop.
3. **A recursion over a structure** such as a tree: keep a `vector` of nodes still to be processed.
4. **A recursion that builds subsets:** count in binary with a bit mask.

### The precise version: tail recursion

Look again at Euclid's function:

```text
gcd(a, b):  if b == 0 return a;  return gcd(b, a % b);
```

The recursive call is the last thing that happens, and its result is returned unchanged. Nothing is waiting. So the old frame is not needed, and the "call" can reassign the parameters and jump back to the top.

{{code: LNG-16/snippets.cpp region=gcd-loop}}

The loop body is the recursive call, written as three assignments. `a, b = b, a % b` needs the old `a % b`, so it is first stored in `r`. The condition `b != 0` is the negated base case. When the loop ends, `a` holds the answer, which is what the base case returned.

The same recipe works for any tail-recursive function:

1. Make the parameters into ordinary variables.
2. Turn the base case into a loop condition: loop *while the base case does not apply*.
3. Replace the recursive call by assignments to the variables.
4. Return what the base case returned.

The sum is not tail recursive as it stands, because `n +` waits. But it can be written so that it is, by passing the sum so far as an extra parameter, called an **accumulator**:

{{code: LNG-16/snippets.cpp region=sum-tail}}

`sumTail(n, acc)` adds `n` to the running total and passes it on. The base case returns the total. Now the call is the last action. The loop version follows the recipe:

{{code: LNG-16/snippets.cpp region=sum-loop}}

Here the accumulator `s` is the variable that carries the work from one round to the next.

### The precise version: bottom-up

The plain recursion for Fibonacci asks for smaller values on the way down. A loop can compute them **first**, from the bottom, and keep only what the next step needs:

{{code: LNG-16/snippets.cpp region=fib-loop}}

`a` and `b` hold `F(i)` and `F(i + 1)`. Each round moves the pair forward by one. After `n` rounds, `a` is `F(n)`. This was in [[LNG-16.03]]. It is the loop version of a recursion with a table. Every recursion that fills a table of answers can be turned this way, going through the table from the smallest index to the largest, so that each answer is ready when needed. That is the bottom-up style of dynamic programming.

### Example 1: depth of every node in a tree

The recursive version of the "depth of each node" computation passes the depth down. Here `child[u]` lists the children of `u`, and node `0` is the root:

{{code: LNG-16/snippets.cpp region=depth-recursive}}

The recursive call is not the last action, because the loop over the children continues after each return. So this is not tail recursion, and the loop for it needs an **explicit stack**:

{{code: LNG-16/snippets.cpp region=depth-stack}}

The vector `todo` plays the role of the call stack. It holds nodes whose depth is set but whose children have not been looked at. The loop takes the last one, `back()`, removes it, and for each child sets its depth and pushes it. This replaces the recursive call `go(v)` by `todo.push_back(v)`.

Take the tree in the picture. Node `0` has children `1, 2`, and node `1` has children `3, 4`. Start with `todo = {0}`. Take `0` and push both children. With `todo = {1, 2}`, the loop takes `2` next. It has no children. Take `1`, push `3` and `4`, then visit `4` and `3`. The depths are `{0, 1, 1, 2, 2}`. The recursion gives the same depths.

There is one visible difference. The recursion visits child `1` first. The loop above pushes `1` and then `2`, so it takes `2` first. The depths still come out right. If you also need the same visiting order, push the children in reverse.

Try that change on the picture above. Push `2` and then `1`. Take `1` off the back and push its children `4` and then `3`. Now `todo` holds `[2, 4, 3]`, with `3` next. The recursive stack shows `[0, 1, 3]` as it enters `3`. Why are the other numbers different? The recursive calls remember the route here. The vector remembers the work still waiting.

This conversion is what saves the path of a million nodes from the last section. The `todo` vector lives on the heap and has room for millions of nodes. The program in [[LNG-16.05]] used exactly this loop on a path and finished without trouble.

> [!why]
> **Why the explicit stack gives the same results.** Each frame in the call stack records one thing that matters here: a node that is being processed. The recursion handles a node by setting the depth of every child and then handling the children. The loop does the same, with `todo` in place of the call stack: a node is on `todo` exactly when its depth is known and its children are still to be handled. Every node is pushed once, right after its depth has been set, and popped once, when its children are handled. When `todo` is empty, every node reachable from the root has had its depth set from its parent's depth plus one. That is the same assignment the recursion performs, node by node. Only the order of the handling differs, and the depth of a node depends only on its parent, never on the order. So the results are the same.

### Example 2: when the input is already in the right order

Often a tree is given as a list of parents, with each node's parent having a smaller number than the node itself. Then no recursion and no stack is needed at all. A parent is always processed before its children, so one loop in order is enough:

```text
for (int i = 1; i < n; ++i) depth[i] = depth[parent[i]] + 1;
```

This is the best case. If the structure of the input gives an order in which every item comes after what it depends on, use that order. This idea, to process things in an order that makes recursion unnecessary, returns in many topics: dynamic programming over a table, and shortest paths in graphs without cycles.

### The precise version: subsets by counting

The recursion for subsets from [[LNG-16.04]] decided one item at a time. There is a loop with the same effect: count from `0` to `2^n − 1`. Each number in binary is a pattern of bits, and bit `i` says whether item `i` is in the subset. Every pattern appears exactly once.

{{code: LNG-16/snippets.cpp region=mask-subsets}}

Take the items `{1, 2, 3, 4}` and the target `5`. Bit `i` of the mask stands for `item[i]`. Mask `0b0011` takes `item[0] = 1` and `item[1] = 2`, with sum `3`, so it does not count. The two masks that reach `5` are `0b1001`, the subset `{1, 4}`, and `0b0110`, the subset `{2, 3}`. So the count is `2`, which matches the recursion.

This loop is short, fast, and has no stack. Its limits: `n` must be below about 30, because the mask is an `int`, and you cannot prune a branch. The recursion can stop early when the sum goes over the target. The mask loop always tries all `2^n` patterns.

### Testing a conversion

Never trust a conversion because it "looks the same". Test it, using the recursion as the checker:

1. Write both versions.
2. Generate many small random inputs.
3. Compare the outputs. They must match on every input.

The stress tests for this topic did exactly this. Each recursive version was compared with a loop version and with a plain slow one, on 1,000 random inputs each. If you keep the recursion as the reference, the conversion can be as clever as you like, and a mismatch will show it at once.

### When to keep the recursion

A loop is not always better. Recursion is often shorter and easier to see to be right. Use it when the depth is small, for example `log n` in a halving, or at most a few thousand. Use it for backtracking, where the call stack *is* the state that you want to restore, and doing this by hand is complex and bug-prone. Convert to a loop when:

- the depth can reach `10^5` or more,
- the recursion is a simple chain or an accumulation (tail recursion), where the loop is as short,
- you need the speed of a tight loop and the calls are many.

### What it costs

A loop with variables takes `O(1)` extra memory, where the recursion takes `O(depth)` stack. An explicit stack takes `O(depth)` memory too, but on the heap, which is much larger, and a `vector` grows only as needed. The time is about the same. A loop is a little faster, because there is no frame to build for each call. For a million steps this is a few milliseconds.

### Where the picture breaks

Your own list needs discipline. The assistant never forgets a note. A programmer who keeps their own stack can forget to push something, push it twice, or pop it too early. Such mistakes give wrong answers quietly, where a recursion would be right by construction. That is the reason to test against the recursion.

Also, the to-do list shows only *what* is pending. If a job needs to do something *after* its children finish, such as adding up their results, the list must carry that fact as well. The simple stack in this section works because the depth is set on the way down. For work on the way up, you need to push a marker, or process the nodes in reverse order of their discovery. That is a topic for the graph articles.

### Common mistakes

> [!watch]
> **Reassigning in the wrong order.** Symptom: the gcd loop gives wrong answers. Cause: `a = b; b = a % b;` uses the new `a`. Fix: compute `r = a % b` first, or use `tie(a, b) = make_tuple(b, a % b)`.

> [!watch]
> **A loop condition that is the base case.** Symptom: the loop runs zero times, or forever. Cause: the base case was copied instead of its negation. Fix: loop *while the base case does not apply*.

> [!watch]
> **Forgetting to push the start.** Symptom: nothing happens. Cause: the explicit stack starts empty. Fix: `todo{0}` or `todo.push_back(start)` before the loop.

> [!watch]
> **Using** `back()` **after** `pop_back()`. Symptom: a crash or wrong node. Cause: the element was removed, and the reference is dangling. Fix: copy it first: `int u = todo.back(); todo.pop_back();`.

> [!watch]
> **A different visiting order than expected.** Symptom: output differs from the recursion in order, not in content. Cause: a stack hands out the last pushed item first. Fix: push the children in reverse order, or accept the order if it does not matter.

> [!watch]
> **A mask that overflows.** Symptom: no subsets or wrong ones for large `n`. Cause: `1 << n` with `n ≥ 31` overflows `int`. Fix: for `n` up to 62 use `1LL << n`, and for larger `n` the method is too slow anyway.

> [!watch]
> **Losing the work that comes after the call.** Symptom: the numbers are printed in the wrong order, or a factor is missing. Cause: the recursion calls first and prints on the way **back**. A plain loop has no way back. Fix: if something remains to be done after the call, collect it in a stack, or let the loop run in the other direction.

### Check yourself

1. **Q1:** Why can `gcd` be turned into a loop without a stack?

<details class="answer">
<summary>Show answer</summary>

The recursive call is its last action, and its result is returned unchanged. Nothing is pending, so no frame needs to be kept.

</details>

2. **Q2:** What does the loop condition of `gcdLoop` correspond to in the recursion?

<details class="answer">
<summary>Show answer</summary>

The negation of the base case. The recursion stops at `b == 0`, so the loop runs while `b != 0`.

</details>

3. **Q3:** In which order does the explicit-stack version visit the children of a node?

<details class="answer">
<summary>Show answer</summary>

In reverse: the last pushed child is taken first. Push the children in reverse order to get the order of the recursion.

</details>

4. **Q4:** The mask loop counts from `0` to `2^n − 1`. How many subsets does it visit for `n = 4`?

<details class="answer">
<summary>Show answer</summary>

Four bits give `2^4 = 16` masks. The loop visits 0 through 15 inclusive. Mask 0 selects nothing and mask 15 selects all four items.

</details>

5. **Q5:** Why do you test a conversion against the recursion?

<details class="answer">
<summary>Show answer</summary>

A manual stack is easy to get wrong in ways that quietly give wrong answers. The recursion is correct by construction on small inputs, so comparing on many random inputs reveals any mistake.

</details>

6. **Q6:** Write `sumTo(n)` as a loop. What takes the place of the values that wait on the stack?

<details class="answer">
<summary>Answer</summary>

`long long s = 0; for (int i = 1; i <= n; ++i) s += i;`. The variable `s` holds the sum so far, so nothing has to wait.

</details>

### Variants and extensions

- **Postorder with an explicit stack.** Work that must happen after the children are done is handled by pushing a marker, or by recording the visiting order and processing it backwards.
- **Queue in place of stack.** If the todo list is a queue (first in, first out), the walk goes level by level. That is breadth-first search ([[GR-01]]).
- **Recursion with memory.** A recursion with overlapping subproblems becomes a table filled in a loop. This is the core of dynamic programming.
- **Trampolines.** Some languages without tail call optimisation use a loop that calls small steps. In contests a plain `while` does the same.
- **Library help.** `std::stack` is the library's name for a `vector` used as a stack ([[LNG-17]]).

### What to practise next

- **Drill 1:** convert `digitSum` to a loop, and check it on `0`, `9`, `10` and `10^18`.
- **Drill 2:** write the loop version of `sumTo` and the tail-recursive one, and test all three on `n` up to 10.
- **Drill 3:** write a depth-first walk of a tree with an explicit stack that visits children in the same order as the recursion.

### Quick recap

- Every recursion can be replaced by a loop. The loop keeps what the stack kept.
- Tail recursion: overwrite the parameters, loop while the base case does not apply.
- Table-filling recursion: compute from the smallest index upwards.
- Tree recursion: use a `vector` as your own stack. It has no depth limit except memory.
- Subsets: count with a bit mask, for `n` below about 30.
- Test the loop against the recursion on many small random inputs.
- Keep the recursion when the depth is small and the code is clearer.
