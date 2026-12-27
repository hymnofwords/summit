# Practice · 21 problems

### Warm-up

**1.** From calm, a market stays calm with 0.9; from wild, it stays wild with 0.7. Long-run share of calm days?

<details class="answer">
<summary>Solution</summary>

Flows balance: 0.1·c = 0.3·w → c = **¾**.

</details>

**2.** How long does a wild phase last on average?

<details class="answer">
<summary>Solution</summary>

1/0.3 = **3.3 days**.

</details>

**3.** Today calm. Chance of wild in two days?

<details class="answer">
<summary>Solution</summary>

0.9 × 0.1 + 0.1 × 0.7 = **16%**.

</details>

**4.** Each row of a transition matrix sums to 1. The columns too?

<details class="answer">
<summary>Solution</summary>

Not in general. If they do, the uniform distribution is a stationary one.

</details>

### Core

**5.** A fair game: you have 3, the opponent 7, stakes of 1. Chance that you win everything? Average length?

<details class="answer">
<summary>Solution</summary>

Fair: 3/10 = **30%**. Length 3 × 7 = **21** rounds.

</details>

**6.** The same, but you win each round with 0.45.

<details class="spoiler">
<summary>Hint</summary>

h(x) = (1 − r^x)/(1 − r^{10}), r = q/p.

</details>

<details class="answer">
<summary>Solution</summary>

r = 1.2222: (1 − 1.826)/(1 − 7.438) = **12.8%**.

</details>

**7.** Average number of tosses until HTH?

<details class="answer">
<summary>Solution</summary>

The pattern equals itself at length 1 (H) and 3: 2 + 8 = **10**.

</details>

**8.** A frog jumps on the corners of a triangle, each time to one of the two others at random. On average how many jumps until it returns to the start?

<details class="answer">
<summary>Solution</summary>

Long-run share ⅓, so the return time is **3**.

</details>

**9.** A knight wanders at random over a chessboard. Average time until its return to the corner?

<details class="spoiler">
<summary>Hint</summary>

Long-run share is proportional to the number of possible moves; the sum over all squares is 336.

</details>

<details class="answer">
<summary>Solution</summary>

From the corner 2 moves: 336/2 = **168**.

</details>

**10.** Ratings: A stays A 90%, falls to B 10%. B rises to A 10%, stays 80%, defaults 10%. Average time to default from A? From B?

<details class="spoiler">
<summary>Hint</summary>

t_A = 1 + 0.9t_A + 0.1t_B.

</details>

<details class="answer">
<summary>Solution</summary>

t_A = 10 + t_B; t_B = 1 + 0.1t_A + 0.8t_B → 0.2t_B = 1 + 1 + 0.1t_B → t_B = **20**, t_A = **30**.

</details>

**11.** Chance that a company starting at A defaults within two years? Three?

<details class="answer">
<summary>Solution</summary>

Two: 0.1 × 0.1 = **1%**. Three: + (0.9 × 0.1 × 0.1 + 0.1 × 0.8 × 0.1) = 0.009 + 0.008: **2.7%**. The risk per year *rises* for a good borrower.

</details>

**12.** You may roll a die up to three times and take the last result. Value?

<details class="answer">
<summary>Solution</summary>

3.5; 4.25; ⅓ × 5.5 + ⅔ × 4.25 = **4.67**.

</details>

**13.** You see 10 offers one after the other in random order and can accept each only at once. How do you get the best one most often?

<details class="spoiler">
<summary>Hint</summary>

Let the first k go by, then take the first that beats all of them.

</details>

<details class="answer">
<summary>Solution</summary>

P(k) = (k/10)·Σ_{j=k}^{9} 1/j: for k = 3: 0.3 × (1/3 + … + 1/9) = **39.9%**, the maximum. For many offers: let 1/e = 37% go by.

</details>

### Hard

**14.** A price walks ±1. You are long at 0 with a stop at −2 and a target at +5. Average result, chance of the target, average duration? What if the walk has up-probability 0.52?

