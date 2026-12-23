---
id: CMB-05.01
title: "Burnside in depth and Pólya counting"
level: L6
hard: true
prereqs: [DS-09, CMB-04.02]
cues: ["count colourings up to symmetry", "necklaces with a fixed number of each colour", "cycle index", "Pólya counting", "rotations of a cube", "bracelets with exactly r gold beads"]
---

> [!story] Three gold beads
> A jeweller threads six beads on a ring. Exactly three are gold and three are plain. A bracelet can be turned on the wrist and flipped over. How many different designs can the shop sell?
>
> There are $\binom{6}{3} = 20$ strings. Dividing by 6 turns gives 3.33. Dividing by 12 moves gives 1.67. Neither is even a whole number.

[[CMB-04.02]] showed the repair for free colouring. Average, over all moves, the number of colourings each move leaves alone. Here the colours are not free, because exactly three beads must be gold. That one rule breaks the shortcut $k^{\text{loops}}$, and it is what this lesson repairs.

The same repair handles cubes, boards and any finite set of moves. You only need to know how each move shuffles the places.

### The picture: each loop votes with a shopping list

> [!picture] Every move still votes, but now it brings a receipt
> In [[CMB-04.02]] each symmetry voted by ticking the colourings it did not change. Now each symmetry hands in a receipt. The receipt lists how many of its unchanged colourings use 0, 1, 2, 3 gold beads and so on.
>
> | In the shop | In the counting |
> |---|---|
> | a place for a bead | a position in $0 \ldots n-1$ |
> | a turn or flip | a permutation $g$ of the positions |
> | beads that the move carries round in a ring | a loop (cycle) of $g$ |
> | a loop painted one colour | a factor $1 + x^{L}$ for a loop of length $L$ |
> | the receipt | the product of the factors |
> | averaging the receipts | the pattern inventory |

**Where the picture breaks.** A receipt is added up once per move, and averaging works only for moves that form a group. A random handful of turns does not form one, and the average can then be a fraction.

### The idea in plain words

A move leaves a colouring alone only when every loop of the move has one colour. So a loop of length $L$ is a lump: it takes $L$ gold beads or none. Write each lump as $(1 + x^{L})$, where $x$ marks a gold bead. Multiply the lumps. The coefficient of $x^r$ counts the unchanged colourings with exactly $r$ gold beads. Average that coefficient over all moves.

![A half turn of six beads joins opposite beads into three loops of length two.](img/01.svg)

### A tiny example by hand

> [!pause] Before the table: predict
> The flip through beads 1 and 4 has loop lengths 1, 2, 2 and 1. How many strings with three gold beads does it keep?
>
> <details class="answer">
> <summary>Fill the lumps</summary>
>
> Three gold means one single bead plus one pair. There are 2 choices of single and 2 choices of pair, so 4.
>
> </details>

The table below lists all twelve moves of the bracelet. It was printed by the program.

{{trace: CMB-05/01.trace.md}}

The ticks add to 36 over 12 moves, so there are 3 designs. You can list them as `111000`, `110100` and `101010`, read round the ring. Turns alone give 4, because a mirror pair then counts twice.

### The precise version

A **group** of moves is a set that contains "do nothing", and where doing one move after another is again in the set. For a move $g$, let the loop lengths be $L_1, L_2, \ldots$. The **cycle index** of the group $G$ records the loop lengths of every move:

$$Z_G(z_1, z_2, \ldots) = \frac{1}{|G|} \sum_{g \in G} \prod_{\text{loops of } g} z_{L}.$$

In words: for each move write one variable per loop, tagged by the loop's length, then average. Turning six beads and flipping them gives

$$Z = \tfrac{1}{12}\left(z_1^6 + 3 z_1^2 z_2^2 + 4 z_2^3 + 2 z_3^2 + 2 z_6\right).$$

**Pólya's theorem** says what to put in place of each variable. With colours of weight $x_1, x_2, \ldots$, set $z_L = x_1^L + x_2^L + \cdots$. The coefficient of each product of weights is the number of orbits with that colour recipe. An **orbit** is one family of colourings that the moves turn into each other.

Two special cases cover most problems.

- **All colours free.** Set every $z_L = k$. This is the $k^{\text{loops}}$ rule of [[CMB-04.02]].
- **Exact colour counts.** Set $z_L = 1 + x^L$ and read off the coefficient of $x^r$.

The steps are these.

1. Write each move as a list: position $i$ goes to position $g[i]$.
2. Grow the group from a few generating moves, if you were not given all of them.
3. Find the loop lengths of each move.
4. Multiply the factors and add the chosen coefficient.
5. Divide by the number of moves, using a modular inverse when working modulo a prime.

{{code: CMB-05/polya.hpp region=cycles}}

{{code: CMB-05/polya.hpp region=inventory}}

The inner loop runs downwards, so each loop of the move is used at most once. This is the same order as the 0/1 knapsack, and [[CMB-05.08]] explains why.

### Building the group from a few moves

