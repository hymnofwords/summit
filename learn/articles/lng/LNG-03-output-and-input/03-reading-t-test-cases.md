---
id: LNG-03.03
title: "Reading t test cases"
level: L1
hard: false
prereqs: ["LNG-03.01", "LNG-03.02"]
cues: ["reading t test cases", "multiple test cases", "while t--", "input ends with 0 0", "sentinel value", "first line contains t", "second test case wrong", "works on first test only", "Case #1", "each test case starts with n"]
---

> [!story] Where does the second envelope begin?
> Somebody hands you this row of numbers: `3 4 50 -20 -45 30 1 -5 2 10 10`. They say: "Three wallets. For each one, how many times money went in or out, and then the amounts. Tell me how every wallet ends."

Try it with a pencil. The first number, 3, says how many wallets there are. The next one, 4, belongs to wallet one: four amounts follow, 50, −20, −45 and 30. So wallet one ends with 15. Where does wallet two begin? At the 1, because the four amounts are used up. One amount follows, −5. Then comes a 2, and two amounts of 10.

You found the borders without a single line end. You used only the counts. A program has to do the same, and it has to do it exactly. If it reads one number too few, it takes the next wallet's amount for a count, and from there on everything is nonsense.

### Why one file holds many small tasks

A judge runs your program once per test file. Many problems put hundreds or thousands of small tasks into one file. Each of them is called a **test case**. The program reads one, answers it, and goes on to the next.

There are three usual ways to say how many there are:

| Layout | What the input looks like | Where you learn the code |
|---|---|---|
| A count first | `t`, then t test cases | Example 1 below |
| A stop value | Test cases until a special line such as `0 0` | Example 2 below |
| Nothing at all | Test cases until the input ends | [[LNG-03.04]] |

[[CON-01.03]] shows how to recognise the three in a statement. Here we write them in C++. On Codeforces you will meet the first one nearly every time.

### The picture

> [!picture] A box of envelopes with a number on the lid
> A box arrives. The number on its lid says how many envelopes are inside. You open one envelope, do what it asks, write the answer on your list, put the envelope away, and take the next.
>
> | The box | The program |
> |---|---|
> | The number on the lid | `int t; cin >> t;` |
> | Taking the next envelope | One round of the outer loop |
> | The first sheet says how many sheets follow | Reading `n` for this test case |
> | Reading every sheet, also the boring ones | Reading all n values, always |
> | A clean page for every envelope | Variables that are created inside the loop |
> | One line on the answer list | One `cout` with a line end per test case |
> | The box is empty after t envelopes | The loop ends |

![The first number is the lid. Every envelope starts with its own count, and only the counts show where one ends.](img/envelopes.svg)

### The shape of the loop

In words:

1. Read t.
2. Repeat t times:
   - create fresh variables for this test case,
   - read **everything** that belongs to it,
   - print its answer, with a line end.

Two loops in C++ do "repeat t times". `for (int tc = 1; tc <= t; tc++)` counts upwards, and `tc` tells you the number of the current test case. `while (t--)` counts t down to zero. It is shorter, and you will see it in most contest solutions, also in the books [[book:CP4-1:54|(CP4, p. 24)]]. How it works: a number used as a condition means "not zero", and `t--` takes one away after looking at it. With t = 3 the conditions see 3, 2, 1 and then 0, so there are three rounds.

Use the `for` version when you need the number of the test case. Use either one when you don't.

### Example 1 · Wallets

**The task.** The first line has t, the number of wallets, with 1 ≤ t ≤ 10^4. Each wallet has a line with n, the number of changes, and a line with the n changes. Every wallet starts empty. A positive change puts money in and a negative one takes money out. For each wallet print the final balance and the **lowest** balance it ever had, where the empty wallet at the start counts too. The sum of all n is at most 2·10^5, and each change is from −10^9 to 10^9.

```input
3
4
50 -20 -45 30
1
-5
2
10 10
```

```output
15 -15
-5 -5
20 0
```

Check the first line by hand. The balance goes 50, 30, −15, 15. So it ends at 15, and the lowest point is −15. Why is the lowest value of the third wallet 0? Because it started empty and never went below that.

{{code: LNG-03/wallet.teach.cpp region=wallet}}

The important lines are not the calculation. They are these three:

