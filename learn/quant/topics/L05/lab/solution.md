# Lab solution

Sums: P 6, Q 4, R 2, S -2. Class 2.5.

| Rule | P | Q | R | S | Net | Gross | Exposure |
|---|---|---|---|---|---|---|---|
| 17 | +1 | +1 | +1 | -1 | +2 | 4 | 2.6 |
| 18 | +1 | +1 | +1 | +1 | +4 | 4 | 3.8 |
| 19 | +0.75 | +0.25 | -0.25 | -0.75 | 0 | 2 | +0.65 |
| 20 | -0.75 | +0.75 | -0.25 | +0.25 | 0 | 2 | -0.35 |

Rules 19 and 20 are balanced in risk units and still exposed to the common driver. Negating the four relative scores negates every position in 19.

### Part 2 · Multi-day 4-contract factor check (days 6–59)

| Rule | Gross (risk units) | Avg common beta | Turnover | Net @ 0.05 | Net @ 0.10 |
|---|---:|---:|---:|---:|---:|
| 17 · Normalised trend | −4.69 | +1.311 | 86.0 | −8.99 | −13.29 |
| 18 · Asset-class trend | −0.74 | +1.548 | 92.0 | −5.34 | −9.94 |
| 19 · Relative momentum | −0.55 | **+0.181** | 55.0 | −3.30 | −6.05 |
| 20 · Relative carry | −3.56 | −0.350 | 2.0 | −3.66 | −3.76 |

Even though **Rule 19** holds equal long and short risk units (`sum = 0`) every day, its average common-factor exposure is **`+0.181`** because higher-beta contracts tend to win during positive factor drift. Zero net units does **not** mean zero factor risk. Step 6 is left open.
