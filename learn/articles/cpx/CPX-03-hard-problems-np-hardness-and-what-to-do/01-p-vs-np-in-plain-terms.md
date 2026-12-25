---
id: CPX-03.01
title: "P vs NP in plain terms"
level: L5
hard: false
prereqs: [GR-03]
cues: ["P vs NP", "what is NP-hard", "NP-complete", "verify a solution quickly", "satisfiability", "polynomial time reduction", "why is there no fast algorithm"]
---

> [!story] The jigsaw and the photograph
> Someone hands you a finished jigsaw and asks whether it is correct. You look at it once: every piece fits, the picture matches the box. Seconds.
>
> Now someone hands you the loose pieces and asks you to finish it. That is an afternoon, or a week. Checking and finding are very different jobs, and nobody knows whether they must be.

This article is about problems where checking is quick but no quick way of finding is known. Recognising them saves days: instead of hunting for a clever formula that almost certainly does not exist, you read the limits and pick a tool that fits.

### The picture: two machines

> [!picture] A checker and a searcher
> The **checker** takes a problem and a proposed answer and says whether it is right. The **searcher** must produce the answer from nothing. For many problems the checker is fast and the only known searcher tries an enormous number of candidates.
>
> | In the picture | In the theory |
> |---|---|
> | the proposed answer | a certificate |
> | the fast checker | a polynomial-time verifier |
> | problems with a fast searcher | the class P |
> | problems with a fast checker | the class NP |
> | the hardest problems with fast checkers | NP-complete |
> | at least as hard as those | NP-hard |

![Finding may take exponentially many guesses; checking one is quick.](img/verify.svg)

### The idea in plain words

**Polynomial time** means the running time grows like `n`, `n^2` or `n^5`, never like `2^n` or `n!`. Theory treats polynomial as "fast", which is rough but useful.

**P** holds the yes-or-no questions a computer can answer in polynomial time: is the graph connected, is there a path of length at most `k`.

**NP** holds the questions where a "yes" answer can be **proved** with a certificate that is checked in polynomial time. Is there an assignment that satisfies this formula? The assignment is the proof.

Every problem in P is also in NP, since the checker may ignore the certificate and solve the question itself. Whether NP is larger than P is the famous open question.

**NP-complete** problems are the hardest in NP: a fast algorithm for any one of them would give a fast algorithm for all of NP. **NP-hard** means at least that hard, and includes optimisation versions that are not yes-or-no questions.

### A tiny example by hand

Take three variables and three clauses: `(a or b)`, `(not a or c)`, `(not b or not c)`. A clause is satisfied when at least one of its parts is true, and the whole formula needs every clause.

> [!pause] Before the table: predict
> How many of the eight guesses will work?

{{trace: CPX-03/sat.trace.md}}

Two guesses work. Checking a single row took three tiny tests. Finding a good row, in the worst case, means looking at all of them, and with 60 variables there are more than a billion billion rows.

### The precise version

The problem above is **SAT**, satisfiability. A formula in conjunctive normal form is a list of clauses; a literal is a variable or its negation. In 3-SAT each clause has at most three literals. SAT was the first problem proved NP-complete (Cook and Levin), and 3-SAT stays NP-complete.

The code below does the honest thing: check each of the `2^n` assignments.

{{code: CPX-03/sat.teach.cpp region=solve}}

Read it as two separate parts. `satisfies` is the **verifier**: it runs in time proportional to the size of the formula. `solveSat` is the **search**: it calls the verifier up to `2^n` times.

**Reductions.** To show a new problem `B` is hard, take a known hard problem `A` and translate any instance of `A` into an instance of `B`, in polynomial time, with the same yes-or-no answer. Then a fast solver for `B` would solve `A` quickly. The direction matters: translate **from** the known hard problem **into** yours.

### Why it works

**In one breath.** A translation that is fast and keeps the answer turns any fast solver for the target into a fast solver for the source.

**Proof.** Suppose the translation takes time `p(n)` and produces an instance of size at most `p(n)`. Suppose `B` can be solved in time `q(m)` on instances of size `m`. Then `A` is solved by translating and calling the solver, in time `p(n) + q(p(n))`, a polynomial of a polynomial, which is still a polynomial. So if `A` has no polynomial algorithm, neither has `B`.

**Check on the tiny example.** The verifier accepted `a=1, b=0, c=1`: clause one has `a`, clause two has `c`, clause three has `not b`. ✓

