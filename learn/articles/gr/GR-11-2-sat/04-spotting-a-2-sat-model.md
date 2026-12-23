---
id: GR-11.04
title: "Spotting a 2-SAT model"
level: L6
hard: true
prereqs: [GR-11.03]
cues: ["spotting a 2-SAT model"]
---

> [!story]
> A delivery service gives every courier two possible starting stations. Some pairs of stations cannot be used together because their loading bays overlap. The problem statement may never mention SAT, clauses or an implication graph. Yet each courier makes one Boolean choice, and every conflict forbids a pair of choices. This is the modelling pattern that often reveals 2-SAT in contests.

### The picture

> [!picture]
> Imagine each courier holding a ticket with two sides, A and B. Turning it over changes their chosen station. A conflict chart marks a pair of ticket sides that cannot both be displayed. Each forbidden square becomes a rule requiring at least one courier to turn away from the marked side.
>
> | In the situation | In the method |
> |---|---|
> | Ticket with two possible sides | One Boolean variable |
> | Specific ticket side | Literal |
> | Forbidden pair of sides | NOT a OR NOT b |
> | A forced side | Unit clause |

![A pairwise conflict is encoded by forbidding the simultaneous truth of two choice literals.](img/04.svg)

### The idea in plain words

Start with the choices that are independent before constraints are imposed. If every item must choose exactly one of two alternatives, one Boolean variable naturally represents that decision. You do not need two independent variables plus a separate exactly-one constraint.

For any pair of specific choices a and b that cannot coexist, write NOT a OR NOT b. This clause excludes precisely the invalid combination in which both choices hold.

Many other rules also translate into one or two clauses. If choosing a requires b, write NOT a OR b. If at least one choice a or b must be made, write a OR b. If a must be chosen, write a OR a. If a and b must have the same truth value, include both directions of implication. If they must have different truth values, require at least one and forbid both.

The challenge is translating every original rule without strengthening or weakening it. Start from the forbidden combinations rather than trying to guess the implication arrows.

### A tiny example by hand

Three couriers A, B and C must each use one of two pickup locations. Let true mean their first location and false mean their second location.

The conflicts are as follows. A's first and B's first locations conflict. A's second and C's first locations conflict. B's second and C's second locations conflict. A is required to use its first location.

| Original constraint | Bad combination | Clause |
|---|---|---|
| A first conflicts with B first | A=true, B=true | NOT A OR NOT B |
| A second conflicts with C first | A=false, C=true | A OR NOT C |
| B second conflicts with C second | B=false, C=false | B OR C |
| A must use first | A=false | A OR A |

The forced A=true means the first conflict requires B=false. The third clause then requires C=true. The second conflict imposes no restriction here, since A is not using its second location. Thus the assignment A=true,B=false,C=true works.

Suppose a new rule forbids C's first location together with A's first location. Add NOT C OR NOT A. With A forced true, it requires C=false. But the earlier chain required C=true. We now have an impossible formula.

> [!pause] Which clause would forbid A's second choice and B's first choice appearing together?

The bad literals are NOT A and B. Negating each gives A OR NOT B.

### The precise version

For every item i, set xi=true to mean its first option and xi=false to mean its second. Define lit(i,b) as the literal that is true when xi equals b.

For these common constraints, a and b below are literal IDs representing particular choices.

| Desired rule | Clause or clauses |
|---|---|
| At least one of a,b | a OR b |
| At most one of a,b | NOT a OR NOT b |
| Exactly one of a,b | a OR b, AND NOT a OR NOT b |
| a requires b | NOT a OR b |
| a equals b | NOT a OR b, AND NOT b OR a |
| a differs from b | a OR b, AND NOT a OR NOT b |
| Force a | a OR a |
| Forbid a | NOT a OR NOT a |

For a forbidden pair of item choices (i,vi) and (j,vj), call forbid(lit(i,vi),lit(j,vj)). The helper negates both supplied literals, correctly producing the allowed clause.

Be explicit about whether a choice value refers to the first alternative, the second alternative or the literal's truth. In our convention bool true consistently means the first alternative. Input labels may instead number options zero and one in their own order. Map them deliberately.

### Why the model preserves solutions

Each original solution chooses exactly one of the two alternatives per item. Mapping the first alternative to true and the second to false gives a bijection between such choice assignments and Boolean variable assignments.

For every original forbidden pair, its clause is false if and only if both forbidden choices are selected. Therefore the Boolean assignment satisfies that clause exactly when the original pairwise rule is obeyed. The same equivalence holds for forced choices and two-choice implications.

The original problem requires all its rules to hold together. Taking the conjunction of their clauses expresses exactly that requirement. This proves both directions: every valid original solution yields a satisfying Boolean assignment, and every satisfying Boolean assignment yields valid original choices.

