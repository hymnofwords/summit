---
id: ADH-06.01
title: "Building the answer backwards"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["building the answer backwards"]
---

> [!story]
> A wall starts bare. A painter can cover one whole row or one whole column with one colour, written as a capital letter. New paint hides old paint. You are shown the finished wall and asked for a painting order that produces it, or told to say that none exists.
>
> The natural attempt is to guess the first stroke, then the second, and search. A wall with 500 rows and 500 columns has 1000 lines and 26 letters, so even the first stroke has 26,000 choices. Which stroke can you be certain about?

The first stroke is the hardest one to see, because almost all of it may have been painted over. The **last** stroke is different. Nothing came after it, so it is still completely visible. Somewhere on the finished wall there must be a full line in one letter.

### The picture

> [!picture] Unstacking posters on a notice board
> People pin posters on top of one another all week. On Friday you want to know the order. You cannot see what was pinned first, because it is buried. You can see which poster is whole. Lift it off, and another one becomes whole among those left.
>
> | At the notice board | In the method |
> |---|---|
> | a poster | one painting operation |
> | a poster with nothing over it | a line whose visible cells share one letter |
> | lifting it off | marking the row or column as removed |
> | the order of lifting | the painting order, reversed |
> | the bare cork at the end | cells that were never painted |
>
> **Where the picture breaks:** a poster has its own edges and you can see which paper is on top. A painted line leaves no edge. Two different lines can look equally removable, and you cannot tell which was painted later. The method is safe anyway, for a reason that needs a proof.

![The wall CAB, CAA, CAB is peeled: column 1, then column 2 and row 2, until nothing remains.](img/01.svg)

### The idea in plain words

Work from the finished wall towards the bare one. Find a row or column whose remaining cells all show the same letter, record it, and cross it out. Repeat. The strokes you recorded, read from last to first, paint the wall.

Crossing a line out means "whatever was there before this stroke no longer matters". The cells under a later stroke are free: any earlier paint is allowed there, because it will be covered.

### A tiny example by hand

Take the wall with rows CAB, CAA and CAB. Look for a line in one letter. Column 1 reads C, C, C. Remove it. Column 2 then reads A, A, A, so it can go as well. Row 2 still has its third cell, an A, and nothing else, so it can also go.

Before you look at the table, predict what is left after those three removals.

{{trace: ADH-06/01.trace.md}}

The program peels the lines in a slightly different order from the hand walk, and that is fine. The hand walk took column 1, column 2 and row 2, which leaves only column 3 with live cells, B and B. The program instead peels rows 1, 2 and 3, which each have one live cell. Either way the wall empties, so the answer is yes. Reading the peeled list backwards gives a painting order.

Notice what made progress. Row 1 began as CAB, three different letters. It never needed to be painted in one go. Two of its cells were covered by column strokes, and what remained became a single B.

### The precise version

A **line** is a row or a column. A cell is **live** while neither its row nor its column has been removed. A line can be **peeled** when it has at least one live cell, all its live cells hold the same letter, and none is bare. Bare cells are written as a dot.

1. While some line can be peeled, record its number and letter, and remove it.
2. When nothing can be peeled, check the live cells. If any of them holds a letter, answer no.
3. Otherwise answer yes and print the record in reverse.

A line with no live cells is skipped. Painting it first would be harmless and pointless.

A subtle rule hides in step 1. A line that contains a bare cell anywhere can never have been painted, because a stroke covers the whole line and paint cannot be removed. Could we peel such a line after its bare cell stopped being live? No. A cell stops being live only when a peeled line crosses it, and a peeled line was painted, so it contains no bare cell. A bare cell therefore stays live until the end, and blocks its own row and column.

> [!pause] A wall has one row, AAB. Can you make it?
> Think about which lines can be peeled first. Rows and columns both count.
>
> <details class="answer">
> <summary>Look at columns too</summary>
>
> Yes. Each of the three columns has one cell, so each is one letter. Painting the columns one at a time gives AAB.
>
> </details>

### Why it works

> [!why] Removing a line never hurts
> Peeling only deletes cells. A line that was one letter before some other removal is still one letter afterwards, unless all its cells have gone. So a chance to peel is never lost.

Here is the full argument, in three claims.

First, **if the loop empties the wall, the printed order is correct**. Play the order forwards. Take any live-at-the-start cell and ask which recorded line removed it first during peeling. That line is the latest stroke in forward order that touches the cell, so it decides the final colour. Its letter matched the cell, because the line was one letter among its live cells and this cell was one of them.

Second, **if a painting order exists, the loop cannot get stuck with paint showing**. Suppose it stops with a painted live cell. Look at all strokes in a real painting order that touch some live cell, and take the latest one. Its line is still unpeeled, since it has a live cell. Every live cell on it was last painted by that very stroke, because no later stroke touches any live cell. So those cells all show its letter. The line can be peeled, which contradicts "stuck".

Third, **the loop ends**, since every round that continues removes at least one of the finitely many lines.

The second claim is where the word **greedy** belongs. A greedy method commits to a choice and never takes it back. Here any peelable line will do, and the proof shows why no choice can lead to a dead end. Check it on the example: after removing column 1 first, column 2 was still peelable, and it would have stayed peelable whatever else we removed first.

### What it costs

The teaching program rescans every line in every round. One round reads each cell at most twice, and there are at most R + C rounds. That is O((R + C) · R · C). For R = C = 500 it is about 500 million cell reads in the worst case, which is too slow to rely on.

The compact program keeps, for each line, a count of each letter among its live cells. Removing a line updates the crossing lines, one count each. Finding the next peelable line still loops over all lines in each round, at 27 counts apiece. The total is O((R + C) · R · C) only if you rescan cells; here it is O(27 · (R + C)^2 + R · C), about 27 million steps at the same size. Memory is 27 counters per line.

