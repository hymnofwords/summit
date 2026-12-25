# Lab · Clone a signal, then add a real second opinion

Two rules watch one market. The raw values below are already divided by the market's daily swing. Treat these 12 days as the whole history, for both the scalar and the correlation. (In real use you would use only data from before each day.)

```python
A = [0.3, 0.5, 0.9, 1.4, 0.7, 0.2, -0.4, -0.6, -0.5, 0.4, 0.6, 0.5]
B = [2.0, -1.0, 1.0, 2.0, -2.0, -3.0, 1.0, -2.0, 3.0, 3.0, -1.0, 2.0]
```

1. Predict: what will the diversification multiplier be if you mix A with a copy of A?
2. For each rule compute the forecast scalar, then scale and cap at 20.
3. **Identical pair.** Mix A with A at 50% each. Show the correlation, the multiplier and the combined forecast.
4. **Complementary pair.** Mix A with B at 50% each. Show the same three things. On which days does B reduce the position A wanted?
5. **Three rules.** Use A, A and B at one third each. Show that the combined forecast before the multiplier equals a two-rule mix with other weights. Which weights?
6. **Trade band.** Start holding 60 contracts. Apply a 10% band, trading to the target, to these daily targets. List the holding each day, the total contracts traded with and without the band, and every day on which you were late.

```python
targets = [60, 63, 58, 61, 65, 68, 70, 74, 77, 79, 52, 50, 53, -30]
```

7. Repeat step 6 with a 25% band. What did the wider band buy, and what did it cost?
