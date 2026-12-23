---
id: CON-02.01
title: "Time boxes"
level: L0
hard: false
prereqs: ["CON-01.01"]
cues: ["time boxes", "how long should I think before reading the editorial", "how long to spend on one problem", "when to give up on a problem", "stuck for hours on one problem", "I read the editorial too fast", "how much time per problem in practice", "daily study time", "how to plan a study session", "time limit for practice problems"]
---
> [!story] Two evenings on the same problem
> Two friends practise on the same problem on the same evening.
>
> The first one refuses to give up. At 7 pm she starts, at 8 pm she is still trying the same idea, and at 10 pm she closes the laptop, tired and annoyed. She solved nothing that evening and did not try a second problem. She also feels worse about herself.
>
> The second one reads the statement, thinks for five minutes, feels lost and opens the editorial. Ten minutes later he has an Accepted. He feels good. A week later the same idea appears in a contest, and he does not recognise it. He never did the thinking, so nothing stayed.
>
> Both evenings were wasted, in opposite ways. One person thought too long without help. The other got help too early. The fix for both is the same small habit: decide in advance how long you will think on your own, and keep to it. That decision is called a **time box**.

### The picture: a parking meter

> [!picture] A parking meter
> When you park in a paid street, you decide first how long you will stay, and you pay for that time. The meter then counts down. You do your errand without checking your watch every minute. When the meter runs out, you do not stay "a little longer" by accident. You either drive away, or you walk back and pay for more time, on purpose.
>
> | The parking meter | Your practice |
> |---|---|
> | Choosing how long to park, before you leave the car | Choosing the time box before you read the problem |
> | Paying for that time | Starting a timer |
> | Doing your errand without watching the clock | Thinking about the problem with full attention |
> | The meter running out | The time box ending |
> | Walking back to pay for a little more, on purpose | One hint, then 15–20 more minutes |
> | Driving away | Reading the editorial and learning the solution |
> | A parking ticket for staying too long | A whole evening lost on one problem |
> | Leaving after five minutes when you paid for an hour | Giving up long before the box ends |
>
> The point of the meter is that the decision happens once, calmly, before you start. In the middle of an errand, or in the middle of being stuck, you make worse decisions.

### The idea in plain words

A time box is the amount of time you allow yourself to think about a problem alone, before you take any help. You set it before you start. You keep it in both directions. You do not take help before the box ends, and you do not keep struggling silently after it ends.

Why both directions? The time you spend really thinking, trying ideas and failing, is where you learn. Reading a solution feels like learning, but it teaches much less. So a box that is too short throws away the most useful part of practice. On the other hand, hours of being stuck in the same place teach little. You get tired, you lose confidence, and you solve fewer problems. A box that is too long wastes time and spirit.

Zeitz describes the beginner's problem well. A beginner often gives up quickly: they do not know how to begin, or they make a little progress and stall, or they try a few things and quit [[book:ZTZ:18|(p. 2)]]. A time box is a promise to yourself that you will not quit early. It also has an end, so the promise is one you can keep.

### How long a box should be

The Ladder fixes a time box for each phase. It grows as the problems get harder. These are the numbers in the Ladder's data:

| Phase | Days | Time box per problem |
|---|---|---|
| 0. Set-up | 1–7 | none (no problems to solve yet) |
| 1. C++ from zero | 8–84 | 20–30 minutes |
| 2. Newbie → Pupil | 85–196 | 20–30 minutes |
| 3. Pupil → Specialist | 197–350 | 30–40 minutes |
| 4. Specialist → Expert | 351–560 | 40–45 minutes |
| 5. Expert → CM | 561–854 | 45–60 minutes |
| 6. CM → Master | 855–1190 | 60 minutes |
| 7. Master → GM | 1191–1554 | 60–75 minutes |
| 8. GM → IGM | 1555–1918 | 75–90 minutes |

The box is for **fresh** problems: ones you have never seen. Use the lower number for problems at your level, and the higher number for problems that are meant to stretch you. The Ladder marks those "(stretch)" and asks for one full box on them.

