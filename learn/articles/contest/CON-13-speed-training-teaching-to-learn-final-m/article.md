## The 60-second version

**The last part of training is not a new method. It is using what you know: faster, more safely, and without being told which tool fits.**

This topic consists of one long section: [[CON-13.01]]. It has three parts:

- **Speed.** Measure where your time goes, and train the largest block. Also: in which order should one work, and when should one leave a problem?
- **Teaching.** Explain a solution with its reason until you no longer hesitate.
- **Mixing.** Remove the labels, so that recognising the method becomes part of the practice.

Each part comes with a small, clean ordering problem: most problems within a time limit, melting points, and arranging topics without equal neighbours.

## Use this when

- **You understand solutions afterwards**, but finish too few in time.
- **You solve problems inside a topic**, and are lost without the label.
- **You can code a method**, but cannot say why it works.
- **Your rating has stood still for months**, and you do not know why.

**Not this article:**

- What to do when stuck on a single problem: [[IDX-stuck]].
- From words in the statement to a method: [[IDX-symptoms]].
- Contest routine for beginners: [[CON-07]].
- Proofs for greedy orders: [[GRD-03]].

## When you're stuck on a problem like this

1. **Name the loss.** Reading, idea, writing, testing, searching for mistakes: what took longest last week? Without numbers, you will guess wrongly.
2. **If ideas are missing:** take easier problems, but many, and mixed.
3. **If writing takes long:** three standard parts from an empty file, and repeat them the next day.
4. **If mistakes cost the time:** keep a list with their kinds. Three entries of the same kind are a training plan.
5. **If the same thought is always missing:** explain the last solution that used it, aloud.
6. **If the contest itself is the problem:** virtual contests with a rule for leaving.
7. **For an ordering problem in a statement:** compare two neighbours and see which one should go first.

## Cheat card

| You see | Think of |
|---|---|
| as many jobs as possible within a limit | shortest first |
| least sum of finishing times | shortest first |
| losses at different rates | time divided by rate, compared crosswise |
| own values, limited time | knapsack |
| deadlines, as many as possible | sort by deadline, throw out the longest |
| smallest arrangement under a condition | place by place, with a test of the rest |
| no equal neighbours | the most frequent one at most `⌈n/2⌉` times |

**The journal.** One line per problem: contest and letter, minutes, and one of four results: *no idea*, *wrong idea*, *right idea with a mistake*, *solved*. Plus the sentence "next time, I notice it by …". At the end of the month, count the four. Each one asks for a different remedy:

| Most frequent result | Remedy for the next month |
|---|---|
| no idea | mixed problems slightly below the limit; read the lists of symptoms |
| wrong idea | small examples and a brute force before coding |
| right idea with a mistake | border cases, stress tests, a list of mistakes |
| solved, but too late | the clock, the order, standard parts |

### How to run a virtual contest

1. **Choose** an old contest slightly above your level. Do not look at the problems, tags or ratings.
2. **Set the clock** to the real length. The phone stays outside the room.
3. **First five minutes:** read the first few problems and estimate them.
4. **Work** in the order of your estimates. Note the minute whenever a part ends.
5. **Last fifteen minutes:** begin nothing new. Test what is there.
6. **Afterwards, a break.** Then the first unsolved problem, without a clock.
7. **Three lines per problem** in the journal.

### Before you submit

- Read the output format once more.
- Try one border case: the smallest `n`, all equal, the largest values.
- Do sums and products fit into 64 bits?
- Is everything reset for several test cases?
- Are the debugging outputs gone?

These five points take half a minute. A wrong attempt costs more in every scoring system.

### After a bad contest

Do not decide anything on the same evening. The next day, solve the first problem you failed. Write down the **one** greatest cause in a sentence. Change one habit, for two weeks. One contest is chance, five are a trend.

**An example of the whole process.** Somebody has been at 1850 for four months. The journal of the last 40 problems says: 6 times no idea, 5 times a wrong idea, 17 times the right idea with a mistake, 12 times solved. So it is not a lack of methods. Among the 17, there are 8 overflows and wrong types, 5 borders, and 4 others. The plan for two weeks: before each submission, write the largest possible value beside each product. Every morning, one binary search with fixed borders. No new topic. After that, count again. Such a plan is dull. It is also cheaper than learning three further data structures that were not the problem.

### A plan for the last hour before a contest

- Sixty to thirty minutes before: one easy problem to warm up. You should solve it without trouble. It is not for learning, but for getting your hands and your head used to the work.
- Thirty minutes before: open the editor, compile the template once, and test that the input from a file works. Water, paper, two pens.
- Ten minutes before: no more reading of notes. Say your two rules aloud: when to leave a problem, and what to check before each submission.

Whoever learns something new in the last hour will not use it, or will use it in the wrong place.

### How to choose the pack for mixed practice

Take twelve problems: four that you solved more than a month ago, four that you once failed, and four new ones slightly below your limit. Let a program shuffle them. Write no topic beside them. During the session, write down **before coding** in one line which method you choose and which words in the statement led you there. Afterwards compare: was the choice right, and was the reason right? A right choice for a wrong reason counts as a mistake. It will not work the next time.

If you have no idea after five minutes, write down the two methods that seem least unsuitable, and one reason against each. That too is practice: excluding is a part of choosing, and often the faster one.

After three sessions, look at the wrong choices. Often two methods are confused again and again, such as greedy and DP, or two pointers and binary search. Then write a small table with the difference: which sign speaks for the one, and which for the other. That table is worth more than ten further problems.

### What remains from the whole library

You do not have to remember every article. What remains are a few questions that fit everywhere: What do the limits allow? What happens for small cases? What never changes? What contributes how often? What is the last step? What would the brute force calculate twice? Whoever really asks these questions, on paper and in this order, finds a way in to most problems. And the rest is what the next contest is for.

### Practice assignment

The folder holds three original tasks with a starter file each and a local checker. Take them with a clock running.

```text
node check.mjs 01
```

#### 1. The contest plan

Given the minutes needed by each problem and the contest length, print how many can be solved and the least total finishing time.

```input
3 10
7 2 3

```

```output
2 7
```

#### 2. The falling points

Each problem has a value, a loss per minute and a duration. All are solved one after another. Print the largest total score.

```input
2
500 1 10
500 6 2

```

```output
976
```

#### 3. The shuffled queue

Given a string of lowercase letters, print the smallest rearrangement with no two equal neighbours, or -1.

```input
aabbb

```

```output
babab
```

### Where to return if you get stuck

All three tasks are covered in [[CON-13.01]]: the plan in the main part, the falling points in the timed problem and the queue in the mixed practice part.
