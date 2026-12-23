---
id: ADH-06.02
title: "Deciding whether an answer exists first (parity, counting)"
level: L4
hard: false
prereqs: [ADH-06.01]
cues: ["deciding whether an answer exists first (parity, counting)"]
---

> [!story]
> A workshop floor is a grid of R rows and C columns. Two squares are taken by pillars. You have long mats that each cover two neighbouring squares. Can the mats cover every other square exactly once? If yes, show where each mat goes.
>
> You could try placing mats one at a time and backing up when stuck. On a 100 × 100 floor the number of ways to try is astronomically large. And if the answer is no, the search only learns that after visiting all of them.

The quickest way to say no is to find a number that every attempt must respect and the request violates. The quickest way to say yes is to build the thing. A good constructive solution does both, and in that order.

### The picture

> [!picture] Partners at a dance class
> A teacher pairs students who stand next to each other, one from the red team and one from the blue team. If the room has five red and three blue students, you do not need to try arrangements. Two red students will be left over, whatever anyone does.
>
> | In the dance class | On the floor |
> |---|---|
> | a student | a free square |
> | team colour | the chessboard colour of the square |
> | a dancing pair | a mat |
> | equal team sizes needed | equal numbers of light and dark squares |
>
> **Where the picture breaks:** equal team sizes do not promise that neighbours can pair up. The room's shape may strand a student. Colour counting can only rule things out. A yes still needs a construction.

![A four by four board numbered along a closed tour with two holes at steps fourteen and seven.](img/02.svg)

### The idea in plain words

Colour the floor like a chessboard. Every mat covers one light and one dark square. So the free squares must split evenly. When a floor has an even number of squares and the two pillars have different colours, that condition is also enough, and a route that walks the whole floor in a loop shows how to place the mats.

The first sentence is a **necessary** condition: without it the answer is certainly no. The second half proves it **sufficient**: with it the answer is certainly yes. You need both.

### The two counting checks

Before drawing anything, compare numbers.

1. There are R · C − 2 free squares. Mats cover two each, so R · C must be even.
2. A board with an even number of squares has as many light as dark. Removing two pillars of the same colour leaves one colour two ahead. So the pillars must have different colours.

Square (r, c), counted from zero, is light when r + c is even. Check the second rule on two neighbours: they differ by one in r or in c, so their colours differ.

> [!pause] A 3 × 3 floor has one pillar in the corner and one in the middle. Possible?
>
> <details class="answer">
> <summary>Count squares first</summary>
>
> No. Seven squares are free, an odd number.
>
> </details>

### A tiny example by hand

Take a 4 × 4 floor with pillars at row 1 column 1 and row 3 column 2. The first is light and the second is dark, so counting allows it.

Now draw a route that visits every square once and returns to the start. Go right along the top row from column 2 to column 4. Drop a row and come back to column 2. Drop and go right, drop and go left. Then climb the first column to the top. Number the squares in the order you visit them.

{{trace: ADH-06/02.trace.md}}

The pillars sit at two steps of the route. Removing them cuts the loop into two stretches. Before reading on, ask how long each stretch is. Is it even?

It is, and it had to be. Colours alternate along the route. A stretch that starts just after a light pillar begins dark. It ends just before the dark pillar, so it ends light. A run that starts dark and ends light has an even length. Pair its squares in order: first with second, third with fourth.

### The precise method

1. If R · C is odd, or the pillars have the same colour, answer no. This also covers two pillars on one square.
2. If R is odd, turn the floor sideways so the even side is the number of rows.
3. Build the loop: snake through columns 2 to C across all rows, then climb column 1.
4. Start just after the first pillar. Walk the loop, skipping the second pillar, and join squares two at a time.

The statement must say that both sides are at least 2. On a floor with one row there is no loop.

### Why it works

> [!why] The loop turns a two-dimensional puzzle into a line
> Neighbours along the loop are neighbours on the floor. Pairing along a line is something you cannot get wrong.

The loop is closed because the number of rows is even: the snake ends on the left side of the columns it covers, at the bottom row, next to column 1. Going right on the first, third and every odd row, and left on the even rows, needs an even count to finish at the left.

Removing two squares from a loop leaves two paths, or one path if the pillars are next to each other on the loop. Each has an even number of squares, by the colour argument above. An empty path is even too. A path of even length splits into consecutive pairs, and consecutive squares touch. So every free square gets exactly one mat.

The proof of **no** and the proof of **yes** use the same colouring, from opposite sides. That is a common sign you have found the right invariant.

### What it costs

The loop has R · C squares and you walk it once. Time and memory are O(R · C). For a 1000 × 1000 floor this is a million squares, and about half a million mats. Printing the mats is the slowest part, so use fast output.

### The code

{{code: ADH-06/02.teach.cpp region=solve}}

{{code: ADH-06/02.teach.cpp region=main}}

The walk starts at `start + 1` and holds one square until it has a partner. Skipping the second pillar is the single special case. The compact version pairs positions arithmetically inside each arc.

{{code: ADH-06/02.contest.cpp region=solve}}

Both are checked by a program that confirms every mat joins neighbours and every free square is used once. A backtracking search on small boards agrees about which inputs are impossible.

### Example problem E1: a network where everyone has the same number of friends

You must connect n people so that each has exactly d friends. When is it possible?

Count before you build. Each friendship contributes one to two people, so the total of all friend counts is even. That total is n · d, so n · d must be even. Each person can befriend at most n − 1 others, so d < n.

Those two conditions turn out to be enough. Seat the people round a table.

