# Practice · 11 problems

### Warm-up

**1.** ∫₀² (3x² + 1) dx? ∫₁^e 1/x dx? ∫₀^∞ e^{−3x} dx?

<details class="answer">
<summary>Solution</summary>

**10**; **1**; **⅓**.

</details>

**2.** Sum 1 + 2 + … + 200? 1 + ½ + ¼ + …?

<details class="answer">
<summary>Solution</summary>

**20,100**; **2**.

</details>

**3.** Order flow 100·t per hour over 4 hours. Total?

<details class="answer">
<summary>Solution</summary>

50 × 16 = **800**.

</details>

### Core

**4.** ∫₀^∞ x·e^{−x} dx? ∫₀^1 x·e^{x²} dx?

<details class="answer">
<summary>Solution</summary>

**1** (by parts); (e − 1)/2 = **0.859** (substitute u = x²).

</details>

**5.** Average of S_t over a year if S_t = 100e^{0.05t}?

<details class="answer">
<summary>Solution</summary>

100(e^{0.05} − 1)/0.05 = **102.54**.

</details>

**6.** A rent of 5 per year is paid continuously for 10 years at an interest of 4%. Value today?

<details class="answer">
<summary>Solution</summary>

5(1 − e^{−0.4})/0.04 = **41.2**.

</details>

**7.** Trapezoid rule for ∫₀^1 x² dx with 2 and 4 intervals. Error? With 8?

<details class="answer">
<summary>Solution</summary>

0.375, 0.34375; errors 0.0417, 0.0104: a **quarter** each time. With 8: 0.0026.

</details>

**8.** d/dx ∫₀^{x²} cos t dt?

<details class="answer">
<summary>Solution</summary>

**2x·cos(x²)**.

</details>

### Hard

**9.** ∫_{−∞}^{∞} e^{−x²/2} dx: show that it is √(2π).

<details class="spoiler">
<summary>Hint</summary>

Square it and use polar coordinates.

</details>

<details class="answer">
<summary>Solution</summary>

I² = ∫₀^{2π}∫₀^∞ e^{−r²/2} r dr dφ = 2π × 1. So I = **√(2π)**.

</details>

**10.** ∫₀^1 1/√x dx converges, ∫₀^1 1/x dx does not. What does this mean for a numerical integral?

<details class="answer">
<summary>Solution</summary>

The first is 2, though the function is unlimited. A grid that hits 0 breaks down; substitute x = u²: ∫₀^1 2 du.

</details>

### Interview

**11.** *"Sum 1/(1·2) + 1/(2·3) + … + 1/(99·100)?"*

<details class="answer">
<summary>Solution</summary>

Telescope: 1 − 1/100 = **0.99**.

</details>