### What it costs

| job | cost for `n` variables and formula size `s` |
|:---|:---:|
| verify one assignment | `O(s)` |
| search all assignments | `O(2^n s)` |
| `n = 20` | about a million tries |
| `n = 40` | about a million million tries |
| `n = 60` | more than a billion billion tries |

No algorithm is known that solves every SAT instance in polynomial time. That is an observation about what people have found, not a proof that none exists.

### Example problem E1: the switches

> **Problem.** There are `n` switches and `m` rules. Each rule lists up to three demands of the form "switch `i` is on" or "switch `i` is off", and at least one demand in each rule must hold. Print the smallest number whose binary bits give a working setting, or `-1`.
>
> Limits: `n ≤ 20`, `m ≤ 100`.
>
> Example: with the two rules "1 on" and "1 off", the output is `-1`.

**Plan.** `n` is at most 20, so there are about a million settings and a hundred rules: about `10^8` simple steps. Try them in increasing order and stop at the first that works.

**Testing.** The program was compared with a recursive search written separately, on small random formulas including empty formulas and contradictions.

**Contest version.**

{{code: CPX-03/sat.contest.cpp region=snippet}}

### A worked classification

The words are easy to mix up, so sort a few questions.

| question | class | why |
|:---|:---|:---|
| Is this graph connected? | P, hence NP | a traversal answers it |
| Is there a satisfying assignment? | NP-complete | SAT |
| Is there a tour of length at most `k`? | NP-complete | the tour is the certificate |
| What is the shortest tour? | NP-hard | optimisation version |
| Is **every** assignment satisfying? | in co-NP | a "no" has a short proof, a "yes" may not |

Look at the last row. The certificate idea is one-sided: it proves "yes". A question whose "no" answers have short proofs sits in a mirror class.

### What this means in a contest

A problem setter cannot ask you to solve an NP-hard problem on large general inputs. So when your reading of a statement turns into a famous hard problem, one of three things is true.

- The limits are **small** (`n ≤ 20`, `n ≤ 40`, sum of values `≤ 10^5`), and an exponential or value-based method fits.
- The input has **special structure** (a tree, a two-sided graph, sorted or unit weights) that the general problem lacks.
- You have **misread** the problem, and the real one is easier.

The rest of this article takes these one at a time.

### Where the picture breaks

> [!picture] Where checker and searcher mislead
> The two machines are a cartoon of worst-case theory.
>
> | The picture says | What to remember |
> |---|---|
> | searching is hopeless | many real instances are solved quickly by clever solvers |
> | polynomial means fast | `n^10` is polynomial and useless |
> | NP means "not polynomial" | it means **checkable** quickly; P is inside it |
> | hardness is about one input | it is about the worst case as inputs grow |

### Mistakes and misconceptions

> [!watch] Reading NP as "not polynomial"
> Then "shortest path is in NP" sounds like "shortest path is slow", which is wrong. NP means: a given answer can be **checked** in polynomial time. Every problem in P belongs to it as well. For slow problems the word is "NP-hard".

> [!watch] Turning the wrong problem into the other
> "I can write my task as SAT, so it is hard." Sorting can also be written as SAT and is easy. You must show that a **known hard** problem can be written as yours. Then yours is at least as hard.

> [!watch] Calling every slow problem NP-hard
> Your program tries all pairs of cuts and needs `2^n` steps, so you say "NP-hard" and stop. But a DP over positions solves the same task in `n²`. That one program is slow says nothing about the problem. NP-hard needs a proof: a known hard problem can be turned into yours.

> [!watch] Believing that P and NP are proved to be different
> "There is certainly no fast method for this problem" is a stronger sentence than anybody can prove. Nearly everybody expects it, but the question is open. For a contest this changes nothing: if the task is NP-hard, look for small limits or a special structure.

> [!watch] Forgetting that a number is short
> Testing whether `n` is prime by dividing up to `n` looks linear. But a number with 18 digits needs 10^18 steps, although the input is 18 characters long. The size of the input is the number of **digits**.

> [!watch] Giving up at the word "hard"
> The task is a tour through all towns, and you skip it. But `n` is at most 15. Then `2^15 · 15² = 7.4` million steps are enough. "Hard" speaks about growing `n` without limit. Read the constraints before you decide.

