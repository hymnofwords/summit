## The 60-second version

**A loop answers two questions. What do I do once? When should I do it again?** If a problem gives you a thousand readings, start by deciding what to do with one reading. Then decide what you need to carry into the next trip.

Try a tiny job. Start with five coins. Give away two coins at a time while you can afford a complete pair. The first test sees five, so give away two. The second sees three, so give away two. The third sees one. Stop. You made two gifts and kept one coin.

That short story contains every ingredient of a working loop. The starting state is five coins and zero gifts. The test asks whether at least two coins remain. The body subtracts two and records a gift. The progress argument is that the pile shrinks. The final state tells you both answers.

Now start with one coin. You should make zero gifts. That is a useful question to ask before writing any code. Can the first trip be forbidden? If so, test before the body. If the task always needs one attempt, a bottom test may be a better fit.

A loop becomes easier to debug when you can finish one sentence. **Before the next trip, my variables mean …** In the coin problem, the pile holds the coins left after all gifts so far. The gift counter equals the number of complete pairs already handed out. You can check the original five at any time by adding the pile to twice the gift count.

## Use this when

Come here when a statement asks you to repeat an action, process a sequence or keep going until a condition changes. You need basic integer arithmetic, input and output, and an `if` condition. Each example below is a complete program you can run on its own. The shorter version that follows each program is there for comparison. You can learn the main idea without knowing how to write a function yet.

### Pick the section that matches your question

- [[LNG-07.01|For, while and do]] starts with a lighthouse that must stop on time. Use it when you are unsure about a boundary, the update or the first test.
- [[LNG-07.02|Digit-by-digit loops]] rebuilds a missing check digit. Use it when a number must be taken apart, especially when zeros matter.
- [[LNG-07.03|Count, sum, records, any and all]] turns a stream of readings into a small report. Use it when the input is long but the answer is short.
- [[LNG-07.04|Break and continue]] follows a parcel through three possible routes. Use it when some items should be ignored and others should end the job.
- [[LNG-07.05|Tracing by hand]] finds a wrong answer that hides behind a correct length. Use it when two pieces of code look equivalent but only one passes.

### A route through the four study days

On day 19, draw the six lighthouse tests and try the counting and record examples in section three. Cover the code and write a loop that reads exactly the promised number of values. Make the first test fail on purpose. Check the result before adding more features.

On day 22, compare a `while` and a `do` on the input zero. Then try the label printer with 102. Explain why every zero must use a position. When you can predict both cases, change the task to counting odd digits.

On day 23, rebuild the sensor report from an empty sheet. Use a single negative reading, a reading of zero and an empty input. For each output say what evidence would change it. That question distinguishes a running minimum from a flag.

On day 24, trace a skipped parcel and a stop event. Finish with the streak task. Give yourself a version where the second comparison accepts equality. Find the first wrong row before you fix the code. The week has gone well if you can explain the failure without pointing to a compiler message.

## When you're stuck on a problem like this

### Write a contract in four short lines

1. **Input.** How many values exist? Does a count, an end marker or a failed read tell you to stop? Does the marker count as data?
2. **State.** What is known before any work? Which values must survive the closing brace? What does each one measure?
3. **One trip.** What information becomes available now? Which old values do you still need? Which lines must run even on a skipped item?
4. **Exit.** Which event ends the repetition? Why must it eventually occur? What does the answer mean if the body never ran?

Try those questions on a new task. You have a travel pass with twelve rides left. Each study day uses two rides. You want to know how many complete days the pass covers. The input is a balance. The state is the remaining balance and the number of days covered. One trip through the loop pays for a day. Exit when the next whole day is unaffordable. The result is six days with no rides left.

Now change the pass to thirteen rides. You still have six days, with one ride left. A test that only asks whether the balance is positive would pay for a seventh day that you cannot afford. A single extra unit separates a correct stopping rule from an incorrect one.

### Diagnose a wrong answer without random edits

If your output is one item too long, write down the first forbidden candidate. Ask whether the test lets it through. If your first value is missing, check whether the update happened before the body. If earlier work vanishes, find the line that sets the variable back to its starting value. If only large tests fail, bound the largest intermediate value as well as the final answer.

If your program never finishes, pick a value that enters the loop. Follow every branch back to the next test. For a counted loop, point at the change in the counter. For a digit loop, point at the division. For an input loop, point at the next read. A route that can return with the same input and the same state deserves immediate attention.

