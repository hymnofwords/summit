---
id: ADH-02.04
title: "Clean-code habits"
level: L2
hard: false
prereqs: [ADH-02.03]
cues: ["clean-code habits", "readable contest code", "names that say what", "one function one job", "tables instead of branches", "direction table", "magic numbers", "copy paste bugs", "find the repeated shape", "refactor", "assert on state", "structure before typing", "short functions", "dispatch on command letter"]
---

### Code that you can still read at minute forty

In a contest you write code once and read it several times: while you write it, when a test fails, and when you hunt a bug. The reader is always you, tired, under the clock, and the one thing that you cannot afford is code that needs to be decoded. That is the whole reason for clean-code habits in a contest. They are not about style prizes. They are about **fewer bugs and faster debugging**.

The same textbook that reported the ranking problem with 3.59 attempts per accepted solution says that implementation problems get much easier when you know your language well and write structured code: split into functions, group data in structures, choose good names (*Principles of Algorithmic Problem Solving*, chapter 4). It adds that spending a minute or two thinking about how to organise a complex solution can pay off in shorter code and fewer bugs. The chapter shows a chess problem whose first solution had almost 300 lines and was rewritten to under half that, by spotting a common shape in all the piece moves. We will do the same on a smaller scale.

> [!picture]
> **Everyday picture: labelled moving boxes.** On moving day you can pack fast by throwing everything into boxes. The new flat then has twenty boxes marked *stuff*. Finding the kettle means opening them all. Or you spend ten seconds per box to write *kitchen: kettle, mugs* on the lid. Unpacking is quick, nothing is lost, and a helper can work without asking you. Clean code is the second way: a little work at packing time to save a lot at unpacking time.
>
> | On moving day | In the program |
> |---|---|
> | a label on the lid | a **name** for a variable or function that says what it holds or does |
> | one room per box | **one job per function** |
> | a packing list taped inside | a short **comment** where the reason is not plain from the code |
> | the same item packed twice | **copy-pasted code**: two places to fix |
> | a box marked "stuff" | a variable called `a2`, `tmp` or `x1` |
> | checking the box count at the end | an `assert` that the state still makes sense |

![Left, three unlabelled boxes marked a, tmp and x2. Right, three boxes labelled plates, books and coats with the room they belong to.](img/boxes.svg)

### The idea in plain words

Seven habits cover most of what helps in a contest. None of them takes much time, and each one removes a particular kind of bug.

1. **Names that say what.** `inside` and `peak` beat `a` and `b`. Use one convention for the whole program: all positions 0-based, or all 1-based, never both.
2. **One function, one job.** A function that reads, computes and prints is three jobs. Split them, and each can be tested alone ([[LNG-09.06]]).
3. **Tables instead of branches.** When four cases differ only by numbers, put the numbers in an array and index it.
4. **Named constants instead of magic numbers.** `FREE_DAYS = 3` says what `3` means and lets you change it in one place.
5. **Find the repeated shape.** If you paste a block and change two characters, the block wants to be a function, or the two cases want to be one case with a parameter.
6. **Group data that travels together.** A position `(x, y)` and a facing `dir` belong in one `struct` if you pass them to three functions ([[LNG-14.01]]).
7. **Check the state with** `assert`. Write down what must be true after each step and let the program test it ([[CON-03.05]]).

What these have in common is that they **move the difficulty from the logic to the structure**. When the structure is simple, there is little left that can go wrong.

### The precise version

Here is one small task, written twice. A robot stands at `(0, 0)` facing north. A string of commands moves it: `F` steps one cell forward, `B` steps one cell back, `L` turns 90 degrees left, `R` turns 90 degrees right. Where does it end?

First the copy-and-paste style that comes to mind when you type fast:

{{code: ADH-02/robot.cpp region=messy}}

It works. It also has sixteen hand-written branches: four for each of the four commands, each repeating the same four facings. One mistyped sign in one branch is invisible on the sample and wrong on a hidden test, and all the branches look alike when you re-read them.

Now the tidy version:

{{code: ADH-02/robot.cpp region=tidy}}

The facing is a number from 0 to 3, in the order north, east, south, west, so that turning right adds one and turning left subtracts one, modulo 4 (written `+ 3` to avoid a negative remainder, [[LNG-05.02]]). The two tables `DX` and `DY` hold the step for each facing. A back step is a forward step with the sign flipped, so `B` and `F` share one line. The first version has 29 lines in its region and the second has 16, and the second has nothing left to mistype except two tables of eight numbers.

Are they really the same? The program below runs both versions on 5000 random command strings and asserts that they agree, then prints six hand-checkable cases:

{{trace: ADH-02/robot.trace.md}}

Check one row by hand: `FLFRB` starts north. `F` goes to `(0, 1)`. `L` turns west. `F` goes to `(-1, 1)`. `R` turns north again. `B` steps back, south, to `(-1, 0)`. The table says `(-1, 0)`. The last row, `BBLF`, shows that a robot can start by going backwards: `B` twice gives `(0, -2)`, `L` turns west, `F` gives `(-1, -2)`.

