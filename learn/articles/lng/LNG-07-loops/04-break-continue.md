---
id: LNG-07.04
title: "Break/continue"
level: L1
hard: false
prereqs: [LNG-07.03]
cues: ["break vs continue","skip this item","stop at sentinel","early exit","stuck while loop","multiple test cases"]
---

> [!story] One damaged parcel, one blocked door
> A van has room for ten units of weight. The parcels arrive in a fixed order. A damaged parcel goes to the repair desk. An intact parcel that will not fit blocks the doorway. Nobody behind it can get through. Both parcels stay out of the van. Should your program treat them the same way?

That last question is the reason C++ has two different ways to interrupt a loop. When a parcel is damaged, the next parcel still matters. When the doorway is blocked, the rest of the line cannot affect the answer. The decision concerns what happens **after** the current item.

A `continue` skips the rest of the current trip. A `break` leaves the nearest enclosing loop when used directly inside it. Neither instruction undoes work you already performed. If you have changed the remaining space, that change survives either instruction.

### Draw the two destinations

> [!picture] Two signs in the loading bay
> The repair desk has a side door. The full van has a shutter. A parcel sent through the side door leaves the lane open. Closing the shutter ends this shipment.
>
> | Sign | Program action |
> |---|---|
> | Damaged, send to repair | `continue` skips the loading lines |
> | Shutter closed | `break` goes to the code after the loop |
> | Load | Reduce space and increase the count |
> | Call the next parcel | Run the normal update and test |

![A damaged parcel takes the update path. A blocked doorway takes the exit path. A loaded parcel also uses the update path.](img/routes.svg)

**Where the picture breaks.** Parcels in a real queue might be rearranged. This task forbids rearranging. C++ does not know about the doorway rule. Your code chooses whether to consider later items. In a different problem a heavy parcel might be put aside while lighter parcels are still allowed through.

### Understand exactly where control goes

In a counting loop, the order is start, test, body, update, test again. Suppose the first line inside the body reads a weight. A `continue` after that read leaves the remaining lines of the body untouched. In a `for` loop it proceeds to the update. Only then does it test the condition again. That is why the position still advances past a damaged parcel.

A `while` loop has no separate update slot. A `continue` goes straight to its condition. If the only update appears at the bottom of the body, the skipped update never runs. This difference explains many programs that appear to freeze on a particular input.

In a `do` loop a `continue` goes to the bottom condition. The condition still decides whether to run another trip. It does not send you directly to the first instruction of the body.

A `break` in any of these loops skips the rest of the body, the update and the next test. Execution resumes at the first instruction after the loop. If the program must remember why it stopped, record that information before leaving. A `return` inside `main` would end the program and could skip the required final report.

| Action inside the body | `for` | `while` | `do` |
|---|---|---|---|
| Reach the end | Update, then test | Test | Bottom test |
| `continue` | Update, then test | Test | Bottom test |
| `break` | Exit | Exit | Exit |

### Example 1 · A full van is not the ending condition

Our input begins with the number of entries `n` and the starting space. Each following integer describes a parcel or a signal. A value of minus one means damage. A zero is a closing signal. A positive number is the weight of an intact parcel.

The van begins with space 10. The entries are 3, minus one, 2, 5, 1 and 0. Before reading the trace, ask yourself which entry actually stops the program. The contract says to stop on the first closing signal or the first intact parcel that is too heavy.

{{trace: LNG-07/cargo.trace.md}}

The first parcel leaves seven units free. The second uses no space and takes no place in the count. The third leaves five. The fourth fits exactly. We must still consider the next entry because the task asks for the position of the event that ends the process. An empty van and a full van follow the same rule for recognizing a damaged package or a closing signal.

At position five, a parcel of weight one cannot fit in zero space. Its position is recorded. We leave the loop before loading it. There is no sixth row. The program never reads the closing signal because the result was already fixed.

> [!pause] Replace one weight
> Change the fifth entry to minus one. The loaded count and free space stay the same. Which part of the report changes?

