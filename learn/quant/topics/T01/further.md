# Going further · Rounds against the clock

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### T01.03.b · A game, and then someone learns something

Interviewers like to start with an easy game and then change *who knows what*. Practise precisely this step, aloud.

**The game.** Two dice are rolled. You name a price at which you buy *and* sell the total. Fair value: 7.

**The change.** The other player may look at one die first.

```output
fair price of the total of two dice: 7
  after seeing a 1: 4.5
  after seeing a 3: 6.5
  after seeing a 6: 9.5
  you quote 7.0 at 7.0: the player who sees one die earns 1.500 per round
  you quote 6.5 at 7.5: the player who sees one die earns 1.000 per round
  you quote 6.0 at 8.0: the player who sees one die earns 0.667 per round
```

If you still quote 7, they buy at 4, 5, 6 and sell at 1, 2, 3. They earn **1.5 per round**, from you. If you quote 6.5 at 7.5, it is still 1.0. And with 6 at 8, 0.67.

Say aloud in the interview:

1. "My value was 7. What has changed is not the value, but *who* is trading with me."
2. "If they buy, their die shows at least 4. Then the total is worth 5 + 3.5 = 8.5 on average, not 7."
3. "So my selling price must be at least 8.5." At 8.5 only the 6 still buys (worth 9.5) and the 5 is indifferent. So the price has to go up further.
4. "At 9.5 nobody gains anything from me, but nobody trades either."

This is adverse selection (E10, P04) in two minutes. The third point is the one that most people miss: with every step of the price the *group of those who still trade* changes as well.

### Two more games to practise

**Roll up to three times**, keep the last one. Work backwards (T01.03):

```output
one roll left: 3.5
2 rolls left: keep [4, 5, 6], worth 4.2500
3 rolls left: keep [5, 6], worth 4.6667
```

**Card swap.** Both draw a card from 1 to 10 and may exchange it once for a new one, without seeing what the other does. The higher card wins, a tie counts half.

```output
swap below a limit: my chance against an opponent with limit 6
  4: 0.465  5: 0.485  6: 0.500  7: 0.505  8: 0.495  9: 0.470
best answer to each limit of the opponent: {1: 6, 2: 6, 3: 6, 4: 6, 5: 7, 6: 7, 7: 7, 8: 7, 9: 6, 10: 6}
```

Against an opponent who exchanges everything below 6, it is best to exchange everything below 7. And against 7, again 7. So if both play 7, neither can improve: an **equilibrium**. The game for *one* player would give a different answer: the average rises for every card below 5.5. Winning and having a high average are not the same thing.

### T01.01.b · The plan for four weeks

| Day | Block (25 to 45 minutes) |
|---|---|
| Monday | maths round: 8 questions in 20 minutes |
| Tuesday | coding: one CSES problem, 45 minutes |
| Wednesday | a game aloud, recorded on the phone |
| Thursday | repeat the mistakes of the previous week, *with changed numbers* |
| Friday | a hard puzzle without a clock |
| every second Sunday | mock interview with another person |

**A maths round.** Set the clock to 20 minutes, without a calculator:

1. 47 × 53
2. 17% of 350
3. What rise makes up for a 20% loss?
4. Three coins: chance of at least two heads?
5. How many zeros are there at the end of 25! ?
6. Average number of rolls until the first 6?
7. Two dice: chance that the larger number is 4?
8. √200 to one decimal place

<details class="spoiler">
<summary>Solutions with the quick way</summary>

1. 50² − 3² = **2,491**
2. 35 + 24.5 = **59.5**
3. 1/0.8 = 1.25, so **25%**
4. Symmetry: "at least two heads" and "at least two tails" are equally likely, one of them always applies: **½**
5. Factors of 5: 5, 10, 15, 20 one each, 25 two: **6**
6. **6**
7. (4² − 3²)/36 = **7/36**
8. 14² = 196, plus 4/28 = 0.14: **14.1**

</details>

### The log

| Date | Question | Minutes | Hints | Result | Type of mistake | Again on, with a change |
|---|---|---|---|---|---|---|
| 5 Jan | larger of two dice is 4 | 3 | 0 | wrong (1/6) | counted order wrongly | 12 Jan: smaller number is 3 |

