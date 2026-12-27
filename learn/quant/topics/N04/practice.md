# Practice · 10 problems

### Warm-up

**1.** S = 50, u = 1.2, d = 0.9, r = 0 for one step. q? Call with strike 50?

<details class="answer">
<summary>Solution</summary>

0.1/0.3 = ⅓; ⅓ × 10 = **3.33**.

</details>

**2.** How many shares does the hedge need? Loan?

<details class="answer">
<summary>Solution</summary>

10/15 = **⅔**; −30.

</details>

**3.** With R = 1.02. q? Call?

<details class="answer">
<summary>Solution</summary>

0.12/0.3 = 0.4; 4/1.02 = **3.92**.

</details>

### Core

**4.** Two steps from S = 100, u = 1.1, d = 0.9, r = 0. European put with strike 100?

<details class="answer">
<summary>Solution</summary>

q = ½. Ends 121, 99, 81: 0, 1, 19: ¼(2 × 1 + 19) = **5.25**.

</details>

**5.** The same American?

<details class="answer">
<summary>Solution</summary>

After down 90: hold 10, exercise 10: equal. **5.25**. With interest exercising would win.

</details>

**6.** The bank says the option is at 5, you calculate 5.25. Trade?

<details class="answer">
<summary>Solution</summary>

Buy the put and hedge it by the tree: delta (0.5 − 10)/20 = −0.475, so buy 0.475 shares. Earns **0.25** – *if* the tree is right.

</details>

**7.** u and d for σ = 25%, monthly steps (CRR)?

<details class="answer">
<summary>Solution</summary>

e^{0.25·√(1/12)} = **1.0748** and 0.9304.

</details>

**8.** What goes wrong if d > R?

<details class="answer">
<summary>Solution</summary>

Then the share beats the bank in every case: **arbitrage**, q would be negative.

</details>

**9.** The price from the tree jumps back and forth between n = 50 and 51 steps. Remedy?

<details class="answer">
<summary>Solution</summary>

Average both, or place the strike on a node, or replace the last step by Black–Scholes.

</details>

### Interview

**10.** *"The true probability of 'up' is 99%. Why does it not enter the price?"*

<details class="answer">
<summary>Solution</summary>

Since the hedge works in *both* cases. Whoever believes in 99% should buy the share, not doubt the option price.

</details>
