# Practice · 23 problems

### Warm-up

**1.** Of 200 trades, 80 were in the morning, and 28 of these lost money. In all, 60 lost money. What is P(loss | morning), and what is P(morning | loss)?

<details class="answer">
<summary>Solution</summary>

28/80 = **35%** and 28/60 = **47%**. The same 28, two different denominators.

</details>

**2.** P(A) = 0.5, P(B) = 0.4, P(A and B) = 0.2. Independent? Exclusive?

<details class="answer">
<summary>Solution</summary>

0.5 × 0.4 = 0.2: **independent**. Not exclusive, since both can happen. (Exclusive events with positive probabilities are *never* independent: if one happens, the other cannot.)

</details>

**3.** Two cards are drawn without replacement. What is the chance that both are aces?

<details class="answer">
<summary>Solution</summary>

4/52 × 3/51 = **1/221**.

</details>

**4.** A signal is right 60% of the time on quiet days (80% of days) and 45% on wild days. How often is it right overall?

<details class="answer">
<summary>Solution</summary>

0.8 × 0.60 + 0.2 × 0.45 = **0.57**.

</details>

**5.** Odds of 3 to 1 against. Which probability is that? And what are the odds in favour of an event with probability 0.2?

<details class="answer">
<summary>Solution</summary>

¼; 0.2 : 0.8 = **1 : 4**.

</details>

### Core

**6.** A disease occurs in 1 of 500 people. A test finds 98% of the sick and gives a false alarm for 3% of the healthy. You test positive. What is the chance that you are sick?

<details class="spoiler">
<summary>Hint</summary>

Odds before × strength of evidence.

</details>

<details class="answer">
<summary>Solution</summary>

Odds 1 : 499, strength 0.98/0.03 = 32.7: odds 0.0655, so **6.1%**. Per 100,000 people: 196 real alarms against 2,994 false ones.

</details>

**7.** A second, independent test is positive too. Now?

<details class="answer">
<summary>Solution</summary>

0.0655 × 32.7 = 2.14: **68%**.

</details>

**8.** Three machines make 50%, 30% and 20% of the parts, with 1%, 2% and 4% defective. A part is defective. From which machine does it most likely come, and with what chance?

<details class="answer">
<summary>Solution</summary>

Weights: 0.005, 0.006, 0.008, sum 0.019. From the **third**, with 8/19 = **42%**, although it makes the fewest.

</details>

**9.** A dealer believes that 20% of customers know the outcome. The informed always buy if the news is good and always sell if it is bad; the others buy or sell with ½. Good and bad news are equally likely. Someone buys. What is the chance that the news is good?

<details class="answer">
<summary>Solution</summary>

P(buy | good) = 0.2 + 0.8 × ½ = 0.6. P(buy | bad) = 0.4. So **60%**. That is why the dealer raises the price after a purchase.

</details>

**10.** And after two purchases in a row (different customers)?

<details class="answer">
<summary>Solution</summary>

Odds (0.6/0.4)² = 2.25: **69%**.

</details>

**11.** A strategy "works" in 10% of all cases you research. A working one passes your test with 80%, a worthless one with 5%. One passes. What is the chance that it works? What if only 1% of ideas work?

<details class="answer">
<summary>Solution</summary>

0.08/(0.08 + 0.045) = **64%**. With 1%: 0.008/(0.008 + 0.0495) = **14%**. A test tells you little without the base rate of ideas.

</details>

**12.** P(rain) = 0.3. If it rains, a bus is late with 0.5, otherwise with 0.1. The bus is on time. What is the chance of rain?

<details class="answer">
<summary>Solution</summary>

0.3 × 0.5/(0.15 + 0.7 × 0.9) = 0.15/0.78 = **19%**.

</details>

**13.** You roll two dice and hear: "at least one six". What is the chance of two sixes?

<details class="answer">
<summary>Solution</summary>

11 outcomes have at least one six, one has two: **1/11**.

</details>

**14.** You roll a red and a blue die and hear: "the red one is a six". Now?

<details class="answer">
<summary>Solution</summary>

**1/6**. The news now names a die. This cuts the outcomes to 6 rather than 11.

</details>

### Hard

