# Practice · 7 problems

### Warm-up

**1.** `7 // 2`, `7 % 2`, `-7 // 2`, `7 / 2`?

<details class="answer">
<summary>Solution</summary>

3; 1; **−4** (rounded down); 3.5.

</details>

**2.** `a = [1, 2]; b = a; b.append(3); print(a)`?

<details class="answer">
<summary>Solution</summary>

**[1, 2, 3]**: two names, one list.

</details>

**3.** `"3" + 4`?

<details class="answer">
<summary>Solution</summary>

**TypeError**: string and number. `int("3") + 4` gives 7.

</details>

### Core

**4.** `0.1 + 0.2 == 0.3`? How do you compare?

<details class="answer">
<summary>Solution</summary>

**False**. `math.isclose(0.1 + 0.2, 0.3)`; for money: whole cents or `Decimal`.

</details>

**5.** In a notebook you run cell 3, change cell 1, run cell 4. What may be wrong?

<details class="answer">
<summary>Solution</summary>

Cell 3 still has the **old** state. "Restart and run all" before every result that you pass on.

</details>

**6.** A traceback has 12 lines. Which one do you read first?

<details class="answer">
<summary>Solution</summary>

The **last** (type and message), then upwards to the first line of *your own* file.

</details>

### Think further

**7.** `x = 5; def f(): x = 6; f(); print(x)`. Output, and why?

<details class="answer">
<summary>Solution</summary>

**5**: the x in the function is a local one.

</details>
