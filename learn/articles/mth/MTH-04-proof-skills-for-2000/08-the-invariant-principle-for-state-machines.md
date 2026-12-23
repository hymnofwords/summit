---
id: MTH-04.08
title: "The invariant principle for state machines"
level: L6
hard: true
prereqs: [MTH-04.07]
cues: ["state machine", "preserved invariant", "reachable states", "partial correctness", "termination", "derived variable", "strictly decreasing", "loop proof", "binary gcd", "does this program always stop"]
---

> [!story] The gcd without division
> A tiny controller has no divide instruction. It can halve, subtract and compare. Someone hands you a loop that claims to compute the greatest common divisor using only those. You test a few pairs and it agrees. Would you fly an aeroplane on it?
>
> Testing shows examples. You want a proof about **every** pair, and about whether the loop ever ends.

[[MTH-02.07]] taught invariants of a process, and [[MTH-02.08]] the one-paragraph algorithm proof. This lesson gives the formal frame both fit into, the one a loop, a game, a protocol and a puzzle share. It also separates three claims people mix up.

### The picture: a board game and its rulebook

> [!picture] Positions and legal moves
> A board game has positions and rules for what may follow. You never need to play every game to know that a bishop stays on its colour. You read **one rule** and check it keeps the colour.
>
> | On the board | In a state machine |
> |---|---|
> | a position of all pieces | a **state** |
> | the opening set-up | the **start state** |
> | one legal move | a **transition** |
> | a fact true after any legal move | a **preserved invariant** |
> | positions you can actually get to | **reachable states** |

**Where the picture breaks.** In a game, two players choose. A state machine just allows any listed transition, so a proof must cover all of them.

> [!picture] Water running downhill
> A second picture covers stopping. Water on a staircase goes down at least one step each time it moves. With finitely many steps below, it must come to rest.
>
> | Stairs | Machine |
> |---|---|
> | the height of the water | a **derived variable**, computed from the state |
> | each move goes down | strictly decreasing |
> | the ground floor | a smallest possible value |

**Where this picture breaks.** A variable that only never goes **up** (weakly decreasing) may stand still for ever.

### The idea in plain words

Describe the program as states and moves. To prove it never does something bad, find a fact true at the start that every move keeps. To prove it finishes, find a whole number that every move lowers. To prove it is right, combine the invariant with the reason it stopped.

### A tiny example by hand

The rules, on two positive numbers, with a counter `twos`:

1. both even: halve both and add 1 to `twos`;
2. one even: halve that one;
3. both odd: replace the larger by half the difference;
4. equal: stop. The answer is $x \cdot 2^{twos}$.

> [!pause] Predict
> Start at (84, 60). Which rule applies first, and what stays the same?
>
> <details class="answer">
> <summary>Both even</summary>
>
> Rule 1 gives (42, 30) with `twos` = 1. The product $2^{1} \cdot \gcd(42, 30) = 2 \cdot 6 = 12$ equals $\gcd(84, 60)$.
>
> </details>

{{trace: MTH-04/08.trace.md}}

One column never changes and another only falls. Those are the whole proof.

![A state machine diagram: a state holding x, y and twos, with arrows for the four rules and a note that two to the twos times the gcd stays fixed.](img/08.svg)

### The precise version

A **state machine** is a set of states, a start state (or several), and a set of allowed transitions. An **execution** is a sequence of states, each following from the last. A state is **reachable** if some execution from the start visits it.

A **preserved invariant** $P$ is a property with: if $P(q)$ and $q \to r$, then $P(r)$. Note that the requirement applies from **every** state satisfying $P$, reachable or not.

**Invariant principle** (Floyd): if a preserved invariant holds at the start, it holds in every reachable state.

Three claims about a program:

| Claim | Says | Proved by |
|---|---|---|
| safety | it never reaches a bad state | a preserved invariant |
| partial correctness | **if** it stops, the answer is right | invariant + stop condition |
| termination | it does stop | a strictly decreasing derived variable |

**Total correctness** is the last two together.

{{code: MTH-04/machine.hpp region=binary}}

### Why it works

> [!why] Induction on the number of steps
> The invariant principle is ordinary induction: true after 0 steps, and true after $t+1$ if true after $t$.

**Invariant.** $I = 2^{twos} \cdot \gcd(x, y)$ equals the gcd of the input. Check each rule. If both are even, $\gcd(x, y) = 2 \gcd(x/2, y/2)$, and the extra 2 moves into `twos`. If exactly one is even, the 2 is not a common factor, so halving it keeps the gcd. If both are odd, $\gcd(x, y) = \gcd(x - y, y)$. The difference $x - y$ is even and $y$ is odd, so halving it keeps the gcd.

