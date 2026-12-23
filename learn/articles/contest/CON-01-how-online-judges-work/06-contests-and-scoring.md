---
id: CON-01.06
title: "Contests, scoring, pretests and hacks"
level: L0
hard: false
prereqs: []
cues: ["how is ICPC scored", "penalty time", "20 minutes penalty", "IOI subtasks", "partial score", "pretests passed", "system testing", "what is a hack", "hacked", "uphack", "Codeforces divisions", "Div. 2 rules", "educational round rules", "AtCoder penalty", "frozen scoreboard", "how to start competitive programming", "which site should I use"]
---
> [!story] Pretests passed, then not
> It is your first Codeforces round. You solve problem B at minute 40, and the verdict is **Pretests passed**. You go to bed pleased. In the morning your submission says **Wrong answer on test 31**, and B is worth nothing.
>
> Nothing was wrong with the judge. During the round, Codeforces checks submissions on a smaller set of tests, the **pretests**, so that thousands of people get a quick answer. After the round, every submission that passed is run on the full set, the **system tests**. Test 31 was one of those. Some other contestant may even have found your weakness during the round and broken your solution with a test of their own: a **hack**.
>
> Different contests score in very different ways. Knowing the rules of the contest you are in changes what you should do in it. This section covers the main formats: ICPC, IOI, Codeforces and AtCoder, plus the practice sites.

### The picture: sports day

> [!picture] Preliminary results, the photo finish, protests and judges' points
> Think of a big sports day. In the relay, teams of three share one baton. Teams are ranked first by how many laps they finished, then by time, and a false start adds a time penalty. Right after each race, a board shows **preliminary results**; the official result comes later, after the **photo finish** has been checked. A rival team can lodge a **protest**, with evidence, if they think your run broke the rules. In gymnastics, there is no stopwatch: judges give points for each part of the routine you perform well.
>
> | At sports day | In programming contests |
> |---|---|
> | A relay team of three sharing one baton | An ICPC team of three sharing one computer |
> | Laps finished | Problems solved |
> | Finishing time, plus a penalty for each false start | ICPC penalty time: solve times plus 20 minutes for each rejected try |
> | The results board covered for the last laps | The ICPC scoreboard frozen in the last hour |
> | Gymnastics points for each element, no bonus for speed | IOI points for each subtask; finishing early earns nothing extra |
> | Preliminary results on the board | Pretests passed |
> | The photo-finish check that makes results official | System tests after a Codeforces round |
> | A rival's protest, with evidence | A hack: another contestant's test that breaks your solution |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Every contest uses the judge you already know, but scores differently. In **ICPC**-style contests, a problem counts only when it is fully solved, teams are ranked by the number solved, and ties are broken by penalty time, which grows with every rejected try. In **IOI**-style contests, each task is split into subtasks worth points, partial solutions score, and speed does not matter. On **Codeforces**, many rounds judge on pretests during the contest and on full tests afterwards, and contestants may hack each other. **AtCoder** gives points per problem with a small time penalty. Practice sites like **CSES** and **Kattis** have no contest at all: you solve problems at your own pace.

### ICPC: three people, one computer, five hours

The International Collegiate Programming Contest is the big contest for university students. The books agree on its shape [[book:CPH:25|(p. 15)]] · [[book:CP4-1:34|(p. 4)]]:
- teams of **three students** from the same university, of any nationality;
- **one computer** per team, so the three must take turns at the keyboard;
- **five hours** and about ten problems;
- a problem counts only if the solution passes **every** test;
- regional contests first, then a World Finals for the best teams. Laaksonen notes there were 133 places at the Finals in 2017, so even reaching it is a big achievement in many regions.

**How ICPC ranks teams.** Teams are ranked by the number of problems solved. Among teams with the same number, less **penalty time** is better. The penalty for one solved problem is the minute of its accepted submission plus **20 minutes for every rejected try before it**. Halim and co-authors and Diks and co-authors describe exactly this rule [[book:CP4-1:34|(p. 4)]] · [[book:LFC2:8|(p. viii)]]. Halim's team adds that if the penalty is also equal, the team with the earlier last accepted submission ranks higher.

