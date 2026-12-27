# Practice · 8 problems

### Warm-up

**1.** `s = "ABC-2024"`; get "ABC" and "2024".

<details class="answer">
<summary>Solution</summary>

`s.split("-")`, or `s[:3]`, `s[-4:]`.

</details>

**2.** List, tuple, dictionary or set: tickers without duplicates; price per ticker; one fixed (date, price) pair; orders in sequence?

<details class="answer">
<summary>Solution</summary>

**Set; dictionary; tuple; list.**

</details>

### Core

**3.** Count trades per ticker from a list of (ticker, qty).

<details class="answer">
<summary>Solution</summary>

```python
def count(trades):
    n = {}
    for t, _ in trades:
        n[t] = n.get(t, 0) + 1
    return n
```

</details>

**4.** Moving average over k values in O(n).

<details class="answer">
<summary>Solution</summary>

```python
def moving(xs, k):
    out, s = [], 0.0
    for i, x in enumerate(xs):
        s += x
        if i >= k:
            s -= xs[i - k]
        if i >= k - 1:
            out.append(s / k)
    return out
```

</details>

**5.** Two numbers in the list with the sum s: O(n).

<details class="answer">
<summary>Solution</summary>

```python
def pair(xs, s):
    seen = set()
    for x in xs:
        if s - x in seen:
            return s - x, x
        seen.add(x)
```

</details>

**6.** Sort by signal descending, ties by name.

<details class="answer">
<summary>Solution</summary>

`sorted(rows, key=lambda r: (-r["signal"], r["name"]))`: now the result is the same in every run.

</details>

**7.** 100,000 lookups `x in big_list` (100,000 entries) take minutes. Why? Cure?

<details class="answer">
<summary>Solution</summary>

Each lookup reads the list: 10¹⁰ steps in all. A **set**: about 10⁵.

</details>

### Think further

**8.** Maximum gain from one purchase and one later sale: O(n).

<details class="answer">
<summary>Solution</summary>

```python
def best(prices):
    low, gain = float("inf"), 0
    for p in prices:
        gain = max(gain, p - low)
        low = min(low, p)
    return gain
```

</details>
