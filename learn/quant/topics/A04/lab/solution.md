# Lab solution

### Part 1 · Six-state quote table

1. Dealer profit by face (`3/4`): `−2, −1, 0, 0, −1, −2`.
2. Per roll: `6 ÷ 6 =` **1.00**. Per fill: `6 ÷ 4 =` **1.50**.
3. It falls (`2.5/4.5`). Customer sells on `1` and `2` (dealer `−1.5, −0.5`) and buys on `5` and `6` (`−0.5, −1.5`). Total `4`, per roll **0.67**, per fill **1.00**.
4. Bid **`1`**, ask **`6`**. A strict gain needs a face above the ask or below the bid, and there is none.

### Part 2 · Signed trade journal (`3/4`, fee `0.25`/fill, start cash `100.00`)

| Roll | Face | Dealer action | Trade cash | Fee | Settlement | Net change | Running cash |
|---:|---:|---|---:|---:|---:|---:|---:|
| 1 | 1 | Buy at 3 | −3.00 | −0.25 | +1.00 | **−2.25** | 97.75 |
| 2 | 4 | No trade | 0.00 | 0.00 | 0.00 | **0.00** | 97.75 |
| 3 | 6 | Sell at 4 | +4.00 | −0.25 | −6.00 | **−2.25** | **95.50** |

Check: `100.00 − 2.25 + 0.00 − 2.25 =` **95.50**.

6. **Failure case:** Omitting the `0.25` fee on both filled trades reports ending cash **`96.00`** (`0.50` too high). Dropping the minus sign on the `−3.00` buy outflow books `+3.00` instead of `−3.00`, reporting **`101.50`** (`6.00` too high) — turning a losing journal into a fake profit.

### Part 3 · Flipped role (customer vs `2.5/4.5`, fee `0.25`/trade)

| Face | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|
| Action | sell @ 2.5 | sell @ 2.5 | stay out | stay out | buy @ 4.5 | buy @ 4.5 |
| Gross | +1.50 | +0.50 | 0.00 | 0.00 | +0.50 | +1.50 |
| Fee | −0.25 | −0.25 | 0.00 | 0.00 | −0.25 | −0.25 |
| **Net** | **+1.25** | **+0.25** | **0.00** | **0.00** | **+0.25** | **+1.25** |

Total across 6 rolls: **`+3.00`**. Average per roll: **`+0.50`**. Average per fill: `3.00 ÷ 4 =` **`+0.75`**.

Part 4 (8-sided die) is left open for your own work. For the face-4 correction entry (Step 9), reverse the erroneous row explicitly before booking the corrected line:

| Roll | Face | Entry type | Trade cash | Fee | Settlement | Net change |
|---:|---:|---|---:|---:|---:|---:|
| 2 (err) | 4 | Erroneous buy at 3 | −3.00 | −0.25 | +4.00 | +0.75 |
| 2 (rev) | 4 | Reversal of erroneous row | +3.00 | +0.25 | −4.00 | **−0.75** |
| 2 (fix) | 4 | Corrected: no trade | 0.00 | 0.00 | 0.00 | **0.00** |
