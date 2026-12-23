---
id: MTH-02.07
title: "Invariants of a process"
level: L2
hard: false
prereqs: [MTH-02.06]
cues: ["invariant", "invariant principle", "loop invariant", "state and transition", "something that never changes", "parity invariant", "impossibility by invariant", "water jugs", "flip two lamps", "fast exponentiation invariant", "partial correctness", "termination measure", "conserved quantity", "reachable states"]
---

### What never changes

A process moves through *states*: the positions of a robot, the lamps that are on, the contents of two jugs, the values of the variables of a loop. At each move the state changes. Questions about processes often have the form "can we ever reach state X from state Y?", and a clever way to answer "no" without trying every sequence of moves is to find a quantity that **no move can change**. If the quantity is different for X and for Y, the journey is impossible.

That quantity is called an **invariant**. The same word names the property of a loop that stays true at every round, and it is the same idea. In both cases you prove the property once, by looking at a single move, and then it holds for any number of moves. This section teaches how to find invariants, how to prove them, and how a proof of an algorithm is built from one.

> [!picture]
> **Everyday picture: two jugs that can only pour.** You have a 6-litre jug and a 9-litre jug and a tap. You may fill a jug, empty a jug, or pour one into the other until one is full or empty. You want exactly 4 litres in one of them. Try for an hour and you fail. Why? Because every amount that ever appears is a multiple of 3. Filling gives 6 or 9. Emptying gives 0. Pouring moves a multiple of 3 from one jug to the other, so both amounts stay multiples of 3. Four is not one. You do not need to try all the sequences. The invariant "both amounts are multiples of 3" closes the question.
>
> | At the tap | In the proof |
> |---|---|
> | the pair (litres in A, litres in B) | a **state** |
> | fill, empty, pour | the allowed **moves** (transitions) |
> | both amounts are multiples of 3 | the **invariant** |
> | the start: both jugs empty | the invariant is true at the start |
> | each move keeps it true | the invariant is **preserved** by every move |
> | "4 is not a multiple of 3" | the target state violates the invariant |
> | so 4 litres cannot be reached | the invariant principle gives impossibility |

![Two jugs of 6 and 9 litres with some water, a pouring arrow, and the notes that every move keeps both amounts in 0, 3, 6, 9, so four litres is out of reach.](img/tanks.svg)

### The idea in plain words

An **invariant** of a process is a statement about the state that is

1. **true in the starting state**, and
2. **preserved by every move**: if it is true before the move, it is true after.

Then it is true in every state the process can reach, however long the sequence. This is induction on the number of moves ([[MTH-02.05]]): the base case is the start, and the step is "one move keeps it true". The conclusion is the **invariant principle**: *if the invariant holds at the start, it holds forever*.

To use it for **impossibility**, find an invariant that the *target* state violates. Then the target is unreachable. To use it for **correctness** of a loop, find an invariant that is true when the loop is over and says what you want.

### The precise version

A computer can map out a small process completely. The program below starts both jugs empty and explores every state reachable by filling, emptying or pouring, with jugs of 6 and 9 litres:

{{code: MTH-02/invariant.cpp region=jugs}}

{{trace: MTH-02/invariant.trace.md}}

Only 10 states are reachable. Jug A can hold 0, 3 or 6 litres, and jug B can hold 0, 3, 6 or 9. Every amount is a multiple of 3, as the invariant says. The machine confirms the claim for this size. The proof is shorter and works for all sizes: *with jugs of `p` and `q` litres, every amount is a multiple of `gcd(p, q)`*. For 6 and 9 the gcd is 3. (The gcd is the topic of [[MTH-01.06]].)

The general recipe for an invariant proof has four lines. You will see it again in [[MTH-02.08]]:

1. **Name the state** and the moves.
2. **State the invariant** as a sentence about the state.
3. **Check the start** and **check one move** (a move that is allowed, from a state where the invariant holds).
4. **Conclude**: the invariant holds in every reachable state, so a state that violates it is unreachable.

### Example 1 · Lamps toggled in pairs

A row of lamps, some on. A move picks **any two** lamps and toggles both (on becomes off, off becomes on). Can you ever turn all lamps off, starting from three lamps on and the rest off?

Look at the number of lamps that are on. A move toggles two lamps, and there are three possible effects: both were on (the count drops by 2), one was on and one off (the count stays the same: one goes off and one goes on), both were off (the count rises by 2). In every case the count changes by `−2`, `0` or `+2`. So the **parity** of the count, whether it is even or odd, never changes. This is the invariant: *the number of lamps that are on is odd*.

At the start it is 3, odd. The target "all lamps off" has 0 lamps on, even. The invariant is violated by the target, so the target is unreachable, whatever the number of lamps and however many moves are made. The same argument shows that from an *even* number of lamps on, the all-off state *is* reachable (when there are at least two lamps) by pairing them up. So the parity of the count decides the question completely, for any two-lamp toggle.

