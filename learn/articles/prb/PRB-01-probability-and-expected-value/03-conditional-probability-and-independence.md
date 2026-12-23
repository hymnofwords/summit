---
id: PRB-01.03
title: "Conditional probability and independence"
level: L4
hard: false
prereqs: [PRB-01.02]
cues: ["given that", "conditional probability", "independent events", "knowing that", "at least one six given", "false positive", "without replacement dependence"]
---

> [!story] The alarming test
> A rare condition affects 1 person in 1000. A test catches 99 of every 100 who have it, and wrongly flags 1 of every 100 who do not. Your result is positive. How worried should you be?
>
> Most people say "about 99 percent". The right answer is about 9 percent. The test is good; the trouble is that healthy people are so many that their few false alarms swamp the true ones.

"The chance of A given B" asks a different question from "the chance of A". Information removes outcomes, and the chances must be re-shared among those left.

### The picture: a smaller room

> [!picture] Sending people out of the room
> A room holds everyone who could be in the story. News arrives: "the result was positive". Everyone who does not match leaves. The chance you want is now a share of the people still in the room.
>
> | In the room | In probability |
> |---|---|
> | everyone at the start | the sample space |
> | the news | the condition `B` |
> | people still present | outcomes in `B` |
> | those present who also match `A` | `A and B` |
> | their share of the room | `P(A given B)` |

![The 36 cells of two dice. The 11 cells containing a six are drawn solid, and 5 of them, with sum at least 10, are highlighted.](img/shrink.svg)

### The idea in plain words

**Keep what matches the news, and re-count.** `P(A given B)` is the weight of `A and B` divided by the weight of `B`. Nothing else changes: outcomes keep their relative weights.

**Independence** means the news changes nothing: `P(A given B) = P(A)`. Two dice are independent of each other. Two cards from one pack are not.

### A tiny example by hand

Roll two dice. You are told that at least one shows a six.

> [!pause] Before the table: predict
> What is the chance the total is at least 10? Is it the same as "given the first die is a six"?

{{trace: PRB-01/cond.trace.md}}

Eleven outcomes survive and five qualify: `5/11`. Had the news been "the first die is a six", six outcomes would survive and three qualify: `1/2`. Without any news the chance is `6/36`. Three different pieces of information, three different answers.

### The precise version

**Definition.** For `P(B) > 0`, `P(A given B) = P(A and B) / P(B)`.

**Product rule.** `P(A and B) = P(B) x P(A given B)`.

**Independence.** `A` and `B` are independent when `P(A and B) = P(A) x P(B)`.

**Mutual independence** of several events asks the product rule to hold for every subgroup, not only for pairs.

To count under a condition, carry the condition as part of the state. For dice, remember whether a six has appeared:

{{code: PRB-01/cond.teach.cpp region=solve}}

### Why it works

**In one breath.** Conditioning rescales the surviving weights so that they add to 1 again.

**Proof that the rescaled weights form a probability.** Give each outcome `w` in `B` the weight `P(w) / P(B)`. These are not negative and add to `P(B) / P(B) = 1`. The event `A` inside this new space has weight `P(A and B) / P(B)`, which is the definition.

**Proof of the program.** After `k` dice, `ways[seen][sum]` counts sequences with that sum in which a six has (`seen = 1`) or has not appeared. Adding a face moves a sequence to a single new cell, with `seen` staying 1 once it is 1. So the counts stay exact.

**Pairwise is not mutual.** Flip two fair coins. Let `A` be "first is heads", `B` "second is heads", `C` "the two agree". Each has chance `1/2`, each pair has chance `1/4`, but all three together have chance `1/4`, not `1/8`.

**Check on the tiny example.** `P(six) = 11/36`, `P(six and at least 10) = 5/36`, ratio `5/11`. ✓

### What it costs

The extra flag doubles the table: `O(n^2)` work for `n` dice, as before. In general a condition that can be tracked with a small state costs a constant factor.

### Example problem E1: a six was seen

