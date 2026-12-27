# Practice · 23 problems

### Warm-up

**1.** How many different four-digit PINs are there? How many have four different digits?

<details class="answer">
<summary>Solution</summary>

10⁴ = **10,000**. With four different digits: 10 × 9 × 8 × 7 = **5,040**, just over half.

</details>

**2.** A fund holds 12 shares. You pick 3 for a closer look; the order does not matter. How many choices?

<details class="answer">
<summary>Solution</summary>

C(12, 3) = 12 × 11 × 10/6 = **220**.

</details>

**3.** Two dice. What is the chance that the sum is 9?

<details class="spoiler">
<summary>Hint</summary>

List the pairs with the dice told apart: (3, 6) and (6, 3) are two outcomes.

</details>

<details class="answer">
<summary>Solution</summary>

(3,6), (4,5), (5,4), (6,3): 4 of 36 = **1/9**.

</details>

**4.** One card is drawn from a pack of 52. What is the chance of a heart **or** a king?

<details class="answer">
<summary>Solution</summary>

13 + 4 − 1 (the king of hearts was counted twice) = 16 of 52 = **4/13**.

</details>

**5.** Three fair coins. What is the chance of at least one head?

<details class="spoiler">
<summary>Hint</summary>

"At least one" nearly always asks for the opposite.

</details>

<details class="answer">
<summary>Solution</summary>

1 − P(no head) = 1 − 1/8 = **7/8**.

</details>

### Core

**6.** In how many ways can the letters of LEVEL be arranged?

<details class="spoiler">
<summary>Hint</summary>

Pretend all letters differ, then ask how often you have counted each word.

</details>

<details class="answer">
<summary>Solution</summary>

5! = 120 if all differed. L occurs twice and E twice, so each word was counted 2 × 2 = 4 times: **30**.

</details>

**7.** From 5 traders and 4 engineers a team of 4 is drawn at random. What is the chance of exactly 2 of each?

<details class="answer">
<summary>Solution</summary>

C(5,2) × C(4,2)/C(9,4) = 10 × 6/126 = **10/21 ≈ 0.476**.

</details>

**8.** You hold five cards. What is the chance that they contain exactly one pair (and nothing better)?

<details class="spoiler">
<summary>Hint</summary>

Choose the rank of the pair, its suits, then three *other* ranks, each with a suit.

</details>

<details class="answer">
<summary>Solution</summary>

Ways: 13 × C(4,2) × C(12,3) × 4³ = 13 × 6 × 220 × 64 = 1,098,240. Divided by C(52,5) = 2,598,960: **0.423**. (The three other ranks are chosen *together*, otherwise you count each hand six times.)

</details>

**9.** How many people must be in a room for the chance of a shared birthday to exceed ½? (365 equally likely days.)

<details class="spoiler">
<summary>Hint</summary>

Compute the chance that all differ: 365/365 × 364/365 × …

</details>

<details class="answer">
<summary>Solution</summary>

P(all differ) for n people is ∏(1 − k/365), k = 0 … n − 1. With 22: 0.524; with 23: 0.493. So **23**. Rule of thumb: about C(n,2)/365 ≈ 0.69, since each *pair* is a chance, and 23 people make 253 pairs.

</details>

**10.** Eight orders wait in a queue in random order. What is the chance that yours is among the first three?

<details class="answer">
<summary>Solution</summary>

By symmetry each place is equally likely: **3/8**. No counting of 8! needed.

</details>

**11.** Six people sit at random at a round table. What is the chance that Ann and Bob sit next to each other?

<details class="spoiler">
<summary>Hint</summary>

Seat Ann first. How many places are left, and how many are beside her?

</details>

<details class="answer">
<summary>Solution</summary>

After Ann sits, Bob has 5 equally likely places, 2 of them next to her: **2/5**.

</details>

**12.** A lottery draws 6 numbers of 49. What is the chance of matching exactly 4?

<details class="answer">
<summary>Solution</summary>

C(6,4) × C(43,2)/C(49,6) = 15 × 903/13,983,816 = **0.00097**, about 1 in 1,032.

</details>

**13.** Four letters are put at random into four addressed envelopes. What is the chance that **none** is right?

<details class="spoiler">
<summary>Hint</summary>

Inclusion–exclusion over "letter i is right".

</details>

<details class="answer">
<summary>Solution</summary>

