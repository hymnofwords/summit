# Going further · Structures that remember the right thing

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

Lesson 5 showed that the choice of structure decides the running time. Here are the four that come up again and again in trading code: a queue, a heap, a balanced tree and a table of partial solutions. For each: the slow version first, then the idea, then the case that breaks a careless solution.

### B03.05.b · The rolling maximum

You need the highest price of the last 500 values, for each of 20,000 values. The simple version looks at 500 values each time: nearly 10 million looks.

**Naive improvement.** Remember the maximum. Look again only when it leaves the window. On a random price path this is 80 times faster. On a price that *always falls* it is slower than the simple version:

```output
rolling maximum, 20,000 values, window 500: values looked at
  random walk     simple  9,750,500   memory    124,000   queue  39,784
  always falling  simple  9,750,500   memory  9,770,000   queue  20,000
```

In a falling market the maximum is always the oldest value. It leaves the window at every step, and each time you search everything again. The day on which your program becomes slow is the day of the crash.

**The idea.** A value that is *older and smaller* than another one can never be the maximum again. Throw it away. What remains is a queue of falling values. Its front is the maximum.

![Ten prices; within the window only four of them can still become the maximum.](figures/candidates.svg)

| New value | Queue (window 3) | Maximum |
|---|---|---|
| 5 | 5 | – |
| 3 | 5, 3 | – |
| 4 | 5, 4 (the 3 is out) | 5 |
| 2 | 4, 2 (the 5 is too old) | 4 |
| 6 | 6 | 6 |

<details class="proof">
<summary>Why it is fast in every case, and why it is right</summary>

**Fast.** Every value enters the queue once and leaves it at most once. So with n values there are at most 2n operations, no matter how large the window is and what the prices do. A single step can be expensive (many leave at once), but all steps together cannot.

**Right.** Claim: the maximum of the window is always in the queue. A value is thrown out for one of two reasons. Either it is too old, then it is no longer in the window. Or a newer value at least as large came along. That one stays in the window longer, so the discarded one is no longer needed. The queue is falling from front to back, so the largest value is at the front. ∎

**Memory:** at most as many positions as the window is long, namely with falling prices.

</details>

### B03.03.b · The best price: heap or sorted?

An order book needs the highest bid after each change. Prices come and go. There are three ways:

| Way | Change | Best price | The best five |
|---|---|---|---|
| dictionary only | 1 step | look at all | look at all, sort |
| dictionary + **heap** | about log n | 1 step | awkward |
| dictionary + **sorted list** | search log n, moving n | 1 step | 5 steps |

A **heap** is a list in which each entry is at least as large as its two "children" at the positions 2i + 1 and 2i + 2. So the largest is always in front. Everything else is only roughly ordered. That is less than sorting, and therefore cheaper: a new value climbs at most from the bottom to the top, log₂ n steps.

A heap cannot delete from the middle. The trick is **lazy deletion**: delete the price in the dictionary only, and discard dead entries when they reach the top.

```output
price levels: 50,000 changes, all three agree after every one; heap held up to 48 entries for at most 41 prices
```

At most 48 entries for 41 possible prices: the rubbish stays small here. This depends on the usage. If prices far from the best were added and deleted all the time, the heap would grow without the top ever moving. Then you rebuild it once the dead entries outnumber the living.

### Balanced trees

A **search tree** keeps the order permanently: smaller to the left, larger to the right. Searching, inserting and deleting take as many steps as the tree is high. With random insertion that is little. With *sorted* insertion each node hangs to the right of the previous one, and the tree degenerates into a list:

```output
height of a search tree with 800 prices
  random order: 18, with rotations 11;  sorted order: 800, with rotations 10
```

Sorted input is not exotic. Prices in a trending market are like that. An **AVL tree** allows the heights of the two sides of each node to differ by at most 1, and repairs a violation with *rotations*. So its height stays at about 1.44 × log₂ n at most. `std::map` in C++ uses a relative (the red-black tree). Python has no tree in its standard library. For a few hundred price levels the sorted list is quicker anyway, because moving small memory blocks is very fast.

### Graphs: the best chain of currencies

Every currency is a node, every rate an edge. You want GBP to become as many JPY as possible. Rates are *multiplied* along a chain. The shortest-path algorithms *add*. The bridge is the logarithm: length = −ln(rate). Then the largest product is the shortest path.

```output
GBP to JPY: (['GBP', 'EUR', 'JPY'], 194.51039999999992) | via USD only: 193.95
with GBP/USD at 1.2990: None
```

Via EUR you get 194.51, via USD 193.95. In the second line GBP/USD is 1.2990. The program returns `None`: there is a circle in which money multiplies by itself.

EUR → GBP → USD → EUR: 0.85 × 1.2990 × 0.9088 = 1.0035. In that case there is no "best chain", as you could go round again and again. The method (Bellman–Ford) recognises this. After as many rounds as there are nodes, nothing may improve any more. If something does, there is a circle. In the real world, check first whether one of the quotes is simply *old*.