- If d is even, befriend the d/2 nearest on each side.
- If d is odd, then n must be even. Befriend the (d − 1)/2 nearest on each side and also the person directly opposite.

For n = 8 and d = 3, each person gets their two neighbours and the one opposite. For n = 7 and d = 3 the total would be 21, so no network exists. For n = 7 and d = 4, the two nearest on each side give 14 friendships. An exhaustive search over all networks with up to seven people confirms the rule.

Notice the shape of the answer: a short test, then a picture that always works. Judges love this pair, and you should look for it whenever the statement asks "print any, or say impossible".

### Example problem E2: what counting can and cannot do

Cut two opposite corners from an 8 × 8 board. Both removed corners have the same colour, so 30 squares of one colour face 32 of the other. No arrangement of dominoes exists, and you can say so without any search.

Now cut a light and a dark square that are far apart. The counts agree, and our loop builds a tiling. But for other shapes, such as a floor with many pillars, equal colour counts are not enough. A square that is walled in by four pillars can never be covered, whatever the counts say. The invariant has no opinion about geometry. When it says yes, you still need an argument.

### Where the picture breaks

The colour count works because each mat takes exactly one of each colour. Change the piece to a straight mat of three squares and two colours no longer suffice. You would need three colours, painted along diagonals, and a new argument. Always derive the colouring from what one move changes.

### Finding the thing that cannot change

The hard part of an impossibility proof is noticing what to count. Look at one move and write down how it changes each candidate quantity.

Suppose a panel has lamps in a row, and one move flips any **two** of them. Start with all lamps off and ask to reach exactly three lit lamps. The number of lit lamps changes by −2, 0 or +2 on a move, so it stays even. Three is odd, and the request is impossible, however many moves you use.

Now ask for exactly four lit lamps among six. Parity allows it, and two moves build it: flip lamps 1 and 2, then flip lamps 3 and 4. So here the parity test is both necessary and sufficient, provided the target count is at most the number of lamps.

Common things to count are the number of items of one colour, a sum modulo a small number, the number of pairs out of order, and the number of odd-degree vertices. Try them in that order. If a move changes a quantity by a varying amount, abandon it and try another.

> [!pause] A move turns three lamps at once. Is the parity of lit lamps still fixed?
>
> <details class="answer">
> <summary>Check one move</summary>
>
> No. Flipping three lamps changes the count by an odd number, so parity flips every move. It now tells you the parity of the number of moves instead.
>
> </details>

That answer is worth keeping. An invariant can fail, and still give you information about how many moves must be used.

### Mistakes and misconceptions

> [!watch] Taking equal colours for a proof
> There are 8 white and 8 black squares, but one corner is walled in by pillars. No domino covers it. Equal numbers are necessary, not sufficient. Say "possible" only when you have a construction for all remaining cases.

> [!watch] Checking only the size
> A 4 × 4 floor with two light pillars has 14 free squares, an even number, and still cannot be tiled.

> [!watch] Forgetting the odd side
> With R = 3 and C = 4 the snake across rows does not close. Turn the floor so the even side is the rows.

> [!watch] Treating a floor of one row like the others
> In larger floors you can walk in a ring through all squares. A single row has no ring. With pillars at 2 and 5 of 6 squares, two stretches have the length 1. Test here that every stretch has an even length.

> [!watch] Skipping the test for equal pillars
> Two pillars on one square have the same colour, so the colour test already rejects them. A separate special case is not needed, but forgetting to think about it is risky.

> [!watch] Building before testing
> Two pillars stand on squares of the same colour. You walk along the ring and lay dominoes, and at the end one square is left without a partner. That costs time and prints half an answer. Compare the colours first.

> [!watch] Taking the colour count as proof on any floor
> On a 4 × 4 floor put pillars at (1,2), (2,1), (3,3) and (4,4). Two dark and two light squares are gone, so the count allows it. But the corner (1,1) has lost both neighbours, and no mat can cover it. The count is a proof only for the floors for which you have the loop.

### Check yourself

**1. Which two numbers do you test first?**

<details class="answer">
<summary>Size and colour</summary>

Whether `R · C` is even, and whether the two pillars stand on different colours. A domino covers one square of each colour, so 62 squares must split 31 to 31 on a full board of 64.

</details>

**2. Why does each stretch of the loop have even length?**

<details class="answer">
<summary>Colours alternate</summary>

It begins and ends with different colours, and the colours alternate. So it has as many light as dark squares.

</details>

**3. Can 9 people each have 3 friends?**

<details class="answer">
<summary>Total the counts</summary>

No. The total is 27, which is odd.

</details>

**4. On a 1 × 8 floor with pillars at columns 3 and 6, is it possible?**

<details class="answer">
<summary>Look at each stretch</summary>

The stretches have lengths 2, 2 and 2, so yes.

</details>

**5. Why is "no" from counting trustworthy, while "yes" from counting is not?**

<details class="answer">
<summary>Necessary versus sufficient</summary>

A violated invariant rules out every attempt. A satisfied one only removes one obstacle.

</details>

**6. What does the colour argument become for three-square mats?**

<details class="answer">
<summary>One of each colour per mat</summary>

Three colours along diagonals, each needing the same count.

</details>

### Change one thing

Remove only one pillar from a floor with an odd number of squares. Which squares may it be? On an R × C floor with both sides odd, the light squares outnumber the dark by one, so the pillar must be light. A tiling exists for every light pillar, which you can prove by splitting the floor into rectangles with an even side.

The next section turns from "does it exist" to "which choice is best": [[ADH-06.03]].
