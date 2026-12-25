# Lab · Defend one complete piece of work

Parts A to C are a rehearsal with made-up data. Part D is your own project and takes much longer.

### Part A · A trace across two desks

Rules agreed beforehand: one lot is 10 shares. The fee is 2 dollars per lot. The position may never exceed 40 lots. If ledger and broker disagree, no new orders go out until the cause is known.

| No. | Time | Event |
|---|---|---|
| 1 | Mon 16:00 | Research: target 20 lots |
| 2 | Mon 16:05 | Order A1: buy 20 |
| 3 | Tue 09:00 | Report F1: bought 12 lots at 50.00. Ledger 12 |
| 4 | Tue 09:01 | Report F2: bought 8 lots at 50.50. Ledger 20 |
| 5 | Tue 16:00 | Research: target 35 lots |
| 6 | Tue 16:05 | Order A2: buy 15 |
| 7 | Wed 09:00 | Report F3: bought 10 lots at 52.00. Ledger 30 |
| 8 | Wed 09:00 | Report F3: bought 10 lots at 52.00. Ledger 40 |
| 9 | Wed 09:02 | Report F4: bought 5 lots at 52.20. Ledger 45 |
| 10 | Wed 09:03 | Risk control: above the limit. Order A3: sell 10 |
| 11 | Wed 09:03 | Report F5: sold 10 lots at 51.50. Ledger 35 |
| 12 | Wed 16:00 | Closing price 53.00. Broker reports 25 lots |

1. Which is the first false entry? Which entries only made it visible?
2. Rebuild the ledger: position, cash and result at Wednesday's close.
3. What result did the false ledger show? What would the result have been without the mistake?
4. The target is 35 lots. Do you buy 10 lots on Thursday morning? Say what must be done first.

### Part B · The decision

The research desk registered this rule before the test:

> Range = estimate ± 2 standard errors. **Reject** if the whole range is below 0.10% a month. **Try on paper** if the whole range is above 0 and the average stays positive with doubled costs. Otherwise **hold**.

The test gave 36 months with an average of 0.30% a month after costs. The standard deviation is 1.8%. Costs were 0.25% a month.

5. Calculate the standard error, the range, and the average with doubled costs. What does the rule say?
6. Somebody proposes: "Next test: three more months." How much does the standard error change? How many months in total would bring it down to 0.15%?

### Part C · Four packets

Use the rule of Part B, without the condition about doubled costs. A dash means that the field is empty.

| | P | Q | R | S |
|---|---|---|---|---|
| Rule registered before the test | yes | yes | yes | yes |
| Open serious mistakes | – | 0 | 0 | 0 |
| Undeclared sources | – | 0 | 0 | 1 |
| Simulations called live | – | 0 | 0 | 1 |
| Reference to the run | – | run-41 | run-57 | run-60 |
| Author, second person | – | A, B | A, B | A, A |
| Rerun from an empty folder, same numbers | – | yes | yes | yes |
| Dissent | – | recorded | recorded | recorded |
| Next test | "x" | complete | complete | complete |
| Average, standard error | – | −0.10, 0.04 | 0.20, 0.25 | 0.90, 0.20 |
| Written decision | try on paper | reject | try on paper | try on paper |

7. For each packet answer two separate questions: Are the papers complete? Does the written decision follow from the numbers?

### Part D · Your own project

8. **Mandate.** Choose a market you have not worked on. One page, as in lesson 1.
9. **Registration.** Idea, data, number of tries, closed test period, rule for all three outcomes. Date it before the test.
10. **Both desks.** Produce signal, target, orders, fills, ledger, comparison with the broker's (simulated) statement, and an explained result. Include at least one missed fill and one repeated report.
11. **Exchange.** Give another learner the mandate, the rules and the frozen files, without the result. They start from an empty folder, compare positions first, then change one core assumption and run it again. You do the same with their work.
12. **Final page**, as in lesson 5.

If you have no partner, do the rerun yourself after a week, from the written rules only, and state clearly: "No independent reproduction."

### Failure case

Write your own checklist for packets as a table or program. Then hand it packet P. A checklist that treats an empty field as zero, or accepts any text as a next test, lets P through. Change it until P fails for every missing line and Q still passes.

### Hand in

- the answers to 1 to 7;
- your checklist and what it says about P, Q, R and S;
- from Part D: mandate, registration with its date, the ledger with its comparison, the other person's report, the final page.

### Independent challenge (unanswered, Project P12)

Do **not** look for an answer key for this challenge:

- Hand a second reviewer **only** the frozen inputs and mandate (before showing your report). Double the assumed fee from **2 to 4 dollars per lot** and rerun from an empty cache. Record whether the verdict changes and note every unexplained residual. A well-supported **"no"** passes.

### Empty-folder rerun checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every number matches your first run.
- [ ] Packet checker rejects incomplete packet `P` and accepts complete packet `Q`.
- [ ] Doubled-fee empty-cache independent rerun completed and signed off.
