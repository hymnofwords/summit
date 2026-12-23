---
id: MTH-04.07
title: "Potential-function and exchange arguments"
level: L6
hard: true
prereqs: [MTH-04.06]
cues: ["does the process always stop", "how many moves in total", "potential function", "a quantity that only increases", "what order should the items be in", "swap two neighbours", "exchange argument", "custom comparator"]
---

> [!story] The crowded stepping stones
> A long row of stones holds $k$ counters, all on one stone. Whenever a stone holds two or more, one counter hops left and one hops right. Does the hopping ever stop? If it does, can you say **how many hops** there were, without simulating them?
>
> The order of hops is your choice, and there are many stones to choose from. A proof must not care.

[[ADH-08.01]] used a quantity that only moves one way to show a process ends. Here the quantity does more: it **counts** the steps exactly, or bounds them well enough to price an algorithm. The second half of this lesson turns to ordering problems, where the same idea compares two neighbours.

### The picture: a taxi meter with a ceiling

> [!picture] The meter only climbs
> A taxi meter goes up with every block. If each move adds **exactly** 2 to the meter, the number of moves is the final reading minus the first, divided by 2. You do not need to watch the journey.
>
> | In the taxi | In the process |
> |---|---|
> | the meter reading | the potential $\Phi$ |
> | one block | one move |
> | fixed charge per block | the change in $\Phi$ per move |
> | the final fare | $\Phi$ at the end |
> | the highest fare possible | a bound that forces stopping |

**Where the picture breaks.** A real meter has a fixed tariff. Many potentials jump by different amounts, and then they only give a **bound** on the number of moves.

> [!picture] Two neighbours in a queue
> Some people wait to be served and you may choose the order. Ask only whether two **neighbours** should swap. If a swap between them never helps, and the rule for "who goes first" is consistent, then sorting by that rule is best.
>
> | In the queue | In the proof |
> |---|---|
> | two neighbours trade places | the exchange |
> | everyone else is unaffected | the key property to check |
> | the queue with nobody wanting to swap | the sorted order |

**Where this picture breaks.** It needs the rest of the queue to be unaffected. If a swap changes what happens later, the argument must follow that change.

### The idea in plain words

For a process: find a number that every move pushes the same way, and see how far it can travel. For an ordering: work out when "A then B" beats "B then A", turn that into a sort key, and check that the key is consistent.

### A tiny example by hand

Five counters on stone 0. Positions run from -2 to 2.

> [!pause] Predict
> The sum of (position)² starts at 0. What does one hop from stone 0 make it?
>
> <details class="answer">
> <summary>Two counters now at distance 1</summary>
>
> $1 + 1 = 2$. It rose by 2.
>
> </details>

{{trace: MTH-04/07.trace.md}}

Every row adds exactly 2 to the last column.

![A line of stones with counters; one hop sends one counter left and one right, raising the sum of squared positions by two.](img/07.svg)

### The precise version

A hop takes two counters from stone $x$ and puts them on $x-1$ and $x+1$. Define

$$\Phi = \sum_{\text{counters}} x^2.$$

The change in one hop is $(x-1)^2 + (x+1)^2 - 2x^2 = 2$. It does not depend on $x$.

So the number of hops is $\Phi_{\text{end}} / 2$. From $k$ counters on stone 0, the program's final position has $\lfloor k/2 \rfloor$ counters on each side on consecutive stones, plus one at 0 when $k$ is odd. With $h = \lfloor k/2 \rfloor$ this gives $\Phi_{\text{end}} = 2(1^2 + \cdots + h^2)$, and

$$\text{hops} = \frac{h(h+1)(2h+1)}{6}.$$

{{code: MTH-04/chips.hpp region=fire}}

### Why it works

> [!why] Three facts, proved separately

**Two sums stay fixed.** A hop keeps the number of counters. It also keeps the sum of positions, since $(x-1) + (x+1) = 2x$. Both are invariants.

**No gap of two inside the crowd.** Take two neighbouring stones that have held a counter. They can never both be empty again. A hop from one of them puts a counter on the other, and nothing else removes a counter from either.

**It stops.** The crowd grows outwards one stone at a time, so every neighbouring pair inside it has held a counter. With $k$ counters and no two empty neighbours, the crowd spans at most about $2k$ stones. It also contains position 0, the unchanging centre. So $\Phi$ is bounded. It grows by 2 on each hop, so the hops are finite.

