# Lab · One portfolio, whole contracts, one bad week

You run 500,000 dollars. All figures are made up. Use a spreadsheet or your own code.

### Part A · How many bets?

1. The portfolio has 5 equally large strategies. Their average correlation is 0.20 in ordinary weeks and 0.80 in bad weeks. Calculate the effective number of bets for both.

### Part B · From targets to contracts

| Market | Target in dollars | Value of one contract |
|---|---|---|
| X | +130,000 | 35,000 dollars |
| Y | −170,000 | 45,000 dollars |
| Z | +90,000 | 25,000 euros, at 1.10 dollars per euro |

The gross exposure, all sizes added without their signs, may not exceed 400,000 dollars.

2. Round each target to the nearest whole contract. Write the position, the signed amount left over (target minus position), gross and net.
3. Repeat with the rule "never larger than the target". Which version respects the gross limit?
4. The risk budget is cut in half, so all three targets are halved. Apply the rule of step 3. By how much did the gross exposure fall?
5. On that day the market of Y is closed. X and Z trade, Y does not. What are gross and net now? What would you do until Y opens?

### Part C · Cash

Use the contracts of step 3.

| | X | Y | Z |
|---|---|---|---|
| Margin per contract, dollars | 9,000 | 12,000 | 7,000 |

You pledge bonds worth 100,000 with a haircut of 8%.

6. Is the margin covered? Repeat for a week in which margins rise by a quarter and the haircut goes to 20%.
7. You have borrowed 600,000. What does a rise of 1.5 percentage points cost per year, in cash and as a share of your capital?

### Part D · Explain the result

| Signal before costs | Financing | Currency | Trading costs |
|---|---|---|---|
| +37,000 | −8,000 | +15,500 | −4,500 |

8. Build the bridge in cash and in percent of 500,000. What remains without the currency piece?

### Failure case

Round the targets of Part B with **floor**. Show which position breaks the rule "never larger than the target", and why a test with only long positions would not have found the mistake.

### Part E · Your experiment register (Project P8 · all 30 BK27 variants)

For every strategy you study in L02 to L08, keep one record containing **all 13 required fields**:

1. `BK27 key` (exact source code below)
2. `parent` rule
3. `one change` (exactly one mechanism changed vs parent)
4. `required contract data`
5. `clock` (decision time and order time)
6. `forecast scale`
7. `sizing unit`
8. `trade buffer`
9. `execution assumption`
10. `turnover`
11. `absolute & risk-matched comparison`
12. `failure regime`
13. `verdict` (where real contract data is absent, label explicitly `"not replicated — synthetic demonstration only"`)

| No. | BK27 key | Rule | Parent | What changes |
|---:|---|---|---|---|
| 1 | `BK27.01` | buy and hold, one contract | none | starting point |
| 2 | `BK27.02` | with risk scaling | 1 | size from a fixed risk estimate |
| 3 | `BK27.03` | variable risk scaling | 2 | risk estimate is updated |
| 4 | `BK27.04` | several markets | 3 | more markets |
| 5 | `BK27.05` | slow trend, long only | 4 | hold only in an uptrend |
| 6 | `BK27.06` | slow trend, long and short | 5 | short positions allowed |
| 7 | `BK27.07` | trend strength | 6 | size depends on strength |
| 8 | `BK27.08` | fast trend | 7 | speed |
| 9 | `BK27.09` | several trend speeds | 8 | speeds combined |
| 10 | `BK27.10` | basic carry | 4 | another signal |
| 11 | `BK27.11` | carry and trend | 9, 10 | signals combined |
| 12 | `BK27.12` | adjusted trend | 9 | trend signal adjusted |
| 13 | `BK27.13` | different risk regimes | 11 | behaviour depends on the regime |
| 14 | `BK27.14` | spot trend | 9 | trend measured on spot prices |
| 15 | `BK27.15` | accurate carry | 10 | how carry is measured |
| 16 | `BK27.16` | trend and carry allocation | 11 | how much each gets |
| 17 | `BK27.17` | normalised trend | 9 | prices scaled by risk |
| 18 | `BK27.18` | trend of asset classes | 17 | group instead of single market |
| 19 | `BK27.19` | relative momentum | 17 | compared with its group |
| 20 | `BK27.20` | relative carry | 10 | compared with its group |
| 21 | `BK27.21` | breakout | 9 | another trend measure |
| 22 | `BK27.22` | value | 19 | bets on a return of long moves |
| 23 | `BK27.23` | acceleration | 9 | change of the trend |
| 24 | `BK27.24` | skew | 4 | another signal |
| 25 | `BK27.25` | dynamic optimisation | 11 | whole contracts chosen together |
| 26 | `BK27.26` | fast mean reversion | 4 | short horizon, opposite direction |
| 27 | `BK27.27` | safer fast mean reversion | 26 | a protective rule |
| 28 | `BK27.28` | spreads between instruments | 26 | two legs |
| 29 | `BK27.29` | triplets | 28 | three legs |
| 30 | `BK27.30` | calendar strategies | 28 | two dates of one market |

Four shared tactics apply as overlays across all 30 variants and are recorded once:
- `BK27.T1` — contract selection and rolling
- `BK27.T2` — execution
- `BK27.T3` — cash and compounding
- `BK27.T4` — risk management

Start with one complete record for a rule you have already worked on. If you do not have real contract data, write `"not replicated — synthetic demonstration only"`. That is an honest entry.

### Independent challenge (unanswered)

Do **not** look for an answer key for this challenge. Start from the **step 3** portfolio row (`X: +3` contracts @ 35,000, `Y: −3` @ 45,000, `Z: +3` @ 27,500), **100,000** in pledged bonds at **8%** haircut (collateral value **92,000**), **0** extra free cash, initial margins `X = 9,000`, `Y = 12,000`, `Z = 7,000` per contract (total margin **84,000**):

- On a roll day for market **X**, you sell all **3** expiring contracts at the prior close (`35,000` each) to close the old leg, the old contract gaps **−8%** overnight (reducing each contract's notional by `2,800` to `32,200` if still held or changing margin/PnL on any residual), and the broker **cancels** the buy leg of your roll into the next contract (`0` new contracts opened). Record the resulting gross and net exposure, the mark-to-market loss if the old leg filled before vs after the gap, the margin/collateral shortfall, and your written decision (re-enter, reduce, or flatten) before trading resumes.

### Empty-folder rerun & hand-in checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Results of Parts A to D and the negative-target failure case (`floor` vs `trunc`).
- [ ] Complete 13-field experiment records for your studied `BK27` variants (with `BK27.T1–T4` overlays linked).
- [ ] Two sentences for a client: what did the strategy earn, and what came from the currency?
- [ ] Your answer to the contract-gap and cancelled-roll challenge.