Here is one team's log, scored step by step under these rules. In this example, as in many contests, a compilation error is not counted as a rejected try.

{{trace: CON-01/scoreboard-icpc.trace.md}}

Notice two things in the table. The wrong submission on B at minute 95 changes nothing, because B was already solved. And the two wrong tries on C cost nothing at all, because C was never solved. Rejected tries only cost you on problems you go on to solve.

#### Example: a whole scoreboard

Here is a three-team contest written for Learn. Each line of the log gives the minute, the team, the problem and the verdict.

```input
3 3 9
Owls Lynx Hares
12 Owls A AC
15 Lynx A WA
21 Lynx A AC
40 Hares A AC
55 Owls B TLE
61 Lynx B AC
70 Owls B AC
88 Hares B CE
95 Hares B AC
```

A program written for Learn turns the log into the final standings: rank, team, problems solved, penalty minutes. It was tested against a second program written in a different way on 1,000 random contests and 6 hand-made ones. Its output:

```output
1 Lynx 2 102
2 Owls 2 102
3 Hares 2 135
```

> [!pause] Score it yourself
> Before reading the explanation, work out the penalty of Lynx and of Owls from the log. They come out equal. Which rule decides who ranks first?

Check it by hand. Lynx: A at minute 21 after one wrong try, 21 + 20 = 41; B at 61; total 102. Owls: A at 12; B at 70 after one time-out, 70 + 20 = 90; total 102. The same number solved and the same penalty, so the tie is broken by the last accepted submission: Lynx's was at minute 61, Owls' at minute 70, so Lynx ranks first. Hares: 40 + 95 = 135, because the compilation error is not counted. If you are curious, the whole program is below; the C++ articles teach everything in it.

{{code: CON-01/scoreboard.teach.cpp region=scoreboard}}

**The frozen scoreboard.** During an ICPC contest everyone can watch the live scoreboard, but for the last hour it is frozen: new results are hidden until the awards ceremony [[book:GCP:20|(p. 3)]].

**How the problems are chosen.** Halim and co-authors describe the aim of ICPC problem setters: every team should solve at least one problem, no team should solve them all, and every problem should be solved by at least one team [[book:CP4-1:35|(p. 5)]]. Laaksonen adds that ICPC topics are less fixed than the IOI's and usually need more mathematics [[book:CPH:26|(p. 16)]].

> [!booknote] A little ICPC history
> Diks and co-authors give the history [[book:LFC2:8|(p. viii)]]. The first contest took place in Texas in 1970; 1977 counts as the first year with a final round. Until the late 1980s it was mostly American and Canadian, and it went worldwide in 1989/90. In 1997, 2,520 students took part in the qualifying rounds; in 2018/19 there were 52,709. Their book lists every world champion up to 2019, and the medals: for several years, twelve (four gold, four silver, four bronze).

### IOI: one person, two days, points for every part

The International Olympiad in Informatics is the big contest for secondary-school students [[book:CPH:25|(p. 15)]] · [[book:GCP:326|(p. 319)]] · [[book:CP4-1:33|(p. 3)]]:
- each country sends a team of up to **four** students, chosen through a national contest that is open to everyone, often followed by training camps and regional olympiads such as the Baltic (BOI), Central European (CEOI) and Asia-Pacific (APIO) ones;
- everyone competes **individually**;
- there are **two contest days**, each of **five hours** with **three tasks**;
- each task is worth **100 points**, so the maximum is 600.

**Subtasks.** Each task is divided into subtasks, each with its own points. A subtask is usually the same task with smaller or simpler inputs. You get a subtask's points only if your program passes all of its tests. Laaksonen shows how much subtasks matter with a task from IOI 2023: it was the easiest task of the contest, the average score was 44.62 points, yet only 28 of 351 contestants scored the full 100 [[book:GCP:330|(p. 323)]]. Most points came from subtasks.

