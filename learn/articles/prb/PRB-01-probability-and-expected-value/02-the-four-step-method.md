---
id: PRB-01.02
title: "The four-step method"
level: L4
hard: false
prereqs: [PRB-01.01]
cues: ["tree diagram", "four step method", "draw without replacement", "take turns until", "Monty Hall", "multiply along the path", "game with random draws"]
---

> [!story] The three doors
> A prize hides behind one of three doors. You pick one. The host, who knows where the prize is, opens a different door with nothing behind it, and offers a swap. Is it worth swapping? Many careful people answer "two doors left, so it makes no difference". They are wrong: swapping wins two times in three.
>
> Arguments by feel fail here. A small, mechanical method does not: draw every way the story can unfold, weigh each path, and add the paths you want.

The method has four steps: find the outcomes, mark the event, give each outcome a probability, and add. A tree diagram does the first and third at once.

### The picture: forking paths in a wood

> [!picture] A walk with signposts
> You walk into a wood where the path forks. At each fork a signpost gives the share of walkers who take each branch. A leaf is where a walk ends. The share of walkers reaching a leaf is the product of the shares on its path.
>
> | In the wood | In the method |
> |---|---|
> | a fork | one random choice |
> | the signpost | probabilities of that choice |
> | the end of a path | an outcome |
> | product along the path | probability of the outcome |
> | adding several path ends | probability of an event |

![A tree of draws from an urn with 2 red and 3 blue balls. First red at draw one has probability 2/5, draw two 3/10, draw three 1/5, draw four 1/10. Draws one and three belong to player one.](img/tree.svg)

### The idea in plain words

**Break a random process into small choices.** At each step, the chances depend only on what has happened so far, and those are easy to read off: how many balls are left, how many are red. Multiply the chances along a path. Add the paths that make up your event.

**Two facts keep you honest.** The branches leaving any fork add to 1. All the leaves together add to 1.

### A tiny example by hand

An urn holds 2 red and 3 blue balls. Two players draw in turn without putting balls back. The first to draw red wins.

> [!pause] Before the table: predict
> Player one draws first. Is their chance above or below one half? Guess a fraction.

{{trace: PRB-01/urn.trace.md}}

The four leaves have probabilities `2/5, 3/10, 1/5, 1/10`, which add to 1. Player one owns the first and third: `3/5`. Going first is worth something.

### The precise version

**The four steps.**
1. **Sample space.** Draw the tree; its leaves are the outcomes.
2. **Event.** Mark the leaves that satisfy the question.
3. **Probabilities.** Label each edge with the chance of that choice given the path so far. A leaf's probability is the product on its path.
4. **Answer.** Add the probabilities of the marked leaves.

For the urn with `r` red and `b` blue there is a shortcut through counting. Lay all `r + b` balls out in the order they would be drawn. Every choice of the `r` red positions is equally likely, so there are `C(r + b, r)` outcomes. Player one wins when the first red position is even, counting from 0.

{{code: PRB-01/urn.teach.cpp region=solve}}

### Why it works

**In one breath.** A path's probability is the chance of its first step, times the chance of the second given the first, and so on.

**Proof of the product rule.** By definition `P(B given A) = P(A and B) / P(A)`, so `P(A and B) = P(A) x P(B given A)`. Applying it along a path gives the product of all edge labels. Different leaves cannot both happen, so the probability of a set of leaves is their sum.

**Proof of the counting shortcut.** Imagine the balls numbered and drawn to the end even after someone has won. All `(r + b)!` orders are equally likely. Each set of red positions arises from the same number of orders, `r! x b!`, so the sets are equally likely too. If the first red is at position `k`, the other `r - 1` reds are among the `r + b - k - 1` later positions.

**Check on the tiny example.** `r = 2, b = 3`: first red at position 0 leaves `C(4,1) = 4`, position 2 leaves `C(2,1) = 2`. So `6/C(5,2) = 6/10 = 3/5`. ✓

