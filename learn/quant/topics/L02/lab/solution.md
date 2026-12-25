# Lab solution

The yearly risk budget is 15% × 52,000 = **7,800**. One A contract at 20% volatility carries 10 × 500 × 0.20 = 1,000, at 40% it carries 2,000. One B contract carries 100 × 80 × 0.30 = 2,400.

### 1. and 2. Contracts and profit

For 04 each market gets half the budget, times 1.414 because two unrelated markets calm each other: 5,515 each.

| Variant | A, exact | A, held | B, exact | B, held | Profit |
|---|---|---|---|---|---|
| 01 | | 1 in every period | | 0 | **70** |
| 02 | 7.8 | 8 in every period | | 0 | **560** |
| 03 | 7.8 and 3.9 | 8, 8, 4, 4, 8 | | 0 | **720** |
| 04 | 5.5 and 2.8 | 6, 6, 3, 3, 6 | 2.3 | 2 | **1,140** |

In 04, A earns 540 and B earns 600.

### 3. Where the changes come from

| Step | Change | Why |
|---|---|---|
| 01 to 02 | +490 | eight contracts instead of one: more risk, not more skill |
| 02 to 03 | +160 | fewer contracts in the wild periods, which happened to lose on balance |
| 03 to 04, exact positions | +466 | a second market, which happened to rise |
| rounding in 04 | −46 | 1,186 with exact positions, 1,140 with whole ones |

### 4. Too little money

With a capital of **4,000** the exact positions are 0.42 A and 0.18 B. Both round to zero. The system is running, sends no orders and earns nothing. That is a real problem for small accounts, and a test with fractional contracts never shows it.

Five periods prove nothing about which variant is better. The exercise is about knowing **which step** a profit came from.
