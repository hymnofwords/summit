---
id: CON-05.02
title: "Virtual contests"
level: L2
hard: false
prereqs: [CON-05.01]
cues: ["virtual contest", "virtual participation", "Div. 4 virtual", "ABC virtual", "how to do a virtual contest", "time plan for a contest", "which problems first", "penalty minutes", "rejected tries", "mock contest at home", "practice contest", "skip a stuck problem", "how many problems in a Div. 4", "A to D in 135 minutes", "contest day rehearsal", "before the first real contest"]
---

> [!story] The rehearsal Mira nearly skipped
> Mira has her first live contest on Saturday. On Thursday she thinks about practising a few easy problems. Her friend suggests a different plan: "Take an old Div. 4 round you have never seen, and sit it as if it were real. Two hours, no help."
>
> Mira does it on Thursday evening. She opens the problems at the start, reads A to D, and writes down a rough order. A takes 8 minutes. B is rejected once and accepted at minute 31. C costs her 35 minutes and she is accepted at minute 66. D she reads three times and never starts.
>
> She learns four things that no problem set had told her. She reads too slowly at the start. She submitted B without testing a small case. She had no plan when C went long. And she found that after 90 minutes her attention was gone.
>
> On Saturday she makes the same mistakes less. The rehearsal cost her nothing, because it did not count.

A virtual contest is the cheapest way to practise being in a contest. This section explains how to run one, how to plan the time, and what the numbers look like for the two rounds the ladder uses in this phase: the Codeforces Div. 4 and the AtCoder Beginner Contest.

### The picture: a flight simulator

> [!picture] A flight simulator
> A pilot does not learn to handle an engine failure by waiting for one over the ocean. The pilot sits in a **simulator**: the same cockpit, the same instruments, the same time pressure, and no danger. The scenario is real. The pilot cannot pause it, cannot ask for the answer, and has to make decisions. Afterwards, an instructor goes through the recording.
>
> | In the simulator | In a virtual contest |
> |---|---|
> | the cockpit and instruments | the real problems, the real rules, the real timer |
> | the scenario that cannot be paused | one sitting, no pausing |
> | no danger | no rating change, no rank |
> | the instructor's replay | upsolving and your log ([[CON-05.03]]) |
> | an engine failure drill | a problem that you cannot solve, and what you do about it |
> | the first time in a real cockpit | your first live contest |

![A timeline of 135 minutes divided into problem A with 10 minutes, B with 15, C with 25, D with 40 and a last block of 45 minutes of slack, with marks at 0, 10, 25, 50, 90 and 135.](img/timeline.svg)

### The idea in plain words

A **virtual contest** is a past contest that you sit as if it were live. On Codeforces there is a "virtual participation" button on every past contest, and it runs the timer for you. AtCoder has a similar virtual mode. If you prefer, you can start your own timer and read the problems from the archive.

The rules for a good virtual contest are few.

1. **Choose a contest you have not seen.** Not one you know the problems of, not one a friend described.
2. **No help of any kind.** No editorial, no tags, no blog, no standings, no chat, no notes you would not have in a live round.
3. **One sitting at full length.** Use the real duration. Do not pause.
4. **Real rules.** The same penalty and the same scoring.
5. **Stop when the time is up.** Then, and only then, start upsolving.

If you break a rule, write the rule next to the result. A virtual contest with a peek at the tags is a practice set, and that is also fine, as long as you call it that.

### The two rounds of this phase

The ladder gives you a virtual Div. 4 round and a virtual ABC. Learn's catalogue gives some numbers for both.

**Codeforces Div. 4.** The catalogue holds 28 Div. 4 rounds. Their length is **135 minutes** in 16 of the 28, and from 120 to 150 minutes in the others. A round holds **7 to 9 problems** (11 rounds have 7, 11 have 8 and 6 have 9). The ratings of the problems rise with the letter. The median rating in the catalogue is 800 for A, B and C, **1,100 for D**, 1,200 for E and 1,500 for F. So, A to D, which is what the ladder asks you to try, are the four problems with ratings from 800 to 1,100 that you can realistically solve at this stage.

The rules are those of an ICPC-style round, as described in [[CON-01.06]]. A problem counts only when fully solved. Ties between people with the same number of problems are broken by **penalty time**, which is the sum of the minutes at which you solved each problem, plus 10 minutes for each rejected try before the accepted one on that problem.

**AtCoder Beginner Contest.** The catalogue holds 487 ABC rounds. 444 last **100 minutes**. All of the latest 100 contests have exactly **7 problems** (A to G), and 100 minutes. The ladder asks you to try A to C. Each problem has a fixed number of points, and ties are broken by time, with **5 minutes added for every wrong try** on problems you solved ([[CON-01.06]]).

Div. 3 rounds, which you will meet later, are slightly harder: the median ratings by slot are 800 (A), 900 (B), 1,100 (C), 1,400 (D) and 1,600 (E).

