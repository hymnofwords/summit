# Lab solution

```python
quantity_text = input("Quantity: ")
price_text = input("Price: ")

quantity = int(quantity_text)
price = float(price_text)

total = quantity * price
print(f"Order value: {total:.2f}")
```

1. 15 × 8.40 = 126.00.
2. Output ends with `Order value: 126.00`.
3. 25 × 8.40 = 210.00. The file is unchanged; only the input differs.
4. `TypeError: can't multiply sequence by non-int of type 'str'`. Both values are still text, and Python cannot multiply text by text.
5. It prints `158.40`: the text `15` joined to the text `8.40`. Joining text is a legal operation, so Python has nothing to complain about.
6. `p type(quantity)` shows `<class 'int'>` and `p type(price)` shows `<class 'float'>`.

### Independent hand trace (no Python needed)

| Case | `quantity_text` | `price_text` | `quantity` (`int`) | `price` (`float`) | Operation | Output / Error |
|---|---|---|---|---|---|---|
| Base run | `"15"` | `"8.40"` | 15 | 8.4 | `15 × 8.40` | `Order value: 126.00` |
| Second input | `"25"` | `"8.40"` | 25 | 8.4 | `25 × 8.40` | `Order value: 210.00` |
| Unconverted multiply | `"15"` | `"8.40"` | — | — | `"15" * "8.40"` | `TypeError` (cannot multiply two strings) |
| Unconverted join | `"15"` | `"8.40"` | — | — | `"15" + "8.40"` | `Order value: 158.40` (text concatenation, not arithmetic) |
| Non-numeric quantity | `"fifteen"` | `"8.40"` | fails | — | `int("fifteen")` | `ValueError` |
