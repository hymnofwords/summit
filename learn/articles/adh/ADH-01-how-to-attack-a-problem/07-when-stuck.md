---
id: ADH-01.07
title: "When you are stuck: the stuck ladder and editorials"
level: L2
hard: false
prereqs: [LNG-10]
cues: ["I'm stuck", "no idea after 30 minutes", "should I read the editorial", "how to read an editorial", "how long before I look at hints", "I read the solution but can't write it", "time box", "give up or keep trying", "hint, not the answer", "upsolve one problem"]
---
> [!story] Forty minutes on one problem
> You have been on a problem for forty minutes. The sample works on paper, the brute force is written, and still no fast idea comes. Two bad choices tempt you. One is to open the editorial and read it top to bottom; in five minutes you understand it, and next week you cannot do a similar problem. The other is to keep staring for another hour, trying the same thing again and again.
>
> There is a better path between them, and the Ladder writes it down as eight steps: the **stuck ladder**. It tells you what to try, in what order, when to take a small hint, and how to read a solution so that it stays with you. This section explains each step and why it is there.

### The picture: looking for lost keys

> [!picture] Where did I put my keys?
> You cannot find your keys. Panicking and tipping out every drawer is slow and messy. Sitting on the sofa hoping they appear is slower. A sensible search goes through the **usual places in a fixed order**: the hook, the coat pockets, yesterday's bag. If that fails, you **retrace your steps** from when you last had them. After a fair time, you **ask someone for a hint**, "did you see me come in last night?", not "please find them for me". When you find them, you decide **where keys live from now on**, so it does not happen again.
>
> | Looking for keys | Being stuck on a problem |
> |---|---|
> | The usual places in a fixed order | The stuck ladder's first steps: reread, small examples, brute force |
> | Retracing your steps | Going back to the phase where you went wrong |
> | Tipping out every drawer | Random attempts with no plan |
> | Sitting and hoping | Staring at the statement without writing |
> | Asking for a hint, not the keys | Reading only the first hint of the editorial |
> | Someone handing you the keys | Reading the full editorial: fast, but you learn little |
> | Deciding where keys live | The Lessons log line, so the next search is short |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Being stuck is normal. It is not a sign you are bad at this; it is the part of solving where you learn the most. What matters is that you are stuck **actively**: always doing a concrete next step, and taking outside help in small, measured doses.

So you need two things. A fixed list of steps to try when no idea comes, so you never sit idle. And a rule for when to take help, and how much, so you learn from the help instead of being replaced by it.

### A tiny example by hand

The problem: count the stretches a[l..r] of an array whose product is even. Sample: 3 5 2 7 9 1, answer 12.

You worked the sample by listing every stretch from each start l. A program printed the same table:

{{trace: ADH-01/stuck-sample.trace.md}}

You see 12 even and 9 odd. Then you are stuck: how do you count the even ones fast? Notice that the right-hand column is short and simple: the odd stretches are exactly the ones with no even number inside. That observation is the whole solution. Whether you see it depends on whether you look at the table from the other side. The stuck ladder is a way to make yourself look from every side.

### The precise version: the stuck ladder

The Ladder's eight steps, with the reason for each:

1. **Reread the statement slowly. Check the limits.** Many "stuck" moments are misreadings. The limits also hint at the method.
2. **Work 3 or 4 small examples by hand.** Small cases show structure ([[ADH-01.03]]). Pick examples that differ: all odd, all even, mixed.
3. **Write down a brute-force solution, even a slow one.** It proves you understand the problem, gives answers for patterns, and will check your final code.
4. **Ask: which topic could this be? What does the limit on n allow?** With n ≤ 2·10^5 you need about O(n log n) or O(n). Counting? Sorting? Prefix sums? Go through the plan questions of [[ADH-01.04]].
5. **After the time box, read only the first hint (or the tags).** The time box is the time you allow yourself before any help: 20–30 minutes in the Ladder's early phases, growing to an hour or more at high levels.
6. **Try again for 15–20 more minutes.** The hint is a nudge. Your own thinking does the rest, which is what makes it stick.
7. **Then read the editorial. Close it, and write the solution from memory.** Reading gives understanding; rewriting from memory checks it and makes it yours.
8. **Add a line to your Lessons log.** Trigger, idea, trap ([[ADH-01.06]]).