### Example 1 · Finding the repeated shape

How did the messy code become the tidy one? Not by cleverness. By asking, for each block, *what is the same in the copies?*

- The four `L` branches all say *the next facing after this one in a fixed cycle*. A cycle is arithmetic on an index, so the facing becomes a number, and `L` becomes `dir = (dir + 3) % 4`.
- The four `F` branches all say *add a fixed pair of numbers that depends on the facing*. That is a table lookup: `x += DX[dir]; y += DY[dir];`.
- `F` and `B` differ only in the sign. So one line handles both, with a `step` of `+1` or `-1`.

The same trick is the heart of the chess example in the textbook. All the pieces except pawns move by the rule *pick a direction from a list and go up to some number of steps, stopping at the edge or a piece*. A king has the eight directions and a limit of one step, a queen has the same eight with no limit. Once the movement is written as *directions plus a step limit*, the many pieces collapse into one function and a few lists. The lesson to take is not about chess but about the question: *what do my copies have in common, and can that be a parameter or a table?*

For grids the same table has a familiar form, which [[LNG-12.03]] introduced for four-way movement:

{{code: ADH-02/snippets.cpp region=direction-table}}

### Example 2 · Names and constants

Look again at the fine function from the previous sections. Compare the bare line `owed = min(2 * a + 5 * b, price);` with this version:

{{code: ADH-02/snippets.cpp region=named-constants}}

The second is longer and reads like the statement: a number of free days, a number of days at the cheap rate, a cheap rate and a dear rate. If the statement had said *the first 5 days are free*, you would change one constant and check the rest by eye. In the first form, the `3` and the `7` are buried in the arithmetic and the `10` is hidden in a formula.

Two small rules on constants. Use `const int` (or `constexpr`) at the top of the file, one line per fact. And do not name a constant `TWO`: if the name only repeats the number, it carries no meaning. The name should say *what the number is for*.

Names inside functions follow the same idea. `inside`, `peak`, `wasFull` and `emptied` from the door log in [[ADH-02.03]] let you read the loop as a sentence. A version with `a`, `b`, `f` and `e` is the same program and takes twice as long to check.

### Example 3 · How much structure is enough

Clean code can be overdone. A 15-line problem does not need a class hierarchy, and it does not need six functions. The aim is **the smallest structure that removes the risk**. A decision rule that works:

- *Fewer than about 25 lines and no repeated block:* write it straight, with good names and a constant or two.
- *A block that repeats three or more times with small changes:* make it a function, or a table.
- *More than five rules, or rules that interact:* one function per rule, as in [[ADH-02.02]].
- *State that travels together* (`x`, `y`, `dir`): a `struct`, once the same three variables appear in more than two function signatures.
- *A subtle part that you will need to test alone:* make it a function even if it is called once.

Take **one or two minutes before typing** to choose among these. The textbook's estimate is that this pays back through shorter code and fewer bugs. In practice the structured version is rarely much longer than the plain one, and it is easier to debug when a test fails.

And once the code is accepted, do not tidy it in the contest. Tidying is for practice. Use the minutes after the contest to rewrite one accepted solution in a cleaner way and check it with a brute force or a stress test ([[CON-03.07]]), because a refactor without a check is a good way to introduce a bug.

> [!why]
> **Why structure removes bugs and not only mess.** A bug needs two things: a place to hide and a moment when you do not look. Repeated blocks give it many places, since a slip in one of the four copies looks like the other three. A table has one place, and you can read it as data. Long functions give it many moments, because you must hold the whole function in your head to check one line. Short functions with one job let you check each in isolation. The effect is statistical: you do not make fewer typing errors, but each one is caught sooner or cannot happen at all. This is true even for the experienced, as the book's own first solution to the chess problem shows: it had a misspelt helper name, a list of knight moves called `rook`, and a missing check that only the cleanup uncovered.

### What it costs

Clean code costs seconds, not minutes, when you have built the habit: a few good names, a constant, a table. It costs more the first times, because you are choosing among designs you have not seen before. That is why the habit is built by writing the same task twice, as in this section, and comparing.

There is also a small cost in **run time** for tiny functions and `assert`s. The functions are inlined by the compiler at `-O2`, so you pay nothing. Asserts cost a comparison each, which matters only in the hottest loops and disappears when `NDEBUG` is defined ([[CON-03.05]]). A table lookup is not slower than a chain of four comparisons.

### Where the picture breaks

The moving boxes fit most of the story and not all of it:

- **Labels cost the same however big the move is.** In a program a label can also be wrong. A name that said `peak` and now holds something else is worse than `tmp`. Keep names true when the code changes.
- **A mover keeps the boxes.** Contest code is thrown away. Spend the effort where it reduces bugs *in this contest*, and do not polish what nobody will read.
- **Boxes are independent.** Functions share variables when they use globals, and a function with a hidden dependence is harder to test. Prefer parameters to globals when the program is more than a page.
- **There is no clock when you pack.** In a contest, a refactor in the last ten minutes is more dangerous than the mess it removes.

