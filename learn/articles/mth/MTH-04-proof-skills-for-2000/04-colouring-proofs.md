---
id: MTH-04.04
title: "Colouring proofs"
level: L6
hard: true
prereqs: [MTH-04.03]
cues: ["can the board be tiled", "cover exactly with bricks", "colour the cells", "each piece covers one of each colour", "count colour classes", "impossible tiling", "de Bruijn brick theorem"]
---

> [!story] The floor and the long tiles
> A floor is 10 by 10 squares. The tiles are 1 by 4 strips. The area is 100, which divides by 4. A fitter keeps trying and keeps failing by a few squares. Is the fitter unlucky, or is it impossible?
>
> Backtracking answers it for one floor, after a long search. A colouring answers it for every floor of this kind, in three lines.

[[ADH-06.02]] used the two colours of a chessboard with dominoes, and [[ADH-08.07]] used striped wallpaper for three-cell planks. Here you choose the colouring yourself, for any piece, and learn when the condition it gives is also **enough**.

### The picture: paint that each tile must collect

> [!picture] Stripes chosen to suit the tile
> Paint the floor in $k$ colours in diagonal stripes. A straight $1 \times k$ tile, lying either way, crosses one square of **each** colour. If all tiles collect the colours equally, the floor must hold equal amounts of each colour.
>
> | On the floor | In the proof |
> |---|---|
> | the colour of a square | a value of $(i + j) \bmod k$ |
> | one tile | $k$ squares of $k$ different colours |
> | all tiles together | equal counts of every colour |
> | the floor's own counts | what you compare against |

**Where the picture breaks.** The paint can only say **no**. Equal counts do not show that a tiling exists.

> [!picture] Weights on a tray
> A second picture: give each square a weight in place of a colour. If every possible tile position weighs a multiple of some number, then every tiled region does too. Colours are the special case where weights are $1, \omega, \omega^2, \ldots$ around a clock.
>
> | On the tray | In the proof |
> |---|---|
> | the weight of a square | a number chosen by you |
> | every tile weighs 0 | the key property to check |
> | the tray weighs something else | no tiling |

**Where this picture breaks.** Weights can be chosen to fail for one tile position. Check **every** orientation and place.

### The idea in plain words

Find a labelling under which every piece covers the same mix of labels. Count the labels on the whole board. If the board's mix is not a multiple of the piece's mix, no arrangement works.

### A tiny example by hand

Count the four colours $(i + j) \bmod 4$ on small floors.

> [!pause] Predict
> A 4 by 6 floor has 24 squares. Are the four colour counts equal?
>
> <details class="answer">
> <summary>One side divides by 4</summary>
>
> Yes. Each column of four squares holds each colour once, so every count is 6.
>
> </details>

{{trace: MTH-04/04.trace.md}}

On the 10 by 10 floor the counts are 25, 26, 25 and 24. A tile takes one of each, so 25 tiles would need 25 of each. The fitter was right to give up.

![A ten by ten floor in four diagonal stripe colours, with one horizontal and one vertical strip each covering all four colours.](img/04.svg)

### The precise version

**Claim 1.** An $m \times n$ floor can be covered by $1 \times k$ strips exactly when $k$ divides $m$ or $n$.

**Claim 2 (bricks).** It can be covered by $a \times b$ bricks, turned either way, exactly when all of these hold:

1. $a$ divides $m$ or $n$,
2. $b$ divides $m$ or $n$,
3. each of $m$ and $n$ can be written as $ax + by$ with $x, y \ge 0$.

The third condition says each side of the floor can be filled by a row of brick edges. This is a known theorem, usually linked to de Bruijn and Klarner.

{{code: MTH-04/bricks.hpp region=rule}}

The code tries each $x$ up to $b$. Beyond that, $x$ can be lowered by $b$ and $y$ raised by $a$, giving the same total, so no new cases appear.

### Why it works

> [!why] One colouring per side length
> Colour with $a$ colours to force $a$ into a side. Colour with $b$ colours to force $b$. The edges of the floor force the sums.

**Why $k$ must divide a side.** Let $m = pk + r$ and $n = qk + s$ with $0 < r, s < k$. Colour with $(i + j) \bmod k$. The parts of size $pk \times n$ and $(m - pk) \times qk$ hold equal numbers of every colour, because they are made of full runs of $k$. What remains is an $r \times s$ corner. Suppose $r \le s$. Colour $s - 1$ appears once in each of its $r$ rows, so $r$ times. Colour $s \bmod k$ appears one time fewer. So the counts differ, and no tiling exists.

