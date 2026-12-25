---
id: LNG-07.03
title: "Loop patterns (count, sum, min/max, \"does any\", \"do all\")"
level: L1
hard: false
prereqs: [LNG-07.02]
cues: ["count matching values","running sum","min max","all negative","does any","do all","empty input","one pass"]
---

> [!story] One reading at a time
> A greenhouse sends you temperatures through a tiny display. Each new reading erases the previous one. At the end, someone wants the lowest reading, the highest, the total and three safety checks. You have space for a few numbers. What would you write down?

Suppose the first reading is 4. At that instant, 4 is both the lowest and the highest reading you have seen. Now a reading of minus two arrives. You can change the lowest to minus two without remembering when the 4 arrived. The current maximum stays 4. The two numbers on your paper summarize everything you need for those two questions.

The skill here is to turn a question about many values into a small question about **one more value**. If you know the total so far, add the new value. If you know how many were safe, add one when the new value is safe. You can discard the reading once every question has used it.

### Start with the exact questions

For this invented sensor, a reading is safe if it is between 0 and 10, including both endpoints. The input begins with `n`, the number of readings, followed by those integers. The count can be zero. We need the following information in this order.

1. How many readings were safe?
2. What was the sum of **all** readings?
3. What were the smallest and largest readings, or was the stream empty?
4. Did **any** reading equal zero?
5. Were **all** readings safe?

Circle the word “all” in the second question. A reading that fails the safety check still contributes to the sum. It may also be the minimum. A common wrong solution discards unsafe readings as soon as it sees them. That program has thrown away information before deciding which questions need it.

> [!picture] The keeper's small report card
> Imagine writing in pencil. Each box has a fixed question. Erase a box only when the latest reading changes its answer.
>
> | Box | Before the first reading | When a reading arrives |
> |---|---|---|
> | Safe tally | 0 | Add one if safe |
> | Running total | 0 | Add the reading, even if negative |
> | Lowest and highest | Both blank | Fill blanks, then improve records |
> | Saw a zero | No | Change to yes on a zero |
> | Everything safe | Yes so far | Change to no on the first failure |

![Three readings change a report card. The minimum and maximum have no value until the first reading arrives.](img/card.svg)

**Where the picture breaks.** A piece of paper can leave a box blank. An integer in C++ needs a rule telling you whether its value is meaningful. In this program the first iteration fills both boxes, and `n == 0` prevents printing an invented minimum.

### Count and sum answer different questions

A counter records how many times an event happened. Give it zero before the loop. When the event happens, add exactly one. The code `if (safe) ++safeCount` reads almost like the question. For two safe readings 4 and 8, the count is two regardless of their size.

An accumulator is a variable that combines new values with a result carried from earlier trips. A running sum uses addition. Start it at zero because adding zero leaves every value alone. The same two readings contribute twelve to the sum. Think about units. A count is measured in readings. A sum contains the values of those readings. If you catch yourself adding the temperature to the count, the units reveal the error.

To find the sum of *safe* readings instead, put the addition inside the safety condition. To count readings outside the range, subtract the safe count from the number read. You do not need a new loop for either variation.

### A minimum must come from somewhere

You might start the minimum at zero. Try that on the single reading 4. The comparison `4 < 0` fails, so your program reports zero. The greenhouse never sent zero. Starting the maximum at zero makes the same mistake on an all-negative list.

One solution reads the first value before the loop and initializes both records from it. That works only after handling the empty case. The loop must then process exactly the remaining values, and the first value still needs to contribute to the other answers.

We will use a second approach. Process every value in the same loop. On the first trip set both records to the incoming value. Later trips only replace a record if the new value improves it. The condition `i == 0 || value < low` means “this is the first reading, or it beats the previous low.” C++ evaluates the left part first. When it succeeds, the right part is unnecessary.

### Does any versus do all

