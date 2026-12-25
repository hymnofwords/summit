# Lab solution

Filled in by hand, with averages of three closes:

| Day | Close | Average | Wanted | Order | Filled next open | Cash after |
|---|---|---|---|---|---|---|
| 3 | 22 | 21.00 | 10 | buy 10 | 22.50 | −225 |
| 4 | 21 | 21.33 | 0 | sell 10 | 21.00 | −15 |
| 5 | 23 | 22.00 | 10 | buy 10 | 23.50 | −250 |
| 6 | 20 | 21.33 | 0 | sell 10 | 19.50 | **−55** |

```python
def run(closes, opens, fee=0, same_close=False):
    cash, held = 0.0, 0
    for t in sorted(closes):
        window = [closes.get(t - k) for k in range(3)]
        if None in window:
            continue                                    # not enough prices: do nothing
        want = 10 if closes[t] > sum(window) / 3 else 0
        order = want - held
        price = closes[t] if same_close else opens.get(t + 1)
        if order and price is not None:
            cash -= order * price + fee
            held = want
    return cash, held

closes = {1: 20, 2: 21, 3: 22, 4: 21, 5: 23, 6: 20}
opens = {4: 22.50, 5: 21.00, 6: 23.50, 7: 19.50}
print("the rule:          ", run(closes, opens))
print("with a fee of 1:   ", run(closes, opens, fee=1))
print("filled at the same close:", run(closes, opens, same_close=True))
print("no open on day 7:  ", run(closes, {t: p for t, p in opens.items() if t != 7}))
print("no close on day 2: ", run({t: p for t, p in closes.items() if t != 2}, opens))
```

```text
the rule:           (-55.0, 0)
with a fee of 1:    (-59.0, 0)
filled at the same close: (-40.0, 0)
no open on day 7:   (-250.0, 10)
no close on day 2:  (-40.0, 0)
```

3. The same-close version shows −40, which is 15 better. It buys at the very price that produced the signal. You only know that close when trading at it is over.
4. Without an open on day 7 the last sale cannot happen. The honest report is **−250 in cash and 10 shares still held**. Cash alone looks like a disaster, and leaving out the open shares hides a risk.
5. Without the close of day 2, days 3 and 4 have no full window, so nothing happens until day 5. The result, −40, looks better than −55. That is luck and no reason to drop data. This program says "missing means do nothing". It could also have said "missing means stop". Choose one, write it down, and count how often it happens.
