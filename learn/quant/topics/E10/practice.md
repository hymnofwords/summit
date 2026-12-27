# Practice · 21 problems

### Warm-up

**1.** 17 × 23 in your head? 0.98 × 450? 1/7 of 100?

<details class="answer">
<summary>Solution</summary>

20² − 3² = **391**; 450 − 9 = **441**; **14.29**.

</details>

**2.** You are asked for a market in the sum of two dice. Fair value? A sensible width?

<details class="answer">
<summary>Solution</summary>

**7**, for example 6.5 at 7.5. The standard deviation is 2.4; narrower if you may trade often, wider if the other side may know something.

</details>

**3.** Someone buys from you at 7.5. What do you do with the quote?

<details class="answer">
<summary>Solution</summary>

Move it **up** (say 6.8 at 7.8): you are short, and they may know something.

</details>

**4.** A bet: 60% for +100, 40% for −100, stake at most your 1,000. Expected value for a stake of 100? Would you stake everything?

<details class="answer">
<summary>Solution</summary>

**+20**. Not everything: 40% ruin. Kelly: 20% of your wealth.

</details>

### Core

**5.** A card is drawn (ace = 1 … king = 13). You quote its value. Fair value? What after the news "it is not a court card" (1–10)?

<details class="answer">
<summary>Solution</summary>

**7**; **5.5**.

</details>

**6.** Sum of three cards drawn from a pack with values 1 to 13. Fair value? One is shown: a 12. New value?

<details class="answer">
<summary>Solution</summary>

21. 12 + 2 × (364 − 12)/51 = 12 + 2 × 6.90 = **25.8**.

</details>

**7.** Your market is 25 at 27 in this game, fair 25.8. A partner sells to you at 25. You believe with 30% that they know a card (and it is low: value on average 3 lower than you think). New fair value?

<details class="answer">
<summary>Solution</summary>

25.8 − 0.3 × 3 = **24.9**. You bought at 25 what is now worth 24.9. That is why 25 was a poor bid for a fair value of 25.8 with an informed counterparty.

</details>

**8.** With utility ln(W), W = 1,000: what is the certain equivalent of a 50:50 bet on +300/−300?

<details class="answer">
<summary>Solution</summary>

√(1,300 × 700) = 954: **−46**. Approximation: −variance/(2W) = −45.

</details>

**9.** You hold 5 units, each unit has a standard deviation of 4 up to the settlement, risk aversion γ = 0.01. By how much do you lower both quotes?

<details class="answer">
<summary>Solution</summary>

γσ² × 5 = 0.01 × 16 × 5 = **0.8**.

</details>

**10.** How many shares change hands in a day for a company with a market value of 50 billion, price 100?

<details class="answer">
<summary>Solution</summary>

500 million shares; yearly turnover of about once: 500 m/250 = **2 million a day**, 200 million in money. State the assumption (once a year), then the number.

</details>

**11.** 40% chance that the hidden number is 10, otherwise uniform on 0 to 6. Fair value? The holder of information offers to sell to you at 5. Trade?

<details class="answer">
<summary>Solution</summary>

4 + 0.6 × 3 = **5.8**. If they know the number, they only sell at 5 when it is below 5: then on average 2.5. **No.**

</details>

**12.** You may play a game with a value of +1 and a standard deviation of 30 for 20 rounds or 2,000. Chance of a loss at the end?

<details class="answer">
<summary>Solution</summary>

z = √20/30 = 0.15: **44%**; √2000/30 = 1.49: **6.8%**.

</details>

### Hard

**13.** 1 in 5 traders is informed and knows whether a contract is worth 0 or 100 (prior ½). They trade only profitably; the others buy or sell at random. What are bid and ask at zero profit?

<details class="answer">
<summary>Solution</summary>

Ask: P(100 | buy) = 0.6/(0.6 + 0.4) → **60**; bid **40**.

</details>

**14.** After a purchase you quote anew. New ask?

<details class="answer">
<summary>Solution</summary>

Odds 1.5 × 1.5 = 2.25: **69.2**; bid: back to **50**.

</details>

**15.** You sell one unit at the ask of 60 and one is bought from you at 40 by the same uninformed person. Profit 20. In a market with the informed fraction 20%, how much of the half-spread of 10 do you keep on average?

<details class="answer">
<summary>Solution</summary>

**Nothing**: it covers exactly the loss to the informed: 0.2 × ½ × (−40) + 0.8 × ½ × (+10) = −4 + 4 per customer (for sales at the ask; per side).

</details>

**16.** An auction: the good is worth V to you, uniform on 0 to 100 and unknown; the seller accepts your bid if it is above V. The good is worth 1.5·V to you. What do you bid?

<details class="spoiler">
<summary>Hint</summary>

What is V on average, *given* that your bid b is accepted?

</details>

<details class="answer">
<summary>Solution</summary>

b/2. Then worth 0.75b to you and it costs b. Bid **0**. Whoever calculates with the average of 50 (worth 75) forgets what acceptance reveals.

</details>

**17.** You bid in a sealed auction where the highest bid wins and pays its bid. Values are uniform on 0–100, private, 4 bidders. Your value is 80. Bid?

<details class="answer">
<summary>Solution</summary>

(n − 1)/n × 80 = **60**. You bid the expected second-highest value, given that yours is the highest.

</details>

### Interview

**18.** *"Make me a market on the number of petrol stations in Germany."*

<details class="answer">
<summary>Solution</summary>

84 million people, about 50 million cars, one filling every 2 weeks of about 40 litres: 25 million fillings a week, 3.6 million a day. A station serves perhaps 250 a day: about 14,000. Market: **10,000 at 19,000**, "I'll narrow it when you have traded." (The real number is around 14,000.)

</details>

**19.** *"I pay you the square of a die roll. Price? And one option to roll again?"*

<details class="answer">
<summary>Solution</summary>

91/6 = **15.17**. With a reroll: keep 16, 25, 36: ½ × 25.67 + ½ × 15.17 = **20.4**.

</details>

**20.** *"I offer you 2:1 against rain tomorrow. How much do you stake with a wealth of 10,000 if you believe in 40%?"*

<details class="answer">
<summary>Solution</summary>

Edge: 0.4 × 2 − 0.6 = +0.2. Kelly 0.2/2 = 10%: 1,000. In practice half of it, **500**, since the 40% is itself an estimate.

</details>

**21.** *"What is the probability that the sun will rise tomorrow? Quote a market for a contract paying 100."*

<details class="answer">
<summary>Solution</summary>

Not 100 at 100. "99.9 at 100." The question tests whether you know that nobody sells at 100 without a reason, and that you bear the risk of *settlement* (who pays if not?).

</details>