This is the typical shape of a contest impossibility argument: a counting quantity, taken modulo 2 (or 3), that every move keeps. It is also a form of the parity tricks of [[MTH-01.03]]. Note what the invariant does **not** give: *how many* moves are needed when the target is reachable. That needs another argument, and if the lamps may only be toggled in neighbouring pairs, the cost depends on how far apart the lit lamps are.

### Example 2 · A loop invariant for fast exponentiation

The same idea proves that an algorithm computes what it should. Fast exponentiation computes `bᵉ` by repeated squaring:

{{code: MTH-02/invariant.cpp region=power}}

The loop updates three variables, `result`, `base` and `exp`. The quantity to look at is `result · baseᵉˣᵖ`. **Claim: it equals the original** `bᵉ` **at the top of every round.**

- **Start.** `result = 1`, `base = b`, `exp = e`. So `result · baseᵉˣᵖ = 1 · bᵉ`. True.
- **One round.** Suppose `result · baseᵉˣᵖ = bᵉ`. If `exp` is odd, the code multiplies `result` by `base`, and `exp` has one factor of `base` taken out of it, so the product is unchanged: `(result · base) · base^(exp − 1) = result · base^exp`. Then it squares `base` and halves `exp`, so `(base²)^(exp/2) = base^exp`. The product is unchanged again.
- **End.** The loop stops when `exp = 0`. Then `base⁰ = 1` and the invariant says `result = bᵉ`. That is the answer.

The assert in the function checks the invariant at the top of every round, for small inputs where the plain power is cheap. The last line of the trace says that `power(b, e)` agrees with plain multiplication for all `b` from 0 to 6 and `e` from 0 to 12. A passing assert is not the proof (the argument above is), and it catches an error in the argument or in the code. Compare this with the assert technique of [[CON-03.05]], where this exact kind of statement was called an invariant without the name being explained.

### Example 3 · The invariant of a sum loop, and why it is enough

Here is the smallest loop invariant. A loop adds up an array:

{{code: MTH-02/snippets.cpp region=invariant-loop}}

*Invariant:* before round `i`, `total` equals the sum of the first `i` elements. At `i = 0` the sum of no elements is 0, and `total` is 0. A round adds `a[i]`, so the invariant holds for `i + 1`. When the loop ends, `i = n`, so `total` is the sum of the first `n` elements, which is all of them. The goal follows from the invariant plus the exit condition.

That last sentence is the pattern: **invariant, and loop is over, gives the goal**. The loop condition fails when it is over, and the invariant says something that *together with* that failed condition is what you wanted. If a loop uses a condition such as `lo < hi` ([[MTH-02.08]]), the exit condition is `lo ≥ hi` and the invariant pins the answer down.

> [!why]
> **Why invariants are the right tool for processes.** A process may run for a billion steps, and a proof cannot follow them one by one. The trick is to reduce the whole run to *one* step: a quantity that is true before and after every move. Proving it for one move proves it for all of them, by induction on the number of moves. This replaces "all sequences of moves" (an astronomical set) with "one move" (a short check). Most of the hard part is *finding* the quantity, and there are a few usual suspects: parity, a remainder modulo `m`, a sum or a product, the multiset of values, a sorted prefix, an inequality between two quantities. When a problem asks "is it possible to reach…", try each of them on one move before anything else.

### What it costs

Finding an invariant is a creative step with no guarantee. It helps to **run small cases** first, which is what the jug program does: list the reachable states and look for a pattern. Once you have a guess, checking it takes a minute, one move at a time.

In code, writing the invariant as an `assert` costs run time (the check may be as expensive as the loop), so it belongs in a test build, and it pays off at once: a wrong invariant fails on the first small input ([[CON-03.07]] suggests comparing with a slow version as well).

### Where the picture breaks

The jug picture shows the mechanism and hides four things:

- **An invariant need not be a multiple of anything.** It can be an ordering ("the left part is sorted"), an inequality, or a relation between two variables. The jugs show the arithmetic kind only.
- **An invariant is only true of reachable states.** If you start from a state that already violates it, the claim does not hold. Always check the start.
- **A true invariant does not prove everything.** It proves that unreachable states are unreachable. It does *not* prove that a state satisfying the invariant is reachable. In the jugs, "multiple of 3" allows the state (3, 9), and you still have to show it can be reached.
- **Processes have no tap.** A loop that never ends has an invariant too, and the invariant does not make it stop. That needs a measure ([[MTH-02.06]]).

### Common mistakes

> [!watch]
> **Checking the invariant on the start only.** Symptom: "it is true at the start, so it is invariant". Cause: skipping the step. Fix: show that one allowed move from any state satisfying the invariant leads to a state satisfying it.

> [!watch]
> **Checking one move only for the moves you thought of.** Symptom: a missed move in the rules (an extra way to pour, an edge case such as toggling the same lamp twice). Cause: not reading the rules fully. Fix: list every kind of move and check each one.