**Best result per subtask.** The current IOI rules count, for each subtask, the best result over **all** your submissions, and add these up. So two partial programs can together score more than either alone. Here is a made-up task with four subtasks:

{{trace: CON-01/ioi.trace.md}}

No single submission scored more than 70, but submission 3 solved subtask 3 and submission 5 solved the rest, so the task scores 100.

**No penalty, no prize for speed.** A wrong submission costs no points at the IOI, because only your best result in each subtask counts. After each submission the system gives feedback per subtask, such as "output isn't correct" or "execution timed out" [[book:GCP:340|(p. 333)]]. Halim and co-authors point out that speed does not count either: 100 points at 4 hours 59 minutes is worth the same as 100 points at 30 minutes [[book:CP4-1:34|(p. 4)]]. What counts is how far you get.

**Medals.** About one twelfth of the contestants win gold, one sixth silver and one quarter bronze, so about half get a medal [[book:GCP:330|(p. 323)]]. Halim and co-authors note that historically gold needed about 400 of 600 points, silver 300 and bronze 200.

> [!booknote] More about the IOI
> Laaksonen's chapter on preparing for the IOI [[book:GCP:326|(pp. 319–334)]] has much more. The first IOI was held in Bulgaria in 1989 with 46 contestants from 13 countries; in 2023 in Hungary there were 351 contestants from 87 countries. Early tasks had no subtasks and no feedback, and read their input from files; a 1994 task that was hard then is a beginner's exercise today. The IOI week has a practice session, two contest days and excursions. At the time of writing C++ is the only language allowed, and no notes or pre-written code may be brought in. He advises reading the contest rules and the description of the contest computers beforehand, and using the practice session to learn how the system and its feedback work. One clever trick: because extra submissions cost nothing, you can test a guess about the task by adding a deliberate endless loop that runs only when the guess is false; "execution timed out" then tells you the guess was wrong. Advice on time use and pressure during the contest belongs to the contest technique article (CON-07).

### Codeforces: rounds, pretests, system tests and hacks

Codeforces holds rounds about once a week, in **divisions** by rating, from Div. 4 for beginners up to Div. 1 for the strongest [[book:CPH:25|(p. 15)]]. Each round's announcement says which ratings it counts for. Two main rule sets are used.

**Standard rounds** (most Div. 1 and Div. 2 rounds):
- During the round, submissions run only on the **pretests**. Passing them gives **Pretests passed**, not Accepted.
- After the round, every submission that passed pretests is run on the full **system tests**. Only then does it become Accepted, or fail.
- Problems are worth points that fall as time passes, and rejected tries reduce them further. The round's announcement gives the values.
- Resubmitting a problem that already passed pretests is risky. Under the usual rules only the newer submission is judged after the round, its points are counted from the later time, and the older one is marked Skipped. Resubmit only if you know the old submission is wrong.
- During the round you may **hack** other contestants' solutions. A successful hack gives +100 points and an unsuccessful one −50.

**Educational, Div. 3 and Div. 4 rounds** use ICPC-style rules: problems are solved or not, ties are broken by penalty time, and each rejected try before the accepted one costs 10 minutes. After the round there is a **12-hour open hacking phase**, in which anyone can try to break any accepted solution, without points for the hackers. Then every solution is run again, including the successful hacks.

![B passes the pretests at minute 40. After the round the system tests run, test 31 fails and B is worth nothing.](img/pretests.svg)

These details come from the Codeforces rules and round announcements (checked in December 2026), not from the books, and they change from time to time. Read each round's announcement.

#### What a hack is, and how to survive one

A **hack** is a test written by another contestant to break your solution. On Codeforces, after you lock a problem in a standard round, you can open other contestants' code for it, read it, and if you see a mistake, submit an input that should make it fail. The judge runs that input on their code. If their output is wrong, or the program crashes or runs too long, the hack succeeds and their solution is marked **Hacked**. Successful hacks are usually added to the system tests too.

