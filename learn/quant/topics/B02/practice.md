# Practice · 7 problems

### Warm-up

**1.** Write `side(qty)`: "buy", "sell" or "flat".

<details class="answer">
<summary>Solution</summary>

```python
def side(qty):
    if qty > 0:
        return "buy"
    return "sell" if qty < 0 else "flat"
```

</details>

**2.** `not (a > 3 and b < 2)` without `not`?

<details class="answer">
<summary>Solution</summary>

`a <= 3 or b >= 2`.

</details>

### Core

**3.** What is wrong with `def add(x, log=[]): log.append(x); return log`?

<details class="answer">
<summary>Solution</summary>

The list is created **once** and shared by all calls. Use `log=None` and create it inside.

</details>

**4.** Write a function for the largest fall of a list of prices.

<details class="answer">
<summary>Solution</summary>

```python
def max_drawdown(prices):
    peak, worst = prices[0], 0.0
    for p in prices:
        peak = max(peak, p)
        worst = max(worst, 1 - p / peak)
    return worst
```

Invariant: `peak` is always the highest price *so far*.

</details>

**5.** Three tests that you write for it at once?

<details class="answer">
<summary>Solution</summary>

Rising prices → 0; [100, 50] → 0.5; one single price → 0. And what about an empty list? Decide, and test it.

</details>

**6.** `try: x = float(s) except: x = 0`. Why is that bad?

<details class="answer">
<summary>Solution</summary>

It swallows *all* errors, and 0 is a possible price. Catch `ValueError` and return `None` or raise the error with the content of `s`.

</details>

### Think further

**7.** Loop `while x != 1: x = x - 0.1` starting from 2. What happens?

<details class="answer">
<summary>Solution</summary>

It **never** ends: 1 is not hit exactly. Count with whole numbers.

</details>