Inside steps 1 to 4, use these moves too:

- **Diagnose the phase.** Can you get the sample output by hand? If not, you are stuck in understanding: reread. Do you have an idea but the code fails? You are stuck in carrying out: compare with the brute force. Do you have no idea at all? You are in planning: small cases and the plan questions.
- **Vary your attempts.** Repeating the same attempt is not trying again. Change one thing: the point of view, the parameter you shrink, the question you ask.
- **Solve an easier problem.** Drop a condition, shrink the numbers, fix one value. If you cannot solve the easier problem either, find an easier one still. There is always one you can solve.
- **Write "no, because …".** When you reject an idea, write the reason. A clear reason often shows the idea was closer than you thought.
- **Watch for signs of progress.** A fact you had not used comes into play. A simpler related problem appears. A pattern shows in a table. Follow such signs, but keep checking: a sign makes a direction likely, not certain.

> [!booknote] Being stuck, in the books
> Pólya's dictionary has entries on diagnosing which phase failed, on varying the problem (an insect beats against a window again and again, while a mouse tries every gap in its trap), on signs of progress, on subconscious work after real effort, and on how a teacher should help: unobtrusively, with general questions first [[book:POLYA:part3.html|(Part III: Diagnosis; Variation of the problem; Signs of progress; Subconscious work)]] · [[book:POLYA:part1.html|(Part I, sections 1–2 and 17)]]. Zeitz writes about mental toughness: confidence and concentration grow together when you work on problems you can solve with real effort, and a problem should never be declared impossible after a quick look [[book:ZTZ:29|(pp. 13–20)]]. Skiena advises writing "no, because …" for each rejected idea and, when still stumped, running through the whole question list again [[book:ADM:442|(pp. 429–432)]]. Bentley's programmer was stuck because he was trying to solve the wrong problem; the way out was an easier one [[book:PEARLS:22|(p. 9)]].

![The eight rungs of the stuck ladder, your own work below and help above](img/ladder.svg)

### Why the ladder works

> [!why] Why not read the solution as soon as you are stuck?
> A solution you read is understood in minutes and forgotten in days. Pólya noticed this with students: a plan that comes from outside is easily lost, while one you worked for stays. The struggle before the hint is what makes the hint meaningful. Without it, the editorial explains an answer to a question you never really asked.
>
> But endless struggle has a cost too: time, and confidence. The time box limits the struggle to the part that teaches. The first hint gives the smallest push that can restart your own thinking. Rewriting from memory turns "I understood it" into "I can do it". Each step gives the least help that keeps you moving.

The order also matters for a quieter reason. Steps 1 to 4 cost nothing and fix a large share of "stuck" moments by themselves: a misread rule, a pattern in the small cases, a limit that names the method. Only when they fail do you pay for help.

### Example: one problem through the stuck ladder

Here is the even-product problem as it might go, with a 30-minute time box.

**The problem.** Given n (1 ≤ n ≤ 2·10^5) and a₁, …, aₙ with 1 ≤ aᵢ ≤ 10^9, count the stretches a[l..r] (1 ≤ l ≤ r ≤ n) whose product is even.

**Minutes 0–3, step 1.** Read twice. "Stretch" means contiguous. The product can be enormous: 2·10^5 numbers up to 10^9. So the product must never be computed; only its parity matters.

**Minutes 3–8, step 2.** The sample table above: 12 even stretches. Also an all-odd array 1 3 5: zero even stretches. An all-even array 2 4 6: all 6 stretches.

**Minutes 8–12, step 3.** The brute force, which tracks only "has an even number appeared yet?":

{{code: ADH-01/evenprod.brute.cpp region=brute}}

It does about n²/2 steps, 2·10^10 for the largest n. Too slow, but correct.

**Minutes 12–30, step 4.** The limit wants O(n) or O(n log n). Ideas tried: some kind of prefix sum of evens (no clear formula), sorting (destroys the stretches). Stuck. The time box ends.