Imagine being asked whether anyone in a classroom wears glasses. Seeing one person with glasses settles the question. Later people without glasses cannot undo that evidence. This is the behavior of logical OR, written `||`. Keep a Boolean variable, which stores either true or false. Update it with `anyZero = anyZero || value == 0`.

The question “does everyone wear glasses?” has a different kind of decisive evidence. One person without glasses settles it negatively. The operator for combining requirements is logical AND, written `&&`. Our update is `allSafe = allSafe && safe`. Once false, it stays false.

What about an empty classroom? State the question more mechanically. “Any zero” means you can point to at least one zero. With no readings you cannot. “All safe” means you cannot point to a violation. With no readings there is no violation. That is why the starting answers are false and true respectively.

This convention describes a property of the readings. It is not a guarantee that the greenhouse itself is safe. If a separate task requires at least one measurement as well as no failures, its answer is `n > 0 && allSafe`. Translate the exact words.

### Example 1 · Fill in the report by hand

Try the readings 4, minus two, 0, 10 and 12. Predict which two columns can change only once. Then read the table. Here `1` means true and `0` means false in the final two columns.

{{trace: LNG-07/sensor.trace.md}}

After the second row the sum has fallen to 2. The safe count is still one. The minimum has become minus two, and the all-safe flag has fallen to zero. The next reading is zero. It increases the safe count and flips the any-zero flag without changing the sum. That makes zero an excellent test for confusing a count with a total.

At the fourth row, 10 passes the inclusive upper bound. The final reading 12 sets a new maximum. It does not qualify for the count. The two flags still reflect earlier evidence. Neither needs to remember which reading caused the change.

> [!pause] Cover the first three rows
> If you keep only the third row and the last two input values, can you reconstruct the final row? Could you reconstruct the order of the first three values?

You can finish the report because every box has a rule for processing one more value. You cannot recover the order from these boxes. Swapping the first two readings leaves the same third row. This distinction helps you decide whether a future problem needs storage for the entire sequence.

### Example 2 · Implement the complete report

Allow up to 200,000 readings. Each is between minus one billion and one billion. If there are no readings, print the word `EMPTY` instead of the two extrema. Print Boolean answers as digits.

```input
5
4 -2 0 10 12
```

```output
3 24 -2 12 1 0
```

{{code: LNG-07/sensor.teach.cpp}}

Read the number of readings first. The sum uses `long long` because many large numbers can arrive together. The safe count fits in `int`. Although the record variables are initialized to zero, the first trip always replaces both. The two Boolean initial values make an empty input work without extra repairs.

At the start of each trip read one integer into `value`. The name is local to the body because no later trip needs this particular value. Add it to the sum. The two independent comparisons handle the low and high. Both can succeed on the first trip, so do not join them with `else`.

Next give the range test a name. `0 <= value && value <= 10` checks both ends. The Boolean `safe` can now be used in the tally and the universal check. A separate comparison handles zero. At the bottom of the body every part of the report has been updated exactly once.

The output is built in three parts. Print count and total, then choose either the records or the empty marker. Finish with the two flags. Ordinary C++ stream output prints a Boolean as 1 or 0 unless you change the format. For input `0` alone the full line is `0 0 EMPTY 0 1`.

### Why one pass is sufficient

> [!why] Ask the same five questions about a shorter list
> Immediately before trip number `i` with counting starting at zero, the report answers every question for the first `i` readings. The two extrema are meaningful only if at least one reading has arrived.

The initial empty report satisfies the promise. Assume it is correct before a new reading. The new total is the old total plus that value. Exactly one new reading can qualify, so the tally increases by zero or one. The new minimum must be the previous minimum or the new reading. No third candidate can become smaller. The maximum follows the same argument with the comparison reversed. On the first trip the one value wins both records.

A zero exists in the longer list if it existed before or the new value is zero. All readings are safe if the shorter list was safe and the new one passes. This proves both Boolean updates. After the final trip the shorter list has grown into the whole input. The report is complete.

Take the second row of the trace as a spot check. The previous maximum was 4. The new candidate is minus two. All earlier values were at most 4, so no hidden value can require a different maximum. The proof explains why throwing away the earlier readings was safe.