**The count.** Each hop adds exactly 2, so the number of hops is fixed by the final position. It does not depend on which ready stone you chose. The program and its brute force hop in different orders and agree.

The final shape itself is quoted here from running the program for every $k$ up to 60 and at 200, not proved. The **method** of counting is proved for any final shape.

> [!pause] Recap
> Which of the facts needs the potential to change by exactly 2, and which only needs it to increase?
>
> <details class="answer">
> <summary>Counting needs exactness</summary>
>
> Termination needs an increase and a ceiling. The formula needs the exact step.
>
> </details>

### Potentials you already met

| Process | Potential | Change per step |
|---|---|---|
| bubble sort | number of inversions | exactly -1 per swap |
| team flipping in [[MTH-04.02]] | crossing friendships | at least +1 |
| binary counter | number of 1 bits | cost paid ≤ 2 per increment on average |
| two pointers | left index + right travel | each only increases |

The binary counter is the amortised idea. A long carry is expensive, but it destroys many 1 bits that earlier cheap steps created.

### Example problem E1: the order of the cards

> You start with score $x$. Each card $i$ turns a score $s$ into $a_i s + b_i$, with $a_i, b_i \ge 1$. Use every card once. Maximise the final score, printed modulo $10^9+7$.

**First attempt.** Keep big multipliers for last. With $x = 0$ and cards $(3, 100)$ and $(2, 1)$, that rule plays $(2,1)$ first and ends on 103. The other order ends on 201. The multiplier alone does not decide.

**Exchange.** Take two neighbouring cards $f$ and $g$ and the score $s$ reaching them. Playing $f$ then $g$ gives $a_g(a_f s + b_f) + b_g$. The other order gives $a_f(a_g s + b_g) + b_f$. Both contain $a_f a_g s$, which cancels. So $f$ should go first when

$$a_g b_f + b_g > a_f b_g + b_f, \quad\text{that is}\quad b_f (a_g - 1) > b_g (a_f - 1).$$

In words: the comparison does not depend on the score $s$. Every later card is increasing, so a larger score here gives a larger score at the end.

**Consistency.** For cards with $a > 1$ the rule compares $b/(a-1)$, biggest first. Cards with $a = 1$ only add, and they beat every multiplying card, as if their ratio were infinite. A ratio order is transitive, so sorting works.

{{code: MTH-04/cards.hpp region=order}}

The sort compares exact integers, never the scores themselves. The scores have far too many digits, and only their remainder is printed.

### Why the exchange proves the whole order

Suppose a best order has neighbours that the rule would swap. Swapping them does not lower the score after them, and cards after them preserve "not lower". Repeat. The number of wrongly ordered pairs drops by one each swap, a potential. So it ends at the sorted order, which is therefore also best.

### Example problem E2: a tie-break that breaks

> Why does the statement demand $b \ge 1$?

The card $(1, 0)$ does nothing. Its comparison value against any card is $0 > 0$ both ways, so it ties with a multiplier and with an adder. But the adder strictly precedes the multiplier. "Equivalent" is then not transitive, which `std::sort` requires. The result may be wrong or the program may crash. Remove do-nothing cards first.

### When to suspect there is no order

Take items where "A should go before B" depends on what happened earlier. Then two neighbours cannot be judged alone, and no sort key exists. A quick test is to write both orders, as above, and check whether the earlier state cancels. If it does not cancel, try small cases by brute force and look for a cycle of preferences.

A sound habit for any custom comparator has three checks:

1. `earlier(a, a)` is false;
2. if `earlier(a, b)` then not `earlier(b, a)`;
3. ties are transitive, meaning that if $a$ ties $b$ and $b$ ties $c$, then $a$ ties $c$.

A triple loop over a few hundred random items tests all three in a moment. The identity card fails the third.

### What it costs

Sorting is $O(n \log n)$. Each comparison multiplies two numbers up to $10^9$, below $10^{18}$. The hop simulation costs about $k^3/24$ hops, so for large $k$ use the formula.

### Worked example: two halls without too many quarrels

Some pairs in a class cannot stand each other. Distribute the pupils over two halls so that everyone has at least half of their enemies in the **other** hall.

**Procedure.** Start in any way. As long as someone has more enemies in their own hall than in the other, move that person.

Does it ever end? A move can create new unhappy people, so "number of unhappy people" is not a good measure. Take as **potential** the number of hostile pairs within a hall. When a person moves who has $a$ enemies here and $b$ there, with $a > b$, the potential changes by $b - a \le -1$. It never falls below 0. So there are at most $m$ moves with $m$ hostile pairs.

