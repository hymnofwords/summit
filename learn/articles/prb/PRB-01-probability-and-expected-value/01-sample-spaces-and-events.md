---
id: PRB-01.01
title: "Sample spaces and events"
level: L4
hard: false
prereqs: [CMB-01]
cues: ["probability", "sample space", "event", "equally likely outcomes", "dice sum probability", "at least one", "complement", "favourable over total"]
---

> [!story] Seven or ten?
> Two friends roll two dice. One bets the total will be 7, the other bets 10. "There are eleven totals, from 2 to 12," says the second, "so each has one chance in eleven. The bet is fair." They play two hundred rounds. The player on 7 wins about twice as often.
>
> The mistake is in what was counted. The eleven totals are not equally likely. The thirty-six ways the two dice can land are. This section is about choosing the right list of possibilities before counting anything.

Every probability question has two lists behind it: the list of everything that can happen, and the part of that list you care about. Get the first list wrong and no later arithmetic can save the answer.

### The picture: a box of equal tickets

> [!picture] Tickets in a box
> Imagine one ticket for every way the experiment can turn out, all in a box, each as likely to be drawn as any other. A question picks out some tickets by a rule. The chance is the share of the box that the rule picks.
>
> | With the tickets | In probability |
> |---|---|
> | one ticket | an outcome |
> | the whole box | the sample space |
> | tickets that match a rule | an event |
> | share of matching tickets | probability of the event |
> | the tickets that do not match | the complement |

![A six by six grid of the sums of two dice. The six cells with sum 7 lie on a diagonal and are highlighted, giving 6 out of 36.](img/grid.svg)

### The idea in plain words

**List outcomes that are equally likely, then count.** For two dice, an outcome is a pair `(first, second)`. There are `6 x 6 = 36` pairs. The total is something you compute from a pair; it is not an outcome of its own. Different totals collect different numbers of pairs.

**An event is a set of outcomes.** "The total is 7" is the set of six pairs. "The total is at least 10" is another set of six pairs. Because events are sets, "A or B" is a union, "A and B" is an intersection, and "not A" is the rest of the box.

### A tiny example by hand

> [!pause] Before the table: predict
> Which total of two dice is the most likely, and how many of the 36 pairs give it? How many give 10?

{{trace: PRB-01/dice.trace.md}}

The counts climb from 1 to 6 and fall again. Total 7 has six pairs, total 10 has three. So 7 really is twice as likely as 10. The counts add up to 36, which is the check to run every time.

### The precise version

**Sample space.** A finite set `S` of outcomes. Each outcome `w` has a weight `P(w) >= 0`, and the weights add to 1.

**Event.** A subset `E` of `S`, with `P(E) = sum of P(w) over w in E`.

**Uniform case.** When all outcomes have the same weight, `P(E) = |E| / |S|`.

Rules that follow at once:

1. `P(not E) = 1 - P(E)`.
2. `P(A or B) = P(A) + P(B) - P(A and B)`.
3. If `A` and `B` cannot both happen, `P(A or B) = P(A) + P(B)`.
4. `P(A or B) <= P(A) + P(B)` always. This is the **union bound**.

To compute a probability for many dice, listing all `6^n` outcomes is too slow. A table counts how many outcomes give each total:

{{code: PRB-01/dice.teach.cpp region=solve}}

### Why it works

**In one breath.** Adding one die turns each old total into six new totals, so counts can be carried forward without listing outcomes.

**Proof.** Let `ways[s]` count the outcomes of `k` dice with total `s`. An outcome of `k + 1` dice is an outcome of `k` dice followed by a face `f`. Its total is `s + f`. Every outcome of `k + 1` dice arises from exactly one such pair. So the new count at `t` is the sum of `ways[t - f]` over `f = 1..6`. With no dice there is one outcome with total 0. By induction every count is right, and the counts add to `6^n`.

**The union rule.** Counting `|A| + |B|` counts the outcomes in both sets twice. Taking away `|A and B|` once counts each outcome of the union exactly once.

