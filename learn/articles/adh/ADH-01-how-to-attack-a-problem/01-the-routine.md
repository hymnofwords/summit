---
id: ADH-01.01
title: The routine and the four phases
level: L2
hard: false
prereqs: [LNG-10]
cues: ["I don't know where to start", "I coded it and got Wrong Answer", "how do I approach a new problem", "what should I do before coding", "Polya four phases", "understand, plan, carry out, look back", "solving routine", "I rushed and missed something"]
---
> [!story] Two people, one problem
> Two friends open the same contest problem at the same moment. It asks: given up to 200,000 numbers, how many pairs of them have an even sum?
>
> Ana starts typing at once. Two nested loops, a counter, done in three minutes. She submits and gets Time Limit Exceeded. She tries to speed up the loops and gets Wrong Answer on test 9. Twenty minutes later she is still guessing.
>
> Ben does not type for ten minutes. He reads the statement twice. He works the sample on paper. He notices that only odd and even matter. He asks how big the answer can get, and sees that it does not fit in an `int`. Then he writes a dozen lines and passes on the first try.
>
> Ben is not smarter than Ana. He followed a routine. This section gives you that routine: four phases that work on any problem, and the steps that turn them into habits for contests.

### The picture: a visit to the doctor

> [!picture] How a good doctor works
> A good doctor does not hand you pills the moment you walk in. First they **listen** to what is wrong and **examine** you: where does it hurt, since when, what makes it worse. Then they **diagnose**: they name the illness, often because it looks like cases they have seen before. Then they **treat** you, and they watch how you respond while the treatment runs. Finally there is a **follow-up visit**: did it work, and what goes in your file so the next doctor knows?
>
> Solving a problem has the same four phases.
>
> | At the doctor | In problem solving |
> |---|---|
> | Listening to the complaint, examining the patient | Phase 1, **understand**: read the statement, work the samples by hand |
> | "This looks like a case I have seen before" | Phase 2, **plan**: find a related problem, try small cases, pick an idea |
> | Naming the illness in one sentence | Stating the idea in one sentence, with the reason it is right |
> | Giving the treatment and watching the patient | Phase 3, **carry out**: write the code, checking each step as you go |
> | Ordering a test before a risky operation | Hunting for a counterexample before you code a doubtful idea |
> | The follow-up visit and the note in the file | Phase 4, **look back**: check the result, note the lesson for next time |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Every problem, from a puzzle to a contest task, goes through four phases. The mathematician George Pólya named them in 1945, and they have not changed since.

1. **Understand the problem.** What is asked? What is given? What rules connect them? You cannot solve a problem you have not understood, and most wrong answers start here.
2. **Find a plan.** How could the given things lead to the answer? Have you seen something like it? Can you try small cases and spot a pattern? This is the hard, creative part.
3. **Carry out the plan.** Turn the idea into code. Check each step: does this loop really do what the plan says?
4. **Look back.** Is the answer right? Can you check it another way? What did you learn that will help with the next problem?

The phases are not a strict line. You often jump back. Trying small cases (phase 2) may show you misread the statement (phase 1). Writing code (phase 3) may expose a hole in the plan (phase 2). That is normal. The phases tell you **which kind of work** you are doing, so you can notice when you skipped one.

### A tiny example by hand

Here is the sample from the story: five numbers, 3 8 5 2 7. A brute-force program listed every pair:

{{trace: ADH-01/routine-pairs.trace.md}}

Look at the "yes" rows. Every one is either two odd numbers (3 + 5, 3 + 7, 5 + 7) or two even numbers (8 + 2). That is the whole idea of the problem, found by staring at a table of ten rows. With 2 even numbers there is 2 · 1 / 2 = 1 even pair. With 3 odd numbers there are 3 · 2 / 2 = 3 odd pairs. Together that makes 4, which matches the brute force.

![Understand, plan, carry out, look back, with a way back from carry out to plan](img/phases.svg)

### The precise version: the routine

The Ladder turns the four phases into a routine for contest problems. Run it every time, even on easy problems, until it runs by itself.

