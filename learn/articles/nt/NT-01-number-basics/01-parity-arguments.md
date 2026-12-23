---
id: NT-01.01
title: "Parity arguments"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["parity", "even or odd", "invariant", "can never happen", "impossible", "flip two at a time", "swap changes parity", "inversions parity", "colouring argument", "chessboard colouring", "knight moves colour", "handshake lemma", "odd degree", "count even and odd", "negative remainder", "pairs with even sum"]
---

### A puzzle that needs no search

Six coins lie in a row, all tails up. A move lets you pick any two different coins and turn both over. You may make as many moves as you like. Can you reach a row with exactly one head?

You could try. There are 15 pairs to pick from, and each move leads to a new row. A program could search all 64 rows in a blink. But there is an answer that takes five seconds and works for 6 coins, 600 coins or 6 million coins: **no**.

Look at the number of heads. It starts at 0. A move turns two coins over. If both were tails, heads go up by 2. If both were heads, they go down by 2. If one of each, one head appears and another vanishes, so the count does not change. In every case the number of heads changes by 2, 0 or −2. **Even stays even.** The target has 1 head, which is odd. The target can never be reached.

That argument is a **parity argument**. It does not follow the moves. It watches one small fact, odd or even, and shows that no move can change it. This section teaches how to find such a fact, how to prove it holds, and what it can and cannot tell you.

> [!picture]
> **Everyday picture: a panel of switches that only moves in pairs.** Imagine a control panel with a row of switches. The mechanism is built so that a lever always flips two switches together. A small counter in the corner shows how many switches are up. Every use of the lever changes the counter by two, or by nothing. If the counter started at an even number, it shows an even number forever, whatever you do with the lever.
>
> | At the panel | In the program or problem |
> |---|---|
> | the row of switches | the state of the problem |
> | the lever | one allowed move |
> | the counter in the corner | the quantity you watch (the invariant) |
> | the counter moves by 0 or 2 | each move preserves parity |
> | the target setting shows an odd count | the target has the wrong parity |
> | "the lever cannot do that" | the target is unreachable |

![Four rows of six coins. The first row is all tails with 0 heads. The second row has two heads, after flipping coins 2 and 5. The third row has two heads, after flipping coins 1 and 2. The fourth row has one head and is drawn dashed and marked as never reachable. A note says two flips change the number of heads by 2, 0 or minus 2.](img/switches.svg)

### The idea in plain words

An integer is **even** if it splits into two equal whole parts, and **odd** if one is left over. Two facts about this are used everywhere.

- Adding two numbers: even + even = even, odd + odd = even, even + odd = odd. The sum is odd only when exactly one of the two is odd.
- Multiplying: the product is odd only when both are odd. A single even factor makes the product even.

From these, you can read the parity of a long sum by counting. The sum of a list is odd exactly when the list holds an **odd number of odd numbers**. Even numbers never matter.

An **invariant** is a quantity that every move leaves unchanged. A **parity invariant** is weaker and easier to find: a quantity whose odd-or-even status every move leaves unchanged. The quantity itself may change a lot.

The recipe has three steps:

1. Choose a quantity that can be computed for any state. It must be something you can count, sum or measure.
2. Check every kind of move. Show that each changes the quantity by an even amount.
3. Compare the start and the target. If their parities differ, the target is unreachable.

Step 3 can only say **no**. When the parities match, the argument is silent. The target may be reachable, or may be blocked for another reason. To say **yes**, you need a construction: a list of moves that works, or a search that finds one. Parity is a fast way to rule things out.

### The precise version

First, parity in code. For a whole number `x`, the question "is it odd?" is `x % 2 != 0`:

{{code: NT-01/parity.cpp region=parity-of}}

The test is `!= 0`, never `== 1`. In C++ the remainder takes the sign of the left operand, so `-7 % 2` is `-1`. The test `x % 2 == 1` would call −7 even. The same trap is covered in [[MTH-01.02]] and [[MTH-01.03]].

