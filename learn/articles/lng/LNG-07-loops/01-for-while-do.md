---
id: LNG-07.01
title: "For/while/do"
level: L1
hard: false
prereqs: [CON-01]
cues: ["repeat n times","for vs while","do while executes once","off by one","reverse loop","infinite loop"]
---

> [!story] The flash you must not send
> A lighthouse runs a test. Its lamp flashes at second 2, then every 3 seconds. A photographer takes over at second 17. Your lamp must be dark by then. A teammate sends a schedule with six flashes. Would you approve it?

Write the times on a scrap of paper before reading further. The first is 2. Moving three seconds gives 5, then 8, then 11, then 14. One more move lands on 17. That is a perfectly good time to **check**, and a forbidden time to **flash**. Five flashes pass the test.

That distinction is the heart of a loop. A loop is a way to run the same instructions repeatedly. Each trip through those instructions is an **iteration**. The instructions are the **body**. You also need a rule for entering the body and a way to get closer to finishing.

You could write five print statements. Tomorrow the photographer arrives at a different time. The count changes. A better program writes down the rule once and lets the input decide how many trips happen.

### See the next candidate before you act

> [!picture] A strip of timed tickets
> Imagine a technician checking times on a strip of tickets. Each time she uses one ticket, the next one comes into view.
>
> | On the desk | In the program |
> |---|---|
> | First ticket shows 2 | Set `time` to `first` once |
> | Compare the visible time with 17 | Test `time < stop` |
> | Stamp and record an approved time | Run the body |
> | Advance to the next printed time | Add `gap` |
> | First ticket too late | Leave the loop without stamping it |

![Five approved times and a sixth rejected time. The update returns to the test before another flash.](img/flash.svg)

**Where the picture breaks.** The computer has no strip waiting for it. It generates each time from the previous one. If you forget to advance, the same ticket can stay there forever. If the first ticket is already late, the test ends the whole job immediately.

### Read a for header in execution order

Look at `for (int time = first; time < stop; time += gap)`. Two semicolons divide the header into three parts. The body sits after the closing parenthesis, usually inside braces. To read the loop aloud, visit the parts in this order.

1. **Start once.** Create the integer `time` and give it the first candidate.
2. **Ask permission.** Is the candidate strictly earlier than the stop? If the answer is no, leave.
3. **Do the work.** Print this time and add one to the number of flashes.
4. **Move.** Replace the old time with the old time plus the gap. Then return to step 2.

The update appears above the body on the page. It runs after the body on a normal trip. This is worth saying out loud when learning C++. Running it before the first print would lose the first ticket.

`time += gap` means `time = time + gap` for this integer variable. Likewise, `++flashes` adds one. You will also see `flashes++`. Used alone as an update, both increase the counter by one. They give different values when used inside a larger expression. Keep an update on its own until you can explain that difference.

### Example 1 · Follow all six tests

Read the last row as a failed test followed by the program's final print. It contributes no flash.

{{trace: LNG-07/flash.trace.md}}

The number of successful tests is five. The number of times the condition is evaluated is six. That extra test explains why a loop with zero iterations can still do something observable. It evaluates the condition once and then moves on. The extra test rule assumes normal termination through the condition. A `break` can end the process earlier.

> [!pause] Change only one input
> Move the stop from 17 to 16. Which row changes? Now move it from 17 to 18. Why does just one of those changes add a flash?

At 16 the first rejected candidate is still 17. At 18 the candidate 17 passes, and 20 becomes the first rejection. A loop need not land exactly on the limit. Many broken loops rely on precisely that accident.

### Count trips without a clock

Most contest problems start with a count `n`. You often want an action exactly `n` times. The header `for (int i = 0; i < n; ++i)` makes `i` equal to the number of completed trips at the next test. The first body sees zero completed trips. The final successful body sees `n - 1`.

For `n = 4`, write the four labels 0, 1, 2, 3. The next label 4 fails. The interval includes its left endpoint but excludes its right endpoint. People call this a **half-open interval**, written `[0, n)`. Its length is the end minus the start. This convention makes an empty interval natural when the two ends coincide.

If a statement numbers days from one, you can print `i + 1`. Another choice is `for (int day = 1; day <= n; ++day)`. For a modest nonnegative `n`, both visit the same day numbers. Pick one convention and translate the boundaries once.

Counting backward needs the same care. With a signed integer and `0 <= n <= 1000000`, use `for (int i = n - 1; i >= 0; --i)`. For three items the labels are 2, 1, 0. The update after zero gives minus one, which fails. With no items you start at minus one and do nothing.

The variable declared in a `for` header lives inside the loop. You can use it in the test, update and body. Its name is no longer available after the loop. Declare a result such as `flashes` before the loop if you need that result afterward. A variable declared inside the braces is created again on each visit.

### Three ways to decide when to enter

A `while` puts its test first. The header contains only the condition. You arrange the starting state before it and arrange progress inside it. Here is the schedule written as a recipe.

