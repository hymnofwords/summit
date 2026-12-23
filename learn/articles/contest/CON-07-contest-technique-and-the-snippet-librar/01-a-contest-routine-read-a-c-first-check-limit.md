---
id: CON-07.01
title: "A contest routine (read A–C first, check limits, choose an order, when to switch)"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["a contest routine (read A–C first, check limits, choose an order"]
---

> [!story]
> A two-hour contest begins. There are six problems, and the first one you open looks familiar. You spend forty minutes attempting it before noticing a constraint that rules out your algorithm. Meanwhile, two later tasks were within your reach and could have been finished quickly. The lost time is not evidence that you lack ability. It came from choosing without enough information. A routine can help you make this choice deliberately, even when the clock is running.

### The picture

> [!picture] A station map before a journey
> When you arrive at an unfamiliar train station, finding the platform for the first train you see is tempting. But a short look at the whole departure board lets you choose a route with a reasonable connection. In a contest, your first scan creates a small map of the tasks, constraints and risks before you invest heavily in one implementation.
>
> | In the situation | In the method |
> |---|---|
> | departure board | quick scan of tasks |
> | travel time and connections | estimated solve time and prerequisites |
> | platform signs | constraints and output rules |
> | replanning at a missed train | switching problems at a checkpoint |

![A contest workflow from task scan to proof, implementation, testing, submission and periodic reassessment.](img/01.svg)

### The idea in plain words

Read several likely tasks before committing. Identify easy points, difficult unknowns and the constraints that determine possible techniques. Then solve one task at a time through a repeatable sequence: understand the statement, choose an approach, prove it, implement it and test it. Reassess when your plan stops making progress.

The routine needs to adapt to the contest's scoring rules. An ICPC-style contest rewards solved problems and time, with penalties for incorrect submissions according to its rules. A subtask contest can reward partial progress. A contest with dynamic scores or time penalties creates another decision model. Read the actual rules before choosing a strategy.

### A tiny example by hand

Suppose you have 120 minutes and six tasks. After reading A through C and scanning the constraints of the others, your initial notes look like this.

| Task | First useful observation | Estimated next milestone |
|---|---|---|
| A | one pass through an array | implement in 8 min |
| B | sorting may expose adjacent choices | prove in 8 min, then write |
| C | state definition uncertain | find a small counterexample |
| D | graph shortest path with nonnegative weights | recognise Dijkstra, inspect edges |
| E | huge state space | seek structure later |
| F | unfamiliar process | leave for later |

> [!pause] Which task would you start?
> Choose a next milestone, rather than committing to a guaranteed solve time.

A is a reasonable first choice because the idea has a small uncertain part and a quick implementation path. B may be next. D might move ahead of C if its graph model proves straightforward. The estimates are not promises. They make it easier to notice when your original plan has stopped fitting reality.

Suppose at minute 25, A is accepted, B has a proven approach, and C still has no useful observation. Spend the next block implementing B. If it turns out that B's sorting argument fails, record the counterexample and reconsider D. Switching preserves the work you already did. It does not erase the reasoning or require you to surrender the problem permanently.

### The precise version

Before the contest, confirm that you can create and compile a C++20 file, run samples and read verdicts. Use the allowed tools and the stated environment. A personal snippet library is useful if the rules permit bringing it into the contest. Know the compiler's flags and the difference between local checking builds and the judge's environment. Test the workflow before relying on it during the event.

At the start, read A through C first if the numbering is roughly ordered by difficulty. Some contests do not guarantee difficulty order. Check enough tasks to notice a later question that matches a familiar technique, but do not spend the whole opening scanning without doing anything. For each promising task write three short notes: what must be printed, how large the input is, and your current idea or unknown.

During each solve, move through the following actions.

- Restate the problem with your own small example. Include tie rules, indexing and whether objects are counted by index or value.
- Use constraints to estimate operation counts and memory. For n=200,000, n^2 is forty billion. A sort with n log n comparisons is closer to a few million comparison steps in scale. These estimates do not predict exact timing, but they eliminate many unsuitable methods.
- Write an invariant or correctness argument before implementing. If you cannot justify a greedy decision, try to break it with a small example.
- Implement the shortest clear solution that meets the requirements. Reuse a tested snippet only after matching its contract.
- Test the statement samples, then create boundary cases based on your proof and input limits. Check numeric types, empty or singleton cases where allowed, duplicates, largest values and multiple test cases.
- Submit after checking the output format and your confidence in the contract. If rejected, classify the verdict before changing code.