- `cin >> n;` stands **inside** the outer loop. Every wallet has its own n.
- `long long balance = 0;` and the line below stand inside too. Each round creates them again, with a zero in them. A `long long` is a whole number with much more room than an `int`.
- The inner loop runs exactly n times and reads one change in every round. There is no way out in the middle.

> [!pause] Follow the strip
> After wallet one has been printed, which characters are still unread? Where exactly does the next `cin >> n` start?

This table was printed by a program that looked at the unread input after every round. `⏎` is a line end.

{{trace: LNG-03/envelopes.trace.md}}

Follow the unread input after each round. If another case remains, its next token is the next wallet’s `n`. Spaces or a newline may separate it from the last value. Formatted integer extraction skips either. After the last case there may be no more input.

**Why it works.**

> [!why] The promise at the start of a round
> Whenever a round begins, the next unread number is the `n` of the next test case, and all earlier test cases have been answered. The first round keeps this promise because only t has been read. Each round keeps it for the next one, because it reads one n and then exactly n changes, no more and no less.

**What it costs.** Every number is read once and used in a constant number of steps. So the time grows with the total amount of input, here at most 2·10^5 changes. That is far below a second.

**Do the numbers fit?** One wallet can have 2·10^5 changes of 10^9 each. That makes 2·10^14, which is far more than the 2·10^9 an `int` can hold. A `long long` goes up to about 9·10^18. That is why `balance`, `lowest` and `change` have this type.

In a contest you would put one test case into a function called `solve` and let `main` only count:

{{code: LNG-03/wallet.contest.cpp region=wallet}}

`min(low, sum)` gives the smaller of two values. The template around it comes from [[LNG-02.03]]. The variables are created inside `solve`, so they are fresh each time.

### Two ways to lose your place

**Stopping too early.** Suppose the task only asks whether a wallet was ever below zero. You could stop reading as soon as you know. It looks like a clever saving:

{{code: LNG-03/wallet-skip.cpp region=skip}}

`break` leaves the inner loop at once. Here is what it prints for the same input:

{{trace: LNG-03/wallet-skip.run.md}}

Wallet one is right. But it stopped after −45, and the 30 was still unread. So round two reads 30 as its n, then 1 and −5 and so on as changes. Round three finds its n in the middle of somebody else's data.

Knowing the answer is no reason to stop reading. Read the rest and ignore it.

**Leaving out a value you don't need.** Here each test case is a line `n k`, and the author decided that k is not important for the answer:

{{trace: LNG-03/unread.run.md}}

The input was `10 2`, `20 5` and `30 9`. The program took 10, then 2, then 20. You cannot skip a value by not mentioning it. The strip doesn't move by itself. Read k into a variable, even if you never use it again.

Both mistakes have the same signature: **the first answer is right and the later ones are wrong.** When you see that, don't look at your formula. Look at what is still unread after round one.

### Example 2 · Until the line 0 0

**The task.** Each line holds the goals of the home team and of the guests. The line `0 0` ends the input and is not a match. What follows after it must be ignored. Print for each match its number and the total of goals, in the form `Match 1: 3`.

```input
2 1
0 3
4 4
0 0
9 9
```

```output
Match 1: 3
Match 2: 3
Match 3: 8
```

Nobody tells you the number of matches. You have to read a pair first and then decide whether it was a match. So the test stands in the **middle** of the round, after the reading and before the work:

{{code: LNG-03/stop0.teach.cpp region=stop0}}

`while (true)` goes round forever. The only way out is the `break`. `&&` means "and": the loop ends only if both numbers are zero.

> [!pause] Look at match 2
> The home team scored 0 there. What would happen if the loop stopped as soon as **one** of the numbers is zero?

The program would stop at `0 3`. I ran that version, and it printed one line, `Match 1: 3`, and nothing else. A stop value is the complete line, not a part of it. The statement says "0 0", so both have to be zero.

In the short version the reading and the test stand in the loop's condition:

{{code: LNG-03/stop0.contest.cpp region=stop0}}

Now the condition says when to **go on**, so it is the opposite: go on if `a` is not zero **or** `b` is not zero. `||` means "or". Turning "both are zero" around gives "at least one is not zero". Many bugs sit exactly here, so say both sentences aloud once. Competitive Programming 4 writes the same condition as `(a || b)` [[book:CP4-1:54|(p. 24)]].

### Numbered answers and blank lines