```pseudo
set time to first
while time is earlier than stop
    report this time
    add gap to time
report that the schedule is finished
```

This form works well when the next action depends on a changing value. For example, repeatedly halve a positive pile while at least two items remain. A pile of one needs no action. `while` allows that zero-trip case. You may also use `while (cin >> x)` for a sequence ending at the end of the file. Each successful read puts a fresh value in `x`. Failure ends the loop before the body uses a stale value.

A `do` loop puts the test last. C++ spells it `do { ... } while (condition);`. Here the final semicolon belongs to the syntax. The body always runs once, even when the first test will fail. This is useful for taking at least one digit from a number. The number zero still has a digit. You will build that program in [[LNG-07.02|the next section]].

Try the three choices on `first = 9`, `stop = 4`. A guarded `for` and a guarded `while` reject 9. A plain `do` prints 9 before it asks. The right question is whether the task promises one valid action before you know anything else.

### A three-counter experiment

Run the next program twice. Give it a single integer on each run. Use 3 first. Before the second run, cover the last line and predict what happens for 0. The three outputs count visits to the three bodies in the order they appear.

{{code: LNG-07/forms.cpp}}

For 3 the result is `3 3 3`. The first loop keeps the count of visits separate from its control variable. The next two use the count itself to decide when to stop. For 0 the result is `0 0 1`. The first two tests reject entry. The last body has already added one by the time it can ask its first question.

The experiment does not imply that every `do` loop is one trip longer. With positive input all three agree. The difference appears when an action would be illegal at the very beginning. To make the bottom-tested version safe for an empty job, guard it with an `if` before entering. For a counted job a top test usually says that more directly.

#### What can you leave out of a header?

The pieces of a `for` header have separate jobs. You can initialize a counter outside and leave its first slot empty. You can put the update inside the body and leave the last slot empty. The two separators must stay. If the middle condition is missing, the loop acts as if it were true. The header `for (;;)` therefore needs a way out of the body, such as a `break` when a read fails. Do not expect C++ to invent a stopping rule.

An integer used directly as a test is false at zero and true at every other value, including a negative one. With a positive counter, `while (left)` and `while (left > 0)` behave alike until you allow a negative input or a step that jumps past zero. Use the version that states what you mean.

The setup slot can also introduce a second integer of the same type. In `for (int i = 0, end = n; i < end; ++i)`, the value of `end` is captured once. Comparing with `n` directly would inspect its current value on every test. They agree if `n` never changes. If the body can change it, decide whether you meant the original limit or the changing one.

#### When a test might never settle

Some loops improve an estimate instead of counting tickets. [[book:MC:40|Modern C, pages 40–41]] explores a reciprocal. For a positive number, you want a multiplier that makes the product one. For five, the multiplier is 0.2. Starting with a guess of 0.18 gives a product of 0.9. The product is short of one by 0.1. Increase the guess by that fraction of itself. The new guess is 0.198 and the product is 0.99.

Why did the error shrink? If the old product is one minus a small error, the multiplier grows by a factor of one plus that error. Multiplying those two factors gives one minus the error squared. Here the shortfall fell from 0.1 to 0.01. This needs a suitable starting guess. For example, a zero guess stays at zero forever. The book first changes the scale by factors of two to get a useful starting point. Treat this as a preview of a loop with two stopping rules.

A stored decimal estimate can be rounded. Waiting for the product to equal one exactly may never succeed. A safer design checks an allowed error, rejects a zero input and caps the number of attempts. Report if the cap was reached without success. A limit guarantees an exit. Check accuracy separately. Use a tolerance suited to the task. The integer lighthouse task needs no such tolerance.

> [!booknote] Two views of repetition
> [[book:PAPS:48|PAPS, PDF pages 48–51]] introduces the four parts of a counting loop and the transition to a condition. [[book:MC:38|Modern C, PDF pages 38–41]] compares iteration forms. The second book uses C. Here we use C++20 input, output and Boolean values.

### Example 2 · Build the lighthouse program

Input consists of three integers on one line. The first time and stop lie between zero and one million, inclusive. The gap lies between one and one million. Print each permitted time on its own line. Afterward print `END` and the count separated by a space. Always print that final line.

```input
2 3 17
```

```output
2
5
8
11
14
END 5
```

{{code: LNG-07/flash.teach.cpp}}

The first line brings in standard input and output. The next lets us write `cin` and `cout` without their usual `std::` prefix. `main` is where execution starts. Read the three values in the order the contract gives them. Initialize the count exactly once. The loop's first candidate gets its own variable so the original input remains unchanged.

Inside the braces, the print uses the current time. The increment counts that print. The closing brace transfers control to the update. When the test fails, control reaches the line after the braces. That is why the final report happens once, including when the schedule is empty.

### Why the program cannot miss a flash