The box measures thinking time on your own. Reading the statement carefully, working the samples by hand, trying small cases and writing a slow brute force all count. Those are the first four steps of the Ladder's stuck ladder, and they all happen inside the box.

> [!pause] Quick check
> You are on day 120 of the Ladder. How long is your time box for a fresh problem?
>
> <details class="answer">
> <summary>Find the phase first</summary>
>
> Day 120 is in phase 2 (days 85–196), so the box is 20–30 minutes: about 20 for a problem at your level, 30 for a harder one.
>
> </details>

### The precise version: running one box

1. **Before you read the problem**, decide the length of the box from the table. Write down the start time, or start a timer. A phone timer or a kitchen timer is fine.
2. **Keep a sheet of paper next to you.** Write down every idea you try, even the ones that fail, with one line on why each failed.
3. **Inside the box, take no help.** No editorial, no tags, no comments, no asking a friend, no searching the problem's name. Reading the statement again is allowed and is often the best move.
4. **When the timer rings**, stop and look at your sheet. Then choose:
   - **You have an idea you are testing right now**, and it looks promising. Give yourself one short extension, about 10 minutes, once. Write down that you did.
   - **You are stuck.** Read only the first hint, or the problem's tags, and start a second, shorter box of 15–20 minutes. This is step 5 and 6 of the stuck ladder.
   - **The second box also ends with nothing.** Read the editorial. Then close it and write the solution from memory. How to read it well is the topic of [[CON-02.04]].
5. **Write the result down.** Did you solve it alone, with a hint, or with the editorial? Every problem you did not solve alone gets a row in your Lessons log ([[CON-02.03]]).

![With a time box you think alone for 30 minutes, take one hint, and think alone for 20 more. Without one you get help after 5 minutes, or sit three hours with the same idea.](img/boxes.svg)

The worst case is easy to work out. A 30-minute box, plus a second box of up to 20 minutes after the hint, makes 50 minutes before the editorial. For a 60-minute box it is 80 minutes, and for a 90-minute box it is 110 minutes. After that you are reading and learning, which is a different kind of work.

> [!why] Why a fixed box beats "I'll stop when I feel stuck"
> Feeling stuck is a bad clock. It comes early, often in the first five minutes, exactly when the useful thinking is about to start. And once you have invested an hour, the feeling changes into "I am so close, I can't stop now", which keeps you going long after the learning has ended. A box decided in advance does not depend on how you feel. It protects the early minutes from giving up, and the late minutes from stubbornness. It also makes your practice measurable: "solved inside the box" means something, while "solved eventually" does not.

### Example 1: one 30-minute box, minute by minute

Here is a small problem, followed through a 30-minute box. The learner is on phase 2 and knows loops.

> **Bulbs.** There are n bulbs in a row, numbered 1 to n, all off. Person 1 walks along and flips every bulb. Person 2 flips every second bulb: 2, 4, 6, and so on. Person 3 flips every third bulb, and so on, up to person n, who flips only bulb n. How many bulbs are on at the end? (n can be as large as 10^18.)

**Minute 0.** Timer set to 30 minutes. Sheet of paper ready.

**Minutes 0–4.** Read the statement twice. Write down: "flip = on becomes off, off becomes on". Note that n is huge, so walking through all the people one by one cannot work at full size. But it is fine for small n.

**Minutes 4–12.** Small cases by hand. For n = 1 only bulb 1 is on. For n = 4, bulb 1 and bulb 4 are on. Write a slow program that does exactly what the statement says, and print the answer for some small n. It shows:

| n | Bulbs that end up on | Count |
|---|---|---|
| 1 | 1 | 1 |
| 4 | 1, 4 | 2 |
| 6 | 1, 4 | 2 |
| 10 | 1, 4, 9 | 3 |
| 20 | 1, 4, 9, 16 | 4 |
| 100 | 1, 4, 9, …, 100 | 10 |

> [!pause] Your turn, with a small box
> Stop here and set a timer for five minutes. Which bulbs stay on, and what do those numbers have in common? Write your guess down before you read on.

