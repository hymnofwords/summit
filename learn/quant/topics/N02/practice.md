# Practice · 10 problems

### Warm-up

**1.** S = 100, K = 100, r = 4%, one year, call 9. Put by parity?

<details class="answer">
<summary>Solution</summary>

9 − 100 + 100e^{−0.04} = **5.08**.

</details>

**2.** Lower bound of a European call S = 60, K = 50, r = 5%, half a year?

<details class="answer">
<summary>Solution</summary>

60 − 48.77 = **11.23**.

</details>

**3.** How do you build a share from options and cash?

<details class="answer">
<summary>Solution</summary>

Buy the call, sell the put, invest K·e^{−rT}.

</details>

### Core

**4.** Call 7, put 4, S = 52, K = 50, r = 0. Arbitrage?

<details class="answer">
<summary>Solution</summary>

C − P = 3, S − K = 2: the call is 1 too dear. Sell the call, buy the put, buy the share: pay 49, receive 50 for certain: **+1**.

</details>

**5.** With a dividend of 2 (present value) paid before expiry, S = 52, K = 50, r = 0: C − P?

<details class="answer">
<summary>Solution</summary>

52 − 2 − 50 = **0**.

</details>

**6.** Show that a European call price must be convex in the strike.

<details class="answer">
<summary>Solution</summary>

If the middle one cost more than the average of the outer ones, then buying both outer and selling two middle ones brings money today and pays ≥ 0 at the end.

</details>

**7.** Why does one never exercise an American call without dividends early?

<details class="answer">
<summary>Solution</summary>

Alive it is worth at least S − Ke^{−rT} > S − K. Exercising pays the strike too early and gives up the protection.

</details>

**8.** And the American put?

<details class="answer">
<summary>Solution</summary>

Deep in the money the interest on K is worth more than the rest of the insurance. Extreme: S = 0: exercise **at once**.

</details>

**9.** A box: long call 90, short call 110, short put 90, long put 110. Value with r = 5%, one year?

<details class="answer">
<summary>Solution</summary>

Always pays 20: 20e^{−0.05} = **19.02**. A loan in disguise.

</details>

### Interview

**10.** *"The call is worth more if the share rises on average faster. So the price of a call must depend on the expected return?"*

<details class="answer">
<summary>Solution</summary>

No: the expected return is already contained in the share price, and the hedge removes it (N04, N05).

</details>