### The code

The teaching program returns the operations so that another program can replay them.

{{code: ADH-06/01.teach.cpp region=solve}}

{{code: ADH-06/01.teach.cpp region=main}}

Read the inner test with care. `letter == 0` after the scan means the line had no live cell, so there is nothing to record. A dot makes the line unusable at once. The compact version keeps the counts and skips any line whose bare counter is not zero.

{{code: ADH-06/01.contest.cpp region=solve}}

Because many painting orders are valid, the tests do not compare the printed lines. A checker replays each printed order on a bare wall and compares the result with the input. A second program finds every reachable wall by searching forwards, and the two answers must agree.

### Example problem E1: the queue that remembers who was taller

Five people with heights 1 to 5 stand in a queue. Each reports how many taller people stand in front. The reports, front to back, are 0, 0, 2, 1, 3. Find the heights.

**Natural attempt.** Fill in the front person first. Their report is 0, so no one before them is taller, but that says nothing about their own height. The front knows the least.

**Look from the back instead.** The last person has everyone else in front. A report of 3 means exactly three of all the people are taller. With heights 1 to 5 still unused, three are taller only for height 2.

Remove that height and the last person. The problem that remains has the same shape, one smaller, which is the whole point of working backwards.

| Person, from the back | Report | Unused heights before choosing | Height chosen |
|---|---|---|---|
| fifth | 3 | 1 2 3 4 5 | 2 |
| fourth | 1 | 1 3 4 5 | 4 |
| third | 2 | 1 3 5 | 1 |
| second | 0 | 3 5 | 5 |
| first | 0 | 3 | 3 |

The queue is 3, 5, 1, 4, 2. Each report is now true: for instance the third person, height 1, has two taller people in front.

Why is there no choice? The last person's height is fixed by the report, and after removing them the other reports do not change, because the removed person stood behind everyone else. That second sentence is what you must check in any backward construction: **does removing the last item leave a smaller problem of the same kind?**

The answer also exists exactly when every report is smaller than the person's position, counted from 1. Otherwise some step has too few unused heights.

### Example problem E2: recognise the shape

Backward construction is worth trying when you notice any of these.

- The statement describes a process where later steps overwrite earlier ones.
- Each step's rule depends on everything that was there before, so the last step has the cleanest trace.
- You are asked to reach a target from a simple start, and the target restricts the last move much more than the start restricts the first.

It is not a promise. If several last moves are possible and they lead to different smaller problems, you need a proof that any of them is safe, or a different method such as search.

### Where the method can fail

Change the rules so that a stroke paints a row **or** flips a column's letters. Now a later action depends on what was underneath, the last action need not leave a visible mark, and peeling loses its footing. The argument used one property only: a later stroke completely determines the cells it touches.

### Mistakes and misconceptions

> [!watch] Forgetting to turn the list round
> The wall `AB` over `AB` is peeled: first column 1, then column 2. That is the **last** paint first. Printed like this, the order is right only by chance. Reverse the list before the output, and paint the result once as a check.

> [!watch] Treating a dot as a wildcard
> On a one-cell row A-dot, a dot cannot be painted over and then removed. The line containing it is never a stroke.

> [!watch] Peeling an empty line
> All cells of row 3 are already gone. "All remaining letters are equal" is true for no letters at all, so you record the row again and again. Mark a line as done, and skip lines without living cells.

> [!watch] Demanding that the whole line is equal
> The row `CAB` never has one letter only, so you say "impossible". But the columns with C and B were painted later and are peeled first. Then only A is left. Compare only cells that are still there.

> [!watch] Only one pass
> In the first pass only the last column can be removed. After that the first row would be free, but the loop is already behind it. You report "impossible". Repeat passes until one of them changes nothing.

> [!watch] Undoing in an order that changes the rest
> In the queue, everybody says how many taller people stand in front. If you remove the front person, these numbers change for all behind. The last person influences nobody. Undo the step on which nothing else depends.

> [!watch] Trying every order of removal
> Sometimes two lines are ready at once, and you may feel that you must explore both choices. You need not. Removing one line only makes other lines easier: a line that shows a single letter still does so afterwards. Take any ready line. Trying all orders would cost factorial time and find nothing new.

### Check yourself

**1. What is certain about the last stroke?**

<details class="answer">
<summary>Nothing came after it</summary>

Its whole line still shows its letter, since nothing was painted over it later. That is why the last stroke can be found first.

</details>

**2. The wall AB over BA: yes or no?**

<details class="answer">
<summary>Look for one line in one letter</summary>

No. Both rows and both columns contain two letters, so nothing can be the last stroke.

</details>

**3. Why can peeling in the "wrong" order not spoil things?**

<details class="answer">
<summary>Removal only deletes cells</summary>

A line that was one letter stays one letter until it has no live cells.

</details>

**4. Why is the printed order not compared with a fixed expected output?**

<details class="answer">
<summary>Many answers</summary>

Different peel orders give different valid paintings. A checker replays them.

</details>

**5. In the queue example, what would a report of 5 from the fifth person mean?**

<details class="answer">
<summary>Count the others</summary>

Impossible. Only four other people exist.

</details>

**6. Explain in two sentences why the queue shrinks cleanly.**

<details class="answer">
<summary>Who saw the removed person</summary>

The last person stands behind everyone, so no report counts them. Removing them leaves every other report true.

</details>

### Change one thing

Allow strokes that paint only the first k cells of a row, with k chosen freely. A row is no longer one line but many possible prefixes. Peeling still works, but you must now look for a prefix whose live cells share a letter, and the proof repeats with "prefix" in place of "line".

Next, you will learn to decide whether an answer exists at all before building one: [[ADH-06.02]].