### What it costs

A tree grows exponentially, so it is a tool for thinking and for tiny cases. When many paths lead to the same situation, merge them: that is a DP over states, as in [[PRB-01.07]]. The shortcut above costs `O(r x (r + b))`.

### Example problem E1: first red wins

> **Problem.** With `r` red and `b` blue balls, two players draw alternately without replacement and the first red wins. Print player one's chance as a reduced fraction.
>
> Limits: `1 ≤ r`, `0 ≤ b`, `r + b ≤ 60`.
>
> Example: `2 3` prints `3/5`. `1 1` prints `1/2`.

**Plan.** Count red-position sets whose smallest position is even.

**Testing.** The program was compared with a brute force over every distinct order of the letters, for small urns.

**Contest version,** with a Pascal table:

{{code: PRB-01/urn.contest.cpp region=snippet}}

**The three doors, by the same method.** Fix your pick as door 1. The prize is behind door 1, 2 or 3, each `1/3`. If it is behind door 1, the host opens 2 or 3, each `1/2`, giving two leaves of `1/6`. If it is behind door 2, the host must open 3: one leaf of `1/3`. Likewise for door 3. Swapping wins on the two leaves of weight `1/3`, a total of `2/3`.

### Worked example: a small word, a large difference

A family has two children, each a girl or a boy with equal chance. There are four equally likely cases: GG, GB, BG, BB. "At least one is a girl" leaves three cases, and GG is one of them: `1/3`. "The **elder** is a girl" leaves only two: `1/2`. The tree is the same both times. Only the set of permitted leaves differs. So write that set down before you count.

### Where the picture breaks

> [!picture] Where the forking paths stop
> The wood has finitely many short walks. Some processes do not.
>
> | The picture says | What to remember |
> |---|---|
> | every walk ends | "roll until a six" has walks of every length; sum a series or use states |
> | paths never rejoin | equal situations should be merged, or the work explodes |
> | the signpost is fixed by the rules | if the host chooses differently, the answer changes; state the rule |
> | you can see the whole wood | with many steps, reason by symmetry or counting instead |

### Mistakes and misconceptions

> [!watch] Calling two leaves equally likely because there are two
> After the host opens a door there are two closed doors, with chances `1/3` and `2/3`. Two options need not mean one half each.

> [!watch] The same chance at every level
> Of 5 balls 2 are red. After a red one is drawn, 1 of 4 is left red. Two reds have the chance `2/5 · 1/4 = 1/10`. With `2/5 · 2/5 = 4/25` you put the ball back in between.

> [!watch] Adding along a path
> "Blue first" has the chance 3/5, "then red" 1/2. Both together must be rarer than each alone, but the sum is 1.1, more than certain. Multiply along a path: 3/10. Add only at the end, over different paths.

> [!watch] Ignoring what the host knows
> A host who opens a random door and happens to show nothing leaves the odds even. The rule of the host is part of the experiment.

> [!watch] A missing branch
> The ends of your tree add up to 5/6. One case was forgotten, for example "neither of them". Every following number is then wrong as well. Add up all ends before you answer: the sum must be 1.

> [!watch] Forgetting that the two orders are two paths
> What is the chance of one red and one blue ball in two draws from 2 red and 3 blue? "Red, then blue" gives `2/5 · 3/4 = 3/10`. But "blue, then red" fits as well, with another 3/10. The answer is 3/5. Collect **all** paths that belong to the event.

> [!watch] Letting the game run on after the win
> The chance that the second ball is red is 2/5. The chance that player two wins with the second ball is only 3/10, because the game must still be open: the first ball was blue. In the tree nothing grows behind a win. Cut the path there.

### Check yourself

**1. Predict.** One red, one blue: player one's chance?

<details class="answer">
<summary>Two orders</summary>

`rb` or `br`, so `1/2`.

</details>

