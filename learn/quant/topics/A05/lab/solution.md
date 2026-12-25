# Lab solution

```python
def profit(q, lot=10, fee=6, impact=0.0):
    if q < 0 or q % lot:
        raise ValueError("size must be zero or a whole number of lots")
    if q == 0:
        return 0.0                                  # no trade, no fee
    return (0.40 - impact * q) * q - fee

print("size   profit   cost per unit")
for q in range(0, 251, 10):
    if q in (0, 10, 20, 50, 100, 250):
        print(f"{q:4d}   {profit(q):6.2f}   {'-' if q == 0 else format(0.10 + 6 / q, '.3f')}")

sizes = range(0, 251, 10)
print("first size that earns:", next(q for q in sizes if profit(q) > 0))
for fee in (6, 25):
    best = max(sizes, key=lambda q: profit(q, fee=fee, impact=0.002))
    traded = max(sizes[1:], key=lambda q: profit(q, fee=fee, impact=0.002))
    print(f"with impact, fee {fee}: best size {best}, best size if you must trade {traded}, profit {profit(traded, fee=fee, impact=0.002):.2f}")
```

```text
size   profit   cost per unit
   0     0.00   -
  10    -2.00   0.700
  20     2.00   0.400
  50    14.00   0.220
 100    34.00   0.160
 250    94.00   0.124
first size that earns: 20
with impact, fee 6: best size 100, best size if you must trade 100, profit 14.00
with impact, fee 25: best size 0, best size if you must trade 100, profit -5.00
```

2. The margin is 0.50 − 0.10 = 0.40 a unit. The fee of 6 needs 6 ÷ 0.40 = 15 units. The first whole lot above that is **20**. At 15 you would only break even, and you cannot buy half a lot.
3. The cost per unit falls from 0.70 towards 0.10 and never reaches it: the flat fee gets thinner and thinner. At size 0 it is **undefined**, so print a dash. Printing 0 would claim that nothing costs nothing per unit.
4. Now each extra unit also makes all the others dearer. Profit is (0.40 − 0.002q)q − 6, which is highest at q = 0.40 ÷ 0.004 = **100**, with a profit of 14. Selling 200 would earn less than nothing.
5. With a fee of 25 the best size is still 100, because a flat fee does not depend on the size. But the result there is −5. So the best choice is **0**: no trade. A search that looks only at sizes above 0 would hand you a losing trade and call it the best one.