**15.** Two machines read a ticker. Each is right with 90%, independently, and otherwise reports one of 9 wrong tickers at random. Both report the same ticker. What is the chance that it is right?

<details class="spoiler">
<summary>Hint</summary>

P(both right) against P(both wrong *and the same*).

</details>

<details class="answer">
<summary>Solution</summary>

Right: 0.81. Both wrong and the same: 0.1 × 0.1 × 1/9 = 0.00111. So 0.81/0.8111 = **99.86%**. Agreement on *one of many* possible errors is strong evidence, provided that the errors are independent.

</details>

**16.** Ten coins: nine fair, one with two heads. You choose one at random and see k heads in a row. From which k on is the two-headed coin more likely than not?

<details class="answer">
<summary>Solution</summary>

Odds 1/9 × 2^k > 1 → k = **4** (16/9 = 1.78, so 64%).

</details>

**17.** A market is in state "calm" (70%) or "wild" (30%). Daily moves are ±1 in calm and ±1 or ±3 (half each) in wild. Yesterday's move was 1. Today's too. What is the chance of "wild", if the state has not changed?

<details class="answer">
<summary>Solution</summary>

Each move of size 1 has strength ½ for wild: 0.3 × ¼ : 0.7 = 0.075 : 0.7, so **9.7%**.

</details>

**18.** You believe a coin has P(heads) = 0.4, 0.5 or 0.6, each with probability ⅓. You see 7 heads in 10. Give the new probabilities.

<details class="spoiler">
<summary>Hint</summary>

The binomial coefficient is the same for all three and drops out.

</details>

<details class="answer">
<summary>Solution</summary>

0.4⁷ × 0.6³ = 0.000354; 0.5¹⁰ = 0.000977; 0.6⁷ × 0.4³ = 0.001792. Sum 0.003122: **11%, 31%, 57%**.

</details>

**19.** Simpson: strategy A wins 81 of 90 trades in calm markets and 2 of 10 in wild ones. B wins 10 of 10 and 27 of 90. Which is better in calm markets, in wild ones, and over all?

<details class="answer">
<summary>Solution</summary>

Calm: 90% against 100%. Wild: 20% against 30%. **B is better in both.** Overall A 83%, B 37%. A merely traded mostly in easy markets. Always compare within the groups.

</details>

### Interview

**20.** *"Three doors, one car. You choose one, the host opens another with a goat, and offers you a switch. What if the host does not know where the car is, and happened to open a goat?"*

<details class="spoiler">
<summary>Hint</summary>

Which cases does the news exclude?

</details>

<details class="answer">
<summary>Solution</summary>

A host who knows: switching wins **2/3**, since your first choice remains right with ⅓ and his action tells you nothing about it. An ignorant host: of the three equally likely cases (car behind yours, behind his, behind the third) the news excludes the second. The other two are equal: **½**. The same picture, but another way in which the news arose.

</details>

**21.** *"A family has two children. One of them is a boy born on a Tuesday. What is the chance of two boys?"* (You learned it by asking "is one of them a boy born on a Tuesday?")

<details class="answer">
<summary>Solution</summary>

14 × 14 combinations. With at least one Tuesday boy: 14 + 14 − 1 = 27. Two boys among them: 7 + 7 − 1 = 13. **13/27 ≈ 48%**. The rarer the feature, the more it singles out one child, and the closer to ½.

</details>

**22.** *"You have a coin with unknown bias. Produce a fair toss."*

<details class="answer">
<summary>Solution</summary>

Toss twice. HT → "heads", TH → "tails", otherwise repeat. Both have probability p(1 − p), regardless of p. Average number of tosses: 1/(p(1 − p)), so 4 for a fair one and 11 for p = 0.9.

</details>

**23.** *"I have two envelopes, one with twice as much as the other. You open one and see 100. Swap? 'The other holds 50 or 200, half each, so on average 125.' What is wrong?"*

<details class="answer">
<summary>Solution</summary>

"Half each" is wrong for a *given* amount. It would have to hold for every amount, and no distribution of the envelopes can do that (it would not sum to 1). You need a prior: how likely is the pair (50, 100) compared with (100, 200)? With a sensible one, swap for small amounts and stay with large ones.

</details>