Counting by parity is a common use. The number of pairs of positions `i < j` whose sum is even is the number of pairs that are both even plus the number that are both odd:

{{code: NT-01/snippets.cpp region=even-sum-pairs}}

With `e` evens and `o` odds, the answer is `e(e−1)/2 + o(o−1)/2`. There is no need to look at pairs one by one. The counts are stored in `long long`, because with 10⁵ numbers there are about 5 · 10⁹ pairs, more than an `int` holds ([[LNG-04.03]]).

To test a parity argument, a small program can explore the moves and compare. For the coin puzzle, a row of `n` coins is a bit mask, and one move flips two bits:

{{code: NT-01/parity.cpp region=flip-states}}

The search starts from one mask and keeps every mask it can reach. The trace below runs it for 2 to 8 coins, starting from all tails:

{{trace: NT-01/parity.trace.md}}

The first table is the coin search. With 8 coins there are 256 rows, and the search reaches exactly 128 of them: all rows with an even number of heads. The argument said "never an odd count". The program shows the other half of the truth, too: every even row **is** reachable. That is the construction the argument alone does not give.

### Example 1 · Coins two at a time

Back to the opening puzzle with 6 coins. The invariant is "the number of heads is even". The start has 0 heads. The target has 1. The program confirms that no row with an odd count is reachable.

Now change the question: can you reach all heads? With 6 coins, 6 heads is even, so parity does not forbid it. Flip coins 1 and 2, then 3 and 4, then 5 and 6. Three moves are enough, so the answer is yes.

With 7 coins, "all heads" means 7 heads, which is odd, so it is impossible. The only thing that changed is the length of the row.

Notice what each argument needed. The "no" needed an invariant. The "yes" needed a short list of moves. You should expect to write both in an exam-style problem: one line of parity for the impossible cases and a construction for the rest.

### Example 2 · Swaps and inversions

A list is sorted by swapping two numbers at a time. Does the **number of swaps** you use have to be odd or even? It depends on the list, and parity tells how.

An **inversion** is a pair of positions `i < j` with `a[i] > a[j]`, a pair standing in the wrong order. A sorted list has none ([[SRT-01.01]]). Swapping two **neighbouring** numbers changes exactly one pair, the two that were swapped. So the inversion count goes up or down by exactly 1, and its parity flips.

Swapping two numbers that are far apart also flips the parity. The swap of positions `i` and `j` can be built from an odd number of neighbour swaps (move one number across the others and back), so the parity still flips.

The code counts inversions and counts the swaps that bubble sort makes:

{{code: NT-01/parity.cpp region=inversions}}

For bubble sort, the number of swaps equals the number of inversions, because every swap removes exactly one wrong-order pair. The trace table shows lists like `2 3 1` with 2 inversions and `4 1 3 2` with 4. On 400 random lists, swapping any two entries flipped the parity of the inversion count each time.

What does this give? **Any** way to sort a list with swaps uses a number of swaps with the same parity as the inversion count. For `3 2 1` (3 inversions), you need an odd number of swaps: 1 swap (positions 1 and 3) works, and so does 3 neighbour swaps, but never 2 and never 4.

This is the idea behind the old sliding puzzle with fifteen tiles: half of all starting positions cannot be solved, and the parity of a permutation, combined with the position of the empty square, shows which half.

### Example 3 · A colour that alternates, and a pair that always comes in twos

**The knight.** Colour a chessboard in the usual way: square `(row, column)` is dark when `row + column` is even. A knight moves two squares one way and one square the other, so `row + column` changes by 1 or 3. The colour flips with every move. After an odd number of moves the knight stands on the opposite colour.

Can a knight go from a square back to the same square in exactly 7 moves? No: after 7 moves it is on the opposite colour. A round trip needs an even number of moves.

{{code: NT-01/parity.cpp region=knight-walk}}

The trace shows a knight from the corner of a 6 by 6 board. After 1, 3 and 5 moves it stands only on odd squares; after 0, 2, 4 and 6 moves only on even squares. The number of squares it can reach grows quickly: 1, 2, 10, 18.

