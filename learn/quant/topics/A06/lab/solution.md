# Lab solution

```python
import random

def check(rate):
    if rate <= -1:
        raise ValueError("rate must be above -100%")

def value_by_discounting(flows, rate):
    check(rate)
    return sum(cash / (1 + rate) ** (day / 365) for day, cash in flows)

def value_by_rollback(flows, rate):
    check(rate)
    value, later = 0.0, None
    for day, cash in sorted(flows, reverse=True):
        if later is not None:
            value /= (1 + rate) ** ((later - day) / 365)
        value += cash
        later = day
    return 0.0 if later is None else value / (1 + rate) ** (later / 365)

flows = [(90, 100), (200, 100), (365, 1100)]
for day, cash in flows:
    print(f"day {day}: {cash} is worth {cash / 1.08 ** (day / 365):.2f} today")
for rate in (0.08, 0.0):
    print(f"rate {rate}: {value_by_discounting(flows, rate):.6f}  {value_by_rollback(flows, rate):.6f}")

random.Random(1).shuffle(flows)
print("shuffled:", abs(value_by_discounting(flows, 0.08) - value_by_rollback(flows, 0.08)) < 1e-6)
try:
    value_by_discounting(flows, -1)
except ValueError as e:
    print("refused:", e)
```

```text
day 90: 100 is worth 98.12 today
day 200: 100 is worth 95.87 today
day 365: 1100 is worth 1018.52 today
rate 0.08: 1212.509378  1212.509378
rate 0.0: 1300.000000  1300.000000
shuffled: True
refused: rate must be above -100%
```

The first way takes every payment to today by itself. The second starts at the last payment and walks back, picking up money on the way: 1,100 is carried 165 days back to day 200, then 100 is added, and so on. Both use the same growth for the same number of days, so they must agree.

3. At a rate of 0 nothing shrinks. Both give the plain sum, 1,300.
4. The order of the list must not matter. The second way sorts first. Without that line it would still print a number, and a wrong one.
5. At −100% the growth factor is 0 and you would divide by zero. Below that you would take a power of a negative number.
