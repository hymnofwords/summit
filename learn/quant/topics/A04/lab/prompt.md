# Lab · Quote the die (Project P0: Trade diary)

A ticket pays one fair die. A customer sees the roll and trades only for a strict gain.

### Part 1 · Six-state quote table

1. With bid 3 and ask 4, fill in six rows by hand: face, customer's action, dealer's profit.
2. Work out the dealer's loss per roll and per fill.
3. Change the quote to 2.5 and 4.5. Predict whether the loss per roll rises or falls, then fill the rows again.
4. Find the tightest quote, centred on 3.5, at which this customer never trades.

### Part 2 · Signed trade journal and failure case

Start cash is **100.00**. Fee is **0.25 per filled trade** (paid by the dealer). Quote is **3 bid / 4 ask** against an informed customer. Three rolls arrive in sequence: **face 1, face 4, face 6**.

5. Write one signed journal row per roll: roll, face, action, cash outflow/inflow, fee, settlement payoff, net change, and running cash. Confirm ending cash.
6. **Failure case:** What happens to ending cash if a trader omits the fee on both filled trades, or drops the minus sign on the buy outflow when settling face 1?

### Part 3 · Flip the dealer role and add a fee

Swap seats: **you are the informed customer** facing a dealer quoting **2.5 bid / 4.5 ask**, and you pay a **0.25 fee per trade**.

7. For each face 1..6, decide whether you sell at 2.5, stay out, or buy at 4.5, and compute your net profit after the fee. Give your average profit per roll and per fill.

### Part 4 · Fresh variation (unanswered)

Do **not** look for an answer key for this part. Work it independently:

8. An **8-sided die** (1..8) is quoted at **3.0 bid / 6.0 ask**. You are the informed customer and pay a **0.60 fee per trade**. (This exercise is separate from the assessment questions.) Which faces trade, what is your net profit per roll, and what is your net profit per fill?
9. Before reversing the mistake, note this **erroneous row** entered for Roll 2 (face 4): `Roll 2 | Face 4 | Buy at 3 | Trade cash −3.00 | Fee −0.25 | Settlement +4.00 | Net +0.75`. Add one **reversal entry** that zeroes out that erroneous row, followed by the corrected **no-trade** line for face 4.

### Empty-folder rerun & hand-in checklist

- [ ] Start from a blank sheet or empty folder with only this prompt.
- [ ] Six-state quote table for 3/4 and 2.5/4.5 agrees on per-roll and per-fill totals.
- [ ] Signed journal reconciles: `start cash + sum(net changes) = ending cash`.
- [ ] Quantify the impact of omitting both fees and of dropping the minus sign on the buy outflow.
- [ ] Flipped-role calculation (2.5/4.5, fee 0.25) is completed and checked.
- [ ] Unanswered 8-sided variation and reversal + corrected no-trade entry for face 4 are recorded.