### Planning the time

Contest time is a budget. A reasonable first plan for a 135-minute Div. 4 round, if you aim at A to D:

| Problem | Ceiling | Running total |
|---|---:|---:|
| A | 10 | 10 |
| B | 15 | 25 |
| C | 25 | 50 |
| D | 40 | 90 |
| slack | 45 | 135 |

The ceilings add up to 90 minutes, leaving 45 minutes of **slack**. The slack is for the things that always happen: a rejected try, a misread, a problem that took longer, or the next problem, E. Think of the ceiling as a point where you say: "I will write down what I have, and go on to the next problem". It is **not** a target.

The same idea works for an ABC of 100 minutes. A to C is three problems; at about 14 minutes a problem (100 ÷ 7), a first aim is to solve A, B and C in the first 50 minutes and then try D.

### During the contest: a short routine

1. **At the start**, read A, B and C quickly, one after another. Do not code yet. Note which looks easiest.
2. **Solve in the order that fits you,** which is usually A, B, C. Problems in a Div. 4 are roughly in order of difficulty, but not always.
3. **Test before you submit.** Run the samples and one case of your own. A rejected try costs you 10 minutes of penalty in Div. 4, and 5 in an ABC. Testing costs 2 minutes.
4. **At the ceiling,** stop. Write down the idea you had, then move on. Read the next problem. Come back when the slack arrives.
5. **Watch the standings of the problem, not of the people.** In a live round, you can see that many people solved D. That is a hint that D is easier than E. Use it, but do not panic.
6. **In the last 15 minutes,** do not start a new problem that you have not read. Use the time to re-test the one you have, or to finish the one that is nearly done.

### A penalty example

Mira solves A at minute 8, B at minute 31 after one rejected try, and C at minute 66. In a Div. 4 round her penalty is 8 + (31 + 10) + 66 = **115 minutes**, with 3 problems solved. The 10 minutes for the rejected try on B is a small share (9%), but it cost her the same as writing a short problem.

An ABC example, with 5 minutes a wrong try: A at minute 6, B at minute 20 after two wrong tries. The time for the two problems is 20 + 2 × 5 = **30 minutes**. Wrong tries on a problem you never solve add nothing. So in an ABC, it is cheap to try a problem and fail, and expensive to submit carelessly on one you solve.

### Example 1: Mira's Thursday evening

Mira's rehearsal has a log, which you can read like a plan.

| Minute | What happened |
|---:|---|
| 0 | opened the problems; read A, B and C in 7 minutes |
| 8 | A accepted (ceiling 10) |
| 20 | B submitted without testing a small case |
| 24 | B rejected: she had read "at least" as "exactly" |
| 31 | B accepted (it took 23 minutes against a ceiling of 15) |
| 66 | C accepted (it took 35 minutes against a ceiling of 25) |
| 66 to 135 | read D three times, wrote a first idea, did not finish |

The numbers: 3 solved (A, B, C), penalty 115 minutes, 135 minutes in all. Compared with the plan, B and C each used more than their ceiling, so D started 16 minutes late (minute 66, against a planned 50). The lesson is not "go faster". It is: **test B before submitting**, and **write the output you expect from the first sample** to catch misreadings.

### Example 2: choosing a virtual contest

You have a Saturday afternoon of 3 hours. What do you choose?

- **A Div. 4 round, 135 minutes.** Leaves 45 minutes for a break and the first minutes of upsolving.
- **An ABC, 100 minutes.** Leaves 80 minutes, which suits an upsolve of one problem.
- **A harder contest (Div. 3 or an ARC),** which is too hard for this phase. If your last contest had 2 solved, do not choose a harder one.

Pick an ABC if you want time to upsolve. Pick a Div. 4 if you want to practise the longer, steadier effort. Alternate them week by week.

> [!why] Why rehearse the whole contest
> A contest is more than a list of problems. It has a clock, a penalty, an order of choices and a body that tires after two hours. None of those are visible when you solve problems one at a time. A virtual contest shows you the **whole** system, and the mistakes in it, such as spending 40 minutes on one problem while three easy ones wait, are cheap to make at home and costly in a live round.

### What it costs

| Item | Time |
|---|---|
| a Div. 4 virtual | 135 minutes |
| an ABC virtual | 100 minutes |
| setting up (choose, clear the desk, template) | 10 minutes |
| writing the timeline | 10 minutes |
| upsolving the first miss | 60 minutes ([[CON-05.03]]) |

A virtual contest takes a whole afternoon. Do not do more than one a week at this stage.

### Where the picture breaks

- **A simulator is built by experts to hit your weak spots.** A past contest is not made for you. You may get problems you cannot start. That is information.
- **In a simulator, stakes are fake.** In a virtual contest, you know it does not count, so you may take risks you would not in a live one. Try to behave as if it were real.
- **A simulator has an instructor.** You do not. You have to read your own replay, and that is why you write the timeline.
- **A pilot can repeat the scenario.** You cannot: once you have seen the problems, the contest is spent. Keep a stock of unseen rounds.

