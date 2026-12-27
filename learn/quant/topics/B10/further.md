# Going further · Hunting errors with a slow twin

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### B10.04.b · Two versions, one truth

You have written a fast rolling maximum (B03). It gives the right result on your example. How do you find out whether it is *always* right?

The best help is a second version, as simple as possible, slow, obviously correct:

```python
def simple(x, w):
    return [max(x[i - w + 1:i + 1]) for i in range(w - 1, len(x))]
```

Then thousands of random lists through both. But *which* lists?

```output
version that stores values, test with 20,000 random lists
  decimal numbers:    no difference
  whole numbers 0-3:  difference in list 2, 21 values, window 17
  made smaller:       [3, 3, 0], window 2: fast [3, 0], right [3, 3]
version that stores positions: no difference in 20,000 lists
```

The first test used random decimals: 20,000 lists, no difference. You could have shipped it. The second used only the numbers 0 to 3. The error appeared in the second list.

The faulty version stores *values* instead of *positions*. To discard the oldest one it asks: "is the front equal to the value that is leaving?" As long as all values are different, that is correct. With two equal ones it throws out the *newer*, which it still needs. Random decimals are practically never equal. Prices in ticks are equal all the time.

### Make the failing case small

A list with 21 values does not explain anything. So let the computer shrink it: remove a value, reduce the window, lower a number. As long as the error remains, go on. The result has three values, and you can follow it with a pencil:

Window 2, list 3, 3, 0. After the second value the queue contains one 3 (the newer). When the third value arrives, the first 3 leaves the window. The program sees a 3 at the front and removes it. Result 0, right is 3.

This little list goes into your tests, permanently.

### A list of nasty inputs

| Input | What it finds |
|---|---|
| few different values | mistakes with equality, `<` against `<=` |
| length 0, 1, window = 1, window = length | mistakes at the edges |
| always rising, always falling | hidden slowness, memory |
| all equal | both |
| very large, negative, NaN | assumptions about numbers |

### B10.04.c · How does the time grow?

A single time says little. **Double the length** and look at the ratio:

```output
seconds when the length doubles, window = length / 10, falling values (best of 5)
   length      simple   ratio       queue   ratio
    2,000      0.0023     nan      0.0003     nan
    4,000      0.0088     3.8      0.0005     1.7
    8,000      0.0340     3.9      0.0010     1.9
   16,000      0.1390     4.1      0.0021     2.1
```

- Ratio 2: time proportional to n.
- Ratio 4: proportional to n². For the simple version the window grows with it, so n × n/10.
- A little above 2: usually n log n.

At 16,000 values the difference is 0.14 against 0.002 seconds. At one million values it would be about nine minutes against an eighth of a second. You know this *without* waiting: 62.5 times the length, so 3,900 times the time.

### And memory?

```output
largest extra memory for 200,000 values, window 20,000, result not kept
  random          2 KB
  falling       709 KB
  rising          1 KB
```

The same program, the same length: 1 KB or 709 KB, depending on the prices. In the falling case the queue contains the entire window. For a time-and-memory claim, therefore, always state the input for which it holds: "at most the window length, reached with falling prices".

> [!watch] A random test is not a proof
> 20,000 lists without a difference make an error unlikely *for this kind of list*. The first test was just as green. Think about which property your generator never produces.

### Exercises

**1.** Your two versions agree in all tests, but both are wrong. How can that be?

<details class="answer">
<summary>Solution</summary>

Both rest on the same misunderstanding, for example "window of 5 days" including today, whereas the task excludes today. A comparison finds programming errors, not errors in *understanding*. For this you need an example calculated by hand from the task text.

</details>

**2.** Doubling the length gives the ratios 2.1, 2.1, 2.2, and at the last step suddenly 5. What is likely?

<details class="answer">
<summary>Solution</summary>

The data no longer fit into the cache or into main memory. The number of steps still grows evenly, but each step becomes more expensive (S08).

</details>

**3.** The simple version takes 0.1414 s for 16,000 values. Estimate one million (window again a tenth).

<details class="answer">
<summary>Solution</summary>

(1,000,000/16,000)² = 3,906 times: about **552 s**, a good nine minutes.

</details>

**4.** Write a generator for test lists that is suitable for an order book.

