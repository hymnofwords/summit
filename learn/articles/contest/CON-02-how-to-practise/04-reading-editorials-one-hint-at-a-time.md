---
id: CON-02.04
title: "Reading editorials one hint at a time"
level: L0
hard: false
prereqs: ["CON-02.03"]
cues: ["reading editorials one hint at a time", "how to read an editorial", "I read the solution but can't write it", "should I look at the tags", "hide tags codeforces", "how to use hints", "editorial has no hints", "spoilers in comments", "reading other people's code", "learning from solutions", "editorial too hard to understand"]
---
> [!story] Thirty seconds to read, nothing learned
> Sam's time box ran out on a problem. He opens the editorial and reads it from top to bottom in thirty seconds. It all makes sense. "Right," he thinks, "I almost had that." He closes the tab and moves on to the next problem.
>
> The next morning, on review day, he tries to write that solution again. He remembers that the editorial talked about "the total", but not why, and not what to do with it. He has to read the editorial again, as if for the first time.
>
> Sam did two things that waste an editorial. He read all of it at once, so the solution arrived before his own thinking could use any part of it. And he never tested whether he could produce it himself. This section is about doing the opposite: taking help in the smallest pieces that work, and checking yourself after each one.

### The picture: a driving instructor with dual brakes

> [!picture] A driving instructor with dual brakes
> A learner driver sits at the wheel. The instructor beside them has a second brake pedal and sometimes reaches for the wheel. A good instructor stays quiet while the learner drives well. When the learner hesitates, the instructor asks a question: "What does that sign mean?" Only if that is not enough do they say what to do, and only in an emergency do they brake or steer themselves. As soon as the learner is back in control, the instructor goes quiet again.
>
> | The driving lesson | Reading an editorial |
> |---|---|
> | The learner at the wheel | You, working on the problem |
> | The instructor staying quiet | Your time box, with no help ([[CON-02.01]]) |
> | "What does that sign mean?" | A question you ask yourself, or the problem's tags |
> | "Slow down here" | The first hint |
> | "Turn left at the junction" | The next hint, or the main idea |
> | The instructor steering the car | Reading the full solution, or the code |
> | The learner taking the wheel back | Closing the editorial and continuing alone |
> | A lesson where the instructor drove all the way | Reading the whole editorial at once |
>
> A lesson where the instructor drives is comfortable and teaches nothing. A lesson with no instructor at all may end in a ditch. The skill is in giving the right amount of help, and then handing the wheel back.

### The idea in plain words

When your time box ends, you take help, but in layers, from the smallest to the largest. After each layer you stop reading and think again. You go to the next layer only if the one before was not enough.

Pólya wrote this down for teachers long ago. The student should do as much of the work as possible. A teacher who does not help at all leaves the student stuck, and a teacher who helps too much leaves nothing for the student to do. The best help is a question the student could have asked themselves [[book:POLYA:OPS/xhtml/part1.html|(Part I, §1)]]. When you read an editorial alone, you are both the teacher and the student. Reading one hint at a time is how you avoid helping yourself too much.

The second half of the idea is the test. Reading a solution and understanding it is much easier than producing it. So after you understand, you close the editorial and write the solution from memory. If you get stuck, you have found the exact part you did not really understand.

### The ladder of help

Take these layers in order. After each one, close the editorial and give yourself a short box, about 10 to 15 minutes, before the next.

| Layer | What you look at | What it gives away |
|---|---|---|
| 0 | Your own questions: What is asked? What are the limits? Did I use all the information in the statement? Have I seen a problem like this? | Nothing. This is the last step inside your own box. |
| 1 | The problem's tags (if you keep them hidden) | The general method, for example "greedy" or "math" |
| 2 | The editorial's first hint | A direction: what to look at |
| 3 | The next hint, one at a time | A smaller step towards the idea |
| 4 | The solution idea | The key step, in words |
| 5 | The details and the proof | Why it works and how to handle the edge cases |
| 6 | The editorial's code, or other people's code | How to write it; read only after your own code is accepted |

![Seven layers of help. Your own questions give away nothing, the tags give the method, hints give small steps, and the code gives away all of it.](img/help.svg)

The questions in layer 0 come from Pólya's list. He says they work as well for someone working alone as for a teacher with a class [[book:POLYA:OPS/xhtml/part1.html|(Part I, §2)]]. Asking them once more, on purpose, often finds the idea without any outside help.

The Ladder's stuck ladder uses the same order at the end. After the box: read only the first hint (or the tags), try again for 15–20 more minutes, then read the editorial, close it and write the solution from memory, then add a line to your Lessons log.

> [!pause] Quick check
> You read the first hint of an editorial and an idea comes to you right away. What do you do next?
>
> <details class="answer">
> <summary>What do you do with a good idea?</summary>
>
> Close the editorial and work on the idea yourself, with a short box. Do not read on "just to check". If the idea works, you solved the problem with one hint, and you write it in the Lessons log as "with hint".
>
> </details>

### The precise version: after you have read enough

