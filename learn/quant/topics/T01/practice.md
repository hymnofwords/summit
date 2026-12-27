# Practice · 34 problems

### Mental arithmetic: 60 seconds each

**1.** 48 × 52. 3.5% of 840. 1/0.96 roughly. √250. 2^{20} roughly.

<details class="answer">
<summary>Solution</summary>

50² − 2² = **2,496**; **29.4**; **1.042**; **15.8**; **1.05 million**.

</details>

**2.** A fall of 20%: which rise makes up for it? And after 45%?

<details class="answer">
<summary>Solution</summary>

**25%**; 1/0.55 = 1.818: **82%**.

</details>

**3.** A share with 32% yearly volatility: typical daily move? Per week?

<details class="answer">
<summary>Solution</summary>

32/16 = **2%**; 32/7.2 = **4.4%**.

</details>

**4.** 7% a year: how long until doubling? 2% a month?

<details class="answer">
<summary>Solution</summary>

Rule of 72: **10 years**; 36 months = **3 years**.

</details>

**5.** 37/64 as a decimal? 5/7?

<details class="answer">
<summary>Solution</summary>

**0.578**; **0.714**.

</details>

**6.** 0.99^{100}? 1.01^{70}?

<details class="answer">
<summary>Solution</summary>

e^{−1} ≈ **0.37**; ≈ **2.0**.

</details>

**7.** Bid 99.96, ask 100.02, fee 1 bp each way. Cost of buying and selling 50,000 worth?

<details class="answer">
<summary>Solution</summary>

Spread 6 bp + 2 bp = 8 bp: **40**.

</details>

### Sequences and numbers

**8.** 2, 6, 12, 20, 30, …

<details class="answer">
<summary>Solution</summary>

n(n + 1): **42**.

</details>

**9.** 1, 11, 21, 1211, 111221, …

<details class="answer">
<summary>Solution</summary>

Read aloud the previous one: "three ones, two twos, one one": **312211**.

</details>

**10.** What is the last digit of 7^{100}?

<details class="spoiler">
<summary>Hint</summary>

7, 9, 3, 1, …

</details>

<details class="answer">
<summary>Solution</summary>

Period 4: 100 is divisible by 4: **1**.

</details>

**11.** Sum of all numbers from 1 to 1,000 that are divisible by 3 or 5?

<details class="answer">
<summary>Solution</summary>

166,833 + 100,500 − 33,165 = **234,168**.

</details>

**12.** Clock: angle between the hands at 3:40?

<details class="answer">
<summary>Solution</summary>

Minute hand 240°, hour hand 110°: **130°**.

</details>

### Bounds and estimates

**13.** How much does all the gold in the world weigh, and how large a cube does it make? (About 210,000 tonnes, density 19.3.)

<details class="answer">
<summary>Solution</summary>

10,900 m³: a cube with an edge of **22 metres**.

</details>

**14.** How many trades a year does a market maker need who earns 0.2 bp per trade of 20,000, to pay costs of 20 million?

<details class="answer">
<summary>Solution</summary>

0.40 per trade: **50 million** a year, 200,000 a day.

</details>

**15.** Which is larger, e^π or π^e? Without a calculator.

<details class="spoiler">
<summary>Hint</summary>

Compare ln x/x at e and π.

</details>

<details class="answer">
<summary>Solution</summary>

ln x/x has its maximum at e. So 1/e > ln π/π → π > e·ln π → **e^π** is larger.

</details>

### Invariants

**16.** 8 × 8 board, two opposite corners removed. Can 31 dominoes cover it?

<details class="answer">
<summary>Solution</summary>

**No.** Both corners have the same colour, so 32 against 30 squares, while every domino covers one of each.

</details>

**17.** A chocolate bar of 6 × 8 pieces is broken along the lines into single pieces. How many breaks at least?

<details class="answer">
<summary>Solution</summary>

Each break makes one more piece: **47**, no matter how.

</details>

**18.** 13 green, 15 blue and 17 red chameleons. When two of different colour meet, both take the third colour. Can all become one colour?

<details class="spoiler">
<summary>Hint</summary>

Look at the differences modulo 3.

</details>

<details class="answer">
<summary>Solution</summary>

Every meeting changes each difference between colours by 0 or ±3. 13, 15, 17 have the remainders 1, 0, 2, all different; the end state would need two equal ones. **No.**

</details>

**19.** 25 horses, 5 per race, no clock. How many races to find the three fastest?

<details class="answer">
<summary>Solution</summary>

5 heats, one race of the winners (6), then a last race with: 2nd and 3rd of the fastest group, 1st and 2nd of the second one, 1st of the third: **7**.

