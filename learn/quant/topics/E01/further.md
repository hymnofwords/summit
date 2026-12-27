# Going further · One lecture, one problem set, one unseen question

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### How to use this sheet

Five lessons on counting are over. Do you *master* counting now, or only our examples? Test yourself with material from people who do not know our lessons. MIT publishes its course 18.05 complete with solutions.

| Our lesson | Read there | Practise there |
|---|---|---|
| E01.01 outcomes and events | Class 1b reading, section 2.2 | Problem Set 1, problem 3 (b) |
| E01.02 sum and product | Class 1b reading, section 2.3 | Class 1, board questions 2 and 3 |
| E01.03 permutations and combinations | Class 1b reading, section 2.4 | Problem Set 1, problem 1 |
| E01.04 with replacement | Class 1, DNA questions | Problem Set 1, problem 3 (c), birthdays |
| E01.05 overlaps and the opposite | Class 1b reading, section 2.3 | Class 1, board question 1 |
| all together, unseen | nothing beforehand | Exam 1 review problems, problem 2 |

**The order.** Reading (30 minutes). Then the class questions without solutions. Two days later Problem Set 1. A week later the exam question, with a clock and without notes. Only then compare with the published solutions.

### One of their questions, worked through

How probable is a poker hand with *exactly one pair*? The class sheet lets you guess first: under 5%, …, over 40%.

A hand is a *set* of 5 out of 52 cards. Build it in steps, so that every hand arises exactly once:

1. the rank of the pair: 13
2. two of its four suits: C(4, 2) = 6
3. three **different** other ranks: C(12, 3) = 220
4. a suit for each of the three: 4³ = 64

13 × 6 × 220 × 64 = 1,098,240 of 2,598,960, so **42%**.

The usual mistake is in step 3: 12 × 11 × 10 instead of C(12, 3). Then the same hand is counted 6 times, since the three single cards have no order. The result would be 254%: a good reason always to check whether a probability is below 1.

**Check with a small pack.** You cannot list all hands on paper, but the computer can with 5 ranks and 4 cards per hand:

```output
small pack, 20 cards, hands of 4: formula 2880 listing 2880
```

The same recipe, calculated and listed: the same number. So the recipe is right, not just the arithmetic.

### An unseen question

Solve this one yourself, without looking for a similar example. Write down the time.

> [!pause] Fresh question
> There are 8 shares: 4 banks, 3 miners and 1 airline. You choose 4 of them. In how many selections is at least one bank *and* at least one miner?

<details class="spoiler">
<summary>Solution</summary>

All: C(8, 4) = 70. Without a bank: all 4 from the 3 miners and the airline, 1 way. Without a miner: 4 from the 4 banks and the airline, C(5, 4) = 5. Without both: impossible, there is only one airline. So 70 − 1 − 5 = **64**.

*Tempting and wrong:* choose a bank (4), a miner (3), then any two of the remaining 6 (15), that gives 180. More than all 70! The selection with banks A and B is counted once with A as "the" bank and once with B.

</details>

### What you write down

For each question one line: source, date, minutes, right or wrong, *type* of mistake (order counted, double counting, forgotten case, arithmetic), and the date of the next attempt with **changed numbers**. A question counts as mastered when a fresh variation succeeds a week later without help.

> [!why] Offline
> The reading, the problem sets and their solutions are PDF files. Download them once. The two programs of this sheet need no network.

### Exercises

**1.** Two different pairs in 5 cards: 13 × C(4,2) × 12 × C(4,2) × 44 gives 247,104. What is wrong?

<details class="answer">
<summary>Solution</summary>

The two pairs have no order: "kings and sevens" is the same as "sevens and kings". So C(13, 2) = 78 instead of 13 × 12 = 156. Right: 78 × 36 × 44 = **123,552**, about 4.75%.

</details>

**2.** How many ways are there to order the letters of TRADER, and in how many are the two R next to each other?

<details class="answer">
<summary>Solution</summary>

6!/2! = **360**. Glue the two R together: 5! = **120**. So the probability is ⅓.

</details>

**3.** From 12 shares, 5 of them from one sector, you draw 4 at random. Probability of at least 3 from this sector?

<details class="answer">
<summary>Solution</summary>

C(5,3) × 7 + C(5,4) = 70 + 5 = 75 of C(12,4) = 495: **15.2%**.

</details>

### The whole program

Run it with `python learn/quant/topics/E01/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Counting: published types of question and a fresh one, each solved by formula and by listing everything."""
from itertools import combinations, product
from math import comb

deck = [(r, s) for r in range(13) for s in range(4)]
one_pair_formula = 13 * comb(4, 2) * comb(12, 3) * 4**3
print("poker hand with exactly one pair:", f"{one_pair_formula:,} of {comb(52, 5):,} = {one_pair_formula / comb(52, 5):.4f}")
small = [(r, s) for r in range(5) for s in range(4)]        # listing works for a small pack: 5 ranks, hands of 4
listed = sum(sorted([r for r, _ in h].count(k) for k in set(r for r, _ in h)) == [1, 1, 2] for h in combinations(small, 4))
print("small pack, 20 cards, hands of 4: formula", 5 * comb(4, 2) * comb(4, 2) * 4**2, "listing", listed)

print("\nfresh question: 8 shares from 3 sectors (4 banks, 3 miners, 1 airline); choose 4, at least one bank and at least one miner")
names = ["B"] * 4 + ["M"] * 3 + ["A"]
listed = sum("B" in h and "M" in h for h in combinations(names, 4))
print("  listing:", listed, "| total", comb(8, 4), "- no bank", comb(4, 4), "- no miner", comb(5, 4), "+ neither", 0, "=", comb(8, 4) - comb(4, 4) - comb(5, 4))
wrong = 4 * 3 * comb(6, 2)
print("  tempting: pick a bank, a miner, then any two:", wrong)
```

</details>