### Common mistakes

> [!watch]
> **Copy-paste with a missed edit.** Symptom: one of four similar branches has the wrong sign or variable. Cause: the block was pasted and three of four edits were made. Fix: turn the block into a function or a table the second time it repeats, not the fourth.

> [!watch]
> **Names that lie.** Symptom: you read `count` and it is a sum, or `n` means two things. Cause: a variable reused for another purpose. Fix: one name, one meaning. Make a new variable.

> [!watch]
> **Magic numbers.** Symptom: a `7` or a `10` in a formula that nobody can explain after an hour. Cause: typing the numbers from the statement straight into expressions. Fix: a named constant at the top of the file.

> [!watch]
> **Mixed index conventions.** Symptom: some arrays are 1-based and some 0-based, and every access carries a `-1` or `+1`. Cause: reading input one way and storing another. Fix: choose one convention for the program, and convert once at the input.

> [!watch]
> **Over-engineering a small problem.** Symptom: three classes and an interface for a 15-line task, and time gone. Cause: practising style where it does not pay. Fix: apply the decision rule: structure only where it removes a specific risk.

> [!watch]
> **Refactoring without a check.** Symptom: after a "cleanup", the program fails a test it used to pass. Cause: no comparison with the old version. Fix: keep the old version and compare the two on random inputs, as the robot program does.

> [!watch] **Commenting what instead of why.** Symptom: the line `i++; // increase i` helps nobody, and the strange `+ 59` two lines later stands alone. Cause: comments are written from habit. Fix: comment only what the code cannot say itself: a reason, a unit, a limit. For example `// started hours, so round up`.


### Check yourself

1. **Q1:** Which of the seven habits turns four copied `if` branches into one line?

<details class="answer">
<summary>Show answer</summary>

Tables instead of branches (habit 3), together with finding the repeated shape (habit 5): the four branches differ only by numbers, so the numbers go in an array indexed by the facing.

</details>

2. **Q2:** The facing is an integer 0 to 3 with turning right adding one. How do you turn left without a negative remainder?

<details class="answer">
<summary>Show answer</summary>

Use `(dir + 3) % 4`. Three right turns equal one left turn. At direction 0 this gives 3, while `(dir - 1) % 4` gives −1 in C++. For directions 1, 2 and 3 the formula gives 0, 1 and 2.

</details>

3. **Q3:** Why is a back step coded as a forward step with the sign flipped?

<details class="answer">
<summary>Show answer</summary>

The two moves differ only in direction along the same axis. One line with `step = +1` or `-1` has no copy to mistype, and a change to the facing rule applies to both.

</details>

4. **Q4:** When is a `struct` worth it for a small problem?

<details class="answer">
<summary>Show answer</summary>

When the same few variables travel together through more than two function signatures, for example `x`, `y` and `dir`. For a 15-line task that never passes them around, plain variables are fine.

</details>

5. **Q5:** You want to tidy an accepted solution. What do you do before and after?

<details class="answer">
<summary>Show answer</summary>

Keep the old version. After the rewrite, run both on many random small inputs and compare the outputs. Do it after the contest, not during it.

</details>

6. **Q6:** `bool f = true; if (f == true) { … }`: name two things you would change, and why.

<details class="answer">
<summary>Answer</summary>

The name: `f` says nothing, `isOpen` would. And the comparison: `if (isOpen)` says the same in fewer signs and avoids the slip `if (f = true)`, which is always true.

</details>

### Variants and extensions

- **Commands as a** `switch`. A command letter chooses an action. A `switch` with one `case` per letter is clearer than an `if` chain when there are five or more ([[LNG-06.03]]).
- **Rules as data.** A table of thresholds and rates replaces an `if` chain when tiers grow.
- **A** `step` **function.** In a simulation, put one round into a function `step(state)` and loop over it, which makes a trace easy to print.
- **Return values over globals.** Functions that return their result can be asserted on directly.
- **Small helpers from the library.** `min`, `max`, `abs`, `swap`, `accumulate` ([[LNG-17.08]]) replace several lines of hand-written code each.
- **Templates.** Your own header with fast input, `using ll = long long;` and nothing else, is a clean habit. Heavy macros are not.

### What to practise next

- **Drill 1:** take an old accepted solution with a repeated block and rewrite it with a table or a function. Compare the outputs on random inputs.
- **Drill 2:** extend the robot with a command `S` (spin 180 degrees) in both versions and count the lines you had to touch in each.
- **Drill 3:** replace every magic number in a solution of yours with a named constant and check whether any of the names turned out to be wrong.

### Quick recap

- Clean code in a contest means fewer bugs and faster debugging, not style points.
- Use names that say what, one job per function, tables for repeated cases, constants for numbers.
- When you paste a block and change two characters, find the shape that the copies share.
- Choose the smallest structure that removes a real risk, and spend a minute on it before typing.
- Assert what must be true about the state.
- Tidy only with a comparison against the old version, and after the contest.