<details class="answer">
<summary>Solution</summary>

Few price levels close together, small quantities, many cancels, also of orders that no longer exist, orders that exactly use up a level, and now and then an empty side. Seeds stored, so that each failure can be repeated.

</details>

### The whole program

Run it with `python learn/quant/topics/B10/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""How to test a fast function against a slow one, and how to measure its growth."""
import random
import time
import tracemalloc
from collections import deque


def simple(x, w):
    return [max(x[i - w + 1:i + 1]) for i in range(w - 1, len(x))]


def suspect(x, w):
    """Stores values instead of positions."""
    out, q = [], deque()
    for i, v in enumerate(x):
        while q and q[-1] <= v:
            q.pop()
        q.append(v)
        if i >= w and len(q) > 1 and q[0] == x[i - w]:      # "the oldest value leaves"
            q.popleft()
        if i >= w - 1:
            out.append(q[0])
    return out


def correct(x, w):
    out, q = [], deque()
    for i, v in enumerate(x):
        while q and x[q[-1]] <= v:
            q.pop()
        q.append(i)
        if q[0] <= i - w:
            q.popleft()
        if i >= w - 1:
            out.append(x[q[0]])
    return out


def first_failure(f, values, tries, rng):
    for k in range(1, tries + 1):
        x = values(rng, rng.randint(1, 30))
        w = rng.randint(1, len(x))
        if f(x, w) != simple(x, w):
            return k, x, w
    return None


def shrink(f, x, w):
    """Remove values and lower the numbers as long as the error remains."""
    bad = lambda y, v: 1 <= v <= len(y) and f(y, v) != simple(y, v)
    again = True
    while again:
        again = False
        for y, v in [(x[:i] + x[i + 1:], v) for i in range(len(x)) for v in (w, w - 1)] + [(x, w - 1)] + [(x[:i] + [x[i] - 1] + x[i + 1:], w) for i in range(len(x)) if x[i] > 0]:
            if bad(y, v):
                x, w, again = y, v, True
                break
    return x, w


floats = lambda rng, n: [rng.random() for _ in range(n)]
few = lambda rng, n: [rng.randint(0, 3) for _ in range(n)]
print("version that stores values, test with 20,000 random lists")
print("  decimal numbers:   ", first_failure(suspect, floats, 20_000, random.Random(1)) or "no difference")
found = first_failure(suspect, few, 20_000, random.Random(1))
print(f"  whole numbers 0-3:  difference in list {found[0]}, {len(found[1])} values, window {found[2]}")
x, w = shrink(suspect, found[1], found[2])
print(f"  made smaller:       {x}, window {w}: fast {suspect(x, w)}, right {simple(x, w)}")
print("version that stores positions:", first_failure(correct, few, 20_000, random.Random(2)) or "no difference in 20,000 lists")

print("\nseconds when the length doubles, window = length / 10, falling values (best of 5)")
print("   length      simple   ratio       queue   ratio")
last = None
for n in (2_000, 4_000, 8_000, 16_000):
    x, row = list(range(n, 0, -1)), []
    for f in (simple, correct):
        best = 9e9
        for _ in range(5):
            t = time.perf_counter()
            f(x, n // 10)
            best = min(best, time.perf_counter() - t)
        row.append(best)
    r = [a / b for a, b in zip(row, last)] if last else [float("nan")] * 2
    print(f"{n:9,}   {row[0]:9.4f}   {r[0]:5.1f}   {row[1]:9.4f}   {r[1]:5.1f}")
    last = row

print("\nlargest extra memory for 200,000 values, window 20,000, result not kept")


def stream(x, w):
    q = deque()
    for i, v in enumerate(x):
        while q and x[q[-1]] <= v:
            q.pop()
        q.append(i)
        if q[0] <= i - w:
            q.popleft()


rng = random.Random(3)
for name, x in (("random", [rng.random() for _ in range(200_000)]), ("falling", list(range(200_000, 0, -1))), ("rising", list(range(200_000)))):
    tracemalloc.start()
    stream(x, 20_000)
    print(f"  {name:8} {tracemalloc.get_traced_memory()[1] / 1024:8.0f} KB")
    tracemalloc.stop()
```

</details>