### Dynamic programming: remember the state, not the past

Prices 10, 13, 12, 16, 9, 14, fee 2 per purchase, hold at most one unit. What was the largest possible profit, with hindsight?

There are 2⁵ ways of being in the market or not. With 250 days the number has 75 digits. But on each evening only *two* things matter: the best cash balance if I hold **nothing**, and the best if I hold **one**. How I got there does not matter.

- cash = larger of (cash, hold + price)
- hold = larger of (hold, cash − price − fee)

| Price | cash | hold |
|---|---|---|
| 10 | 0 | −12 |
| 13 | 1 | −12 |
| 12 | 1 | −12 |
| 16 | 4 | −12 |
| 9 | 4 | −7 |
| 14 | **7** | −7 |

Two numbers instead of 32 ways. You have already used the same idea with the option tree (N04) and the chip game (T01.03).

> [!watch] Always check against the simple version
> All four programs here run alongside a slow, obviously correct one, on thousands of small random cases with *many equal values*. That is where the errors are (B10).

### Exercises

**1.** Go through 4, 4, 2, 5 with window 2. What is in the queue after each value, if equal values are thrown out?

<details class="answer">
<summary>Solution</summary>

4 | 4 (the new one) | 4, 2 | 5. Maxima: 4, 4, 5. It is important that the *newer* 4 remains: it stays in the window longer.

</details>

**2.** The window is 500 long. How many positions can the queue hold at most, and when?

<details class="answer">
<summary>Solution</summary>

**500**, when the prices have been falling for 500 steps. Then no value makes an older one superfluous.

</details>

**3.** Someone suggests a heap for the rolling maximum. Does it work, and what does it cost?

<details class="answer">
<summary>Solution</summary>

Yes, with lazy deletion: remove the top as long as its position is too old. Cost about log₂ n per value, and with rising prices the newest value is always on top, so that the dead ones below are never removed. So memory can grow to n. The queue is better: constant on average, at most the window in memory.

</details>

**4.** In the DP table, the update for the same day uses the *new* cash or the old one? Does it matter here?

<details class="answer">
<summary>Solution</summary>

In principle: hold must be computed with the cash *before* selling on the same day. Here it does not matter: selling and buying back at the same price only costs the fee and can never be better.

</details>

**5.** Why does a circle with a product above 1 correspond to a negative total length?

<details class="answer">
<summary>Solution</summary>

The length is −ln of the product. If the product is 1.0035, the length is −0.0035. Each round makes the path "shorter", hence there is no shortest path.

</details>

### The whole program