**Why the brick rule needs both.** An $a \times b$ brick splits into straight strips of length $a$. So a floor tiled by bricks is tiled by $1 \times a$ strips, and Claim 1 gives condition 1. The same with $b$ gives condition 2. Along the top edge, the bricks touching it have widths $a$ or $b$ adding to $n$. That is condition 3.

**Why they are enough.** This half is a construction, in two cases. First, $a$ divides one side and $b$ divides the **other**. Lay every brick the same way, with its $a$ edge along the first side. Done.

Second, both divide the same side, say $n$, and neither case above applies. Condition 3 gives $m = ax + by$. Cut the floor into $x$ layers of height $a$ and $y$ layers of height $b$. In an $a$ layer the bricks are $b$ wide, and $b$ divides $n$. In a $b$ layer they are turned, $a$ wide, and $a$ divides $n$. Every layer fills exactly.

**Check.** 5 by 6 with 2 by 3 bricks: 2 divides 6, 3 divides 6, $5 = 2 + 3$ and $6 = 3 + 3$. It can be done. 1 by 6: the side 1 is not a sum of 2s and 3s.

> [!pause] Recap
> Colouring gave two divisibility conditions. Where did the third come from?
>
> <details class="answer">
> <summary>From the edge of the floor</summary>
>
> It is not a colouring argument at all. Necessary conditions often come from two different sources.
>
> </details>

### Example problem E1: a missing corner

> An 8 by 8 board loses two opposite corners. Can 31 dominoes cover the rest?

Opposite corners have the same chessboard colour. The board keeps 32 of one colour and 30 of the other. Each domino takes one of each, so 31 of them need 31 and 31. Impossible.

### Example problem E2: the knight's round

> Can a knight visit every square of a 5 by 5 board once and return to the start?

A knight always changes colour. A closed tour alternates colours, so it has as many dark as light squares. A 5 by 5 board has 13 and 12. No closed tour exists. An **open** tour is not ruled out by this count, and one does exist if it starts on the larger colour.

### Choosing the colouring

| Piece or move | Colouring to try |
|---|---|
| domino, knight, any step to a neighbour | chessboard |
| straight $1 \times k$ | $(i + j) \bmod k$ |
| L- or T-shaped four cells | stripes by column, or chessboard |
| pieces that must not touch corners | colour by $(i \bmod 2, j \bmod 2)$ |
| nothing works | weights: solve "every placement weighs 0" as in [[MTH-04.01]] |

Take the T-shape of four cells. On a chessboard it covers 3 of one colour and 1 of the other, never 2 and 2. So a board with equal colours needs an **even** number of T-pieces. A 10 by 10 board would need 25, which is odd.

### Worked example: weights when colours feel clumsy

> A floor is 5 by 5. Twelve dominoes and one single square cover it. Where can the single square be?

Give each square the weight $+1$ if $i + j$ is even and $-1$ if odd. A domino weighs $1 - 1 = 0$ wherever it lies. The whole floor weighs $13 - 12 = 1$. So the single square weighs $+1$: it sits on an even square.

The same idea counts colour classes by program. It is worth running before you guess a rule, because it shows which colourings are silent.

{{code: MTH-04/paint.hpp region=paint}}

`paint_counts(10, 10, 4)` returns 25, 26, 25 and 24. With $k = 2$ the same floor gives 50 and 50, which says nothing. The chessboard is the wrong colouring for a strip of four.

Weights also prove what colours cannot. Give square $(i, j)$ the weight $\omega^{i+j}$, where $\omega$ is a root of $1 + \omega + \cdots + \omega^{k-1} = 0$. Every strip weighs zero. That single complex equation is the $k$ colour counts being equal, written in one line.

### What it costs

The rule runs in $O(b)$ time. Backtracking over an 8 by 8 floor visits many partial floors and grows exponentially with area. The difference is why you look for a proof before you write a search: it also handles $m, n$ up to $10^9$.

### Worked example: pieces of unequal colour

Can a 10 by 10 floor be covered with 25 T-shaped pieces of four squares? The areas fit. Chessboard colours do not decide at once, because a T covers either 3 dark squares and 1 light one, or the other way round.

So count. If $a$ pieces have 3 dark squares, then the number of dark squares is $3a + (25 - a) = 25 + 2a$. That is odd. But the floor has 50 dark squares. Impossible.