</details>

**20.** 12 balls, one is heavier or lighter. How many weighings on a balance? Why can 2 never suffice?

<details class="answer">
<summary>Solution</summary>

**3**. Each weighing has 3 results, so 2 give 9 answers, but there are 24 possibilities (ball × heavier/lighter). 27 ≥ 24 is enough.

</details>

### Probability games

**21.** A contract pays the number shown by a die. Fair value? You learn that the number is even. New fair value? And after "odd"?

<details class="answer">
<summary>Solution</summary>

3.5; even: (2 + 4 + 6)/3 = **4**; odd: **3**. The average of the two is 3.5 again: news moves the value, but not on average.

</details>

**22.** Two players toss in turn, whoever first gets heads wins. Chance of the first?

<details class="answer">
<summary>Solution</summary>

p = ½ + ¼p: **2/3**.

</details>

**23.** You have a fair coin. How do you make an event with probability ⅓?

<details class="answer">
<summary>Solution</summary>

Toss twice: HH → yes, HT or TH → no, TT → repeat. P = ¼/(¾) = **⅓**.

</details>

**24.** Three people each think of a number between 1 and 10. Chance that two agree?

<details class="answer">
<summary>Solution</summary>

1 − 0.9 × 0.8 = **28%**.

</details>

**25.** A and B roll a die. A wins with the higher number, B with a tie or higher. Fair price for A's role, if the winner receives 1?

<details class="answer">
<summary>Solution</summary>

P(A higher) = 15/36 = **0.417**.

</details>

**26.** A bag has a million coins, one of which has two heads. You toss one ten times: all heads. Should you believe that it is the false one?

<details class="answer">
<summary>Solution</summary>

Odds 1,024 : 999,999 ≈ **0.1%**. No. From 20 heads on it is about 50:50.

</details>

**27.** A game: draw uniform numbers from (0, 1) and add them; you are paid the sum if you stop at or below 1, nothing above it. Stop from which sum on?

<details class="spoiler">
<summary>Hint</summary>

At sum s, one more draw: E = ∫₀^{1−s}(s + u)du.

</details>

<details class="answer">
<summary>Solution</summary>

That is (1 − s²)/2. Stop if s ≥ (1 − s²)/2 → s² + 2s − 1 ≥ 0 → **s ≥ √2 − 1 = 0.414**.

</details>

### Coding aloud

**28.** Maximum profit from one purchase and one later sale in a price list. Complexity?

<details class="spoiler">
<summary>Hint</summary>

Which single number about the past do you have to remember?

</details>

<details class="answer">
<summary>Solution</summary>

The lowest price so far. **O(n)** time, O(1) memory.

```python
def best(prices):
    low, gain = float("inf"), 0
    for p in prices:
        gain = max(gain, p - low)
        low = min(low, p)
    return gain
```

Say the edge cases: empty list, falling prices (0: no trade).

</details>

**29.** The median of a stream of numbers at any time?

<details class="answer">
<summary>Solution</summary>

Two heaps: a max-heap of the lower half, a min-heap of the upper. Keep the sizes within one of each other. Insert **O(log n)**, read O(1).

</details>

**30.** Average over the last k trades, streaming. Which trap lies in the running sum?

<details class="answer">
<summary>Solution</summary>

Queue plus sum, O(1) per step. **Rounding errors accumulate** over millions of additions and subtractions: recompute the sum now and then.

</details>

**31.** Two sorted lists of quotes with time stamps. For each trade find the last quote before it.

<details class="answer">
<summary>Solution</summary>

Two pointers, each moves only forward: **O(n + m)**. "Before" or "at the same time"? Ask! (B08, G04.)

</details>

**32.** Your function returns the pairs with a given sum in O(n²). Better?

<details class="answer">
<summary>Solution</summary>

A set: for each x look up whether s − x was already seen: **O(n)** time, O(n) memory. If the list is sorted: two pointers, O(1) memory.

</details>

### Working together

**33.** The interviewer says: "Are you sure about the 0.3?" You were. What do you do?

<details class="answer">
<summary>Solution</summary>

Not give in and not dig in: check aloud, by a **second way** or an edge case. "By symmetry it would have to be 0.3 for the other one too, and the sum is 1. Yes, I am sure." Or: "No, I forgot the case of a tie."

</details>

**34.** You do not get any further after 3 minutes. Which three sentences help?

<details class="answer">
<summary>Solution</summary>

"Let me take a smaller case first." – "What I have so far is …; what is missing is …." – "May I assume that …?"

</details>