Set a reassessment time when beginning an uncertain task. For instance, spend ten minutes trying to identify the core idea; at that point ask whether you have gained a specific new observation. If yes, another short block may be productive. If no, another available task may deserve the next block. Experienced contestants adjust these checkpoints to contest format and skill level.

### Why it works

A routine does not prove that one problem order maximises a contest result. The solve times are unknown and depend on your experience. Instead, the routine controls avoidable risks. A quick task scan gathers information before you commit time. Checking constraints eliminates approaches with known excessive resource requirements. Writing down the contract reduces interpretation errors. Checkpoints prevent uncertain efforts from continuing indefinitely without an updated reason.

Consider two available tasks P and Q. Suppose P is confidently estimated at ten minutes and Q needs an unknown insight. If solved-task count is the primary objective, completing P early secures a result and leaves more information about the remaining time. If Q has a much higher score or a special time-dependent bonus, the choice may change. The reasoning uses actual expected gains and contest rules; it does not give a universal ordering by letter.

Proof before coding has a similar advantage. Imagine a proposed algorithm for choosing k cheapest items. You decide to choose the smallest remaining price each time. When every item has equal utility and price is additive, replacing a selected expensive item with an unselected cheaper one never increases the total. That exchange proves the greedy rule. If a budgeted task also requires item compatibility, the same exchange may be invalid. Discovering this condition before coding saves a rewrite.

Testing links the proof to the actual program. A proof might assume 64-bit sums, but the implementation may calculate an intermediate product in int. A proof might use half-open ranges, while the input uses inclusive endpoints. Carefully chosen tests target the differences between the proof and its implementation.

### What it costs

This routine spends a small fraction of contest time gathering information. Reading every task deeply before beginning could be excessive, especially when early tasks are very short. A short scan and task notes are enough for the initial choice. Reassessment also costs time, but a clear checkpoint can prevent much larger losses.

Resource estimation is a skill in itself. For a 2-second task, there is no universal number of allowed operations. Memory accesses, compiler options, input costs and constants vary. Use order-of-growth estimates and known practical experience to identify clear mismatches. If the method looks borderline, simplify expensive operations or benchmark a representative local case where permitted.

Choose a contest data type from the maximum value of expressions, not merely the input types. Ten thousand integers that each fit in int might sum beyond int. A product of two int values is evaluated in int unless converted first. Checking these bounds during the reasoning stage makes later debugging easier.

### Tested input and output driver

{{code: CON-07/task01.cpp}}

### Example problem E1: From statement to submission

An original sample task asks for the maximum total of a nonempty contiguous segment of n integers. The input has n up to 200,000 and values up to absolute 10^9. You recognise several possible approaches.

A quadratic enumeration tries every start and end, with running sums, so it is a useful small-input oracle. It cannot handle maximum n. The efficient method maintains the best sum of a nonempty segment ending at the current position. If its previous value is e and the new value is x, either extend the previous segment and get e+x, or start a new one and get x. Set e=max(x,e+x). Track the maximum e seen.

The crucial word is nonempty. Initialising best to zero would permit an empty segment, which violates the statement. A single-element array [-5] must return -5. An all-negative array [-8,-3,-7] returns -3. A mixed array [-6,4,-1,4,-9] returns seven. A maximum bound on the total magnitude is 2*10^14, so use a signed 64-bit sum.

The brute and efficient implementations in the later stress-pipeline topic give runnable code for this reasoning. That topic is a later L5 idea ([[CON-08.02]]). Here the important routine is to connect the statement word, proof, numeric bound and tests before submitting.

### Example problem E2: Recovering from a rejection

Suppose your solution receives Wrong Answer on a hidden case. Your sample tests still pass. You suspect overflow because the constraint permits very large inputs. Before replacing every type and resubmitting, construct a test with values near the maximum. Compare against a hand-computed answer or a trusted small oracle.

If the failure instead occurs on n=1, inspect initialisation and whether the domain excludes empty objects. If it only occurs after several test cases, inspect state reset. If large random tests time out while small samples pass, inspect complexity and costly copying. Treat each observation as evidence that narrows the investigation.

For a Time Limit verdict, count nested loops and expensive operations in the code, then compare with your analysis. For Runtime Error, inspect indexing, recursion depth, input validity and arithmetic undefined behaviour. For Memory Limit, compute storage by element count and type size. Each verdict points towards questions worth checking; it does not uniquely diagnose the cause.