The damage is ignored. This time the program reaches the closing signal at position six, so the final field changes from five to six. A solution that stops as soon as the van fills gives the same wrong position on both inputs.

### Translate the contract one decision at a time

Use positions starting at one. If the loop processes all entries without hitting a stop event, report zero for the stop position. The maximum number of entries is 1,000. Initial space lies between zero and 10,000. A positive parcel weighs at most 10,000. There is exactly one shipment in the input.

```pseudo
start with no loaded parcels and no stop position
for each position from one through n
    read the entry at this position
    if damaged, skip the rest of this trip
    if closing or too heavy
        remember this position
        leave the loop
    use the space and count the parcel
print loaded count, remaining space and stop position
```

Put the special cases before the ordinary work. Once the damaged case and both stopping cases have been handled, the only possible value is a positive weight that fits. This is a useful way to design a loop. Each early decision narrows the set of possibilities for the lines that follow.

### Example 2 · Implement one shipment

```input
6 10
3 -1 2 5 1 0
```

```output
3 0 5
```

{{code: LNG-07/cargo.teach.cpp}}

The first two integers tell us how many entries may arrive and how much space is available. Set `loaded` to zero because nothing has been accepted. Set `stoppedAt` to zero because no real entry has position zero. This spare value lets us distinguish normal completion from stopping on the final entry.

The header starts at one and allows position `n`. It counts inspected entries, including damaged ones. Read the weight before any branch. The first branch handles minus one by skipping to the update. We never subtract a negative number from the remaining space.

The second branch uses OR. Either a zero signal or a weight greater than the remaining capacity is enough to finish. Save the position and leave. The remaining two lines run only after both guards have allowed loading. Decrease the space and increase the loaded count together. The final print is outside the braces, so every route reaches it.

### Why you can stop here

> [!why] Separate the processed prefix from the unseen tail
> A prefix is the part of the sequence from its beginning up to some point. At the start of each trip the earlier prefix contains no stop event. Every positive parcel in it has been loaded. The reported free space is the initial capacity minus their total weight.

Before the first trip, the prefix is empty. The count and capacity are right. On a damaged entry the rule calls for no load. Leaving the two variables unchanged preserves the promise. The header advances the position even though the body ended early.

If the weight is positive and fits, subtracting it leaves nonnegative space. Increasing the count records exactly one new load. That restores the promise for the longer prefix. If we see a stop event, the promise tells us that no earlier entry stopped us. The current position is therefore the first such event. Later entries cannot change the answer under the fixed-order rule.

On the sample, before position five the accepted weights are 3, 2 and 5. They add to the initial capacity. No earlier entry was too heavy. This verifies both parts of the promise at the most interesting row.

The position advances once per ordinary or skipped trip. It either passes `n` or we leave earlier. If `k` entries were inspected, the work is `O(k + 1)`. The largest possible `k` is `n`. Extra space is `O(1)`. The remaining capacity stays within its starting range. The loaded count and stop position cannot exceed 1,000.

{{code: LNG-07/cargo.contest.cpp}}

This version uses `w < 0` for damage because the input contract allows exactly one negative value. The test `!w` means the value is zero. If a future task assigns several meanings to negative inputs, use explicit comparisons again. A short condition is valid only while it expresses the full contract.

### Example 3 · Repair a loop that never advances

Suppose you have a counter starting at zero. You want to print the odd numbers below five. Read this flawed plan and stop at the first line that repeats forever.

```pseudo
set i to zero
while i is less than five
    if i is even, continue
    print i
    add one to i
```

Zero is even. The skip returns to the condition. The condition still sees zero, and the increment has never run. No output appears. Waiting longer cannot change the result.

There are several sound repairs. Put the increment in a `for` update so every `continue` goes through it. Or keep the `while` and place the print inside an “if odd” branch. Then leave the increment outside that branch. A third solution starts at one and advances by two. That visits only the required numbers. Prefer the third when the entire sequence can be described directly.

### What happens to input you did not read?

