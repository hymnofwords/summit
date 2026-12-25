# Lab · Four contracts, four rules

Price changes over six days, with the usual daily swing of each (taken as known beforehand):

| Contract | Swing | Changes | Carry ratio | Sensitivity to the common driver |
|---|---|---|---|---|
| P | 2 | 2, 4, -2, 2, 4, 2 | -0.3 | 1.4 |
| Q | 5 | 5, -5, 10, 0, 5, 5 | 0.4 | 1.0 |
| R | 1 | -1, 1, 0, -1, 2, 1 | 0.1 | 0.8 |
| S | 4 | -4, -4, 0, -4, 4, 0 | 0.2 | 0.6 |

The signal is the six-day sum of normalised moves. Rules 17 and 18 hold +1 or -1 risk unit per contract by the sign of its own sum or the class sum. Rules 19 and 20 hold 1 unit per side by rank.

1. Give positions for 17, 18, 19 and 20.
2. Give net, gross and exposure for each.
3. Reverse the scores for 19 and confirm the positions flip.

### Part 2 · Multi-day 4-contract factor check (60 days)

Generate 60 days of changes across the four contracts (`betas = [1.4, 1.0, 0.8, 0.6]`, `carries = [-0.3, 0.4, 0.1, 0.2]`, `vols = [2, 5, 1, 4]`):

```js
let s = 77;
const r = () => (s = (s * 16807) % 2147483647) / 2147483647;
const gs = () => Math.sqrt(-2 * Math.log(r())) * Math.cos(2 * Math.PI * r());
const betas = [1.4, 1.0, 0.8, 0.6], vols = [2, 5, 1, 4];
const chg = [[], [], [], []];
for (let t = 0; t < 60; t++) {
  const f = 0.25 + gs();
  for (let i = 0; i < 4; i++) chg[i].push(vols[i] * (betas[i] * f * 0.4 + 0.5 * gs()));
}
```

On days 6..59, form the 6-day normalised signal strictly from `t-6..t-1`, compute Rules 17–20, and track normalised gross P&L (`sum(w_i * chg_i[t] / vol_i)`), average common-factor beta, turnover, and net P&L at 0.05 and 0.10 per unit traded.

4. Report the table for Rules 17–20 across days 6..59.
5. **Failure case:** Check whether Rule 19's zero net risk units (`sum(w_i) = 0`) eliminates common-factor exposure. Show its average beta.
6. **Unanswered variation:** Flip the sign of the common factor drift (`-0.25 + gs()`) for days 30..59 and compare Rules 19 and 20 again.