If the code still looks right, find the smallest input you can solve in your head. Write the expected answer before running the program. Then compare intermediate states. Seeing the first disagreement gives you a concrete question to answer.

## Cheat card

| What you know | Starting point | What must stay true |
|---|---|---|
| Exactly `n` items | `for (int i = 0; i < n; ++i)` | At the test, `i` items are complete |
| Maybe no work | `while (condition)` | Every return to the test can make progress |
| At least one action | `do { ... } while (condition);` | First action is valid without a test |
| Rightmost decimal digit | `x % 10` then `x /= 10` | Use the digit before removing it |
| Number of matches | Start at zero | Add one per matching item |
| Sum | Start at zero in a wide type | Add every required value exactly once |
| Minimum or maximum | Use first valid item | Record comes from the values seen |
| Any match | Start false, combine with OR | One witness is enough |
| All match | Start true, combine with AND | One failure settles it |
| Skip this item | `continue` | The next test can still advance |
| End the search | `break` | No unseen item can change the answer |

### A final test from memory

A game awards a token for each positive score. A zero ends the game. Negative scores are ignored. You see minus two, 4, 7, zero and 9. Predict the token count, name the last inspected value and say whether you need to store the whole sequence.

<details class="answer">
<summary>Check your reasoning</summary>

The answer is two tokens. Zero is the last inspected value. Nine never gets a chance to contribute. A counter and the current score are enough. If the game were one of several fixed-size records in a file, you might still have to consume the unused input before the next game.

</details>

For the book treatment, open [[book:PAPS:48|PAPS, PDF page 48]] for counting loops, [[book:PAPS:51|page 51]] for condition-controlled loops and [[book:MC:38|Modern C, PDF page 38]] for iteration forms. When you return, try describing the next statement executed after a skip in each form. Then write a fresh example where choosing the wrong form changes the very first output.

### Coding assignment · Five C++20 problems

Write one program per problem. The first three focus on how a loop starts, advances and stops. The last two ask you to combine those decisions. Try each sample before opening the hint or extra tests.

**Run your code.** Open `learn/work/LNG-07/Practice` and edit the matching file. For example, save your first solution in `01.cpp` and run `node check.mjs 01` from that folder. This uses Node.js and `g++` locally. Read from standard input and print only the requested result.

#### 01 · Back row first

An usher releases exactly `k` rows of seats, starting at the back. The front row is 1 and the back row is `n`. Print the released rows in order.

**Input** — Read `n k`, where `1 ≤ n ≤ 200000` and `0 ≤ k ≤ n`.

**Output** — Print the row numbers on one line separated by spaces. If nobody leaves, print `EMPTY`.

**Sample input**

```input
8 3
```

**Sample output**

```output
8 7 6
```

The third row to leave is 6. Row 5 stays seated.

<details class="spoiler">
<summary>Hint for 01</summary>

Decide whether your counter means the current row or the number of rows already released. What is its value before the first person leaves?

</details>

<details class="spoiler">
<summary>Check 01 against 3 more cases</summary>

**Test 1**

```input
4 0
```

```output
EMPTY
```

**Test 2**

```input
1 1
```

```output
1
```

**Test 3**

```input
4 4
```

```output
4 3 2 1
```

</details>

<details>
<summary>02 · One more row?</summary>

A mason has `b` bricks. Row one costs one brick, row two costs two and each new row costs one more. Build as many complete rows as possible in order. Never start a row you cannot finish.

**Input** — Read `b` with `0 ≤ b ≤ 1000000000`.

**Output** — Print the number of complete rows and the number of unused bricks.

**Sample input**

```input
14
```

**Sample output**

```output
4 4
```

Four rows cost ten bricks. The next row needs five but only four remain.

<details class="spoiler">
<summary>Hint for 02</summary>

At the test, what is the cost of the next row? Compare it with the remaining balance before you spend anything. Solve this with repeated decisions rather than a formula.

</details>

<details class="spoiler">
<summary>Check 02 against 3 more cases</summary>

**Test 1**

```input
0
```

```output
0 0
```

**Test 2**

```input
15
```

```output
5 0
```

**Test 3**

```input
1000000000
```

```output
44720 38440
```

</details>

</details>

<details>
<summary>03 · Zero stamps</summary>

A label machine uses one stamp for each printed zero. It also logs the sum of the digits. Use the ordinary decimal spelling of a nonnegative number without extra leading zeros. Even zero has a label.

