# Practice · 8 problems

### Warm-up

**1.** State variance 2 (prediction), measurement noise 6. Gain? Prediction 10, measurement 14. New estimate, variance?

<details class="answer">
<summary>Solution</summary>

0.25; **11**; **1.5**.

</details>

**2.** What does a gain near 1 mean?

<details class="answer">
<summary>Solution</summary>

Trust the **measurement**.

</details>

### Core

**3.** Local level: process noise q = 1, measurement r = 9. Steady prediction variance P?

<details class="spoiler">
<summary>Hint</summary>

P = P·r/(P + r) + q.

</details>

<details class="answer">
<summary>Solution</summary>

P² − P − 9 = 0 → **3.54**; gain 0.28.

</details>

**4.** Which exponential average corresponds to it?

<details class="answer">
<summary>Solution</summary>

Weight **0.28** on the newest value: average age about 2.5 steps.

</details>

**5.** Three independent measurements 10, 12, 11 with variances 4, 4, 1, no prior. Best combination?

<details class="answer">
<summary>Solution</summary>

(2.5 + 3 + 11)/(1.5) = **11**; variance 0.67.

</details>

**6.** Innovations have a positive autocorrelation. What does it tell you?

<details class="answer">
<summary>Solution</summary>

The filter is **too slow**: q too small.

</details>

**7.** Hedge ratio by filter and by smoother. Which one may the backtest use?

<details class="answer">
<summary>Solution</summary>

The **filter**; the smoother knows the future.

</details>

### Interview

**8.** *"Why does the covariance not depend on the data?"*

<details class="answer">
<summary>Solution</summary>

In the linear normal model it only depends on the noise and the timing. That is a weakness: after a surprise the filter does not become less certain.

</details>