**Minutes 12–20.** The bulbs that stay on are 1, 4, 9, 16: square numbers. Why? Bulb x is flipped once by each person k who divides x. Bulb 6 is flipped by people 1, 2, 3 and 6: four flips, so it ends off. Bulb 9 is flipped by 1, 3 and 9: three flips, so it ends on. Write on the sheet: "on = odd number of divisors".

**Minutes 20–27.** Divisors come in pairs: 2 and 3 for 6, because 2 × 3 = 6. For 12 the pairs are 1–12, 2–6, 3–4, so 6 divisors. Only a square has a divisor paired with itself, like 4 with 4 for 16, which makes the count odd (16 has 5 divisors). So the answer is the number of squares from 1 to n.

**Minute 27.** Idea found inside the box. The count of squares up to n is the whole-number part of the square root of n: 10 for n = 100, which matches the table. Write it, test it against the slow program on the small cases, submit.

Look at what happened. The idea came at minute 20, well after the "I'm lost" moment around minute 4. With a 5-minute patience, this learner would have opened the editorial and learned nothing. Notice also that every minute produced something written on the sheet. That sheet is what you look at when the timer rings.

### Example 2: a two-hour evening

Boxes also work at the size of a whole session. The Ladder plans a study day like this:

| Part | Time | What you do |
|---|---|---|
| Review | 10–15 minutes | The day's review line, first, while you are fresh |
| Learn | 20–45 minutes | Read about today's idea, write 3–5 lines of notes in your own words |
| Practice | 60–120 minutes | The day's problems, each in its own time box |
| Log | 5 minutes | A Lessons log row for each problem you needed help with |

Say you have a two-hour practice part in phase 2, with 30-minute boxes. Two hours hold at most four fresh problems in their boxes, and fewer if some need a hint and a second box. So a list of eight problems will not be finished, and that is fine. Do them in order. The Ladder says what to cut when time is short: cut the extra "fill" problems, never the Learn part, the named problems or the review line.

The Ladder's day 5 adds one more box: **a fixed daily study time**. Pick an hour you can keep on most days, write it down, and treat it like an appointment. A fixed time removes the daily decision "should I practise now?", which is the decision people lose most often.

### Training boxes and contest boxes

In a contest there are no hints and no editorial, so the box works differently. When your time on a problem runs out, you move to another problem and maybe come back later. What to do in a contest is part of the contest routine (CON-07).

In training without a clock, you may also spend extra time on purpose after you solve a problem: looking for a simpler or faster solution. Halim and his co-authors point out that a harder version of the same problem may come later, and the better solution will help then [[book:CP4-1:40|(p. 10)]]. That time is outside the box. The box is for getting your first solution alone.

### Days, not dates

The Ladder counts days, not dates. If you miss three days, you do not owe three days. You continue with the next unticked day. Never try to do two days in one: that is how people burn out. The daily session is a box too, and it has an end.

### Where the picture breaks

- **A parking meter is the same for everyone; your box depends on the problem.** A problem far below your level may need 5 minutes and no box at all. A stretch problem gets the long end of the range.
- **Paying for more time at a meter costs only money; extending a box costs learning too.** Every extension after a hint means the next part of the solution is less your own. That is why the second box is shorter, and why you extend only once.
- **The errand is the same whether the meter is running or not; thinking changes with a clock.** A clock can make some people anxious. If a ticking timer stresses you, set it and put it out of sight. The point is the decision in advance, not the pressure.
- **A meter cannot tell whether you are making progress.** You can. That is why the rule allows one short extension when an idea is being tested right now. "I am still lost" never earns an extension.

### Mistakes and misconceptions

> [!watch] No timer at all
> "I'll think until I'm stuck" turns into five minutes on a bad day and three hours on a stubborn one. Set a real timer for every fresh problem. It costs ten seconds.

> [!watch] Choosing the box after you start
> If you decide the length after reading the problem, a scary statement gets a short box and you give up. Decide from the table before you read.