1. **Read the statement twice.** The first time for the story, the second time for every word and every limit.
2. **Work the samples by hand.** Get the sample output yourself, on paper, from the sample input. If you cannot, you have not understood the problem yet.
3. **Write down the brute-force idea.** The slowest correct method, usually "try everything". Note how slow it is.
4. **Try small cases.** Make inputs of size 1, 2, 3, 4. Solve them by hand or with the brute force.
5. **Look for a pattern** in those answers, and ask **why** it happens.
6. **State the idea in one sentence**, and the reason it is right in one more.
7. **Hunt for a counterexample**: an input where the idea fails. Try tiny inputs, ties and extremes.
8. **Code it**, checking each part against the plan.
9. **Test it**: the samples, your small cases, the biggest and smallest inputs.
10. **Look back**: what was the key step, and what trap did you avoid?

Each step belongs to a phase:

| Routine step | Phase | The question to ask yourself |
|---|---|---|
| 1. Read twice | Understand | What is the unknown? What is given? What are the rules? |
| 2. Samples by hand | Understand | Can I get the sample output myself? |
| 3. Brute-force idea | Plan | What is the slowest correct method, and how slow is it? |
| 4. Small cases | Plan | What happens for n = 1, 2, 3, 4? |
| 5. Pattern and why | Plan | What do the small answers have in common, and why? |
| 6. One-sentence idea | Plan | Can I say the idea and its reason in two sentences? |
| 7. Counterexample hunt | Carry out | Where could this idea break? |
| 8. Code | Carry out | Does each line match the plan? |
| 9. Test | Look back | Does it pass the samples, my cases and the extremes? |
| 10. Lesson | Look back | What will I do differently next time? |

The later sections of this article take the phases one at a time: understanding in [[ADH-01.02]], small cases in [[ADH-01.03]], finding a plan in [[ADH-01.04]], checking the idea in [[ADH-01.05]], looking back in [[ADH-01.06]], and what to do when you are stuck in [[ADH-01.07]].

> [!booknote] Where the four phases come from
> Pólya's book *How to Solve It* opens with a two-page list: the four phases, each with the questions a good teacher would ask [[book:POLYA:fm4.html|("How to Solve It" list)]]. Part I explains each phase with classroom dialogues [[book:POLYA:part1.html|(Part I)]]. Zeitz describes the same split as **investigation** (finding out what is true) and **argument** (convincing others), and opens with Pólya's story of a mouse that escapes a trap by trying every gap between the bars [[book:ZTZ:28|(pp. 12–13)]]. Skiena gives a question list for designing algorithms, modelled on test pilots who calmly list what they have tried instead of panicking [[book:ADM:443|(p. 430)]].

### Why a routine works

> [!why] Why bother with a routine at all?
> Pólya saw two ways that students fail. Some rush in: they start computing before they understand the problem, or write details before they see the main connection. Others wait: they stare at the problem and hope an idea will arrive. Both are stuck for the same reason. They have no next step to take.
>
> A routine always gives you a next step. If you have no idea, you are not stuck: you are in phase 1 or 2, and the routine says "work the sample" or "try n = 3". Small, sure steps keep you moving, and moving is how ideas appear. Ideas rarely come from staring. They come from tables, failed attempts and small cases.
>
> The routine also protects you from your own speed. Every step that feels like a waste of time (reading twice, checking the size of the answer) is cheap compared with a wrong submission, which costs a penalty and, worse, your confidence.

The questions in the routine are general on purpose. "What is the unknown?" works for a graph problem, a geometry problem or a crossword clue. Pólya even used his list on a word puzzle. Because the questions are general, they become a habit, and a habit is there when you are tired or nervous.

Solving has two aims. The first is to solve **this** problem. The second is to get better at the **next** one. The routine serves both. Phase 4, looking back, exists mostly for the second aim.

### Worked example: even-sum pairs from start to finish

**The problem.** Given n (1 ≤ n ≤ 2·10^5) and numbers a₁, …, aₙ with 1 ≤ aᵢ ≤ 10^9, print the number of pairs (i, j) with i < j such that aᵢ + aⱼ is even.