A cube has 24 rotations. Listing them by hand is slow and error prone. You do not need to. Take two quarter turns, call them **spin** (about the vertical axis) and **roll** (about the left-right axis). Then repeat them in any order until no new arrangement appears.

{{code: CMB-05/polya.hpp region=group}}

This is a breadth-first search where each "town" is an arrangement and each "road" is one basic move. The program finds exactly 24 arrangements from spin and roll. For a necklace, the basic moves are one step of rotation and one flip.

Why does this give a group? Every arrangement reached is a chain of basic moves, so two chains placed one after another are again a chain. In a finite set, undoing a move is the same as repeating it enough times.

### Why it works

> [!why] Count ticks from the loop side
> A colouring survives a move exactly when it is constant on each loop. So the move's generating function factorises over its loops.

**What is being proved.** The coefficient of $x^r$ in the average equals the number of orbits with $r$ gold beads.

**Step 1: restrict.** A move never changes the number of gold beads. So the set $X_r$ of colourings with exactly $r$ gold beads is closed under the group. Burnside's lemma applies to $X_r$ alone.

**Step 2: count fixed points.** A colouring is fixed by $g$ exactly when each bead equals the bead it moves to. Following the arrows, all beads of one loop agree. Choosing gold or plain for each loop independently counts each fixed colouring once. The product of $(1+x^{L})$ sorts those choices by the number of gold beads, which is the sum of the chosen lengths.

**Step 3: average.** Burnside's lemma says orbits of $X_r$ equal the average of $|\mathrm{Fix}_r(g)|$. Averaging the coefficient of $x^r$ does exactly that.

**Why Burnside itself holds.** Count pairs (move, colouring) where the move keeps the colouring. Counted by moves, this is the sum of fixed points. Counted by colourings, each orbit $O$ contributes $|O|$ times the number of moves keeping one member, which is $|G|$. So the sum is $|G|$ times the number of orbits.

**Check on the example.** The orbit of `101010` is that string and `010101`. Six of the twelve moves keep each, so the orbit gives $2 \times 6 = 12$ ticks.

> [!pause] Recap
> Loops turn into factors. Factors multiply inside one move. Moves average. Which part of this changes if the beads may be one of three colours?
>
> <details class="answer">
> <summary>Only the factor</summary>
>
> A loop of length $L$ becomes $(1 + x^L + y^L)$. The averaging is unchanged.
>
> </details>

### Act it out with coins

> [!picture] A clock face and a handful of coins
> Draw six dots on paper like a clock face. Put a coin on each gold dot. Turn the paper under your eyes and see whether the coins cover the same dots as before.
>
> | On the table | In the lemma |
> |---|---|
> | turning or flipping the paper | applying a move $g$ |
> | the coins covering the same dots | a fixed colouring |
> | dots that chase each other round | one loop |
> | tally marks beside each move | the size of $\mathrm{Fix}(g)$ |
>
> **Where the picture breaks:** paper can only be turned and flipped. A cube or a graph has other moves, which you must write as lists of places.

Try the half turn. A coin on dot 0 forces a coin on dot 3, or the picture changes. So coins come in pairs, and three coins can never work. That is the 0 in the table for that move.

### What it costs

For a group of size $|G|$ on $n$ places, finding loops costs $O(n)$ per move. Multiplying factors for one colour count costs $O(n \cdot \text{loops})$, at most $O(n^2)$ per move. A rotation group of size $n$ therefore costs $O(n^3)$ by this direct route. With $n = 60$ that is about 216,000 steps.

For large $n$, group rotations by their gcd. All rotations with $\gcd(r,n) = d$ have $d$ loops of length $n/d$, and there are $\varphi(n/d)$ of them, where $\varphi$ counts coprime residues. Then you only visit the divisors of $n$.

The exact integers can grow fast. The identity move alone contributes $\binom{n}{r}$, about $1.2 \cdot 10^{17}$ for $n = 60$. That still fits in `long long`, but $n = 70$ does not.

### Example problem E1: painting a cube

> A workshop paints the six faces of wooden cubes with $k$ colours. Two cubes are the same product if one can be rotated into the other. How many products exist?

**First attempt.** Divide $k^6$ by 24. For $k = 2$ that is 2.67, so it cannot be right.

**Observation.** The faces are the places, and the 24 rotations are the group. The colour of each face is free, so each move contributes $k$ to the power of its number of loops.

Sort the rotations by the loop shape of the faces.

| Rotations | How many | Face loops | Fixed colourings |
|---|---:|---|---|
| do nothing | 1 | six of length 1 | $k^6$ |
| quarter turns about a face axis | 6 | 1, 1, 4 | $k^3$ |
| half turns about a face axis | 3 | 1, 1, 2, 2 | $k^4$ |
| half turns about an edge axis | 6 | 2, 2, 2 | $k^3$ |
| thirds about a corner axis | 8 | 3, 3 | $k^2$ |

So the answer is $(k^6 + 3k^4 + 12k^3 + 8k^2)/24$. For $k = 1, 2, 3$ it gives 1, 10 and 57. The program does not use the table: it grows the group and counts loops.