On a 4 by 4 floor there are 4 pieces, and $3a + (4 - a) = 4 + 2a = 8$ has the solution $a = 2$. The test allows it, and a tiling exists: four Ts arranged like a windmill.

The lesson: a colouring does not have to give **the same** count for every piece. It is enough that the possible counts share a remainder. Write down the count of each position of the piece, and look for what they have in common. Here it was "always odd", and an odd number of odd numbers is odd.

### Where the picture breaks

Colour counting is one-way for most pieces. A region can have balanced colours and still be untileable, for instance when the region is split into two parts that each are unbalanced. For general regions of dominoes, the exact test is a matching, and that is a flow problem, not a colouring.

### Mistakes and misconceptions

> [!watch] Looking at the area only
> A 6 by 6 floor has 36 squares, and 36 is divisible by 4. Still nine strips of 1 by 4 do not cover it. Colour by `(i + j) mod 4`: the colours occur 9, 10, 9 and 8 times, but nine strips need 9 of each. The area is only the first test.

> [!watch] Testing divisibility only
> A 1 by 6 floor and one brick of 2 by 3: the area is 6, 2 divides 6, and 3 divides 6. But the brick is too wide for the floor. Each side must also be a **sum** of brick sides, and 1 is not made of 2s and 3s.

> [!watch] Forgetting that bricks may be turned
> For strips of length 4 on a 3 by 8 floor you test `3 % 4` and say no. Turned round, the strips lie along the 8 and fit. The condition is: 4 divides one side **or** the other.

> [!watch] Checking only one direction of the piece
> Colour by column, `j mod 4`. A horizontal strip covers every colour once. A vertical one covers the same colour four times, and your count proves nothing. Test the colouring for both directions. `(i + j) mod 4` works for both.

> [!watch] Reading "balanced" as "coverable"
> Equal colour counts are necessary, not more. Take two squares away so that a corner loses both neighbours, and two others so that the counts are equal again. The corner still cannot be covered. Write down which direction you have shown, and build an example for the other.

> [!watch] Using 32-bit products
> $m \cdot n$ with sides of $10^9$ reaches $10^{18}$. The rule above never multiplies the two sides.

> [!watch] Concluding YES from one colouring
> With the chessboard colouring a 6 by 6 board has 18 squares of each colour, and every 1 by 4 strip covers two of each. Everything agrees, but a tiling is impossible. A colouring with four colours shows it. Try several before you believe in YES.

### Check yourself

**1. Decide.** 7 by 7 with 1 by 7 strips?

<details class="answer">
<summary>A side divides</summary>

Yes: seven strips, one in each row.

</details>

**2. Decide.** 10 by 10 with 2 by 5 bricks?

<details class="answer">
<summary>Stack layers</summary>

Yes. $10 = 5 + 5$ each way: 5 rows of two bricks placed along the 5 direction.

</details>

**3. Count.** How many colours would you use for 1 by 3 planks?

<details class="answer">
<summary>Match the length</summary>

Three, by `(i + j) mod 3`. Each plank of length 3, across or down, then covers every colour exactly once. So all three colours must occur equally often.

</details>

**4. Explain.** Why does a knight change colour?

<details class="answer">
<summary>Add the two offsets</summary>

It moves 2 and 1, so $i + j$ changes by an odd amount.

</details>

**5. True or false.** Balanced colours prove a domino tiling.

<details class="answer">
<summary>Think of separate parts</summary>

False. Two separate regions, each unbalanced in opposite ways, balance overall.

</details>

**6. Predict.** `can_tile(6, 6, 2, 3)`?

<details class="answer">
<summary>All three conditions</summary>

YES: 2 and 3 divide 6, and $6 = 2+2+2$.

</details>

**7. Find the bug.** A solution tests `m % k == 0 && n % k == 0` for strips.

<details class="answer">
<summary>One side is enough</summary>

It should be "or". A 4 by 6 board can be filled with strips of 4 put upright, although 6 is not divisible by 4. One fitting side is enough.

</details>

### Change one thing

Allow one square to stay empty in the 10 by 10 floor's cousin, a 9 by 9 floor with 1 by 4 strips: $81 = 20 \cdot 4 + 1$. The colour counts now say **which** square may be the empty one: it must carry the colour that has one extra. That rejects most squares and leaves candidates to test by construction.

The broader colouring problems are in [[book:ENG:39|ENG ch.2, from p. 25]]. To build the objects that colouring cannot rule out, continue to [[MTH-04.05]].
