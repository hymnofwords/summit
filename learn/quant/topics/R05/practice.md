# Practice · 7 problems

### Warm-up

**1.** Accuracy 56%; after shuffling feature A 53%, B 56%. Importance?

<details class="answer">
<summary>Solution</summary>

3 points; **0**.

</details>

**2.** Two copies of a feature. Permutation importance of each?

<details class="answer">
<summary>Solution</summary>

Near **0** although both are important: the other one replaces it. Shuffle them **as a group**.

</details>

### Core

**3.** Impurity importance prefers which features?

<details class="answer">
<summary>Solution</summary>

Those with **many different values**, and it is measured in training: noise features receive something too.

</details>

**4.** A feature has ranks 1, 2, 14, 3, 20 over five folds. Use?

<details class="answer">
<summary>Solution</summary>

**Unstable**: do not build a story on it.

</details>

**5.** PCA on 30 features: 5 components explain 90%. Do they forecast best?

<details class="answer">
<summary>Solution</summary>

Not necessarily: PCA does not know y. The rest may contain the signal.

</details>

**6.** 15% of a column are missing on all days with halts. "Missing" as an indicator?

<details class="answer">
<summary>Solution</summary>

Yes, *if* the absence was known at that time.

</details>

### Interview

**7.** *"The most important feature is the ID number of the share. What has happened?"*

<details class="answer">
<summary>Solution</summary>

The model recognises individual companies (leak through the same ones in training and test) or the numbering follows time.

</details>
