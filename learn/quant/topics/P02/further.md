# Going further · Where you stand in the queue

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### P02.03.b · Twelve messages

Here is the recording of a small order book, best buying price 100. Behind each message is the queue at 100, the oldest on the left:

```output
  1 add bid 100 500 A      queue at 100: A:500
  2 add ask 101 300 B      queue at 100: A:500
  3 add bid 100 200 C      queue at 100: A:500 C:200
  4 cancel A 200           queue at 100: A:300 C:200
  5 sell 350               queue at 100: C:150
  6 add bid 100 400 D      queue at 100: C:150 D:400
  7 cancel C 200           queue at 100: D:400
  8 sell 300               queue at 100: D:100
  9 buy 100                queue at 100: D:100
 10 sell 250               queue at 100: empty
 11 add ask 100 200 E      queue at 100: empty
 12 add bid 99 600 F       queue at 100: empty
```

The rules (C02.03): the better price first, at the same price the older order. Partial fills keep their place. Cancelling frees the place.

Follow message 5: a seller wants to get rid of 350 at once. First A gets 300, then C the remaining 50.

### The same order at six different times

Now *our* order: buy 200 at 100. Same price, same size. Only the moment of entry changes.

```output
our order: buy 200 at 100, entered just before message ...
  1: fills [(5, 200)], open at the end 0
  2: fills [(5, 50), (8, 150)], open at the end 0
  4: fills [(8, 200)], open at the end 0
  6: fills [(8, 200)], open at the end 0
  7: fills [(10, 150), (11, 50)], open at the end 0
  9: fills [(10, 150), (11, 50)], open at the end 0
```

| Entered before | In front of us | First fill |
|---|---|---|
| message 1 | nobody | 5, complete |
| message 2 | A with 500 | 5, only 50 |
| message 4 | A with 500, C with 200 | 8 |
| message 6 | C with 150 | 8 |
| message 7 | C with 150, D with 400 | 10, the rest in 11 |
| message 9 | D with 100 | 10, the rest in 11 |

![The queue at 100 after six messages; our order moves to the front.](figures/queue.svg)

Cancellations help those behind: A withdraws 200 and C withdraws the rest, and we move up without anything being traded.

### Early is not only faster, but better

Look at who the fill came *from*, and what happened next. Whoever is at the front is filled in message 5 while 400 more buyers still arrive afterwards: the price holds. Whoever is at the back is filled in messages 10 and 11. After that there is **nobody left** at 100, a seller is standing there himself, and the next buyer only pays 99.

The back of the queue is only reached when *everybody* in front has been eaten up. This happens precisely when many are selling. So a late place does not just mean "fewer fills". It means: a fill mainly when you do not want it (P04).

> [!watch] What the replay assumes
> We assume that everyone else would have acted just the same with our order in the book. In reality D might not have joined such a long queue, or the seller in message 8 would have sold more. And with aggregated data (only totals per price) you do not know *which* cancellations were in front of you. Then calculate two cases, all cancellations in front of you and all behind, and report the range.

### Exercises

**1.** Our order enters before message 6. How much stands in front of us at that moment, and how much is in front of us before message 8?

<details class="answer">
<summary>Solution</summary>

Before message 6: C with 150. Then C withdraws everything (message 7 cancels up to 200, there were 150). So before message 8 **nobody** is in front of us, D stands behind us. The sale of 300 fills us with 200 and D with 100.

</details>

**2.** Why does "before message 2" result in two fills?

<details class="answer">
<summary>Solution</summary>

In front of us are A's 500, of which 200 are cancelled in message 4. Message 5 sells 350: A 300, we **50**. The remaining 150 come first in message 8.

</details>

**3.** You have only the totals at 100: 700 before a cancellation of 200, of which 500 in front of you. Between which values may the amount in front of you lie afterwards?

<details class="answer">
<summary>Solution</summary>

Between **300** (everything cancelled in front of you) and **500** (everything behind; behind you there were 200). A common compromise is proportional: 500 × 500/700 = 357.

</details>

**4.** Your order gets a price improvement if you go to 101 and take from B. When is that better than the front of the queue at 100?

<details class="answer">
<summary>Solution</summary>

If you *have to* have the quantity, or if the price is likely to rise. You pay 1 tick more, but certainly get 200 at once. In the queue you save the tick, but carry the risk of not being filled, or only when the price falls.

</details>

### The whole program

Run it with `python learn/quant/topics/P02/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""One order sequence, one extra order of ours: how the place in the queue decides what we get."""
from collections import deque

TAPE = [("add", "bid", 100, 500, "A"), ("add", "ask", 101, 300, "B"), ("add", "bid", 100, 200, "C"),
        ("cancel", "A", 200), ("sell", 350), ("add", "bid", 100, 400, "D"), ("cancel", "C", 200),
        ("sell", 300), ("buy", 100), ("sell", 250), ("add", "ask", 100, 200, "E"), ("add", "bid", 99, 600, "F")]


def replay(our_step=None, qty=200, talk=False):
    """Our bid at 100 enters before message number our_step. Returns our fills as (message, quantity)."""
    bid, fills = deque(), []

    def hit(n, amount):
        while amount and bid:
            who, q = bid[0]
            k = min(q, amount)
            amount -= k
            bid[0] = (who, q - k)
            if who == "US":
                fills.append((n, k))
            if q == k:
                bid.popleft()
        return amount

    for n, m in enumerate(TAPE, 1):
        if n == our_step:
            bid.append(("US", qty))
        if m[0] == "add" and m[1] == "bid" and m[2] == 100:
            bid.append((m[4], m[3]))
        elif m[0] == "cancel":
            for i, (who, q) in enumerate(bid):
                if who == m[1]:
                    bid[i] = (who, q - m[2])
            bid = deque((w, q) for w, q in bid if q > 0)
        elif m[0] == "sell":
            hit(n, m[1])
        elif m[:3] == ("add", "ask", 100):                  # a seller joins at our price: trades with the bids
            hit(n, m[3])
        if talk:
            print(f"{n:3} {' '.join(map(str, m)):22} queue at 100: {' '.join(f'{w}:{q}' for w, q in bid) or 'empty'}")
    return fills, dict(bid).get("US", 0)


print("the recording, without us")
replay(talk=True)
print("\nour order: buy 200 at 100, entered just before message ...")
for step in (1, 2, 4, 6, 7, 9):
    f, left = replay(step)
    print(f"  {step}: fills {f}, open at the end {left}")
```

</details>