**Minute 30, step 5.** Read only the first hint: *"Is it easier to count the stretches whose product is odd?"*

**Minutes 30–42, step 6.** A product is odd exactly when every factor is odd. So the odd stretches are the stretches inside blocks of consecutive odd numbers. A block of length L contains L(L + 1)/2 stretches. On the sample:

{{trace: ADH-01/stuck-runs.trace.md}}

21 stretches in total, 9 of them odd, so 12 even, which matches. The idea in one sentence: "count all stretches, subtract the stretches inside blocks of odd numbers." Code:

{{code: ADH-01/evenprod.teach.cpp region=evenprod}}

A stress run against the brute force passed 1,000 random tests and six hand-made ones.

**After Accepted, steps 7 and 8.** Read the editorial anyway, to compare. Suppose it shows a second method: for each start l, every stretch that reaches the first even number at or after l is even. In the sample table, start 1 reaches the first even number (position 3) at r = 3, so r = 3, 4, 5, 6 give 4 even stretches. Close the editorial and write that method from memory too. Then the log line: *Trigger: count stretches with property P where not-P is simple. Idea: count all, subtract not-P. Trap: never compute the product.*

### Example: reading an editorial in layers

Many editorials come in layers: hints, then the idea, then details or code. Here is how to read each layer so that you learn.

| Layer | What you read | What you do next |
|---|---|---|
| Hint 1 | "Count the opposite." | Stop reading. Think for 15–20 minutes with this one push. |
| Hint 2 | "An odd product needs every number odd." | Only if hint 1 left you stuck. Then think again. |
| Idea | "Blocks of odd numbers give L(L + 1)/2 odd stretches each." | Close the editorial. Write the full solution from memory. |
| Code | The editorial's program | Read only after yours is accepted, to compare style and edge cases. |

If the editorial has no hints, make your own layers. Cover the text with your hand or a sheet of paper and reveal one line at a time. Stop at the first line that gives you something new. If the problem has tags, the tags are a very weak first hint ("math", "combinatorics"), and reading them first is often enough to restart you.

After the last layer, the test is the same every time: close everything and write the solution from memory. If you cannot, you understood less than you thought. Reread only the part you could not write, close it again, and retry. This loop is slow the first few times and fast after that.

### Mental toughness: staying in the fight

Being stuck is uncomfortable, and the discomfort makes people quit early. Zeitz's advice is that confidence and concentration grow together, by working on problems that you can solve with real effort, then slowly raising the difficulty. The Ladder builds this in: practise 100–300 rating points above your level. Too easy, and you never get stuck long enough to grow. Too hard, and you never succeed, so confidence falls.

Three habits help:

- **Do not declare a problem impossible after a glance.** Start by assuming it can be solved. Only after several real attempts should you try to show it cannot.
- **Take breaks after real effort.** An idea often arrives after you stop: on a walk, the next morning. Pólya noticed this works only after you have truly worked on the problem, and that it helps to stop after a small success rather than in the middle of confusion.
- **Keep a few unsolved problems on the back burner.** A problem you return to after a day often looks different. That is not wasted time; your memory keeps working on it.

### Where the picture breaks

- **Keys are in one place; a problem may have many solutions.** There is exactly one right answer to "where are the keys". A problem can have several good methods, as the even-product problem shows. The editorial gives one route, not the only one; your half-finished idea may be a different route worth finishing.
- **A key search ends when you find them; solving does not.** After the keys turn up, you are done. After a solution turns up, rewriting it from memory and logging it is where the learning happens.
- **Asking for a hint about keys is free; reading hints has a cost.** Every hint you read removes some of the problem's training value. That is why you take the smallest hint first, and only after the time box.

### Mistakes and misconceptions

> [!watch] Reading the full editorial at the first wall
> The first time an idea does not come is the start of the useful part, not the end. Reading everything at once turns a training problem into a reading exercise. Use the time box, then one hint.