1. **Close the editorial** as soon as you understand the idea.
2. **Write the solution from memory**, without looking. If you get stuck at some point, reread only that part, close it again, and continue.
3. **Submit it.** It is done when the judge says Accepted.
4. **Write the Lessons log row** ([[CON-02.03]]): which layer you needed, what you missed, the idea to remember.
5. **Then, and only then, compare.** Read the rest of the editorial and one or two accepted solutions by strong contestants. Look for a shorter way to write it, or a case you handled by luck.

> [!why] Why layers work better than reading everything
> Each layer you read before thinking again is help you did not need to take. A hint uses your own failed attempts: you have spent the box looking at the problem, so a small push often connects to something you already noticed. A full solution replaces your attempts with someone else's. It is understood in a minute and forgotten in a day, because none of it grew out of your own thinking. Layers keep as much of the solution yours as possible, and what is yours stays.

### Example 1: a problem with three hints

Here is a small problem, with an editorial written in layers.

> **Equal piles.** There are n piles of coins. In one move you take one coin from any pile and put it on any other pile. What is the smallest number of moves that makes all piles equal? Print −1 if it cannot be done.
>
> Sample: piles 5, 1, 3, 7. Answer: 4.

> [!pause] Try it first
> Take ten minutes with paper. Can you make the sample piles equal in fewer than five moves? And can you say why nobody can do it in three?

The learner's 30-minute box ends with notes like "try to move coins from the biggest to the smallest pile?" and a hand simulation that took 5 moves on the sample. That is one too many, and they do not know why.

**Hint 1: "Does the total number of coins ever change?"** The learner closes the editorial. No: a move takes one coin and puts it back somewhere else, so the total stays 16. Then all four piles must end with 16 / 4 = 4 coins. And if the total cannot be divided by the number of piles, it is impossible: piles 2 and 3 have total 5, which two equal piles cannot share, so the answer is −1. Ten minutes pass with this, but how many moves is still unclear.

**Hint 2: "Look at one pile that has too many coins. How many moves must touch it?"** Closed again. Pile 5 has one coin too many, and every move takes away at most one coin from it, so at least 1 move must start there. Pile 7 has 3 too many: at least 3 moves. So at least 1 + 3 = 4 moves. And 4 moves are enough: each one takes a coin from a pile with too many and gives it to a pile with too few. The learner's first try wasted a move by giving a coin to a pile that later had to give one back.

**Hint 3** said "add up the extra coins of the piles above the average". The learner never needed it. They write the solution, test it against a slow program that tries every possible sequence of moves on small piles (it agreed on every case with up to 3 piles and up to 4 coins each), and submit.

Lessons log row: "Solved with 2 hints. Missed: the total never changes, so the final pile size is fixed. Idea: when moves keep something constant, find the constant first; it tells you the end state. Then count what each move can fix."

Two hints instead of the whole editorial. The parts that came from the learner's own thinking, like counting the moves each pile needs, are the parts they will remember.

### Example 2: an editorial with no hints

Many editorials give the solution straight away, with no hints. Then you make your own layers: cover the text with your hand or a sheet of paper, and uncover one line at a time. Stop at the first line that tells you something new, and think again.

Take the bulbs problem from [[CON-02.01]]: n bulbs, person k flips every k-th bulb, how many are on at the end? Suppose the editorial reads, line by line:

1. "Bulb x is flipped once by every person k that divides x."
2. "So bulb x ends on exactly when x has an odd number of divisors."
3. "Divisors come in pairs k and x / k, except when k = x / k."
4. "So only perfect squares have an odd number of divisors."
5. "The answer is the number of squares from 1 to n, which is the whole-number part of the square root of n."
6. The code.

A learner who had already tried small cases uncovers line 1 and stops. With that line, their table from small cases (bulbs 1, 4 and 9 on when n = 10) starts to make sense: bulb 6 has divisors 1, 2, 3 and 6, four flips, so it ends off. Bulb 9 has divisors 1, 3 and 9, three flips, so it stays on. After a few minutes they see lines 2 to 4 themselves. Line 1 was the only help they needed.

If an editorial is too short or too hard to follow, look at the comments under it (only after your box). People often explain the idea in a different way there. Accepted solutions by others can also help, read only after you have tried writing your own.

### Keeping the box clean: hiding spoilers

Help that arrives by accident is still help. Keep it away during your box:

- **Hide the tags.** On the Ladder's day 2 you turn on "hide tags for unsolved problems" in your Codeforces settings. Tags like "greedy" or "binary search" are layer 1 of the help. They are useful after the box and spoilers before it.
- **Keep comments closed.** The comments under a problem often contain the idea in one line.
- **Do not search the problem's name** during the box. Search results show editorial titles and summaries.
- **Rating is a small spoiler too.** Knowing that a problem is rated 800 tells you the solution is short. That is fine for practice lists, but avoid looking it up in the middle of a box to decide whether to give up.

### Problems far above your level

