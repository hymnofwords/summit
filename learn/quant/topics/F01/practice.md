# Practice · 13 problems

### Warm-up

**1.** Returns: −8, −1, 0, 1, 1, 2, 3, 40. Mean? Median? Which one do you report?

<details class="answer">
<summary>Solution</summary>

38/8 = **4.75**; **1**. Both, and the 40 separately: one value supplies more than the whole mean (without it −0.29).

</details>

**2.** A database contains all funds that exist today, with their histories. What is missing, and in which direction does the average err?

<details class="answer">
<summary>Solution</summary>

The closed ones, mostly poor: too **high**.

</details>

**3.** "Funds with a high fee earned more last year." Experiment or observation? Name a third factor.

<details class="answer">
<summary>Solution</summary>

Observation. For example the asset class: hedge funds for commodities are expensive, and commodities rose.

</details>

**4.** 12 values, the largest is a typing error (ten times too large). What happens to mean, standard deviation, median, interquartile range?

<details class="answer">
<summary>Solution</summary>

The first two change strongly, the last two hardly.

</details>

### Core

**5.** Of 1,000 funds, 8% close each year, and the closed ones earned 5 points less than the rest in their last year. By how much does a list of survivors overstate the yearly average?

<details class="answer">
<summary>Solution</summary>

0.08 × 5 = **0.4 points** a year.

</details>

**6.** 2,000 shares over 250 days: 500,000 rows. All shares move with the market (average correlation 0.3). To how many independent rows per day does that correspond?

<details class="answer">
<summary>Solution</summary>

1/(0.3 + 0.7/2000) ≈ **3.3**. So 830 rows, not 500,000.

</details>

**7.** A survey asks traders: "How was your last year?" 30% answer. What do you do?

<details class="answer">
<summary>Solution</summary>

Do not use the average as it stands. Compare the known features of respondents and others; ask some of the silent ones again; give bounds: if the 70% had earned X.

</details>

**8.** You remove all days with moves above 5% "as outliers". What have you done?

<details class="answer">
<summary>Solution</summary>

Removed precisely the risk. Remove only *errors*, with proof for each one (second source).

</details>

**9.** The missing prices are those of days on which trading was halted. Why is filling with the last price dangerous?

<details class="answer">
<summary>Solution</summary>

They are not missing at random: halts occur around big news. The filled series looks calm, and a test could "trade" at a price at which nobody traded.

</details>

### Hard

**10.** Skill is N(0, 1), luck in a year N(0, 2). You take the top 10% of the year. What is their average skill? And their result next year?

<details class="spoiler">
<summary>Hint</summary>

E[skill | result] = result × 1/(1 + 4).

</details>

<details class="answer">
<summary>Solution</summary>

Average result of the top 10%: 1.755 × √5 = 3.92. Skill 3.92/5 = **0.78**; next year on average **0.78** instead of 3.92. (Not zero: they really are better than average.)

</details>

**11.** Hospital A has a death rate of 3%, B of 2%. A treats 80% severe cases (3.5%), B 20% severe ones (4%). Rate for mild cases? Where would you go?

<details class="answer">
<summary>Solution</summary>

A: (3 − 0.8 × 3.5)/0.2 = **1%**; B: (2 − 0.2 × 4)/0.8 = **1.5%**. A is better in *both* groups.

</details>

### Interview

**12.** *"Aeroplanes return with bullet holes, mostly in the wings. Where do you put the armour?"*

<details class="answer">
<summary>Solution</summary>

Where there are **no** holes: engines. The planes hit there did not come back. Then add your own example: strategies in a pitch book.

</details>

**13.** *"The average return of our clients was 4%, that of the fund 9%. How can this be?"*

<details class="answer">
<summary>Solution</summary>

Money-weighted against time-weighted: clients came after good years and left after bad ones (K08.04).

</details>