> [!watch] Extending again and again
> "Ten more minutes" three times in a row is a 30-minute box that became 60. Allow one extension, only for an idea you are testing right now, and write it on your sheet so you see it.

> [!watch] Counting idle minutes as thinking
> Staring at the statement, scrolling your phone between ideas or rereading the same line counts as time but not as thinking. If you notice you are stuck in a loop, move to a concrete step: a small case by hand, or a slow brute force.

> [!watch] Peeking at the comments or the tags during the box
> The comments under a problem often contain the idea in one line. Tags name the method. Either one ends the box early without you noticing. Hide tags in your Codeforces settings and keep the comments closed until the box ends.

> [!watch] A box with nothing written
> If the timer rings and your sheet is empty, you cannot tell whether you were close. Write every attempt, with one line on why it failed. That sheet is what you compare with the editorial later.

> [!watch] Doing two days in one to catch up
> A double session makes both days worse and makes the next day harder to start. Continue with the next unticked day instead.

### Check yourself

**1. In your own words, what is a time box, and why does it have to work in both directions?**

<details class="answer">
<summary>Two directions</summary>

A time box is how long you allow yourself to think alone before taking any help, decided before you start. You keep it in both directions: no help before it ends, because thinking and failing is where you learn; and no endless struggle after it ends, because hours stuck in one place waste time and confidence.

</details>

**2. You are on day 400 of the Ladder and the problem is a normal one at your level. How long is the box, and what is the longest you should go before reading the editorial?**

<details class="answer">
<summary>Which phase is day 400?</summary>

Day 400 falls in phase 4, days 351–560. For a problem at your level, start with about 40 minutes. If stuck, read one hint and try for another 15–20 minutes. That gives roughly 55–60 minutes before the full editorial. Taking the longer 45-minute first box would bring the upper end to 65 minutes.

</details>

**3. True or false: if you have found a promising idea when the timer rings, you should keep going until you finish, however long it takes. Give a reason.**

<details class="answer">
<summary>What turns a box into an evening?</summary>

False. One short extension of about 10 minutes is fine when you are testing an idea right now. But "until I finish" is how a box turns into an evening. If the extension ends without a working solution, take the first hint and a shorter second box, like any other stuck moment.

</details>

**4. Predict what happens. A learner sets a 30-minute box but opens the comments under the problem at minute 8 "just to see if the problem is hard". What has changed, and what should they write in their log?**

<details class="answer">
<summary>When did the box really end?</summary>

The box ended at minute 8, because comments often give the idea away. Whatever they solve after that is "solved with help", not "solved alone". They should log it honestly as a problem not solved alone, with what they missed. Next time, comments stay closed until the box ends.

</details>

**5. You have 90 minutes of practice time tonight in phase 3, where boxes are 30–40 minutes. Your list has six problems. How many can you expect to finish, and what do you cut?**

<details class="answer">
<summary>Divide, and round down</summary>

With boxes of 30 minutes or more, 90 minutes hold at most three fresh problems, and fewer if one needs a hint and a second box. Do the problems in order and keep the named problems and the review line. Cut the extra fill problems at the end of the list.

</details>

**6. Explain it back: in three sentences, why does a box decided in advance work better than stopping "when I feel stuck"?**

<details class="answer">
<summary>When does the stuck feeling come?</summary>

Feeling stuck comes early, in the first minutes, right before the useful thinking starts, so it makes you quit too soon. After a long effort the feeling turns into "I'm so close", which keeps you going after the learning has stopped. A box set in advance does not depend on those feelings, so it protects both ends and makes "solved inside the box" a fair measure of progress.

</details>

### Change one thing

In Example 2, two hours hold at most four fresh problems. Now suppose that **every** problem tonight needs a hint and the second box of 20 minutes. How many fit?

Each one takes 30 + 20 = 50 minutes, so only **two** fit, with 20 minutes left over. And that is before you read a single editorial.

So four problems and two problems can be the same evening, with the same effort. On the second kind of evening you were at your limit the whole time, and that is where you learn. Don't compare evenings by the number of problems. Compare them by the boxes you really used.
