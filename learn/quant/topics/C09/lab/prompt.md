# Lab · One account, three events

Your books are kept in pounds (GBP). At the start, GBP/USD is 1.2500 and you hold:

- 100 shares of a stock at 80.00 USD
- 50 fund units at a NAV of 40.00 USD

Then, with no other news: the stock goes ex-dividend with 1.00 per share (not yet paid), and afterwards splits two for one. Finally GBP/USD becomes 1.2800 / 1.2804.

1. Give the value in USD at the start, after the ex-date and after the split.
2. Give the value in GBP at the start and at the end, using 1.2800.
3. How much of the change came from the stock and the fund, and how much from the currency?
4. If you actually converted all the dollars at the end, at which side of the quote, and how many pounds?

### Step 5 · Conflicting duplicate corporate-action feed (Project P1)

Two records arrive for the same stock ex-date on your **100 shares**: Record A says dividend **1.00 USD**, Record B says dividend **1.20 USD**.

5. Compute the USD and GBP (at 1.2800) error if your loader silently lets Record B overwrite Record A instead of quarantining both records pending the official notice.

### Step 6 · Unanswered variation

6. A feed delivers two conflicting split ratios (2:1 vs 3:1) on the same ex-date for a stock priced in **EUR** (`EUR/USD = 1.1000`). Record the quarantine entry, affected positions, and FX conversion needed once resolved.

### Empty-folder rerun checklist

- [ ] Verify USD total stays 10,000 across start, ex-date, and split; GBP changes only from FX.
- [ ] Confirm conversion uses the ask (1.2804) when buying GBP with USD.
- [ ] Confirm conflicting duplicate corporate actions are quarantined, never silently overwritten.
- [ ] Complete Step 6 independently.