Four columns are decisive. **Hints** separates "solved" from "solved with help". **Type of mistake** shows after 20 lines what you really need to practise. **Again on** prevents you from remembering instead of understanding. And the **change** has to be real: a different number, a different question, or a different rule.

> [!why] A week, and changed
> Whoever sees the same question again on the next day mostly recalls the answer. After a week and with a changed rule you have to go through the train of thought again. This is what is tested in the interview.

### Exercises

**1.** In the dice game the other person sees the **larger** of the two dice before trading. You quote 7 at 7. Without calculating: do they earn more or less than with a random die?

<details class="answer">
<summary>Solution</summary>

More. The larger one says more about the total. For example "larger one is 1" determines the total as 2, and "larger one is 6" gives (2 × (7+8+9+10+11) + 12)/11 = 9.27 on average. In total they earn 64/36 = **1.78** per round instead of 1.5.

</details>

**2.** Verify the 0.667 for the quote 6 at 8.

<details class="answer">
<summary>Solution</summary>

A buys if die + 3.5 > 8: 5 (gain 0.5) and 6 (1.5). Sells if below 6: 1 (gain 1.5) and 2 (0.5). Total 4, divided by 6: **0.667**.

</details>

**3.** Fresh variation for the log line: two dice, chance that the *smaller* number is 3?

<details class="answer">
<summary>Solution</summary>

Both at least 3: 16. Both at least 4: 9. So **7/36**, the mirror image.

</details>

**4.** In the game with three rolls: how much is a fourth roll worth?

<details class="answer">
<summary>Solution</summary>

The value with three left is 4.667. So with four you keep only 5 and 6: (5 + 6)/6 + (4/6) × 4.667 = **4.944**.

</details>

### The whole program

Run it with `python learn/quant/topics/T01/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Two interview games worked out exactly, and what a hint is worth."""
from fractions import Fraction as F
from itertools import product

# Game 1: two dice, you may buy the total at a price. What changes if one player sees one die?
rolls = list(product(range(1, 7), repeat=2))
print("fair price of the total of two dice:", F(sum(a + b for a, b in rolls), 36))
for seen in (1, 3, 6):
    group = [a + b for a, b in rolls if a == seen]
    print(f"  after seeing a {seen}: {sum(group) / len(group)}")
for spread in (0, 1, 2):
    bid, ask = 7 - F(spread, 2), 7 + F(spread, 2)
    gain = sum(max(F(a) + F(7, 2) - ask, bid - a - F(7, 2), 0) for a in range(1, 7)) / 6
    print(f"  you quote {float(bid)} at {float(ask)}: the player who sees one die earns {float(gain):.3f} per round")

# Game 2: roll up to three times, keep the last roll. When do you stop?
value = F(7, 2)
print("\none roll left:", float(value))
for left in (2, 3):
    keep = [r for r in range(1, 7) if r > value]
    value = sum(max(F(r), value) for r in range(1, 7)) / 6
    print(f"{left} rolls left: keep {keep}, worth {float(value):.4f}")

# Game 3: the highest of two hidden cards wins; you see yours and may swap it once for a new one (cards 1 to 10, with replacement)
def win(limit_a, limit_b):
    def dist(limit):
        p = [F(0)] * 11
        for first in range(1, 11):
            if first >= limit:
                p[first] += F(1, 10)
            else:
                for second in range(1, 11):
                    p[second] += F(1, 100)
        return p
    a, b = dist(limit_a), dist(limit_b)
    return sum(a[i] * b[j] * (F(1) if i > j else F(1, 2) if i == j else 0) for i in range(1, 11) for j in range(1, 11))

print("\nswap below a limit: my chance against an opponent with limit 6")
print("  " + "  ".join(f"{k}: {float(win(k, 6)):.3f}" for k in range(4, 10)))
best = {k: max(range(1, 11), key=lambda m: win(m, k)) for k in range(1, 11)}
print("best answer to each limit of the opponent:", best)
```

</details>
