---
id: REF-09.002
title: "Zeitz: strategies, tactics and tools"
level: L2
book: ZTZ
pages: [28, 158]
---

Paul Zeitz (*The Art and Craft of Problem Solving*) distinguishes three levels. The lessons: [[ADH-06]] and [[MTH-04]].

- **Strategy:** a general plan, also psychological. "Get your hands dirty."
- **Tactic:** a method that fits many problems. "Look for an invariant."
- **Tool:** a narrow, sharp trick. "Telescoping."

He also distinguishes an **exercise** (you know at once how to begin) from a **problem** (you do not).

### Strategies for getting in

| Strategy | Question |
|---|---|
| read calmly | What is given, what is asked? Which words are strange? |
| get your hands dirty | Can I calculate a few cases? |
| **penultimate step** | What would I need so that the last step is easy? |
| wishful thinking | What would be nice if it were true? Solve this easier version. |
| make it easier | Remove a condition, take small numbers. |
| draw, colour, recast | Is it really a graph, a counting problem, a game? |
| change your point of view | What does the ant see, the bird, the last guest? |
| perseverance | Have I thought long enough? Then a break. |

### Strategies for the reasoning

Direct; by contradiction; by contraposition; by induction (also strong, or with a strengthened claim); without loss of generality.

### The four great tactics

| Tactic | Idea | Example |
|---|---|---|
| **symmetry** | Do equal things; reflect; pair | Gauss: `1 + 100, 2 + 99, …`; copying moves in a game |
| **extreme principle** | Look at the largest, smallest, first | The shortest crossing connection |
| **pigeonhole** | More objects than places | Two prefix sums with the same remainder |
| **invariants** | What stays the same, or only falls? | Colouring, parity, potential |

### Tactics from single fields

- *Combinatorics:* partition or encode; count twice; complement; inclusion and exclusion; recurrence.
- *Number theory:* factorise; look modulo a small number; compare sizes; descent.
- *Algebra:* factor, add and subtract the same, substitute, symmetric sums, telescoping.
- *Geometry:* draw helping lines, similar triangles, areas, movements.
- *Calculus:* derivative as a rate, integral as a sum.

### Worked example: the extreme principle

"`n` red and `n` blue points, no three on a line. Can they be joined in red–blue pairs so that no two segments cross?"

*Wishful thinking:* Suppose the segments cross. Then exchanging the partners uncrosses them, and the total length falls (triangle inequality). *Extreme principle:* So take the matching with the **smallest total length**. It exists, since there are only finitely many. If two segments crossed there, exchanging would give an even smaller one: contradiction ✓.

The proof is also an algorithm: exchange as long as something crosses. It ends, since the length always falls and there are only finitely many matchings.

### Worked example: penultimate step

"Show that among 10 different numbers from 1 to 100, there are two disjoint groups with the same sum." The penultimate step would be: two **different** groups with the same sum (remove what they share). That smells of pigeonholes: `2^10 − 1 = 1023` non-empty groups, sums at most `100 + 99 + … + 91 = 955`. More groups than sums ✓.

> [!watch] Tactics without strategy
> Whoever only tries tools at random will be slow with real problems. Begin with small cases; the tool shows itself.