{{code: CMB-05/polya.hpp region=cube}}

The answer for $k = 2$ was also checked by a brute force that rotates direction vectors and keeps one representative per family.

### Worked example: a four-bead ring by gold count

With turns and flips on four beads, the program reports the inventory $1, 1, 2, 1, 1$ for $r = 0 \ldots 4$. Only $r = 2$ has two designs: the gold beads are neighbours or opposite. The sum is 6, the same as the free-colour count with $k = 2$. That is a good cross-check: the coefficients at $x = 1$ must add up to the free-colouring answer.

### When the colours must obey a rule

Pólya's substitution handles colour **counts** well. It does not handle a rule like "no two neighbours are gold". Then you count the fixed colourings of each move with your own DP, over one representative of each loop. The averaging step stays the same. For a rotation by $r$, a fixed string repeats with period $d = \gcd(r, n)$. So you run the DP on a ring of length $d$ and average over $r$.

That is the pattern to remember: **Burnside is the outer loop, and any counting method fills the inside.**

### Where the picture breaks

The receipt picture assumes that beads in a loop must be equal. That is true when a move only relocates beads. If a move also changes colours, for example "swap gold and plain", a loop may alternate. Its fixed points then depend on whether the length is even. Recompute $\mathrm{Fix}(g)$ from the definition in that case.

### Mistakes and misconceptions

> [!watch] Using loop count with a fixed quota
> Putting $(1+x)$ for every loop ignores its length. On four beads with two gold and turns only, it gives 1.75 instead of 2.

> [!watch] Forgetting that a loop takes all its beads
> A loop of length 3 adds 0 or 3 gold beads, never 1. The factor is $1 + x^3$.

> [!watch] Averaging over a few moves only
> For a cube in 2 colours you take "do nothing", one quarter turn and one roll. The average is `80/3`, not even a whole number. All 24 turns belong into the sum. Build new moves from the known ones until none is new.

> [!watch] Listing a move twice
> "Flip, then turn by one" is the same as another flip. If you list it separately, the group of a square has more than 8 moves, and the average is wrong. Store each move as an arrangement of the places, in a set.

> [!watch] Forgetting flips, or adding them unasked
> Three gold among six beads gives 4 designs with turns and 3 with turns and flips. Read whether the object can be turned over.

> [!watch] Dividing each term on its own
> For 3 beads and 2 colours the terms are 8, 2 and 2. In whole numbers `8/3 + 2/3 + 2/3 = 2`, but `12/3 = 4`. Add all of them first, then divide once.

> [!watch] Using ordinary division under a modulus
> Modulo a prime, multiply by the inverse of $|G|$. This needs $|G|$ not to be a multiple of the prime.

### Check yourself

**1. Compute.** How many necklaces of 3 beads use 2 colours under turns only?

<details class="answer">
<summary>Three moves, count loops</summary>

$(8 + 2 + 2)/3 = 4$.

</details>

**2. Predict.** Four beads, turns and flips. How many designs have exactly one gold bead?

<details class="answer">
<summary>Slide the single bead</summary>

One. Any position can be turned to any other.

</details>

**3. Find the bug.** A solution multiplies `poly` with the loop going upwards from `len` to `n`.

<details class="answer">
<summary>Which values are old</summary>

Upwards reads cells already updated, so one loop is used many times. That computes $1/(1 - x^L)$ instead of $1 + x^L$.

</details>

**4. Work it out.** What is the loop shape of a third turn about a cube's corner axis on the 8 corners?

<details class="answer">
<summary>Two corners stay put</summary>

The two corners on the axis are fixed. The other six form two loops of 3. So the shape is 1, 1, 3, 3.

</details>

**5. What changes if** the bracelet has 2 beads of each of three colours, out of 6?

<details class="answer">
<summary>Two markers</summary>

Use factors $1 + x^L + y^L$ and read the coefficient of $x^2 y^2$.

</details>

**6. Compute.** Turns only, six beads, two gold. How many designs?

<details class="answer">
<summary>Which moves fix anything</summary>

Do nothing fixes 15 and the half turn fixes 3. The other turns fix 0. So $18/6 = 3$.

</details>

**7. Explain it back.** Why may Burnside be applied to the colourings with $r$ gold beads alone?

<details class="answer">
<summary>Closed sets</summary>

Moves never change how many beads are gold. So they map that set to itself.

</details>

**Change one thing.** Use two gold beads instead of three. Predict both counts for turns only and for turns with flips. Both are 3, because every two-gold necklace on six beads already looks like its mirror.

### Book shelf for this lesson

[[book:CPH:224|CPH, "Burnside's lemma" (p. 214)]] and [[book:GCP:181|GCP §11.2.4 (p. 170)]] state the lemma and count necklaces. [[book:GFO:97|GFO §3.14 (p. 92)]] counts unlabelled hands of cards with generating functions, a cousin of this inventory. Boards under rotation are in [[CMB-04.04]].