> [!why] State a promise at the test
> Before each test, every earlier scheduled time has been printed exactly once. The counter records how many. The variable `time` holds the earliest scheduled time we have yet to consider.

A promise that holds every time execution returns to a particular place is called a **loop invariant**. Check it in three pieces. At the start there are no earlier tickets, the count is zero and the first time is waiting. The promise holds.

Suppose it holds at a successful test. The waiting time is legal. Printing it accounts for exactly one new ticket. Incrementing the count keeps the two records equal. Adding the gap gives the next scheduled time. We have restored the promise for the next test.

If the test fails, the waiting time is too late. Every future candidate is even later because the gap is positive. Nothing remains to print. On the sample, after printing 14 the count is five and the waiting time is 17. This is exactly the situation in the last row.

We also need the loop to finish. As long as the test passes, the positive distance to the stop shrinks by at least one on each trip. It eventually reaches zero or goes below it. The largest update starts at most at 999,999 and adds at most one million. The result fits a signed 32-bit integer. That bound matters because an overflowing signed update would invalidate this reasoning.

### Cost and a reusable version

Call the number of flashes `k`. There are `k` prints inside the loop and one final report. The program does a bounded amount of work per trip with these number limits. We describe that as `O(k + 1)` time. The amount of extra storage stays fixed, or `O(1)` space. We never store the whole schedule.

{{code: LNG-07/flash.contest.cpp}}

Here `emit` groups the loop under a name. It prints the times and returns the count. Read its three parameters as local names for the three inputs. The call finishes before the final print begins. You can use the longer version until functions feel familiar.

### Six small failures worth recognizing

> [!watch] Include the forbidden endpoint
> With input `2 3 2`, changing the test to `time <= stop` prints 2. The correct output is only `END 0`. Compare the words “before” and “through” in a statement.

> [!watch] Wait for equality
> Starting at 2 with gap 3 and stop 6 gives 2, 5, 8. A test of `time != stop` keeps going past the stop. Use the permitted side of the boundary.

> [!watch] Put a semicolon after the header
> In `for (int i = 0; i < 3; ++i);` the body is empty. A following block that prints a star runs once. For three stars, attach the braces directly to the header.

> [!watch] Reset the result on every trip
> If you set the count to zero inside the body, two flashes still leave a count of one. Ask which values must survive the closing brace.

> [!watch] Count down with an unsigned value
> An unsigned counter cannot become negative. After zero it wraps to a large value. Its test against zero using `>=` stays true. Use a signed counter within a checked range.

> [!watch] Forget to change the tested value
> Starting a `while` at 2 and printing 2 repeatedly will never reach 17. Point to the line that changes the next test. Check every path that returns to it.

> [!watch] Change the time before printing it
> With input `2 3 9` the flashes are at 2, 5 and 8. If the addition stands above the output, you print 5, 8 and 11. The first value is lost, and one value beyond the stop appears. Use the value first, then change it.

### Check yourself

**1. Predict the output.** What does the program print for `7 2 7`?

<details class="answer">
<summary>Check the first test</summary>

Only `END 0`. The first candidate already equals the excluded stop.

</details>

**2. Which labels does a loop starting at 8 and subtracting 3 while positive visit?**

<details class="answer">
<summary>Follow the updates</summary>

8, 5 and 2. The next candidate is minus one. A test for inequality with zero would miss the exit.

</details>

**3. How many times is the condition tested for four ordinary trips?**

<details class="answer">
<summary>Include the exit</summary>

Five. The last evaluation is false. An early exit in the body would change this count.

</details>

**4. Which loop fits a required first attempt followed by retries until success?**

<details class="answer">
<summary>Choose the test location</summary>

A `do` loop fits. Make one attempt, then test whether another is necessary. Also enforce an attempt limit if success is uncertain.

</details>

**5. Can you change only the initial time to produce three flashes with gap 4 and stop 14?**

<details class="answer">
<summary>Find more than one answer</summary>

Start at 2 for 2, 6, 10. Starting at 3, 4 or 5 also works. Starting at 1 gives a fourth flash at 13.

</details>

**6. How many flashes are there for start 1, gap 5 and stop 21?**

<details class="answer">
<summary>Answer</summary>

Four: at 1, 6, 11 and 16. The next one would be at 21, and the stop itself is excluded.

</details>

### Try designing a failure before you code

Decide whether you want the output to include the first rejected time. The lighthouse problem excludes it. A different task might ask for the earliest time when the schedule would be too late. The failed test now identifies the answer you want. Keep the time variable in scope after the loop. For the sample that answer is 17. When the first candidate is already late, it is the answer without a single trip.

### A variation to try on paper

Suppose you need only the count. When the first time is too late, the answer is zero. Otherwise subtract the first time from the **last allowed second**, which is `stop - 1`. Integer division by the gap counts whole jumps after the first flash. Add one for the first flash itself. On the sample the distance is 14 and it fits four jumps. That gives five flashes. This independent calculation is also a way to test the loop.
