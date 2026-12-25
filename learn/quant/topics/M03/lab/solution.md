# Lab solution

```python
S0, r, up, down, strike = 100, 0.05, 120, 90, 100
pay = lambda s: max(s - strike, 0)

shares = (pay(up) - pay(down)) / (up - down)
cash = (pay(down) - shares * down) / (1 + r)
print(f"copy: {shares:.4f} shares, cash {cash:.4f}, cost {shares * S0 + cash:.4f}")
print("copy at the end:", [round(shares * s + cash * (1 + r), 6) for s in (up, down)], " claim:", [pay(up), pay(down)])

q = (S0 * (1 + r) - down) / (up - down)
q_share = q * (up / S0) / (1 + r)
print(f"bank as unit:  q = {q:.4f}   price {(q * pay(up) + (1 - q) * pay(down)) / (1 + r):.4f}")
print(f"share as unit: q = {q_share:.4f}   price {S0 * (q_share * pay(up) / up + (1 - q_share) * pay(down) / down):.4f}")

for p in (0.7, 0.3):
    print(f"real chance {p}: average payoff {p * pay(up):.1f}, copy still costs {shares * S0 + cash:.4f}")

middle = 105
prices = []
for i in range(0, 101, 25):
    m = i / 100
    side = (1 - m) / 2                                   # keeps the average at 105
    price = (side * pay(up) + m * pay(middle) + side * pay(down)) / (1 + r)
    prices.append(price)
    print(f"m = {m:.2f}: price {price:.3f}")
print("hedge error in the three states:", [round(shares * s + cash * (1 + r) - pay(s), 6) for s in (up, middle, down)])
```

```text
copy: 0.6667 shares, cash -57.1429, cost 9.5238
copy at the end: [20.0, 0.0]  claim: [20, 0]
bank as unit:  q = 0.5000   price 9.5238
share as unit: q = 0.5714   price 9.5238
real chance 0.7: average payoff 14.0, copy still costs 9.5238
real chance 0.3: average payoff 6.0, copy still costs 9.5238
m = 0.00: price 9.524
m = 0.25: price 8.333
m = 0.50: price 7.143
m = 0.75: price 5.952
m = 1.00: price 4.762
hedge error in the three states: [0.0, 5.0, 0.0]
```

1. Two thirds of a share and a loan of 57.14 give 20 in the up state and 0 in the down state, the same as the call. The copy costs 9.52, so the call is worth **9.52**.
2. With the bank as unit, q = 0.5. With the share as unit, q = 0.571. The two chances differ and the price is the same. Neither is a forecast. Each belongs to its own unit.
3. Nothing changes in the price. The average payoff drops from 14 to 6, but the copy still costs 9.52 and still pays the same in both states.
4. With a third state at 105 the price depends on m, the weight you give to the middle: from **4.76** (m = 1) to **9.52** (m = 0). Both ends are only limits, because every state must keep some weight. Shares and cash alone cannot tell you where in the range you are.
5. The old copy ends exactly right at 120 and 90, and **5 too high** at 105. It costs the most and never falls short. A cheaper portfolio would fall short somewhere. That is what an incomplete market means: you choose which error to keep.