### Cost and a compact alternative

The program performs a bounded amount of work for each of `n` values. Time is `O(n + 1)`, including the empty report. Extra space is `O(1)`. No reading is stored after its trip. In the worst case the absolute sum can reach `200000000000000`. A signed 32-bit integer cannot hold it. A signed 64-bit integer can.

{{code: LNG-07/sensor.contest.cpp}}

This version uses a different identity. Every reading was safe exactly when the safe count equals `n`. It also adds a comparison result directly to the count. In arithmetic a true comparison contributes one and a false one contributes zero. If you prefer the explicit `if`, keep it. Compact code is useful only when you can still explain each update.

### Mistakes that survive friendly samples

> [!watch] Chain a mathematical inequality
> C++ reads `0 <= x <= 10` as `(0 <= x) <= 10`. The first comparison becomes zero or one. Both are at most ten. Even 12 passes. Spell out both tests with `&&`.

> [!watch] Replace the flag with the latest result
> With readings 0 and 5, assigning `anyZero = value == 0` twice ends at false. Preserve earlier evidence with OR.

> [!watch] Start all-safe at false
> There is a single reading, 4, and it is safe. The report should say "all safe", but it says no. The rule is `all = all && safe`, and `false && true` is false. No reading can ever change it back. Start with `true`: with no readings, nothing speaks against it.

> [!watch] Use one branch for both extrema
> On the first reading of 6, a successful minimum update might prevent the maximum update in an `else if`. Both records must become 6.

> [!watch] Add first and widen later
> Three readings of one billion exceed the signed 32-bit limit. Copying an already overflowing sum into a wider variable comes too late. Make the accumulator wide from the start.

> [!watch] Stop reading after a flag is settled
> For 0 followed by 12, the first value settles the zero question. The second still changes the maximum, sum and all-safe flag. Finish the work the other questions require.

> [!watch] Print the answer inside the loop
> With three readings you see three reports, and only the last one is right. The judge compares everything and rejects it. A total is finished only after the last reading. Put the output behind the closing brace.

### Check yourself

**1. What is the report for just one reading, minus seven?**

<details class="answer">
<summary>Compare the two records</summary>

The report is `0 -7 -7 -7 0 0`. The single reading contributes −7 to the sum and is both the minimum and maximum. Initialising the maximum to zero would invent a reading larger than the only one observed. The safe count and both flags are zero.

</details>

**2. Can the safe count go down when a bad reading arrives?**

<details class="answer">
<summary>Think about earlier readings</summary>

No. A bad reading leaves the number already known to be safe unchanged. The fraction of safe readings can go down.

</details>

**3. How can you detect any unsafe reading without another variable?**

<details class="answer">
<summary>Negate a claim</summary>

Use `!allSafe`, or compare `safeCount < n` after the loop. With no readings both expressions give false.

</details>

**4. Which change would find the earliest position of the minimum?**

<details class="answer">
<summary>Think about equal records</summary>

Save `i + 1` whenever the minimum is first set or strictly improved. On equality keep the earlier position. Define an empty-case output separately.

</details>

**5. Can you recover the average from the card?**

<details class="answer">
<summary>Watch the denominator</summary>

For positive `n`, divide the sum by `n`. Convert to a floating-point value first if the fractional part matters. For zero readings there is no ordinary average.

</details>

**6. Which start values are right for a sum, for a product and for a count?**

<details class="answer">
<summary>Answer</summary>

0, 1 and 0. Each is the value that changes nothing: adding 0 and multiplying by 1. A product that starts at 0 stays 0 for ever.

</details>

### A variation for tomorrow

Suppose a judge asks whether exactly one reading is zero. A yes-or-no flag cannot tell one from two. Replace the flag with a zero counter and compare it with one at the end. If only the final decision matters, the counter can even stop growing at two. This is a good design exercise. Decide which histories need to be distinguished before deciding which variables to declare.
