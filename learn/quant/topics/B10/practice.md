# Practice · 7 problems

### Warm-up

**1.** What belongs in version control, what not?

<details class="answer">
<summary>Solution</summary>

Code, configuration, small test data; not: passwords, large raw data, results.

</details>

**2.** `pip install pandas` today and in two years. Problem? Cure?

<details class="answer">
<summary>Solution</summary>

Another version. Pin: `pandas==2.2.3` in a file.

</details>

### Core

**3.** A pure function: what does it mean, why is it good for tests?

<details class="answer">
<summary>Solution</summary>

The same input, the same output, no side effect: a test needs nothing but the call.

</details>

**4.** Write a test for a cost function `cost(qty, px, bp)` = |qty|·px·bp/10⁴.

<details class="answer">
<summary>Solution</summary>

```python
def cost(qty, px, bp):
    return abs(qty) * px * bp / 10_000

def test_cost():
    assert cost(100, 50, 2) == 1.0
    assert cost(-100, 50, 2) == 1.0
    assert cost(0, 50, 2) == 0
```

</details>

**5.** A manifest of a run: which lines?

<details class="answer">
<summary>Solution</summary>

Time, commit, data checksum, configuration, seed, versions, runtime, checksum of the result.

</details>

**6.** The absolute path `C:\Users\me\data.csv` in the code. Better?

<details class="answer">
<summary>Solution</summary>

A path relative to the project, or from the configuration.

</details>

### Think further

**7.** The result of today and that of yesterday differ in the 12th digit. Error?

<details class="answer">
<summary>Solution</summary>

Probably another order of additions (threads). Decide on a tolerance and write it down; for *orders* demand exact equality.

</details>