> [!watch] Taking a hard problem for its easier relative
> "Is there a colouring with 2 colours?" is a simple search. With 3 colours the problem is NP-complete. The two sentences differ by one digit. The same happens with 2-SAT and 3-SAT, or shortest and longest path. Compare each word of the statement with the version you know.

### Check yourself

**1. Predict.** Is checking a proposed tour's length polynomial?

<details class="answer">
<summary>Add the edges</summary>

Yes: add `n` distances and check each city appears once.

</details>

**2. True or false.** Every problem in P is in NP.

<details class="answer">
<summary>Ignore the certificate</summary>

True. If you can solve it fast, you can also check an answer fast: solve it, and compare.

</details>

**3. Find the bug.** "My problem reduces to SAT, so it is NP-hard."

<details class="answer">
<summary>Direction</summary>

The direction is wrong. It must be shown that SAT can be turned into my problem. The other way only shows that my problem is not harder than SAT.

</details>

**4. What changes if...** every clause has exactly one literal?

<details class="answer">
<summary>Forced values</summary>

Each clause fixes a variable; check for a contradiction in linear time.

</details>

**5. Compute by hand.** How many assignments have 10 variables?

<details class="answer">
<summary>Power of two</summary>

`2^10 = 1024`, since each variable has two values, independent of the others.

</details>

**6. Explain it back.** Why would one fast NP-complete algorithm matter?

<details class="answer">
<summary>Everything reduces to it</summary>

Every NP problem translates into it, so all of them would become fast.

</details>

### A reduction from start to finish

Here is a small translation done completely, so that the word stops being mysterious. The task: show that "find an independent set of size `k`" is at least as hard as 3-SAT.

Take a formula with `m` clauses. For each clause, draw one vertex per literal and join the vertices of the same clause to each other, so each clause becomes a triangle, a single edge, or one lonely vertex. Then join every vertex labelled `x` to every vertex labelled `not x`, anywhere in the graph. Ask: is there an independent set of size `m`?

If the formula can be satisfied, pick in each clause one literal that is true. No two picks share a clause, so no triangle edge joins them, and no pick says `x` while another says `not x`, because both cannot be true. So the picks are independent and there are `m` of them.

In the other direction, an independent set of size `m` can hold at most one vertex per clause group, so it holds exactly one from each. Set the chosen literals to true. No contradiction arises, since opposite literals are joined. Every clause has a true literal.

The graph has at most `3m` vertices and is built in polynomial time. So a fast independent set solver would give a fast 3-SAT solver.

**The same example on our formula.** Clauses `(a or b)`, `(not a or c)`, `(not b or not c)` give three edges inside the groups, and cross edges `a` to `not a`, `b` to `not b`, `c` to `not c`. The working row `a=1, c=1, b=0` picks `a`, `c` and `not b`: three vertices with no edge between them. ✓

### Search and decide are close

A solver that only answers yes or no can still produce an assignment. Ask whether the formula is satisfiable. If it is, fix the first variable to false and ask again. If the answer is now no, fix it to true. Repeat for each variable. That is `n` extra calls, so finding costs only polynomially more than deciding. This is why theory is content to study yes-or-no questions.

The same applies to optimisation. To find the smallest tour length with a solver for "is there a tour of length at most `k`", binary search on `k`. The number of calls grows with the number of digits of the answer, which is still polynomial in the input size.

### What a hardness result does not say

It does not say every instance is hard. A formula in which every variable appears once is trivial. A graph with no edges has an obvious largest independent set. Hardness says that no single method is known that handles **all** instances quickly. Your job in a contest is to find out which instances you are being given.

### Change one thing

Allow only **two** literals per clause. Predict whether the problem stays hard. It does not: 2-SAT is solvable in linear time with strongly connected components. One step in clause size moves the problem across the border, which is why the exact statement matters.

### Variants and extensions

- **Easy relatives.** With two literals per rule the question is easy ([[GR-11.01]]). It is also easy if each rule has at most one literal without "not" (Horn formulas).
- **Counting is harder.** Finding one solution of a 2-SAT formula is easy, but no fast method is known for counting all of them.
- **Approximation** gives answers with a guaranteed quality for some hard problems.
- **Randomised search** works well on many practical instances.

### What to practise next

- Write the verifier for a graph colouring.
- Classify three problems you solved recently.
- Continue with problems in disguise.

### Quick recap

- NP: a yes answer has a quickly checkable proof.
- NP-hard: at least as hard as everything in NP.
- Reduce from the hard problem into yours.
- Then look at the limits and the structure.