Some statements want `Case 1: 15` or `Case #1: 15`. Copy the form letter by letter, with the `#`, the colon and the space. The number is your `tc`, or a counter that you increase in every round. Start it at 1.

If there has to be a blank line **between** the answers, use the trick from [[LNG-03.02]]: print it at the start of every round except the first.

### Where the picture breaks

- Envelopes are closed. If you take too much out of one, you notice. In the input there are no walls, and a read runs into the next test case without a warning.
- A real box is visibly empty. A program doesn't look into the box. If the lid says 3 and you read it as 2, it stops after two envelopes and never mentions the third.
- You can put an envelope aside and open it later. Input comes once. If you need all test cases before you can answer the first, you have to store them.

### Seven small failures

> [!watch] Old results in a new round
> With `balance` and `lowest` created before the outer loop, the sample gives `15 -15`, `10 -15`, `30 -15`. The second wallet starts with the first one's money. Create them inside.

> [!watch] Leaving the inner loop early
> The case above. The smallest test that shows it: a first test case that is decided before its last number, followed by any second test case.

> [!watch] A value that is never read
> Each test has `n`, `k` and a list, but you read only `n` and the list. `k` becomes the first element of the list, and from the second test on everything is shifted. Count the values of a test in the sample and compare with your `cin`.

> [!watch] Working on the stop line
> The input ends with `0`. If you compute first and test afterwards, the output has a line too many: `Match 4: 0`. The order in the loop: read, test for the end, work.

> [!watch] Using t for something else
> With `while (t--)` the value of t changes. A line such as `Case t` would count backwards. Keep a separate counter for the number of the case.

> [!watch] An inner loop that uses up the outer counter
> If the inner loop changes `t`, or uses the same variable as the outer one, the rounds get lost. Give every loop its own variable.

> [!watch] Printing only at the end
> If `cout` stands after the outer loop, you get one line for the last test case. Put it inside, and check that your output has t lines.

### Check yourself

**1. The input is** `2 3 1 2 3 2 5 5`. **The layout is: t, then for each test case n and n numbers. What are the two test cases?**

<details class="answer">
<summary>Only the counts show the borders</summary>

The first 2 is the case count. Read the next 3 as a length, then consume exactly `1 2 3`. That leaves `2 5 5`. The 2 is the next length and the two 5s are its data. No tokens remain.

</details>

**2. A program is right on the first test case of every file and wrong on most later ones. Name two causes.**

<details class="answer">
<summary>What can one round hand to the next?</summary>

Either old values: a variable was not set back to its start. Or a wrong place: the round read too little or too much, so the next one starts in the middle of other data.

</details>

**3. A task asks whether the list contains a 7. You find one at position 2 of 100. What do you do with the other 98 numbers?**

<details class="answer">
<summary>Who reads them if you don't?</summary>

Read them and ignore them. Otherwise the next test case takes the third number for its n. Set a variable such as `found` to true and let the loop run to its end.

</details>

**4. The input ends with a line** `-1`. **Each test case is one number, and it can be 0 or more. Where does the test for −1 stand?**

<details class="answer">
<summary>Read, test, work</summary>

Directly after the reading and before anything is calculated or printed. Only then is −1 never treated as a test case.

</details>

**5. With t = 2, how often does** `while (t--)` **check its condition, and what value does t have afterwards?**

<details class="answer">
<summary>Include the check that fails</summary>

Three times: it sees 2, 1 and 0. After the last look it still takes one away, so t is −1. That is one more reason not to use t after the loop.

</details>

**6. Explain why 10^4 test cases with n up to 2·10^5 can still be a small input.**

<details class="answer">
<summary>Look for the sentence about the sum</summary>

The statement limits the sum of all n to 2·10^5. One test case may be that large, but then the others have almost nothing. All together there are never more than 2·10^5 numbers. [[CON-01.04]] shows how to use that sentence.

</details>

### Change one thing

In the wallet sample, change the first line from 3 to 2 and leave the rest alone. What does the program print, and does it complain?

It prints two lines, `15 -15` and `-5 -5`. Then it ends normally, with three numbers still unread. There is no complaint, because a program doesn't know what it has not read.

The same silence protects your mistakes. If your loop makes one round too few, nothing crashes either. So add one check to your routine that costs two seconds: count the lines of your output. There has to be one answer for every test case.

### What comes next

A count on the lid, or a stop line at the end: in both cases somebody tells you when to stop. The next section handles the third layout, where nobody does.