### Common mistakes

> [!watch] Choosing a contest whose problems you have seen
> You remember problem C from a video, solve it in five minutes, and your virtual rank looks wonderful. The number says nothing about your next contest. A contest works only **once** as a test. Look at the titles only, and if one of them reminds you of a solution, choose another round.

> [!watch] Peeking at tags or the editorial for a hint
> After 40 minutes you look at the tag, only at the tag. "Binary search" is half of the solution, and the rest of the contest is no longer real. It is still useful practice. Write "practice, not virtual" in the log, and do not compare this score with others.

> [!watch] Pausing the timer
> The phone rings, and you stop the clock for ten minutes. During this time your head goes on working at the problem. The result looks ten minutes better than it was. A live contest does not wait. Let the clock run, and write down the lost minutes next to the score.

> [!watch] Submitting without testing
> One rejected try costs 10 minutes in a Div. 4 round and 5 in an ABC. A test costs 2.

> [!watch] Staying with one problem past the ceiling
> You planned 35 minutes for C and are now at 60, because it is "nearly finished". D, which would have been easier for you, is never opened. The ceiling is there to protect the other problems. Write one line about where you are, go on, and return with the time that is left.

> [!watch] Skipping the timeline
> A week later you know only that "it went badly". Was it the reading, the 25 minutes on a wrong idea in B, or three rejected tries? Without times you cannot tell, and you practise the wrong thing. Write one line for each problem: opened, idea found, first try, accepted.

> [!watch] Never reading the later problems
> You sit at C for 50 minutes, and D stays unread. Perhaps D uses a topic that you know well, and many others have solved it. When you are stuck, read the next two statements. That takes five minutes, and often shows an easier point.

### Check yourself

1. **Q1:** What are the five rules of a good virtual contest?

<details class="answer">
<summary>Show answer</summary>

Choose a contest you have not seen; use no help; sit it in one sitting at full length; use the real rules; stop when the time is up and only then upsolve.

</details>

2. **Q2:** In a Div. 4 round, you solve A at minute 8, B at minute 31 after one rejected try, and C at minute 66. What is your penalty?

<details class="answer">
<summary>Show answer</summary>

8 + (31 + 10) + 66 = 115 minutes, for 3 problems solved.

</details>

3. **Q3:** In an ABC, you solve B at minute 20 after two wrong tries. What time counts for B?

<details class="answer">
<summary>Show answer</summary>

Under the five-minute penalty rule used here, the accepted submission contributes 20 minutes and the two earlier penalised attempts add 10. The contribution for B is `20 + 2 × 5 = 30` minutes.

</details>

4. **Q4:** The plan for A to D has ceilings of 10, 15, 25 and 40 minutes in a 135-minute round. How much slack is left?

<details class="answer">
<summary>Show answer</summary>

10 + 15 + 25 + 40 = 90, so 135 − 90 = 45 minutes of slack.

</details>

5. **Q5:** You are at the ceiling of a problem and the idea is half-written. What do you do?

<details class="answer">
<summary>Show answer</summary>

Write down the idea you have, move to the next problem, and come back when the slack arrives. The ceiling is a signal to switch, not a target to hit.

</details>

6. **Q6:** In a round with 10 penalty minutes for each rejected try, you solve A at minute 10 after two rejected tries. What does A add to the penalty?

<details class="answer">
<summary>Answer</summary>

`10 + 2 · 10 = 30` minutes. The two tries cost more than the solution itself. That is why two minutes of testing pay off.

</details>

### Variants and extensions

- **A short virtual.** Take only A to C of a Div. 4, with a 60-minute limit, as a warm-up.
- **A reverse order.** Read the problems from D to A to see which are really harder.
- **A two-person virtual.** A friend picks the contest, and neither of you has seen it.
- **A timeline from a live round.** After your next live contest, write the same timeline and compare with your virtual ones.

### What to practise next

- **Drill 1:** write the time plan for your next virtual contest, before you start.
- **Drill 2:** after it, write the timeline with minute, event and what you would change.
- **Drill 3:** list the first problem you could not solve and go to upsolving ([[CON-05.03]]).

### Quick recap

- A virtual contest is a past contest sat as if it were live: unseen, no help, one sitting, real rules.
- The Div. 4 round is mostly 135 minutes with 7 to 9 problems; the median ratings of A to D are 800, 800, 800 and 1,100.
- An ABC is 100 minutes with 7 problems; the ladder asks you to try A to C.
- Plan ceilings per problem, and keep slack: 10, 15, 25 and 40 minutes leave 45 of 135.
- A rejected try costs 10 minutes in a Div. 4 and 5 minutes in an ABC. Test before you submit.
- Write the timeline afterwards: it is the lesson.