<details class="answer">
<summary>Solution</summary>

Fair: 2/7 = 28.6%, average **0**, duration 10. With 0.52: r = 0.923: (1 − r²)/(1 − r⁷) = **34.5%**; average 7 × 0.345 − 2 = **+0.41**. Stop and target do not create an edge. They only reshape one.

</details>

**15.** A queue gains an order with probability 0.4 and loses one with 0.6 per step (not below 0; at 0 with 0.6 nothing happens). Long-run distribution? Average length?

<details class="answer">
<summary>Solution</summary>

π_k = (1 − ρ)ρ^k with ρ = 2/3: **P(empty) = ⅓**, average ρ/(1 − ρ) = **2**.

</details>

**16.** American option on a 2-step tree: S = 100, u = 1.2, d = 0.8, no interest, put with strike 105. Value? Exercise early?

<details class="spoiler">
<summary>Hint</summary>

q = ½. Work from behind.

</details>

<details class="answer">
<summary>Solution</summary>

End: 144, 96, 64 → 0, 9, 41. After up: 4.5 (exercise 0). After down (80): hold 25, exercise 25: equal. Today: ½ × 4.5 + ½ × 25 = **14.75**, exercising now gives 5. So hold.

</details>

**17.** In the HH problem you are paid 1 for each toss needed. You may stop at any time and take the number of tosses, but if HH appears you get nothing. Fair coin. Stop when?

<details class="spoiler">
<summary>Hint</summary>

State: number of tosses n, last toss H or T. Compare n with going on.

</details>

<details class="answer">
<summary>Solution</summary>

After T, one more toss is always safe: go on. After H at n: one toss more gives HH (nothing) with ½, or T with n + 1, after which you go on. Let V be the value with last toss T at n; from T at n you go to T at n + 1 or H at n + 1. For n large, stopping at H is right when n ≥ ½·V_T(n + 1); V_T(n) = ½V_T(n + 1) + ½·max(n + 1, ½V_T(n + 2)). Suppose always stop at H: V_T(n) = Σ 2^{−k}(n + k) = n + 2. Then compare n with ½(n + 3): stop if **n ≥ 3**.

</details>

### Interview

**18.** *"A drunk stands one step from a cliff. Each step: away with ⅔, towards with ⅓. Chance of falling?"*

<details class="answer">
<summary>Solution</summary>

f = ⅓ + ⅔f²: f = 1 or **½**. The smaller is right.

</details>

**19.** *"A gambler with 1 doubles or loses with 50:50 and stops at 1,024. Chance?"*

<details class="answer">
<summary>Solution</summary>

Fair: 1/1,024 whatever the strategy, bold or timid.

</details>

**20.** *"Amoeba: each minute it dies, stays, becomes 2 or becomes 3, all with ¼. Chance that the population dies out?"*

<details class="answer">
<summary>Solution</summary>

p = ¼(1 + p + p² + p³) → (p − 1)(p² + 2p − 1) = 0: **√2 − 1 = 41.4%**.

</details>

**21.** *"Red and black cards, 26 each, face down. You turn them one by one: +1 for red, −1 for black, and may stop whenever you like. What is the value? Try with 2 red and 2 black."*

<details class="spoiler">
<summary>Hint</summary>

At worst you play to the end: 0. So never stop at a minus.

</details>

<details class="answer">
<summary>Solution</summary>

V(r, b) = max(0, r/(r+b)·(1 + V(r−1, b)) + b/(r+b)·(−1 + V(r, b−1))), where the value counts what is still to come. V(1,1) = ½, V(2,1) = ⅔·(3/2) + ⅓(−1 + 2) = 4/3, V(1,2) = max(0, ⅓(1 + 0) + ⅔(−1 + ½)) = 0. So V(2,2) = ½(1 + 0) + ½(−1 + 4/3) = **⅔**. For 26 + 26 the program gives 2.62.

</details>