**The handshake.** In a gathering, count for each person the number of hands they shook. Add up all those counts. Each handshake is counted twice, once for each person, so the total is **even**. A sum of numbers is even only when the number of odd terms is even. So the number of people who shook an odd number of hands is even. You can never have exactly three people with odd counts.

The same fact holds for any network of points joined by lines: the number of points with an odd number of lines is always even.

{{code: NT-01/parity.cpp region=handshake}}

The program draws 400 random networks and checks that the total of the degrees is twice the number of lines and that the count of odd points is even. All 400 agree.

> [!why]
> **Why preserved parity means unreachable.** Suppose a state has the wrong parity and could be reached by moves. Follow those moves from the start. Each move keeps the parity of the watched quantity, so after the last move the quantity still has the starting parity. That contradicts the state's own parity. This is a proof by contradiction, or in other words the contrapositive: if the target were reachable, its parity would match ([[MTH-02.02]], [[MTH-02.07]]). The argument needs no knowledge of which moves are made, only that each one respects the parity.

### What it costs

| Method | Work | When it helps |
|---|---|---|
| parity argument by hand | a few lines | proving "impossible" for any size |
| compute a parity count in code | `n` | counting pairs, sums, degrees |
| search every state | up to `2ⁿ` states | checking a small case |
| construction | depends on the problem | proving "possible" |

A parity argument costs almost nothing at run time, because the answer is decided by one or two counts. The search in the demo visits 128 states for 8 coins; for 40 coins it would visit more than 5 · 10¹¹. That is why you trust the argument for large sizes and use the search only to check small ones.

### Where the picture breaks

- **The panel never says yes.** A matching parity proves nothing about reachability. You still need the moves.
- **The counter is easy to read.** In a real problem, finding a quantity whose parity never changes is the hard part. Several guesses may fail.
- **A lever flips exactly two switches.** Many problems let one move change the quantity by an odd amount in some cases. Then parity is not invariant, and the argument does not apply.
- **The panel has only two settings.** Some problems need remainders modulo 3 or 4, or a colouring with three colours. Parity is the case "modulo 2".
- **Negative numbers.** In code, `x % 2` gives −1 for negative odd `x`. On paper, parity does not care about signs.

### Common mistakes

> [!watch]
> **Testing oddness with** `x % 2 == 1`. Symptom: negative odd numbers are treated as even. Cause: in C++, `-7 % 2` is `-1`. Fix: write `x % 2 != 0`, or use `x & 1`.

> [!watch]
> **Claiming "possible" because the parity matches.** Symptom: a wrong answer on a case that the moves cannot actually reach. Cause: parity only rules out. Fix: give a construction, or search small cases to look for a second obstacle.

> [!watch]
> **Choosing a quantity that some move changes by an odd amount.** Symptom: the argument collapses on one special move. Cause: the move was not checked. Fix: list every kind of move and compute its effect on the quantity.

> [!watch]
> **Forgetting the starting state.** Symptom: the argument says "impossible" but the start already had the target parity. Cause: only the moves were examined. Fix: compute the quantity for the start and for the target, then compare.

> [!watch]
> **Counting pairs with a loop over all pairs.** Symptom: a time limit on `n = 2 · 10⁵`. Cause: `n²` work. Fix: count evens and odds, then use `e(e−1)/2 + o(o−1)/2`.

> [!watch]
> **Storing a pair count in** `int`. Symptom: negative or small answers for large `n`. Cause: `n(n−1)/2` can pass `2 · 10⁹`. Fix: use `long long` from the start.

> [!watch]
> **Reading the parity from the number of terms.** Symptom: "3, 8 and 5 are three numbers, so the sum is odd", but it is 16. Cause: even numbers do not change the parity. Fix: count only the **odd** terms. Here there are two, so the sum is even.

**Does passing the parity test guarantee a route?** Take three switches, all off. Suppose the only permitted move flips switches 1 and 2 together. A target with switches 2 and 3 on has an even count. It still cannot be reached because switch 3 never changes. Parity can rule a target out. To prove that a target is reachable, exhibit legal moves or prove that a construction always works.