**2. True or false.** With replacement and a red chance of `1/2`, player one wins with probability `2/3`.

<details class="answer">
<summary>Sum the series</summary>

True: `1/2 + 1/8 + 1/32 + ... = 2/3`.

</details>

**3. Find the bug.** A solution counts first-red positions `1, 3, 5` with positions numbered from 0.

<details class="answer">
<summary>Who draws at position 1?</summary>

Player two. Numbered from 0, player one draws at the positions 0, 2, 4. The solution has added up the chances of the other player.

</details>

**4. What changes if...** there are three players in a circle?

<details class="answer">
<summary>Which positions belong to player one?</summary>

Positions `0, 3, 6, ...`. Only the step of the loop changes.

</details>

**5. Compute by hand.** The chance of drawing two reds in two draws from 2 red and 3 blue.

<details class="answer">
<summary>Multiply along the path</summary>

`2/5 x 1/4 = 1/10`.

</details>

**6. Explain it back.** Why may we imagine drawing all the balls even after the game ends?

<details class="answer">
<summary>Does drawing more change who saw red first?</summary>

No. Later draws cannot alter the winner, and the full orders are all equally likely, which makes counting easy.

</details>

### Worked example: dice that chase each other

Three unusual dice carry these faces, each twice: die A has `2, 6, 7`, die B has `1, 5, 9`, die C has `3, 4, 8`. Two players each pick a die and roll; the higher number wins. Which die should you choose?

Build the tree for A against B: nine equally likely leaves. A shows 2 and beats only 1. A shows 6 and beats 1 and 5. A shows 7 and beats 1 and 5. That is 5 winning leaves of 9. The same count for B against C gives 5 of 9, and for C against A gives 5 of 9.

So A beats B, B beats C, and C beats A, each more often than not. There is no best die. "Likely to beat" is not an ordering, and intuition from ordinary numbers misleads. The player who chooses second always has the advantage.

### Worked example: the shared birthday

In a room of `k` people, is there a shared birthday? Draw birthdays one at a time. The chance that person 2 differs from person 1 is `364/365`. Given that, person 3 differs from both with chance `363/365`, and so on. The product along the single "all different" path is the complement of what you want. At `k = 23` the product is about `0.493`, so a match is slightly more likely than not. At `k = 57` a match is about 99 percent sure.

The surprise comes from counting pairs: 23 people form 253 pairs.

### The doors with more choices

Take four doors, one prize, and a host who opens one empty door you did not pick. Staying wins `1/4`. The other `3/4` of the weight is now spread over two closed doors, so switching to a random one of them wins `3/8`. With `n` doors and a host who opens all but one other, switching wins `(n-1)/n`. Testing a claim at large `n` is a good habit: with 1000 doors, switching is plainly right.

### When the tree is too big

Look for states that repeat. In the urn game, what matters after some draws is only how many red and blue remain, and whose turn it is. Many paths reach the same state, so compute each state once. The tree then becomes a table, and the four steps turn into dynamic programming.

### Change one thing

Let the winner be the first to draw blue. Predict the new answer for the `2 3` urn. Swap the roles: with 3 balls of the winning colour and 2 others, the positions of the first blue are 0, 1 or 2, with chances `3/5, 3/10, 1/10`. Player one gets `3/5 + 1/10 = 7/10`.

### Variants and extensions

- **Merged trees** become DP tables: state = what is left.
- **Games with choices** add a maximum at your forks; see game DP.
- **Symmetry** can replace a tree: each position is equally likely to hold the last red ball.
- **Infinite games** give equations such as `p = 1/2 + p/4`.

### What to practise next

- Draw the tree for three draws from 3 red and 2 blue.
- Solve the doors puzzle with four doors and one opened.
- Continue with conditional probability.

### Quick recap

- Outcomes, event, probabilities, sum.
- Multiply along a path, add across paths.
- Leaves add to 1.
- State the rules of every choice.