After applying the 2-SAT solver, convert each Boolean value back to its corresponding original option. No extra choices are introduced by this model.

> [!picture]
> Think of a table with four possible pairs of decisions, indexed by the two Boolean values. A forbidden-pair clause crosses out one cell. An exactly-one requirement crosses out two cells. The remaining cells are precisely the legal choices.
>
> | Constraint style | Forbidden truth combinations |
> |---|---|
> | a OR b | Both false |
> | NOT a OR NOT b | Both true |
> | Exactly one | Both true and both false |

For a modelling task, this two-variable table can expose a polarity error before you write the implication graph. Check the invalid cell for every generated clause. If you intended to forbid false/true but the constructed clause forbids true/false, swap or negate the corresponding literal as necessary.

> [!pause] Suppose a conflict involves one item's first and second choices simultaneously
> Should it make the entire problem impossible?

No. One Boolean variable cannot simultaneously take true and false. The forbidden-pair clause becomes a tautology, so it imposes no restriction.

### Recognising when the model is insufficient

A choice among three independent alternatives is not automatically one Boolean variable. You may introduce several Boolean variables representing alternatives, and pairwise at-most-one constraints are expressible in 2-SAT. But requiring that at least one of three distinct alternatives be chosen is a three-literal clause.

For two options, exactly one is built into the Boolean representation. For three or more, at least one becomes the obstacle. Some problems have additional structure that reduces them to 2-SAT, but the reduction must be justified.

Similarly, a constraint such as "at least two of these three independent options must be chosen" is actually expressible using three two-literal clauses: (a OR b), (a OR c), and (b OR c). If at least two are chosen, every pair contains at least one true. If fewer than two are chosen, some pair is all false and violates its clause.

Compare this with "exactly one of three." Pairwise conflicts enforce at most one, but all false still satisfies them. Adding a required-at-least-one condition introduces a three-literal disjunction. This distinction often determines whether a contest problem fits the model.

### What it costs

If n items have two choices and the input supplies m forbidden pairs, constructing the formula takes O(n+m) time and memory. The SCC solver has the same bound.

If conflicts must be discovered from geometric intervals or distances, model construction may dominate. Checking all pairs of n items and all four combinations of their choices takes O(n^2) comparisons and can produce O(n^2) clauses. For n<=2,000 this may be acceptable depending on limits. For n=200,000 it is far too much.

In such a problem, look for a way to identify only necessary conflicts, or express a large structured family of conflict constraints more compactly. The linear SCC algorithm is linear in the constructed graph size, not necessarily the original number of items.

Similarly, enforcing pairwise at-most-one among k choices uses k(k-1)/2 forbidden pairs. This may blow up for a large group. More advanced 2-SAT encodings introduce auxiliary variables to represent cumulative choices and can reduce the clause count. Their correctness requires a proof that the auxiliary assignments correspond to exactly the allowed original configurations.

### C++20 code

{{code: GR-11/sat.hpp region=clauses}}

The clauses helper encodes the two graph implications. The forbid function accepts the two literals that cannot coexist and negates both before passing them to clause. This is less error-prone than constructing the implication edges manually for every modelling case.

{{code: GR-11/model.cpp region=model}}

The driver reads each conflict as u a v b, where a and b are Boolean values represented by zero or one. It converts the choice to literal IDs and calls forbid. Then it prints NO if the optional solve result is absent. Otherwise it prints YES and one valid choice value for each item.

Because the helper solves a Boolean feasibility problem, the driver need not guess which items should be changed first. The graph records all consequences simultaneously.

### Example problem E1

A laboratory assigns each job either a daytime or an overnight processing slot. The two possible intervals for every job are known. Two intervals that overlap cannot both be used. Each job must run exactly once.

Assign one Boolean variable per job, true for daytime and false for overnight. For every pair of jobs, examine all four combinations of their intervals. Whenever two chosen intervals overlap according to the statement's boundary convention, add a forbidden-pair clause for those two choices. If a particular job slot is unavailable, force its other choice.

Suppose job A has daytime interval [1,4) and overnight interval [8,10), while B has daytime interval [3,5) and overnight interval [10,12). The daytime intervals overlap, so add NOT A OR NOT B. The overnight intervals touch at 10 but do not overlap under half-open interval semantics. Do not add a conflict for that combination. If the problem uses closed intervals, the boundary interpretation changes.

Now suppose A's overnight slot is unavailable. Force A=true. The daytime conflict requires B=false, so a solution schedules A in daytime and B overnight.

If B's overnight slot also becomes unavailable, force B=true. The conflict now makes the instance impossible. The 2-SAT result correctly identifies that no choices satisfy the original scheduling rules.