**Termination.** $x + y$ is a positive whole number. Rules 1 and 2 halve at least one of them. Rule 3 replaces $x$ by $(x - y)/2$, which is smaller than $x$. So $x + y$ strictly falls on every step, and it cannot fall for ever.

**Positivity.** Also preserved: $x, y \ge 1$. In rule 3, $x > y$ and both odd give $x - y \ge 2$.

**Partial correctness.** The loop stops when $x = y$. Then $\gcd(x, y) = x$, so $I = x \cdot 2^{twos}$. That is exactly what is returned, and it equals the true gcd.

**How fast.** $x \cdot y$ at least halves on every step, since one of the two is at least halved. Two inputs below $2^{62}$ give a product below $2^{124}$, so at most 124 steps.

> [!pause] Recap
> Why was $x + y$ enough for stopping, yet $x \cdot y$ better for counting?
>
> <details class="answer">
> <summary>Size of each drop</summary>
>
> Any strict drop proves stopping. A drop by a **factor** proves a logarithmic number of steps.
>
> </details>

### Preserved versus reachable

"$x \cdot y$ is at most its starting value" is preserved. "The state is not (7, 9)" may be true of every reachable state and still not preserved, because some unreachable state steps to (7, 9). When your proof fails at one move from a strange state, **strengthen** the invariant to exclude that state. You met the same move in [[MTH-04.05]].

### Example problem E1: the diagonal token

> A token starts at (0, 0) on the infinite grid and moves diagonally: each step changes both coordinates by ±1. Can it reach (3, 4)?

**State** $(x, y)$. **Invariant:** $x + y$ is even. Each move changes $x + y$ by -2, 0 or +2. It holds at the start. $3 + 4 = 7$ is odd, so (3, 4) is unreachable. And every even-sum point **is** reachable: walk diagonally to it, zigzagging in the shorter direction. That second half is separate, as [[MTH-04.01]] insisted.

### Worked example: strengthening until the step works

> A machine starts at $(1, 0)$ and always moves from $(x, y)$ to $(x + 2y,\ x + y)$. Show that $y \le x$ for ever.

The states are (1,0), (1,1), (3,2), (7,5), (17,12). Try to preserve $y \le x$ alone. The new values differ by $(x + 2y) - (x + y) = y$. That is non-negative only if $y \ge 0$, which the claim never said. A state such as $(0, -1)$ satisfies $y \le x$ and moves to $(-2, -1)$, which does not.

So claim more: $x \ge 1$, $y \ge 0$ and $y \le x$. All three hold at the start, and each move keeps all three. The stronger statement is the easier one to prove.

The same run hides a second invariant. $(x+2y)^2 - 2(x+y)^2 = -(x^2 - 2y^2)$, so $|x^2 - 2y^2|$ is 1 for ever. And $x + y$ strictly rises, so no state repeats: this machine never stops.

### Example problem E2: a vote counter

> A stream has one value appearing more than half the time. Find it with two variables.

State: a candidate $c$ and a count $v$. Read $z$: if $v = 0$, set $c = z, v = 1$. Else add 1 if $z = c$, else subtract 1.

**Invariant.** After any prefix, the values not paired off are $v$ copies of $c$, and the rest split into pairs of **different** values. It holds for the empty prefix. Each rule keeps it: a matching value joins the unpaired copies, a different one pairs with one of them. At the end, a value in more than half the stream cannot be hidden inside pairs, since each pair holds it at most once. So it is $c$. If no majority exists, the invariant still holds but says nothing, so count $c$ in a second pass.

### What it costs

The gcd loop takes $O(\log x + \log y)$ steps with constant memory. The vote counter is $O(n)$ time and $O(1)$ memory. The proof adds no running cost, but checking the invariant with `assert` in a test build is cheap insurance.

The vote counter in code keeps exactly the two variables in the proof:

{{code: MTH-04/votes.hpp region=vote}}

### Derived variables, named properly

A **derived variable** is any number computed from the state. It is **strictly decreasing** if every transition makes it smaller, and **weakly decreasing** if no transition makes it larger. Only the first proves stopping on its own, and only when its values are whole numbers with a floor.

Sometimes no single number works. Compare **pairs** instead: first by one number, then by a second when the first ties. A loop with an outer counter $i$ and an inner counter $j$ that resets uses the pair $(n - i, n - j)$. The first part never rises. Whenever it stays put, the second falls.

### Worked example: two jugs

With jugs of 6 and 9 litres, a tap and a sink, can you measure exactly 4 litres?

**State.** The amounts $(a, b)$. The moves are: fill a jug, empty a jug, or pour until one is empty or the other full.