Hackers look for the same weaknesses as hidden tests: the smallest inputs, equal values, overflow at the largest values, and inputs that make a slow method take too long. So the defence is the same as for hidden tests. Before submitting, test the smallest case, the largest values and a worst-case input for speed. Later articles show the special hacks aimed at certain library tools, such as hash tables, and how to protect against them.

### AtCoder: points and a small penalty

AtCoder runs the **AtCoder Beginner Contest (ABC)** most weeks, plus harder Regular (ARC) and Grand (AGC) contests. In an ABC, each problem is worth a fixed number of points (A is worth the least). You are ranked by total points; ties are broken by time: the time of your last accepted submission plus **5 minutes for every wrong try** on the problems you solved. Wrong tries on unsolved problems cost nothing. Here is the log from the ICPC example above, scored under these rules, with problem values 100, 200 and 300:

{{trace: CON-01/scoreboard-atcoder.trace.md}}

These rules come from AtCoder's contest pages (checked in December 2026). AtCoder's pages also state rules about tools; read them before your first contest.

### Practice sites: CSES, Kattis and others

Not every judge holds contests.
- **CSES Problem Set**: a few hundred problems in order of difficulty, made to go with Laaksonen's books. It shows the result of every test after each submission [[book:GCP:22|(pp. 5–6)]]. The Ladder uses all of it.
- **Kattis**: the judge used at the ICPC World Finals, with thousands of problems [[book:PAPS:24|(p. 12)]]. Halim and co-authors count about 2,746 problems on Kattis and about 4,965 on the older UVa judge [[book:CP4-1:56|(p. 26)]].
- **AtCoder and Codeforces** also keep every past problem open for practice. The Ladder uses them heavily.
- Other judges and contest sites named by the books include CS Academy, HackerRank and Topcoder, and companies have run contests too, such as Facebook's Hacker Cup and Google's Code Jam, partly to find people to hire.

**Getting started.** On Ladder day 2 you create accounts on Codeforces, AtCoder and CSES. In the Codeforces settings, turn on the option that hides the tags of problems you have not solved, so a tag does not give the method away. On the first Saturday you open a recent Div. 4 or ABC problem set, read problems A to C, work their samples by hand, and describe a solution to A in words, without any pressure to code. How to practise well is the subject of the next article (CON-02).

> [!why] Why contests score in such different ways
> Each format rewards something different. ICPC rewards solving many problems, fast and without wrong tries, as a team that must share one computer. The IOI rewards getting as far as possible on hard tasks, and gives credit for real partial progress through subtasks. Codeforces needs to judge tens of thousands of people in two hours, so it uses pretests during the round and full tests afterwards, and lets the contestants themselves add tests through hacks.
>
> Knowing the format changes your choices. In ICPC, a rejected try costs 20 minutes, so you test before submitting. At the IOI, an easy subtask is worth taking first, because it banks points and checks your understanding. On Codeforces, a solution that passed pretests can still fail, so you test edge cases even after the green message.

### Where the picture breaks

- In sports, a protest is judged by officials. On Codeforces the hack test is run on the judge, and the program's output decides.
- An athlete cannot rerun a race. A programmer can usually resubmit, though in ICPC each rejected try costs 20 minutes, and in a standard Codeforces round resubmitting can cost points.
- The photo finish confirms what happened in one race. System tests are new tests your program never ran on during the round, so they can overturn the preliminary result completely.
- Gymnastics judges give opinions. IOI points are given by tests: a subtask is either fully passed or scores nothing.

### Mistakes and misconceptions

> [!watch] Treating "Pretests passed" as Accepted
> Pretests are a smaller set of tests. The system tests after the round, and other contestants' hacks, can still break your solution. Test the smallest case, the largest values and the worst case for speed even after pretests pass.

> [!watch] Thinking every rejected try costs penalty
> In ICPC-style scoring, rejected tries count only on problems you solve later. Wrong tries on a problem you never solve cost nothing, and compilation errors often do not count at all. Check the contest's rules.