Number of arrangements with none right: 4!(1 − 1 + ½ − ⅙ + 1/24) = 9. So 9/24 = **3/8**. For many letters the chance tends to 1/e ≈ 0.368, hardly depending on their number.

</details>

**14.** How many paths go from (0, 0) to (5, 3) if each step is one to the right or one up?

<details class="answer">
<summary>Solution</summary>

8 steps, choose which 3 go up: C(8,3) = **56**.

</details>

### Hard

**15.** How many of those paths avoid the point (2, 1)?

<details class="spoiler">
<summary>Hint</summary>

Count the paths *through* the point and subtract.

</details>

<details class="answer">
<summary>Solution</summary>

Through (2,1): C(3,1) × C(5,2) = 3 × 10 = 30. Avoiding: 56 − 30 = **26**.

</details>

**16.** In how many ways can 10 identical lots be spread over 4 accounts? And if each account must get at least one?

<details class="spoiler">
<summary>Hint</summary>

Draw 10 stars and 3 bars.

</details>

<details class="answer">
<summary>Solution</summary>

Any arrangement of 10 stars and 3 bars: C(13,3) = **286**. With at least one each, give one to everybody first and spread the other 6: C(9,3) = **84**.

</details>

**17.** A random walk of 10 steps (+1 or −1) ends at 0. How many of these paths never go **below** 0?

<details class="spoiler">
<summary>Hint</summary>

Reflection: each bad path touches −1. Reflect it from there on. Where does it end?

</details>

<details class="answer">
<summary>Solution</summary>

All paths ending at 0: C(10,5) = 252. A bad path, reflected in the line −1 from its first touch, ends at −2; and every path ending at −2 arises this way exactly once: C(10,4) = 210. Good: 252 − 210 = **42**. (This is a Catalan number. The same trick prices barrier options.)

</details>

**18.** You draw cards one by one from a shuffled pack. On average, how many cards until the first ace (including it)?

<details class="spoiler">
<summary>Hint</summary>

The four aces cut the other 48 cards into five groups. Which group is longer?

</details>

<details class="answer">
<summary>Solution</summary>

By symmetry all five groups have the same average length, 48/5 = 9.6. So the first ace comes on average at **10.6**.

</details>

**19.** Three points are chosen at random on a circle. What is the chance that they lie on one half of it?

<details class="spoiler">
<summary>Hint</summary>

For each point ask: do the other two lie in the half circle clockwise from it?

</details>

<details class="answer">
<summary>Solution</summary>

For a given point the chance is ½ × ½ = ¼. The three events exclude each other (only one point can be the "first"), so add: **¾**. For n points: n/2^{n−1}.

</details>

### Interview

**20.** *"I shuffle a pack and turn over cards. Before one of them you must say 'red', once. You win if the next card is red. What is the best strategy?"*

<details class="spoiler">
<summary>Hint</summary>

Try it with a pack of two or four cards.

</details>

<details class="answer">
<summary>Solution</summary>

Nothing beats ½. After each card, the chance that the *next* is red equals the chance that the *last* card of the pack is red: both are "red cards left ÷ cards left". So every strategy is worth the same as "I bet on the last card", and its chance is ½ from the beginning.

</details>

**21.** *"100 passengers board a plane with 100 seats. The first has lost their pass and sits at random. Everyone after that takes their own seat if free, otherwise a random free one. What is the chance that the last passenger gets their own seat?"*

<details class="spoiler">
<summary>Hint</summary>

Only two seats matter: which ones?

</details>

<details class="answer">
<summary>Solution</summary>

**½**. Whoever has to choose at random ends the story when they take seat 1 (all later ones sit right) or seat 100 (the last one does not). As long as neither is taken, both are equally likely at each choice. So it is a fair coin.

</details>

**22.** *"A stick is broken at two random points. What is the chance that the three pieces form a triangle?"*

<details class="spoiler">
<summary>Hint</summary>

No piece may be longer than ½. Draw the square of the two breaking points.

</details>

<details class="answer">
<summary>Solution</summary>

Points x and y in the unit square. For x < y the pieces are x, y − x, 1 − y, all below ½: x < ½, y > ½, y − x < ½. That is a triangle of area 1/8; with the mirror case **¼**.

</details>

**23.** *"How many zeros are at the end of 100! ?"*

<details class="answer">
<summary>Solution</summary>

A zero needs a factor 2 × 5, and there are plenty of 2s. Factors of 5: 20 (multiples of 5) + 4 (multiples of 25) = **24**.

</details>