**Check on the tiny example.** Two dice give `1, 2, 3, 4, 5, 6, 5, 4, 3, 2, 1`, which adds to 36. ✓

### What it costs

The table has about `6n` entries and each die does `36n` additions at most, so the total is `O(n^2)` times the number of faces. The counts reach `6^n`, which fits in 64 bits up to `n = 24`. For larger `n` work with `double` probabilities, or with a modulus as in [[PRB-01.08]].

### Example problem E1: the dice window

> **Problem.** Roll `n` six-sided dice. Print the chance that the total lies between `lo` and `hi`, as a reduced fraction.
>
> Limits: `1 ≤ n ≤ 20`.
>
> Example: `2 7 7` prints `1/6`. `1 7 9` prints `0/1`.

**Plan.** Build the table of totals, add the entries in the window, and reduce by the gcd with `6^n`.

**Testing.** The program was compared with a brute force that rolls every one of the `6^n` sequences, for up to six dice. The window is sometimes empty or outside all totals.

**Contest version.** One array, filled from the top so each die is used once.

{{code: PRB-01/dice.contest.cpp region=snippet}}

**Using the complement.** For "at least one six in four rolls", count the opposite: no six at all, `5^4 = 625` of `6^4 = 1296`. The answer is `671/1296`, a little over one half. Counting "at least one" directly would mean adding four overlapping cases.

### Where the picture breaks

> [!picture] Where the box of tickets stops
> The box assumes a finite list of equal tickets. Not every experiment fits.
>
> | The picture says | What to remember |
> |---|---|
> | tickets are equally likely | a loaded coin needs weights on the tickets |
> | the box is finite | "flip until heads" has endlessly many outcomes with weights `1/2, 1/4, ...` |
> | you can count tickets | a random point on a line needs lengths, not counts |
> | drawing tells you the chance | a simulation only estimates it, with random error |

### Mistakes and misconceptions

> [!watch] Treating totals as equally likely
> "Eleven totals, so 1/11 each" gives `1/11` for a total of 7. The right value is `6/36`. Outcomes must be the equally likely things, here the ordered pairs.

> [!watch] Merging (1,2) and (2,1)
> With two dice, `{1, 2}` happens two ways and `{1, 1}` one way. Counting unordered pairs gives 21 cases that are not equally likely.

> [!watch] Adding probabilities that overlap
> "Even, or less than 4" on one die is not `1/2 + 1/2`. The face 2 is in both. The answer is `5/6`.

> [!watch] Forgetting the empty window
> If `lo > 6n`, the answer is `0/1`. Code that starts its loop at `lo` without a bound reads past the table.

> [!watch] Overflow in `6^n`
> `6^24` still fits into 64 bits, `6^25` is about 2.8 · 10^19 and does not. The number wraps round without a warning, and the chance comes out above 1 or negative. Divide by 6 after each die instead, or compute modulo a prime if the task says so.

> [!watch] Using integer division for the answer
> `good / all` in integers prints 0 for almost every event. Keep numerator and denominator, or convert to `double` first.

> [!watch] Counting games that end early as equal cases
> You flip a coin until the first head, but at most twice. The possible courses are H, TH, TT. They are three, but not equally likely: H alone has the chance 1/2. "Two of three contain a head" gives 2/3, the truth is 3/4. Write out all courses to full length: HH, HT, TH, TT.

### Check yourself

**1. Predict.** Three coins are flipped. What is the chance of exactly two heads?

<details class="answer">
<summary>List the eight outcomes</summary>

`HHT, HTH, THH` out of eight, so `3/8`.

</details>

**2. True or false.** If `P(A) = 0.6` and `P(B) = 0.7`, then `A` and `B` can never happen together.

<details class="answer">
<summary>Apply the union rule</summary>

False. `P(A or B) <= 1`, so `P(A and B) >= 0.6 + 0.7 - 1 = 0.3`. They must overlap.

</details>