**Step 1, read twice.** The second reading catches details. "Pairs (i, j) with i < j" means each pair is counted once, and a number is never paired with itself. The numbers can repeat. n can be 1, and then there are no pairs at all.

**Step 2, the sample by hand.** For 3 8 5 2 7 the table above gives 4. Doing it yourself is the test of understanding. If you got 5, you probably counted a number with itself or counted (2, 1) as well as (1, 2).

**Step 3, the brute-force idea.** Try every pair:

{{code: ADH-01/evenpairs.brute.cpp region=brute}}

How slow is it? With n = 200,000 there are n(n − 1)/2 = 19,999,900,000 pairs. At the rough rate of 10^8 simple steps per second, that is about 200 seconds. Far too slow, but now you know what "correct" looks like, and you have a checker for later.

**Steps 4 and 5, small cases and the pattern.** The table already showed the pattern: a sum is even exactly when both numbers are even or both are odd. **Why?** Odd + odd = even, even + even = even, odd + even = odd. So only the parity of each number matters, not its value.

**Step 6, the idea in one sentence.** "Count the evens e and the odds o; the answer is e(e − 1)/2 + o(o − 1)/2." The reason in one sentence: "a sum is even exactly when both numbers have the same parity, and c numbers of one kind form c(c − 1)/2 pairs."

**Step 7, hunt for a counterexample.** Try n = 1: e(e − 1)/2 is 0 whether the number is even or odd. Good. Try all numbers equal, say 6 6 6 6 6 6: e = 6 gives 15, and the brute force agrees. Try the biggest case: all 200,000 numbers even gives 19,999,900,000. That number does not fit in an `int`. The idea survives, but the code must use `long long`.

**Step 8, code it.**

{{code: ADH-01/evenpairs.teach.cpp region=evenpairs}}

**Step 9, test.** The sample gives 4. The edge cases n = 1, two evens, two odds, one of each all agree with the brute force. A stress run compared this code with the brute force on 1,000 random inputs and 7 hand-made ones, with no difference.

**Step 10, look back.** The key step was noticing that only parity matters. The trap was the size of the answer. The lesson for the log: "Counting pairs? The answer can reach about n²/2, so use `long long`."

### Example: the same problem in a rush

Now replay Ana's attempt. She skipped steps 1 to 7 and coded the brute force at once with an `int` counter. Two separate failures were waiting.

The first is speed, which step 3 would have caught: 200 seconds of work, against a limit of one or two seconds.

The second is size, which step 7 would have caught. This table shows how big the answer gets when all numbers have the same parity:

{{trace: ADH-01/routine-sizes.trace.md}}

Up to n = 65,536 an `int` still holds the answer. From n = 65,537 it cannot. A counter that passes `INT_MAX` is signed overflow, which C++ calls undefined behaviour: the program may print a wrong, even negative, number. Small tests never reach that size, so the bug hides until a big test. Ana's "Wrong Answer on test 9" is exactly this kind of failure.

Neither failure needed a clever idea to avoid. Both needed only the routine.

### Where the picture breaks

The doctor picture is good for the order of the phases, but it differs from solving in three ways.

- **A doctor cannot experiment freely.** They cannot give a patient ten treatments to see which works. You can: a brute force can test your idea on thousands of inputs in a second. Experiments are cheap for you, so use them far more than a doctor could.
- **The patient explains the problem; the statement does not answer questions.** In a contest you rarely get to ask. The samples are your only conversation, so you must squeeze every detail out of them.
- **A doctor's follow-up is about this patient.** Your follow-up (looking back) is mostly about **future** problems. The note in your Lessons log is for you, not for this problem.

### Mistakes and misconceptions

> [!watch] Coding before understanding
> Typing feels like progress, so it is tempting to start at once. But code written for a misread problem is wasted, and you will not notice until the verdict. If you cannot get the sample output by hand, do not write code yet.

> [!watch] Skipping the samples
> The samples are the only place where the problem setter shows you the meaning of the statement. Reading a sample without working it is like skimming a contract. Work at least one sample fully, by hand, before planning.