> **Problem.** Roll `n` dice. Given that at least one shows a six, print the chance that the total is at least `s`.
>
> Limits: `1 ≤ n ≤ 10`.
>
> Example: `2 10` prints `5/11`. `1 6` prints `1/1`.

**Plan.** Count sequences with a six, and among them those with total at least `s`.

**Testing.** The program was compared with a brute force over all `6^n` sequences for up to six dice.

**Contest version.** "Has a six" equals "all sequences" minus "sequences using faces 1 to 5", so two plain tables are enough:

{{code: PRB-01/cond.contest.cpp region=snippet}}

**The alarming test, counted.** Take 100,000 people. About 100 have the condition and 99 of them test positive. Of the 99,900 others, 999 test positive. The room after the news holds `99 + 999 = 1098` people. The chance of having the condition is `99/1098 = 11/122`, about 9 percent.

### Where the picture breaks

> [!picture] Where the smaller room misleads
> The room shows who remains, not why they were sent out.
>
> | The picture says | What to remember |
> |---|---|
> | the news filters people | how the news was obtained matters: "I saw one die, it was a six" differs from "at least one is a six" |
> | the room is not empty | conditioning on an impossible event is undefined |
> | shares come from counting | real sensitivities are estimates with error |
> | the order of news does not matter | it does not for filtering, but each step must use updated shares |

### Mistakes and misconceptions

> [!watch] Swapping the two directions
> `P(positive given sick) = 0.99` is not `P(sick given positive) = 0.09`. They share the numerator and not the denominator.

> [!watch] Forgetting how common things are
> The base rate of 1 in 1000 drives the answer. With 1 in 10 instead, the same test gives about 92 percent.

> [!watch] Calling disjoint events independent
> If `A` and `B` cannot both happen and both are possible, then knowing `B` rules out `A`. That is strong dependence.

> [!watch] Multiplying without checking independence
> The chance of two aces from one pack is `4/52 x 3/51`, not `(4/52)^2`.

> [!watch] Dividing by the wrong total
> Two dice, and you learn that the sum is at least 10. That leaves 6 cases. The chance of a double is `2/6`, not `2/36`. After the news only the cases that fit it count.

> [!watch] Testing independence only in pairs
> Flip two coins. A: the first is heads. B: the second is heads. C: both show the same. Each pair is independent, but A and B together force C: `P(A, B, C) = 1/4`, not 1/8. For the product of three you need the independence of all three together.

> [!watch] Reading more into the news than it says
> "At least one die shows a six" leaves 11 of the 36 pairs, "the first die shows a six" leaves 6. For a total of at least 10 the chances are 5/11 and 3/6. In the first case you do not know **which** die it was. List the pairs that fit the news word by word.

### Check yourself

**1. Predict.** Two children, at least one is a girl. Chance both are girls?

<details class="answer">
<summary>List the families</summary>

`GG, GB, BG` survive, so `1/3`, assuming each child is a girl with chance one half, independently.

</details>

**2. True or false.** If `A` and `B` are independent, so are `A` and "not B".

<details class="answer">
<summary>Subtract from P(A)</summary>

True: `P(A and not B) = P(A) - P(A)P(B) = P(A)(1 - P(B))`.

</details>

**3. Find the bug.** A program computes `both / total` for a conditional probability.

<details class="answer">
<summary>What should the denominator be?</summary>

`both / total` is the chance that both things happen. For "given that", divide by the number of outcomes in which the condition is true, because only those are still possible.

</details>

**4. What changes if...** the news is "exactly one die is a six"?

<details class="answer">
<summary>Remove the double</summary>

Ten outcomes survive. Totals at least 10: `(4,6), (6,4), (5,6), (6,5)`, so `4/10`.

</details>

**5. Compute by hand.** `P(total 7 given first die 3)`.

<details class="answer">
<summary>One second face works</summary>

`1/6`, the same as without the news. So "total is 7" is independent of the first die.

</details>