**Invariant.** Both amounts are multiples of 3. It holds at the start, for $(0, 0)$. Filling gives 6 or 9. Emptying gives 0. Pouring leaves one jug at 0 or at its full size, and the other at a sum or difference of multiples of 3. So it is preserved, and 4 is out of reach.

With 3 and 5 litres the greatest common divisor is 1, so the invariant forbids nothing. But this alone does **not** prove that 4 is possible. For that you must show a way: fill 5, pour into 3, empty the 3, pour the remaining 2, fill 5, pour 1 into the 3. Now 4 are left. An invariant proves what is impossible. A sequence of moves proves what is possible.

### Where the picture breaks

A preserved invariant proves that states are **not** reached. It never proves that a state **is** reached. For that you construct an execution. Termination is also separate: a loop with a perfect invariant can spin for ever, and some simple loops, such as the $3n+1$ rule, have no known proof either way.

### Mistakes and misconceptions

> [!watch] Leaving out the counter
> For (12, 8) the loop goes to (6, 4), (3, 2), (3, 1), (1, 1). Without counting the two common halvings you return 1, but the gcd is 4. The invariant is `gcd(x, y) · 2^twos`, not the gcd alone. Write down every quantity that a move changes.

> [!watch] Proving the step only for reachable states
> "This state never occurs, so I need not test it": that is just what you want to show. The step must begin with **any** state that satisfies the condition. If it fails there, make the condition stronger until it carries itself.

> [!watch] Taking "never wrong" for "correct"
> `while (true) {}` never gives a wrong answer. "If it stops, the result is right" is only half of a proof. The other half is a whole number that each move lowers and that cannot go below 0.

> [!watch] A measure that falls only now and then
> From (1024, 1) the smaller number is 1 during all ten steps. It never rises, but it does not show that the loop ends. The sum `x + y` falls with every rule. Test your measure against **each** single rule.

> [!watch] Halving the difference in the wrong order
> With unsigned types, `x - y` when $x < y$ wraps to a huge number. Compare first.

> [!watch] Skipping the second pass
> The vote counter on `1 2 3` ends with the candidate 3, who has one vote of three. The method promises only: **if** there is a majority, it is this one. Count the votes of the candidate in a second pass.

> [!watch] Zero as input
> With `x = 0` the rule "one is even: halve it" gives 0 again, and the loop never ends. The proof assumed positive numbers, and here you leave its ground. Handle it before the loop: `gcd(0, y) = y`.

### Check yourself

**1. Run.** (12, 8).

<details class="answer">
<summary>Four steps</summary>

(6,4), (3,2), (3,1), (1,1) with `twos` = 2. The answer is 4.

</details>

**2. True or false.** Every preserved invariant is true in all reachable states.

<details class="answer">
<summary>Only with the start</summary>

False. It must also hold at the **start**. "All values are negative" may be kept by every move, but if it is false at the beginning, it says nothing about the reachable states.

</details>

**3. Measure.** A loop does `if (a > b) a -= b; else b -= a;` with positive values until equal.

<details class="answer">
<summary>Sum falls</summary>

The sum `a + b`. Each step takes away a positive amount, and the sum stays positive. A whole number cannot fall for ever, so the loop ends.

</details>

**4. Explain.** Why is $(1024, 1)$ ten steps?

<details class="answer">
<summary>Ten halvings</summary>

1024 is halved ten times until both are 1. Only the second rule ever applies.

</details>

**5. Predict.** Can the diagonal token return to (0,0) after an odd number of moves?

<details class="answer">
<summary>Each coordinate flips parity</summary>

No. Each move changes `x` by 1, so after an odd number of moves `x` is odd and not 0.

</details>

**6. Find the invariant.** A counter does `s += i; i += 1;` from $s = 0, i = 1$.

<details class="answer">
<summary>Triangular numbers</summary>

`s = i(i - 1) / 2` holds at the start, `0 = 0`, and each round adds `i` and raises `i` by one.

</details>

**7. What changes if** rule 3 did not halve?

<details class="answer">
<summary>Still right, slower once</summary>

The difference is even, so rule 2 halves it next. Correctness holds with one more step each time.

</details>

### Change one thing

Add a fifth rule: "if both are odd, replace the larger by their sum". The invariant still holds, since $\gcd(x+y, y) = \gcd(x, y)$. But $x+y$ can now grow, and the machine can run for ever. Safety survived and termination did not: two separate proofs.

The same ideas for whole protocols are in [[book:MCS:181|MCS ch.6, from p. 173]]. This ends the article. Return to [[MTH-04]] for the card that tells these eight tools apart.