### Example problem E3: Changing tasks without losing progress

At minute 60 of the hypothetical contest, you have accepted A and B. You have spent fifteen minutes on C and learned that your first greedy rule fails on a three-element counterexample. Record that counterexample and your current alternative. D has a graph model that appears to fit nonnegative shortest paths. Spend a short block deriving its mapping and checking graph size.

If D becomes a promising independent task, solve it. If not, return to C with a fresh observation. The routine preserves unfinished thoughts so they can be resumed. The aim is to avoid letting frustration dictate which task receives the next thirty minutes.

### Where the picture breaks

A station departure board has accurate schedules. Contest solve times are estimates, and difficulty depends on the contestant. The routine is a decision aid that you can revise after gathering evidence. Scoring rules, partial credit and allowed resources can change the best order.

### Mistakes and misconceptions

> [!watch] Solving strictly in the order of the letters
> You are stuck on C for 50 minutes, and D was a standard graph task that you could have solved in 15. The letters are only the author's guess at the difficulty. Read ahead, and look at how many others have solved each task.

> [!watch] Coding before the task is clear
> "The largest sum of a **non-empty** part": for `-5` the answer is -5. A program that starts with 0 prints 0. One overlooked word costs a wrong submission and the search for it. Write input, output and one small example of your own first.

> [!watch] Pushing on although the proof fails
> You find no reason why the greedy choice is right, and code it anyway. Ten minutes later it is rejected. A failed proof is often the counterexample itself. Look for it with three or four small numbers before you write code.

> [!watch] Treating every verdict as a small slip
> "Time limit" for `n = 200,000` with two nested loops is no question of faster input. 4 · 10^10 steps need another algorithm. "Wrong answer" can mean the idea, not a typo. Ask what the verdict says before you touch the code.

> [!watch] Changing many things after one rejection
> You change the array size, the loop and the formula at once, and submit again. If it is still wrong, you do not know whether one of the changes was harmful. Find a failing input first, then change one thing.

> [!watch] Taking the samples for a proof
> All three samples have different values, and your program fails on equal ones. Samples explain the format. Add your own: the smallest input, all equal, all negative, the largest numbers.

> [!watch] Never looking at the clock
> "Almost done" can last an hour, while two easier tasks stay unread. Set a limit when you start, for example 25 minutes without progress. Then write down in one line where you stand, and change the task.

### Check yourself

Why scan constraints early?

<details class="answer">
<summary>Estimate feasibility</summary>

They tell you which running time is allowed and whether `int` is enough. `n ≤ 20` or `n ≤ 10^5` often gives away half of the method before you have an idea.

</details>

When is switching tasks reasonable?

<details class="answer">
<summary>Evaluate progress</summary>

When the next step you had planned does not come, and another problem offers a better chance. The time already spent is gone in either case, so it is no reason to stay.

</details>

What does a subtask contest change?

<details class="answer">
<summary>Partial credit</summary>

There are points for parts. A simple solution for small limits can be worth writing, and you should submit it before you look for the full one.

</details>

What should precede an unfamiliar greedy implementation?

<details class="answer">
<summary>Try to justify it</summary>

A reason or a test: an invariant, an exchange argument, or a search for a counterexample by brute force on small inputs. A wrong greedy often passes the samples.

</details>

Does a Wrong Answer prove overflow?

<details class="answer">
<summary>Verdicts are evidence</summary>

No. It says only that some output was wrong. The statement may be misread, a border case forgotten, or variables not reset. Find a small failing input before you change anything.

</details>

Which boundary tests expose a nonempty-subarray mistake?

<details class="answer">
<summary>All-negative or singleton</summary>

`[-5]` and a list with only negative numbers. A program that allows the empty choice answers 0 there; right is the largest single number.

</details>

### Change one thing

Change the hypothetical scoring system so that solving a harder task earns substantial partial credit for several subtasks. The initial scan should now record the subtask limits and accessible points as well as whole-task estimates. A correct partial approach may be a productive milestone.

### Variants and extensions

Team contests also require communication about task ownership, test cases and shared code. Use a short handoff with the task contract, current proof, open issue and next experiment. Individual contests can use the same structure in written notes.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CON-07/01.trace.md}}

### Quick recap

Scan likely tasks, estimate using constraints, prove before implementing, test against the contract and reassess your next milestone. Adjust the order to scoring rules and evidence.