> [!watch] Resubmitting a solved problem in a standard Codeforces round
> Under the usual rules a resubmission replaces the earlier one, and its points are counted from the later time. Resubmit only when you know the old solution is wrong, and check the round's rules.

> [!watch] Skipping easy subtasks at the IOI
> Points come from subtasks. Many contestants score less than they could because they aim straight for a full solution and end with nothing. Take the easy subtasks first; they also confirm that you understood the task.

> [!watch] Waiting until the end of an IOI task to submit
> A partial submission costs no points at the IOI, and each one gives feedback per subtask. Submit partial solutions as you go.

> [!watch] Not reading the round's rules
> Rules differ between contests and change over time: penalty sizes, hacking, which ratings count, what tools are allowed. Read the announcement and the rules page before every contest.

> [!watch] Leaving the obvious weakness for a hacker to find
> Overflow at the largest values and a slow worst case are the first things hackers try. If you can think of a test that breaks your solution, so can someone else.

### Check yourself

**1. Compute the ICPC penalty. A team solves A at minute 30 after two wrong tries, solves B at minute 90 with no wrong tries, and tries C three times without solving it. What are their solved count and penalty?**

<details class="answer">
<summary>Charge only the solved problems</summary>

2 solved. A costs 30 + 2 × 20 = 70, B costs 90, C costs nothing because it was never solved. Penalty 70 + 90 = 160 minutes.

</details>

**2. Two ICPC teams both solve 4 problems with 500 minutes of penalty. Team X's last accepted submission was at minute 250, team Y's at minute 280. Who ranks higher?**

<details class="answer">
<summary>Use the third rule</summary>

Under the tie-break stated here, X ranks higher. The teams tie on solved count and total penalty, so compare their last accepted submission times. X finished 30 minutes earlier. Check the specific contest rules before applying this third comparison elsewhere.

</details>

**3. True or false, with a reason: at the IOI, finishing a task in one hour is better than finishing it in four hours.**

<details class="answer">
<summary>Ask what earns points</summary>

False, for the score: points depend only on which subtasks you pass, not on when. Finishing early does leave more time for the other tasks, which can matter a great deal.

</details>

**4. An IOI task has subtasks worth 20, 30 and 50. Submission 1 passes subtasks 1 and 2. Submission 2 passes subtasks 1 and 3. What is the task score under the current rules?**

<details class="answer">
<summary>Take the best of each column</summary>

100. The best result in each subtask over all submissions counts: subtask 1 (20), subtask 2 from submission 1 (30), subtask 3 from submission 2 (50).

</details>

**5. Explain the difference between pretests and system tests, and why Codeforces uses both.**

<details class="answer">
<summary>Ask when each set runs</summary>

Pretests are a smaller set of tests used during a round, so that thousands of contestants get a quick verdict. System tests are the full set, run on every submission that passed pretests after the round ends, plus any successful hacks. The split keeps judging fast during the round while still testing thoroughly in the end.

</details>

**6. What is a hack, and what is the best defence against one?**

<details class="answer">
<summary>Think like the person writing the test</summary>

A hack is a test written by another contestant to make your solution fail; if it does, your solution is marked Hacked and loses its points. The best defence is to test your own solution on the inputs hackers try first: the smallest cases, equal values, the largest values (overflow) and a worst case for speed.

</details>

### Change one thing

Take the three-team log and score it under the Educational-round rules, where a rejected try costs 10 minutes instead of 20. Lynx had one rejected try on A: 21 + 10 = 31, plus 61 for B, total 92. Owls had one on B: 12, plus 70 + 10 = 80, total 92. They are still tied, because each had exactly one rejected try.

Now give Owls a second rejected try on B. Under the 20-minute rule they drop to 122 and under the 10-minute rule to 102. Lynx stays ahead in both, but the gap halves. This is the practical meaning of a penalty rule: it tells you how many minutes of extra testing one avoided mistake is worth.