At the end everyone is content. And there is a bonus: at least half of all hostile pairs are separated, since that holds for each person.

The search for the right potential is the whole art. Try quantities that change only through the moving element, and for which "allowed move" means precisely "gets smaller".

### Where the picture breaks

An exchange argument shows that no neighbouring swap helps. For that to be enough, the preference must be a consistent order. If $A$ before $B$, $B$ before $C$ and $C$ before $A$ all hold, sorting is meaningless and another method is needed, often a DP over subsets.

A potential must be bounded in the direction it moves. A number that increases for ever proves nothing.

### Mistakes and misconceptions

> [!watch] A potential that sometimes stands still
> If one kind of move leaves the number unchanged, the process may repeat just these moves for ever: a swap and the swap back, for instance. "It never falls" is not enough to prove an end. It must rise strictly with **every** move, or you need a second number for the still moves.

> [!watch] Forgetting the bound
> A counter that grows by 1 with each move proves nothing about an end, for it can grow for ever. You also need a ceiling: "the number of crossing edges is at most `m`". Growth plus ceiling gives an end after at most `m` moves.

> [!watch] A quantity that falls for ever
> 1, 1/2, 1/4, … gets smaller with each step and never reaches 0. From "it falls and is positive" the end does not follow. You need whole numbers, or a smallest step, for example "each move lowers it by at least 1".

> [!watch] Sorting by one field
> Ordering cards by rising $a$ gives 103 on the cards $(3,100)$ and $(2,1)$, where 201 is possible.

> [!watch] A comparator with `>=`
> For two equal cards both "A before B" and "B before A" are then true. `std::sort` relies on the opposite and may run past the end of the array. The program crashes only on inputs with many equal cards. Use `>`.

> [!watch] Cards that change nothing
> The card `(1, 0)` turns `x` into `x`. It compares as equal with **every** other card, although those differ among themselves. The order then has no consistent sense, and the sort may mix up the rest. Take such cards out before sorting; their place does not matter.

> [!watch] Comparing scores after the remainder
> Order A gives 10^9 + 8, order B gives 5. Modulo 10^9 + 7 A is 1, and B seems better. Remainders have no order. Compare two cards by the exact rule on their small numbers, and compute the final score with the remainder.

### Check yourself

**1. Compute.** How many hops from 4 counters?

<details class="answer">
<summary>h is 2</summary>

`2 · 3 · 5 / 6 = 5`, the number of hops for four counters in the article's formula. Check it with the small cases before you trust it for large ones.

</details>

**2. Explain.** Why is the sum of positions unchanged?

<details class="answer">
<summary>Opposite steps</summary>

One counter moves by +1 and one by -1, so the changes cancel.

</details>

**3. Predict.** Two add-only cards $(1,5)$ and $(1,9)$: does order matter?

<details class="answer">
<summary>Addition commutes</summary>

No. The comparison gives 0 both ways: additions can be done in any order.

</details>

**4. Order.** Cards $(2,1)$ and $(1,5)$, start 1.

<details class="answer">
<summary>Adders first</summary>

First add, then double: 1, 6, 13. The other order gives 3 and then 8.

</details>

**5. Find the potential.** A process replaces two numbers $a, b > 1$ by their gcd and lcm when neither divides the other.

<details class="answer">
<summary>Spread increases</summary>

The product stays. The sum strictly increases, since $\gcd + \text{lcm} > a + b$ in this case, and it is bounded by the product plus 1. So it stops.

</details>

**6. True or false.** A process with a finite number of states and no repeated state must stop.

<details class="answer">
<summary>Run out of states</summary>

True, and a strictly increasing potential guarantees no repeats.

</details>

**7. What changes if** cards may be skipped?

<details class="answer">
<summary>Every card helps here</summary>

With $a, b \ge 1$ a card never lowers the score, so you use them all.

</details>

### Change one thing

Let each card be $\max(s, c_i) + d_i$ instead. Write out both orders of two cards and see whether $s$ still cancels. When it does not, the best order may depend on the score, and you need a DP.

Exchange arguments for greedy scheduling are treated in [[book:KT:151|KT §4.2, from p. 125]] and in [[GRD-02.01]]. The next lesson puts invariants and potentials into one formal model, [[MTH-04.08]].
