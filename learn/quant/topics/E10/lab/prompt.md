# Lab · The die market, five rounds

A ticket pays the face of one fair **ten-sided** die (1 to 10). You are the dealer. Each trade is one ticket. Write your answers before checking.

**Round 1: nobody knows anything.** Customers arrive one at a time. They buy or sell with equal chance and always trade.

1. Give the hard limits and the fair value. You quote 4.5 bid, 6.5 ask. What do you make per customer on average?

**Round 2: partial information.** Now one customer in four has been told whether the roll is low (1 to 5) or high (6 to 10), and nothing more. They buy if their average value is above your ask, sell if it is below your bid, and otherwise leave. The others behave as before.

2. At 4.5 and 6.5, what do you make or lose per customer?
3. Find the bid and ask at which you break even.
4. At those prices, a customer buys. What is the ticket worth to you now?

**Round 3: the interviewer changes a condition.** The round restarts with fresh flow, but the interviewer announces: "The roll is even." The informed still learn low or high.

5. Pull your quote. Give the new fair value, then the new break-even bid and ask.
6. Before the next customer you are short 3 tickets and γσ² = 0.2. Keep the same distances from your value to your bid and ask as in question 5, then add the inventory shift. What do you quote?

Say each revised quote aloud with one sentence of reason.

### Round 4 · Noisy signal (Project P2)

**Reset the Round 3 restriction:** the die is **all ten faces (1 to 10)** again (NOT even-only). Keep the **25%** informed share. Change what the informed customer knows: instead of exact `low`/`high`, they receive a **noisy signal** that is right **80%** of the time and wrong **20%** of the time.

7. Compute `E[die | signal = "high"]` and `E[die | signal = "low"]`.
8. At **4.5 bid / 6.5 ask**, compute your new expected profit per customer and compare with Round 2.
9. Solve for the new **break-even half-width `h`** and quote (centred on 5.5).
10. **Failure case:** Explain what happens if a dealer ignores fill conditioning and quotes `5.5 ± 0.25` (5.25 / 5.75) against this flow.

### Round 5 · Fresh variation (unanswered)

Do **not** look for an answer key for Round 5 (still all ten faces 1 to 10):

11. Signal accuracy drops to **70%**, informed share rises to **40%**, and you start long **+2 tickets** with `γσ² = 0.2`. Give the conditional expectations, break-even half-width, and inventory-shifted quote — and explicitly verify whether **both** informed sides still want to trade after the inventory shift.

### Empty-folder rerun checklist

- [ ] Enumerate all 10 faces for Rounds 1–4 (even-only in Round 3, all ten in Rounds 4–5) and verify zero profit at every break-even quote.
- [ ] Compare Round 4 noisy-signal profit directly against Round 2 exact-signal profit.
- [ ] Complete Round 5 aloud with one sentence of reason per revised quote, checking both informed sides after inventory skew.