### Check yourself

1. **Q1:** Eight coins are all tails. A move flips three different coins. Is a row with exactly 2 heads reachable?

<details class="answer">
<summary>Show answer</summary>

A move changes the number of heads by 3, 1, −1 or −3, all odd. So the parity of the heads count flips on every move. Two heads is even, like the start, so it needs an even number of moves. That is allowed. A parity argument does not forbid it. For example, flip coins 1, 2, 3 and then coins 1, 2, 4. Coins 3 and 4 are now heads, and coins 1 and 2 are back to tails. Two heads is reachable in two moves.

</details>

2. **Q2:** The numbers 3, 8, 5, 12, 7 are added. Without adding, is the sum odd or even?

<details class="answer">
<summary>Show answer</summary>

Only the odd numbers matter: 3, 5 and 7 are odd, so there are three of them. An odd count of odd numbers gives an odd sum. The sum is 35, which is odd.

</details>

3. **Q3:** The list `2 1 4 3` is sorted with swaps. How many swaps can it take?

<details class="answer">
<summary>Show answer</summary>

The inversions are (2, 1) and (4, 3), so there are 2. The parity is even. Any sorting by swaps uses an even number of swaps: 2, 4, 6 and so on. Two swaps are enough (swap the first two, then the last two). One swap or three swaps can never sort it.

</details>

4. **Q4:** At a party, 7 people shook hands. Could the number of handshakes each person had be 3, 3, 3, 3, 3, 2, 2?

<details class="answer">
<summary>Show answer</summary>

Five people have an odd count (3). The number of people with an odd count must be even, so five is impossible. The sum is 19, which is odd, but each handshake adds 2 to the total, so the total must be even. Such a party cannot exist.

</details>

5. **Q5:** What does `(-9) % 2` give in C++, and which test for odd numbers is safe?

<details class="answer">
<summary>Show answer</summary>

It gives `-1`. The test `x % 2 != 0` is safe because it is true for both 1 and −1. The test `x & 1` is also safe on two's-complement machines.

</details>

6. **Q6:** Can 45 be the sum of ten odd numbers?

<details class="answer">
<summary>Answer</summary>

No. Ten is an even number of odd terms, so the sum is always even, and 45 is odd.

</details>

### Variants and extensions

- **Other remainders.** If every move changes a quantity by a multiple of 3, its remainder modulo 3 is invariant. A colouring with three colours works the same way as the chessboard.
- **Games.** Who makes the last move? If every game ends after a fixed number of moves, the parity of that number tells you the winner.
- **Counting with parity.** The number of subsets with an even sum, or paths of even length, often comes from splitting the elements into odd and even.
- **XOR.** The XOR of numbers is the parity of each bit position at once, so many parity arguments become XOR arguments.
- **Permutation parity.** The parity of a permutation is the parity of its inversions. Applying one swap flips it.
- **Graphs.** The handshake fact is the first tool in graph problems about degrees, tours and pairings.

### What to practise next

- **Drill 1:** by hand, decide whether 5 coins that start as `HTHTH` can be turned to all tails by flipping two at a time. Then check by running the search for `n = 5`.
- **Drill 2:** write `pairsWithEvenSum` and test it against a double loop on 500 random lists that include negative numbers ([[CON-03.07]]).
- **Drill 3:** prove that no knight tour can visit all squares of a 5 by 5 board and end on the square where it started, using the colour idea, then say what extra condition a closed tour needs.

### Quick recap

- A parity argument watches one count and shows that every move keeps its odd-or-even status.
- Sums are odd exactly when they contain an odd number of odd terms. Products are odd only when every factor is odd.
- Use `x % 2 != 0` for oddness, because negative remainders are negative.
- Matching parity never proves reachability. It only rules out the wrong parity.
- Good invariants include the number of heads, the number of inversions, a colour that alternates, and the sum of degrees in a graph.
- Count evens and odds instead of looping over pairs, and store pair counts in `long long`.