**6. Explain it back.** Why is the test result so weak?

<details class="answer">
<summary>Compare true and false alarms</summary>

There are about ten false alarms for each true one, because the healthy group is a thousand times larger.

</details>

### Worked example: the test again, with odds

Odds compare two weights instead of one weight and a total. Before the test, sick to healthy is `1 : 999`. A positive result is `0.99` likely for the sick and `0.01` for the healthy, a ratio of `99`. Multiply: the new odds are `99 : 999`. As a probability that is `99/1098 = 11/122`, the same answer as before.

Odds make repeated evidence easy. Each independent positive result multiplies the odds by 99 again: `9801 : 999`, about 91 percent. A negative result multiplies by `0.01/0.99`, which pushes them down.

The word "independent" carries weight here. If the test fails because of something in your blood, a second run fails for the same reason. Then the second result adds almost nothing, however many times you repeat it. Independence is an assumption about the world, not a fact of arithmetic.

### Independence you can check, and cannot guess

In a pack of 52 cards, "the card is a heart" has chance `1/4`, and "the card is a king" has chance `1/13`. The king of hearts has chance `1/52`, which is the product, so they are independent. Add two jokers to the pack. Now the chances are `13/54`, `4/54` and `1/54`, and `13 x 4 = 52`, not `54`. The same two events are no longer independent. Nothing about hearts or kings changed; the pack did.

So test independence with the numbers: compare `P(A and B)` with `P(A) x P(B)`. Do not decide from how the events are worded.

### How the news arrives

A family has two children. If you learn "the older one is a girl", the chance of two girls is `1/2`. If you learn "at least one is a girl", it is `1/3`. If you meet one child at random and see a girl, it is `1/2` again, because a two-girl family is twice as likely to show you a girl. The sets of possible families can look the same while the chances differ. Always ask how you came to know.

### Worked example: a word in a message

Suppose 40 percent of messages are junk. A certain word appears in 25 percent of junk and 2 percent of good messages. A message contains the word. In hundredths of all messages: junk with the word is `0.4 x 0.25 = 0.10`, and good with the word is `0.6 x 0.02 = 0.012`. So the chance it is junk is `0.10/0.112 = 25/28`, about 89 percent.

With several words, a simple filter multiplies one ratio per word. That treats the words as independent given the kind of message. It is false in practice, since words travel together, yet the ranking it gives is often useful. Know which assumption you made.

### Independence as a tool

When events are independent, "none of them happens" is a product. If three machines each fail with chance `0.1`, independently, all survive with chance `0.9^3 = 0.729`, so at least one fails with chance `0.271`. The union bound would say at most `0.3`, close and obtained without any assumption.

Without independence the product may be badly wrong. If all three share one power supply, they fail together, and the chance that at least one fails stays near `0.1`. When a statement says "independently", it hands you the product. When it does not, look for the common cause.

### Conditioning inside an algorithm

A DP often computes `P(state and condition so far)` and not the conditional chance. Carry the joint weights all the way, and divide by the total weight of the condition once at the end. Dividing at every step costs precision and invites mistakes, and with a modulus it costs an inverse each time.

### Change one thing

Test positive twice, with independent errors. Predict the new chance. True positives: `100 x 0.99 x 0.99 ≈ 98`. False: `99900 x 0.0001 ≈ 10`. The chance rises to about `0.91`. The independence of the two errors is the doubtful assumption.

### Variants and extensions

- **Bayes' rule** reverses the direction; see [[PRB-01.04]].
- **Odds form:** multiply prior odds by the likelihood ratio.
- **Conditional independence** holds inside each group but not overall.
- **State flags** in DP are conditions carried along.

### What to practise next

- Recompute the test with a false alarm rate of 0.1 percent.
- Find two dice events that are independent without looking it.
- Continue with the law of total probability.

### Quick recap

- `P(A given B) = P(A and B) / P(B)`.
- Independence: the news changes nothing.
- Direction matters; base rates matter.
- Carry a condition as part of the state.