Run it with `python learn/quant/topics/B03/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Rolling maximum, a price-level index, a search tree, a currency graph and a small dynamic programme."""
import heapq
import random
from bisect import bisect_left, insort
from collections import deque
from itertools import product
from math import log


def rolling_simple(x, w):
    """Reference: look at every value of every window."""
    return [max(x[i - w + 1:i + 1]) for i in range(w - 1, len(x))]


def rolling_memory(x, w):
    """Remember the maximum; look again only when it leaves the window. Returns result and values looked at."""
    out, best, looked = [], None, 0
    for i in range(len(x)):
        looked += 1
        if best is None or x[i] >= x[best]:
            best = i
        elif best <= i - w:
            best = max(range(i - w + 1, i + 1), key=lambda k: (x[k], k))
            looked += w
        if i >= w - 1:
            out.append(x[best])
    return out, looked


def rolling_queue(x, w):
    """Keep only values that can still become the maximum. Returns result and values looked at."""
    out, q, looked = [], deque(), 0
    for i, v in enumerate(x):
        looked += 1
        while q and x[q[-1]] <= v:                          # smaller and older: can never win again
            q.pop()
            looked += 1
        q.append(i)
        if q[0] <= i - w:
            q.popleft()
        if i >= w - 1:
            out.append(x[q[0]])
    return out, looked


rng = random.Random(1)
for _ in range(3000):                                       # small, with many equal values: the nasty cases
    x = [rng.randint(0, 4) for _ in range(rng.randint(1, 14))]
    w = rng.randint(1, len(x))
    assert rolling_simple(x, w) == rolling_memory(x, w)[0] == rolling_queue(x, w)[0]
print("rolling maximum, 20,000 values, window 500: values looked at")
walk = [0.0]
for _ in range(19_999):
    walk.append(walk[-1] + rng.gauss(0, 1))
for name, x in (("random walk", walk), ("always falling", list(range(20_000, 0, -1)))):
    print(f"  {name:15} simple {500 * 19_501:>10,}   memory {rolling_memory(x, 500)[1]:>10,}   queue {rolling_queue(x, 500)[1]:>7,}")


class HeapSide:
    """Best (highest) price of one side. Deleted prices stay in the heap until they reach the top."""
    def __init__(self):
        self.size, self.heap = {}, []

    def change(self, price, by):
        if price not in self.size:
            self.size[price] = 0
            heapq.heappush(self.heap, -price)
        self.size[price] += by
        if self.size[price] == 0:
            del self.size[price]

    def best(self):
        while self.heap and -self.heap[0] not in self.size:
            heapq.heappop(self.heap)
        return -self.heap[0] if self.heap else None


class SortedSide:
    """The same with a sorted list: also knows the best five levels."""
    def __init__(self):
        self.size, self.prices = {}, []

    def change(self, price, by):
        if price not in self.size:
            insort(self.prices, price)
        self.size[price] = self.size.get(price, 0) + by
        if self.size[price] == 0:
            del self.size[price]
            del self.prices[bisect_left(self.prices, price)]

    def best(self):
        return self.prices[-1] if self.prices else None


a, b, truth, most = HeapSide(), SortedSide(), {}, 0
for step in range(50_000):
    p = 1000 + rng.randint(-20, 20) if rng.random() < 0.5 or not truth else max(truth)
    by = -truth[p] if p in truth and rng.random() < 0.7 else rng.randint(1, 9)
    truth[p] = truth.get(p, 0) + by
    if truth[p] == 0:
        del truth[p]
    a.change(p, by)
    b.change(p, by)
    assert a.best() == b.best() == (max(truth) if truth else None)
    most = max(most, len(a.heap))
print(f"\nprice levels: 50,000 changes, all three agree after every one; heap held up to {most} entries for at most 41 prices")


def height(keys, balanced):
    """Height of a search tree after inserting keys; balanced = AVL rotations."""
    H = lambda n: n[3] if n else 0

    def fix(n):
        n[3] = 1 + max(H(n[1]), H(n[2]))
        return n

    def turn(n, side):                                      # the child on `side` moves up
        c = n[side]
        n[side], c[3 - side] = c[3 - side], n
        fix(n)
        return fix(c)

    def put(n, k):
        if n is None:
            return [k, None, None, 1]
        side = 1 if k < n[0] else 2
        n[side] = put(n[side], k)
        fix(n)
        if balanced and H(n[side]) - H(n[3 - side]) > 1:
            if H(n[side][3 - side]) > H(n[side][side]):
                n[side] = turn(n[side], 3 - side)
            n = turn(n, side)
        return n

    root = None
    for k in keys:
        root = put(root, k)
    return root[3]


print("\nheight of a search tree with 800 prices")
mixed = rng.sample(range(800), 800)
print(f"  random order: {height(mixed, False)}, with rotations {height(mixed, True)};  sorted order: {height(range(800), False)}, with rotations {height(range(800), True)}")

rates = {("EUR", "USD"): 1.1000, ("USD", "EUR"): 0.9088, ("USD", "JPY"): 150.00, ("JPY", "USD"): 0.006640,
         ("EUR", "JPY"): 165.40, ("JPY", "EUR"): 0.006040, ("EUR", "GBP"): 0.8500, ("GBP", "EUR"): 1.1760, ("GBP", "USD"): 1.2930, ("USD", "GBP"): 0.7710}


def best_chain(start, goal, rates):
    """Bellman-Ford: length of an edge = -log(rate), so the shortest way is the largest product."""
    names = {c for pair in rates for c in pair}
    far, before = {c: float("inf") for c in names}, {}
    far[start] = 0.0
    for lap in range(len(names)):
        changed = False
        for (f, t), r in rates.items():
            if far[f] - log(r) < far[t] - 1e-12:
                far[t], before[t], changed = far[f] - log(r), f, True
        if not changed:
            break
    if changed:
        return None                                         # still improving after n laps: a circle that earns money
    way = [goal]
    while way[-1] != start:
        way.append(before[way[-1]])
    return way[::-1], 2.718281828459045 ** -far[goal]


print("\nGBP to JPY:", best_chain("GBP", "JPY", rates), "| via USD only:", round(1.2930 * 150, 2))
print("with GBP/USD at 1.2990:", best_chain("GBP", "JPY", rates | {("GBP", "USD"): 1.2990}))


def best_trades(p, fee):
    """Largest profit, holding 0 or 1 unit, fee per purchase."""
    cash, hold = 0.0, float("-inf")
    for v in p:
        cash, hold = max(cash, hold + v), max(hold, cash - v - fee)
    return cash


def every_way(p, fee):
    best = 0.0
    for pos in product((0, 1), repeat=len(p) - 1):          # position held overnight
        gain = sum(h * (b - a) for h, a, b in zip(pos, p, p[1:]))
        best = max(best, gain - fee * sum(h and not k for k, h in zip((0,) + pos, pos)))
    return best


for _ in range(300):
    p = [rng.randint(1, 12) for _ in range(rng.randint(2, 9))]
    assert abs(best_trades(p, 2) - every_way(p, 2)) < 1e-9
print("\nbest trades with hindsight, prices 10 13 12 16 9 14, fee 2:", best_trades([10, 13, 12, 16, 9, 14], 2), "| 300 random cases agree with trying all ways")
```

</details>