> [!watch] Trusting a pattern you cannot explain
> Small cases suggest patterns, and some patterns are coincidences. Before you code a pattern, ask why it holds. If you cannot say why, test it on more cases, with the brute force, before you trust it. [[ADH-01.03]] shows a pattern that holds four times and then breaks.

> [!watch] Refusing to write the brute force because it is too slow
> The slow version is not meant to be submitted. It shows you what a correct answer looks like, it gives the small-case answers for spotting patterns, and later it checks your fast version. It is usually five minutes of code. Skipping it saves those five minutes and loses all three benefits.

> [!watch] Stopping at Accepted
> An accepted solution feels finished, so most people close the problem. But the cheapest learning happens in the next two minutes: what was the key step, and what nearly went wrong? Without looking back, you will meet the same trap again.

> [!watch] Treating the routine as a ritual
> The routine is a tool, not a law. On an easy problem steps 4 to 7 may take ten seconds. When an idea arrives early, follow it and use the routine to check it. Pólya warned against asking the list's questions by rote: ask a question when the situation calls for it.

> [!watch] Going on with an idea after a clear counterexample
> The smallest test shows 7 instead of 8. You repair the program with an extra `if`, and the next test fails. A counterexample against the **idea** cannot be repaired in the code. Go back to step 2, and ask what the example has that your idea overlooks.

### Check yourself

**1. Which phase?**
You have an idea, but you are not sure it is right, so you try it on inputs where all numbers are equal. Which phase are you in, and which routine step is this?

<details class="answer">
<summary>Answer</summary>

Phase 3, carrying out, step 7: hunting for a counterexample. Inputs where everything is equal are a classic place for ideas to break, because ties remove the differences an idea may rely on.

</details>

**2. Predict the output.**
For the even-sum pairs problem, what is the answer for 1 2 3 4 5 6 7?

<details class="answer">
<summary>Answer</summary>

An even sum needs two values of the same parity. The three evens give `3 · 2 / 2 = 3` pairs and the four odds give `4 · 3 / 2 = 6`. The answer is 9. As a check, there are 21 pairs in all, and exactly `3 · 4 = 12` have mixed parity.

</details>

**3. Find the size.**
Without running anything: if all n = 100,000 numbers are odd, what does the even-sum program print, and does it fit in an `int`?

<details class="answer">
<summary>Answer</summary>

100,000 · 99,999 / 2 = 4,999,950,000. That is larger than `INT_MAX` = 2,147,483,647, so it does not fit. The table in the rushed example shows the limit: an `int` holds the answer only up to n = 65,536.

</details>

**4. Spot the skipped step.**
A friend says: "My formula worked on the sample, so I submitted, and it failed on n = 1." Which routine step was skipped?

<details class="answer">
<summary>Answer</summary>

Step 7, the counterexample hunt, and step 9, testing the smallest input. n = 1 is the first input to try in a hunt, because formulas often divide by n − 1 or loop from index 1.

</details>

**5. Explain to a friend.**
Why does the routine ask for the brute-force idea even when it is far too slow?

<details class="answer">
<summary>Answer</summary>

Three reasons. It forces you to understand exactly what is being counted. It gives correct answers for small inputs, which is where patterns come from. And later it checks the fast solution: run both on many small inputs and compare.

</details>

**6. What changes if …**
… the problem asked for pairs whose sum is **odd**? Change the one-sentence idea.

<details class="answer">
<summary>Answer</summary>

A sum is odd exactly when one number is even and the other is odd. Every even number pairs with every odd number, so the answer is e · o. For 3 8 5 2 7 that is 2 · 3 = 6, which is the number of "no" rows in the table.

</details>

### Variants and next steps

- **Understanding a long or tricky statement.** [[ADH-01.02]].
- **Getting ideas from small cases.** [[ADH-01.03]].
- **When the idea does not come.** Related problems, working backwards and Skiena's question list: [[ADH-01.04]]. The stuck ladder: [[ADH-01.07]].
- **Counting pairs and groups in general.** The c(c − 1)/2 formula is the number of ways to choose 2 out of c, from [[CMB-01.03]].
- **Turning practice into progress over months**, with time boxes and logs, is the topic of CON-02 (How to practise).