Imagine a file containing two shipments, each with a count followed by that many weights. You stop on the first weight of the first shipment. The next unread number still belongs to the first shipment. If you read it as the size of the second shipment, the rest of the file becomes misaligned.

One repair is to keep reading exactly `n` weights and stop updating the answer after a stop event. Read the next weight first. If the saved stop position is nonzero, immediately continue. The remaining lines see only entries that might affect the answer. You have separated consuming the input from making decisions about it.

Another option is to read and discard the exact number left after the stopping position. The right choice depends on what the input promises. A stream ending at a special signal might not contain any extra entries to discard. Never guess how many tokens remain.

### Six short counterexamples

> [!watch] Swap skip and stop
> With space 5 and entries minus one, 4, a break on damage misses the second parcel. Exactly one parcel should be loaded.

> [!watch] Skip an overweight parcel
> With space 3 and entries 4, 1, a continue on the first entry loads the second illegally. The stop position must be one.

> [!watch] Reject an exact fit
> With space 4 and one weight 4, a test using `>=` stops incorrectly. The correct output is `1 0 0`.

> [!watch] Count before you decide
> One damaged parcel must leave the count at zero. Updating the count before the guard cannot be repaired by `continue`. The instruction never rolls back earlier changes.

> [!watch] Record after leaving
> The very first entry is a closing signal. The stop position should be 1, but the program prints 0. The line `stop = i;` stands behind `break;` in the same block, so it never runs. Save everything that you need first, and write `break;` as the last line.

> [!watch] Exit the wrong construct
> A `break` inside a `switch` inside a loop ends the switch. The next statement of the loop body may still run. In nested loops a direct `break` leaves only the innermost loop. Draw a box around the construct you intend to leave.

> [!watch] Forget to lower the remaining space
> With space 6 and entries 4, 4, only the first parcel fits. If you compare each one with the old space 6, both are loaded. After each loaded parcel, subtract its weight. The next test must see what is left.

### Check yourself

**1. What is the result for space 6 and weights 2, minus one, 4?**

<details class="answer">
<summary>Check the stop field</summary>

The result is `2 0 0`. Loading 2 leaves 4 units. The damaged parcel `−1` uses no space, and the last parcel fits exactly. Two parcels were loaded, no space remains, and the stop position is 0 because the input ended without a closing signal or an oversized parcel.

</details>

**2. What happens if the first weight is zero and space is also zero?**

<details class="answer">
<summary>Identify the signal</summary>

The output is `0 0 1`. The closing signal is meaningful even though no weight could fit.

</details>

**3. Does a skipped position still count toward the limit of a for loop?**

<details class="answer">
<summary>Follow the next instruction</summary>

Yes, for this header. The position update still executes. The separate number of loaded parcels does not change.

</details>

**4. Can you leave as soon as you see the first positive value when asked for the largest positive value?**

<details class="answer">
<summary>Try appending a value</summary>

No. A later value could be larger. An early exit is valid if a proven upper bound has already been attained and no other answer depends on the rest.

</details>

**5. How would you handle an unknown number of parcels ending at a zero signal or end of file?**

<details class="answer">
<summary>Let the read control entry</summary>

Use `while (cin >> weight)` and increment the inspected position once after each successful read, before any skip. Keep the zero and capacity checks inside. A failed read never enters the body.

</details>

**6. Why can** `continue` **turn a** `while` **loop into an endless one, although the same line is harmless in a** `for` **loop?**

<details class="answer">
<summary>Answer</summary>

In a `for` loop the update in the header still runs. In a `while` loop, `continue` jumps over the update at the end of the body, and the same item is tested again and again.

</details>

### A variation that changes the whole decision

Allow the driver to reject heavy parcels and still inspect later ones. Keep zero as the closing signal. The overweight case now skips only the current parcel. Separate it from the closing branch and try the two weights 4 and 1 with space 3 again. This single change in the story changes the answer. The best habit is to explain why later items do or do not matter before typing either keyword.