### Mapping returned assignments

After solving, the Boolean vector may use a convention different from the output labels. For example, if the statement wants the selected interval's start time, print dayStart[i] when answer[i] is true and nightStart[i] otherwise. If it wants option numbers 1 and 2, map the two choices to those numbers.

Verify the returned choices against the original problem conditions, especially when constraints were generated from geometry. A graph witness satisfying the constructed clauses cannot repair an incorrect conflict test. Check that every incompatible pair is excluded, required choices are honoured and each item's reported option matches its Boolean value.



### Where the picture breaks

The two-sided ticket model assumes exactly two independent alternatives per item. A third independent alternative or a constraint involving three literals may require a different representation. Also, discovering conflicts can cost more than solving the resulting 2-SAT instance.

### Mistakes and misconceptions

> [!watch] Negating only one half
> `a` and `b` must not both be true. You write `NOT a OR b`, which means "if `a`, then `b`": the opposite. For a forbidden pair turn **both** halves round: `NOT a OR NOT b`.

> [!watch] One variable for each option
> A wire goes over or under. With the variables "over" and "under", both could be false, and the wire goes nowhere. Either add two clauses for "exactly one", or use **one** variable: true means over, false means under.

> [!watch] Writing `x OR y` for a conflict
> The dishes `x` and `y` do not go together. The clause `x OR y` demands at least one of them and allows both. Wanted is: at least one of them is **missing**, so `NOT x OR NOT y`.

> [!watch] Only one direction of an "equal"
> "Both lamps are in the same state" means `a` implies `b` **and** `b` implies `a`. With the first rule alone, `a` false and `b` true is accepted. Add both clauses: `NOT a OR b` and `a OR NOT b`.

> [!watch] Giving up at three variables
> "At least two of `a, b, c` are true" looks like 3-SAT. But it means that no two of them are both false: `a OR b`, `a OR c`, `b OR c`. Three clauses with two literals are enough. Write down what is forbidden before you judge.

> [!watch] Ignoring overlap endpoint conventions
> For half-open [1,3) and [3,5), touching does not mean overlap. Model the statement's boundaries.

> [!watch] Calling the whole solution linear
> The search of components is linear in the number of clauses. But for 5,000 labels you compare every pair, and up to 50 million clauses may arise. Estimate the clauses first, and look for a way to compare only neighbours.

### Check yourself

How many Boolean variables are needed for n independent two-option items?

<details class="answer">
<summary>One variable represents its two values.</summary>

`n`. Each item has two options, and one yes-or-no variable names the choice.

</details>

How do you forbid xi=false with xj=true?

<details class="answer">
<summary>Negate each selected literal.</summary>

`xi OR NOT xj`: turn both halves of the forbidden case round.

</details>

How do you require x and y to be different?

<details class="answer">
<summary>Require at least one and forbid both.</summary>

`(x OR y)` forbids "both false", `(NOT x OR NOT y)` forbids "both true".

</details>

What clauses express at least two of x,y,z?

<details class="answer">
<summary>Exclude every pair of simultaneous false values.</summary>

`(x OR y) AND (x OR z) AND (y OR z)`. "At least two are true" means that no two of them are both false, and there are three such pairs.

</details>

Why can a three-way at-most-one constraint use pairwise clauses?

<details class="answer">
<summary>Each forbidden pair consists of two true choices.</summary>

"At most one" is broken only if some **pair** is true. So forbid each of the three pairs.

</details>

Why might a 2-SAT model still be too slow?

<details class="answer">
<summary>Count how many clauses are generated.</summary>

The number of clauses can be quadratic, for example if every pair of `n` items must be compared.

</details>

How do you validate the original choices?

<details class="answer">
<summary>Go beyond the implication graph.</summary>

Translate the Boolean values back into the original options, and check the rules of the statement with them. Then you also find mistakes in the **model**, not only in the solver.

</details>

### Change one thing

Change the first courier example so that A is not forced, but A's second and C's first locations still conflict. Try A=false,B=true,C=false. The first conflict is inactive because A is false, the second is respected because C is false, and the third is respected because B is true. The assignment satisfies every clause.

### Variants and extensions

A problem may use Boolean variables for membership, direction, two colours, alternative coordinates or ordering choices. Translate each local forbidden combination directly. For large at-most-one groups, consider proven auxiliary-variable encodings and include those variables in the SCC graph size analysis.

### Verified program outputs

These are real outputs of a finished solution, for three small inputs you can also try yourself.

{{trace: GR-11/04.trace.md}}

### Quick recap

Recognise one Boolean variable per two-option decision. Translate every forbidden pair by negating both chosen literals, and prove that satisfying clauses are equivalent to valid original choices. Account for the work of generating clauses as well as solving them.