**Input** — Read `x` with `0 ≤ x ≤ 1000000000000000000`. For this exercise use integer division and remainder without converting to text.

**Output** — Print the number of zero stamps and the digit sum.

**Sample input**

```input
50700
```

**Sample output**

```output
3 12
```

Two zeros occur at the end and one between 5 and 7. The nonzero digits add to twelve.

<details class="spoiler">
<summary>Hint for 03</summary>

Can you inspect a digit before asking whether any higher digits remain? Try a program with the test at the bottom and compare it with a top test on zero.

</details>

<details class="spoiler">
<summary>Check 03 against 3 more cases</summary>

**Test 1**

```input
0
```

```output
1 0
```

**Test 2**

```input
19
```

```output
0 10
```

**Test 3**

```input
1000000000000000000
```

```output
18 1
```

</details>

</details>

<details>
<summary>04 · Radio votes</summary>

A receiver reads a sequence of signals. Signal 1 votes for A, 2 votes for B, minus one is static and 0 closes the poll. Static does not use a vote. Signals after closure have no effect. If there is no closing signal, count to the end.

**Input** — Read `n` followed by `n` signals, each one of `-1`, `0`, `1` or `2`. Use `0 ≤ n ≤ 200000`.

**Output** — Print the number of valid votes followed by `A`, `B` or `TIE`. A poll with no votes is tied.

**Sample input**

```input
6
1 -1 2 1 0 2
```

**Sample output**

```output
3 A
```

The receiver hears two votes for A and one for B before closure. Static is ignored and the final vote is too late.

<details class="spoiler">
<summary>Hint for 04</summary>

Draw the three possible paths. For each path, say whether to update a count and whether another signal may still matter.

</details>

<details class="spoiler">
<summary>Check 04 against 3 more cases</summary>

**Test 1**

```input
3
0 2 2
```

```output
0 TIE
```

**Test 2**

```input
4
-1 2 -1 1
```

```output
2 TIE
```

**Test 3**

```input
2
2 2
```

```output
2 B
```

</details>

</details>

<details>
<summary>05 · Encore</summary>

A music game begins with zero points and a combo of zero. A zero note is a miss. It resets the combo to zero and leaves points unchanged. A positive note increases the combo by one, then earns its value times the smaller of the new combo and three. The combo itself has no cap. Finish immediately when the score reaches or exceeds the goal.

**Input** — Read `n goal` followed by `n` notes. Use `0 ≤ n ≤ 200000`, `1 ≤ goal ≤ 1000000000000000` and note values from zero through one billion.

**Output** — Print the first note number that reached the goal, the score at the finish and the largest combo seen through that point. Notes start at one. If the goal is missed, print `0` then the final score and largest combo.

**Sample input**

```input
7 21
2 3 0 4 2 3 100
```

**Sample output**

```output
6 25 3
```

The scores are 2, 8, 8, 12, 16 and 25. The miss reset the combo. The sixth note ends the game, so the 100 never scores.

<details class="spoiler">
<summary>Hint for 05</summary>

Trace the current combo, multiplier, points earned, total and best combo separately. A fourth hit still earns triple points. Test a goal reached exactly and one reached by overshooting.

</details>

<details class="spoiler">
<summary>Check 05 against 4 more cases</summary>

**Test 1**

```input
0 1
```

```output
0 0 0
```

**Test 2**

```input
4 10
1 1 1 1
```

```output
0 9 4
```

**Test 3**

```input
5 6
1 1 1 0 9
```

```output
3 6 3
```

**Test 4**

```input
5 9
2 1 0 5 9
```

```output
4 9 2
```

</details>

</details>

#### Finish with a hand trace

For Encore, trace the sample up to the winning note. Record the combo, multiplier, score and best combo after each step. Explain why the next note must be ignored. If your program disagrees, find the first row where the values differ.

<details>
<summary>Where to return if you get stuck</summary>

- **01** · [[LNG-07.01|Counting backward]]. Check the first and last rows and the case where nobody leaves.
- **02** · [[LNG-07.01|Testing before work]]. Can you afford the entire next row?
- **03** · [[LNG-07.02|Processing digits]]. Why does an input of zero need a trip through the body?
- **04** · [[LNG-07.04|Skipping versus stopping]]. Which signal makes all later votes irrelevant?
- **05** · [[LNG-07.03|Running totals and maximums]] and [[LNG-07.05|Tracing by hand]]. Which values reset after a miss, and which survive?

</details>