**3. Find the bug.** A dice table adds `next[s + face] += ways[s]` but updates `ways` in place while looping `s` upwards.

<details class="answer">
<summary>How many times is one die used?</summary>

The same die is added repeatedly, because new entries are read again. Either use a second array or loop `s` downwards and recompute each entry from smaller ones.

</details>

**4. What changes if...** the die has faces `1, 1, 2`?

<details class="answer">
<summary>Are the faces or the values equally likely?</summary>

The three faces are. So value 1 has weight `2/3` and value 2 has `1/3`. In the table, add the face 1 twice.

</details>

**5. Compute by hand.** The chance that two dice differ.

<details class="answer">
<summary>Count the opposite</summary>

Six pairs are doubles, so `1 - 6/36 = 5/6`.

</details>

**6. Explain it back.** Why count ordered pairs even when the dice look identical?

<details class="answer">
<summary>Would painting one die change the physics?</summary>

Painting one die red changes nothing about how they fall, and then `(1, 2)` and `(2, 1)` are visibly different results. The chances cannot depend on the paint.

</details>

### Worked example: an old gambler's puzzle

With three dice, the totals 9 and 10 can each be written as a sum of three faces in six ways. For 9: `126, 135, 144, 225, 234, 333`. For 10: `136, 145, 226, 235, 244, 334`. Yet experienced players saw 10 more often than 9.

The six ways are not equally likely. A pattern with three different faces, such as `135`, happens in 6 orders. A pattern with one pair, such as `144`, happens in 3 orders. The pattern `333` happens in 1. Counting orders gives `6+6+3+3+6+1 = 25` for total 9 and `6+6+3+6+3+3 = 27` for total 10. So the chances are `25/216` and `27/216`. The difference is under one percent, and counting outcomes correctly finds it.

### Two bets that look alike

Bet one: at least one six in 4 rolls of one die. Bet two: at least one double six in 24 rolls of two dice. A tempting argument says both equal `4/6 = 24/36`. That argument adds overlapping events. Use complements:

| bet | chance of failing | chance of winning |
|:---|:---:|:---:|
| one six in 4 rolls | `(5/6)^4 = 625/1296` | about 0.518 |
| double six in 24 rolls | `(35/36)^24` | about 0.491 |

One bet is slightly good and the other slightly bad. Note also that `4/6` is the expected number of sixes, not the chance of seeing one. Keeping those two ideas apart matters later, in [[PRB-01.06]].

### How to choose the sample space

Ask what a complete description of one run looks like. For cards, decide whether order matters, and then use the same choice for the event and the space. Five cards from 52 can be counted as `C(52,5)` hands or as `52 x 51 x 50 x 49 x 48` sequences. Both are uniform, so both give correct answers. Mixing them, ordered on top and unordered below, is off by a factor of `120`.

When outcomes are not naturally equal, refine them until they are. Two identical red balls and one blue: label the reds `r1` and `r2`. Now the three balls are equally likely, and "red" has two of the three tickets. This relabelling trick removes most doubts about what is uniform.

### Change one thing

Replace the sum by the product of two dice. Predict whether 6 or 12 is more likely. Both arise four ways: `(1,6), (6,1), (2,3), (3,2)` and `(2,6), (6,2), (3,4), (4,3)`. The method is unchanged; only the rule that picks tickets is new.

### Variants and extensions

- **Cards without replacement.** Outcomes are subsets or orderings; count them with [[CMB-01]].
- **Weighted outcomes.** Carry probabilities instead of counts in the same table.
- **Union bound.** A quick upper limit on "something bad happens", used to judge randomised methods.
- **Infinite spaces.** Sum a series; see the geometric distribution in [[PRB-01.05]].

### What to practise next

- Count the totals of three dice by hand up to 6.
- Change the program to faces `1..m`.
- Continue with trees for experiments done in steps.

### Quick recap

- Choose equally likely outcomes first.
- An event is a set; probability is the sum of its weights.
- Complement and union rules save counting.
- Check that the counts add to the size of the space.