> [!watch]
> **Choosing an invariant that is true but useless.** Symptom: "the number of jugs is 2" holds for ever and says nothing. Cause: no link to the target. Fix: the invariant must *fail* in the target state, or *imply* the goal when the loop ends.

> [!watch]
> **Mixing up the invariant with the goal.** Symptom: the invariant is the claim "result is correct", checked only at the end. Cause: no intermediate statement. Fix: an invariant describes the partial work done so far, such as "total is the sum of the first `i` elements".

> [!watch]
> **Forgetting termination.** Symptom: a correct invariant and a loop that runs for ever. Cause: the invariant says nothing about stopping. Fix: add a measure that decreases ([[MTH-02.06]]). Together they are the proof of a loop: partial correctness plus termination.

> [!watch]
> **Believing the assert proves the invariant.** Symptom: "my assert never fired, so the loop is proved". Cause: tests cover only some inputs. Fix: the argument is the proof, and the assert is a safety net for small inputs.

> [!watch]
> **An invariant that is too weak to carry itself.** Symptom: for the largest sum of a block you claim "`best` is right for the first `i` numbers", and the step from `i` to `i + 1` cannot be proved. Cause: a block that ends at the new number needs information that the claim does not contain. Fix: add it: "and `cur` is the best sum of a block that ends at `i`".

### Check yourself

**A test that can rule a target out** A move flips exactly two different lamps. All lamps start off. Can you finish with exactly three lamps on? Would the same argument settle a target of four?

<details class="answer">
<summary>Show the reasoning</summary>

The number on changes by +2, 0 or −2. Its parity stays even, ruling out three. Four passes this test, but passing an invariant alone proves no route. If there are at least four lamps and any pair is legal, flip one pair and then a disjoint pair to construct the route.

</details>

1. **Q1:** What two conditions make a statement an invariant of a process?

<details class="answer">
<summary>Show answer</summary>

It is true in the starting state, and every allowed move takes a state where it is true to a state where it is true.

</details>

2. **Q2:** With jugs of 4 and 10 litres, which amounts can ever appear in either jug?

<details class="answer">
<summary>Show answer</summary>

Only multiples of `gcd(4, 10) = 2`, such as 0, 2, 4, 6, 8, 10. Odd amounts such as 3 are impossible.

</details>

3. **Q3:** A move toggles three lamps at once. What happens to the parity of the number of lamps on?

<details class="answer">
<summary>Show answer</summary>

Each move changes the count by an odd number (`±3` or `±1`), so the parity flips every move. After an even number of moves it is back at the start's parity.

</details>

4. **Q4:** In fast exponentiation, what does the invariant say and why does it give the answer at the end?

<details class="answer">
<summary>Show answer</summary>

`result · baseᵉˣᵖ` equals the original `bᵉ`. When `exp` reaches 0, `baseᵉˣᵖ = 1`, so `result = bᵉ`.

</details>

5. **Q5:** An invariant holds in every reachable state. Does it show that a particular state satisfying it is reachable?

<details class="answer">
<summary>Show answer</summary>

No. It rules states out. Reachability of a state that fits the invariant needs a separate construction of the moves.

</details>

### Variants and extensions

- **Monovariants.** A quantity that never *decreases* (or never increases). Used to show that a process cannot return to an earlier state, and to prove termination.
- **Coloring arguments.** Colour the cells of a board so that each move changes the count of black cells in a controlled way. The classic "domino tiling with two corners removed" uses this.
- **Invariants for data structures.** A heap has "every parent is at most its children", a binary search tree has "left keys are smaller". Every operation must restore the invariant.
- **Invariants in graph algorithms.** "All vertices already settled have their final distance" proves the shortest-path method of a later article.
- **Hoare logic.** A formal system for stating invariants and proving programs correct. The informal proofs here are its everyday version.
- **Reversible processes.** If every move can be undone, the reachable set is a connected group of states, and impossibility needs only one invariant that separates two groups.

### What to practise next

- **Drill 1:** extend the jug program to jugs of 4 and 6 and look at the reachable amounts. State the invariant and check it on one move.
- **Drill 2:** find an invariant for the process "replace two numbers `a` and `b` on a board by `a + b`" that tells you what the last number is.
- **Drill 3:** write the invariant of a loop that finds the maximum of an array, and check it with an assert on random arrays.

### Quick recap

- An invariant is true at the start and preserved by every move, so it holds in every reachable state.
- Use it to show that a state is unreachable: find an invariant that the target violates.
- Parity, remainders, sums and orderings are the first candidates.
- A loop invariant plus "the loop is over" gives the goal. A measure that shrinks shows that the loop stops.
- Run small cases to guess an invariant, then check one move.
- An assert checks an invariant on small inputs and does not replace the proof.