> [!watch] Staring without writing
> Thinking "in your head" with nothing on paper often loops around the same two ideas. Write: the small cases, the brute force, a table, the ideas you rejected and why. Paper keeps you moving and shows you what you have not tried.

> [!watch] A time box far too short or far too long
> Five minutes is not enough for the ladder's first four steps. Two hours on one problem at your level usually means repeating attempts, not varying them. Use the Ladder's box for your phase (20–30 minutes early on) and adjust slowly.

> [!watch] Copying the editorial's code
> Copied code passes, and teaches almost nothing. Write your own from memory, even if it takes three tries. If you must look at the code, look at one detail, close it, and continue alone.

> [!watch] "I understood it" without rewriting it
> Understanding while reading is much easier than producing alone. The only reliable test is to close the editorial and write the full solution. If you cannot, you have found exactly the part you still need to learn.

> [!watch] Banging on the same door
> Persistence is good; repeating the same failed attempt is not persistence. If an approach failed twice for the same reason, change something: shrink a different parameter, look from the other side (count the opposite, go backwards), or solve an easier version.

> [!watch] Taking a hint that is too large
> You wanted a small push and read "use a segment tree over the sorted values". The puzzle is over. Take hints in steps: first only the topic, then the first sentence of the editorial, then the key idea. Between two steps try again for ten minutes.

### Check yourself

**1. Diagnose the phase.**
You can get the sample output by hand, you have a brute force, but no fast idea. Which phase are you stuck in, and which ladder steps help most?

<details class="answer">
<summary>Answer</summary>

Planning (phase 2). Steps 2 and 4 help most: more small cases with different shapes, and the question of which topic the limit allows. The plan questions of [[ADH-01.04]] (related problem, work backwards, special case) belong here too.

</details>

**2. Predict the output.**
For the even-product problem, what is the answer for 2 1 1 1 2?

<details class="answer">
<summary>Answer</summary>

The five positions give `5 · 6 / 2 = 15` nonempty stretches. An odd product requires every factor to be odd, so all such stretches lie inside the middle run `1 1 1`. It contributes three singletons, two pairs and one triple. Subtract those six from 15 to get 9 even products.

</details>

**3. Pick the hint size.**
A friend asks you for help on a problem you solved by working backwards from the goal. What is a good first hint, and what is a bad one?

<details class="answer">
<summary>Answer</summary>

A good first hint is general: "Start from the end. What must the last step look like?" A bad one gives the whole idea: "Halve when even, subtract one when odd." Pólya's rule: give the most general hint that could still help, and become more specific only if needed.

</details>

**4. Choose the next step.**
You read the editorial, nodded along, and closed it. Now you cannot write the solution. What should you do?

<details class="answer">
<summary>Answer</summary>

Find the exact point where you got stuck while writing. Reread only that part of the editorial, close it again, and continue from memory. Repeat until you write the full solution alone. Then add the Lessons log line.

</details>

**5. Explain to a friend.**
Why does the stuck ladder put "read only the first hint" after a time box, instead of at the start or not at all?

<details class="answer">
<summary>Answer</summary>

At the start, a hint robs you of the struggle that makes the idea stick, and many stuck moments solve themselves with steps 1 to 4. Never reading hints wastes hours repeating failed attempts and drains confidence. After a fair, active try, the smallest hint gives the least help that gets you moving, and your own thinking finishes the job.

</details>

**6. What changes if …**
… you are in a live contest instead of practice? Which ladder steps change?

<details class="answer">
<summary>Answer</summary>

Steps 1 to 4 stay the same and matter even more. Steps 5 to 7 are impossible during the contest: there is no editorial. Instead, when your time on a problem runs out, move to another problem and come back later. After the contest, upsolve: run steps 5 to 8 on the problem you missed.

</details>

### Variants and next steps

- **Back to the start of the routine**: [[ADH-01.01]].
- **Making the time box, upsolving and the logs a weekly system**: CON-02 (How to practise).
- **Problems where "count the opposite" is the key** appear again in counting: the complement rule in [[CMB-01.01]].
- **Contest-time decisions** (which problem to try next, when to switch): CON-07 (Contest technique).