Sometimes you read the editorial of a problem far beyond you, out of curiosity, for example the last problem of a contest. Here the layers matter less, because you are not trying to solve it. Zeitz compares studying such classic problems to a jazz student listening to great recordings: you cannot play it yet, but hearing it shows you what is possible [[book:ZTZ:26|(p. 10)]]. Read it slowly, enjoy it, write one line if something surprised you, and do not count it as practice.

### Where the picture breaks

- **An instructor sees what you are doing; an editorial does not.** It cannot tell whether you are nearly there or completely lost, so it cannot choose the right hint for you. You must choose, by reading less than you think you need.
- **An instructor can be asked a question; an editorial cannot.** If a hint makes no sense, there is no one to rephrase it. The comments and other people's solutions are the nearest thing to a second explanation.
- **An instructor can take the wheel back from you; an editorial cannot take it from you.** Nothing stops you reading to the end. The discipline has to come from you, which is why a sheet of paper over the text helps.
- **A driving lesson ends when you arrive; reading ends when you have written the code.** Understanding the route is not arriving. The test is writing the solution from memory and getting Accepted.

### Mistakes and misconceptions

> [!watch] Reading the whole editorial at the first wall
> Reading everything at once turns a training problem into a reading exercise. Take the smallest layer first, and think again after each one.

> [!watch] Reading the code first
> The code shows how, but hides why. If you read code before the idea, you learn one program, not a method. Code comes last, after your own Accepted.

> [!watch] Tags that are always visible
> Next to the problem stands "dp, bitmasks, 1900". You have not read a line and already know the method. In the contest nobody shows you this. Hide the tags in the settings before the first practice day.

> [!watch] "I understood it" instead of "I wrote it"
> Nodding along is not the test. Close the editorial and write the solution. The places where you get stuck are the places you did not understand.

> [!watch] Rereading the editorial while writing your code
> Glancing back at every line turns writing from memory into copying. If you must reread, reread one part, close it, and continue alone.

> [!watch] No time box after a hint
> A hint followed by reading straight on is the same as no hint. After each layer, close it and give yourself 10 to 15 minutes.

> [!watch] Logging "read the editorial" without the layer
> Write how much help you needed: tags, one hint, two hints, the full idea. Over time this shows whether you need less help, which is a real sign of progress.

### Check yourself

**1. In your own words, why read an editorial one layer at a time instead of all at once?**

<details class="answer">
<summary>Whose solution is it in the end?</summary>

Every layer you read before thinking again is help you might not have needed. A small hint connects to your own attempts and lets you finish the solution yourself, so more of it is yours and stays with you. Reading everything at once replaces your thinking with someone else's, and it is forgotten quickly.

</details>

**2. Put these in the order you should use them: the editorial's code, the first hint, the tags, the solution idea, your own questions about the statement.**

<details class="answer">
<summary>Smallest help first</summary>

Start with your own questions about the statement. Then try the tags, a first hint and the solution idea, in that order. Stop as soon as you can name a next step and try it yourself. Compare the editorial code only after attempting your own implementation.

</details>

**3. True or false: once you have understood the editorial's idea, the problem is done and you can move to the next one. Give a reason.**

<details class="answer">
<summary>What has not been tested yet?</summary>

False. You still close the editorial, write the solution from memory, submit it until it is accepted, and log what you missed. Understanding while reading is much easier than producing alone; writing it shows whether you really have it.

</details>

**4. An editorial has no hints: it starts with the idea and ends with code. How do you still read it one step at a time?**

<details class="answer">
<summary>Make the layers yourself</summary>

Cover it with your hand or a sheet of paper and uncover one line or sentence at a time. Stop at the first line that tells you something new, close or cover it again, and think for 10 to 15 minutes before uncovering more.

</details>

**5. What changes if you leave tags visible for unsolved problems?**

<details class="answer">
<summary>Which skill do you stop training?</summary>

Every problem starts with its method already named, so you never practise recognising the method yourself, which is what contests test. The tags are layer 1 of the help; with them visible, you take that help before your time box even starts.

</details>

**6. Explain it back: in three sentences, what would Pólya's advice to teachers mean for you, reading an editorial alone?**

<details class="answer">
<summary>Teacher and student in one person</summary>

Pólya says a teacher should help neither too much nor too little, so that the student does a reasonable share of the work, ideally with a question the student could have asked. Reading alone, you are both teacher and student, so you must give yourself the smallest help that gets you moving again. That means your own questions first, then one hint at a time, and closing the editorial as soon as you can continue alone.

</details>

### Change one thing

Put one more coin on the biggest pile: 5, 1, 3, **8**. How many moves now, and which hint would you have needed?

The total is 17, and four equal piles cannot share 17 coins. The answer is **−1**, and hint 1 alone is enough to see it. Now put three more coins on the same pile: 5, 1, 3, 11. The total is 20, every pile must end with 5, and only the last pile has too many, 6 of them. The answer is **6** moves. A search through all move sequences gave the same two answers.

Look at which hint did the work each time. The first hint (the total never changes) decided everything in the first case and half of the second. That is the line for your Lessons log, because it will help on problems that have no coins in them.
