# Lab · Two deliveries, one decision

The exchange was open on **250** days. You have deliveries A and B. A is your main source.

| Stock | ID in A | ID in B | Dividend in A | Dividend in B | Days in A | Days in B |
|---|---|---|---|---|---|---|
| P | 101 | 101 | 0.50 | 0.50 | 250 | 250 |
| Q | 102 | 102 | 0.80 | 0.95 | 250 | 250 |
| R | 103 | 207 | 0 | 0 | 250 | 250 |
| S | 104 | 104 | 0.20 | 0.20 | 250 | 251 |
| T | 105 | not there | 0.10 | not there | 250 | not there |

Results that already exist:

| Result | Made from |
|---|---|
| Test 1 | P and Q |
| Test 2 | S |
| Report 1 | test 1 |
| Report 2 | test 2 and T |
| Report 3 | test 2 and R |

### Part 1: decide

1. List every difference and say what kind it is.
2. Write release 1: for each stock, release or hold back, with a reason. T is a judgement. Say what you would want to know.
3. Which results are out of date? Follow every link.

### Part 2: count

4. Messages are numbered 1 to 2,000. Your file has 1,998 lines, and 3 are repeats. How many messages are missing?
5. You suspect that 1% of rows are bad. What chance do 50 random checks give you of finding one? And 300?

### Part 3: news arrives

6. The company's notice says Q paid 0.95. What goes into release 2? What happens to test 1 and report 1?
7. A manager wants to use 0.875 for Q "until it is settled, so nothing is delayed". Write a two-sentence reply.

**Hand in:** both releases, the list of results that are out of date, and your reply.

### Part 4 · Project P3: Reference replay ledger and future-price invariance

Use fee **1** per filled order, zero cash yield, one currency, no borrowing. Each order fills at the stated open. You see the next open only after committing the prior decision.

| Event | Decision or event | Close / open | Expected cash | Expected units | Expected equity |
|---:|---|---|---:|---:|---:|
| 0 | Start | — | 1,000 | 0 | 1,000 |
| 1 | Close 99, request Buy 4 for next open | 99 | ? | ? | ? |
| 2 | Buy 4 at 100 and pay fee 1 | 100 | ? | ? | ? |
| 3 | Close 102, hold | 102 | ? | ? | ? |
| 4 | Split 2:1, reference mark 51 | 51 | ? | ? | ? |
| 5 | Receive dividend 0.25 each. Close 50, request Exit | 50 | ? | ? | ? |
| 6 | Sell 8 at 49 and pay fee 1 | 49 | ? | ? | ? |

8. Fill in every row and verify final wealth. Reconcile capital gain/loss, dividends received, and fees paid to total change in wealth.
9. **Failure case (future-price invariance):** Change Event 6's open from **49** to **35**. Show which rows change and verify that Events **0 to 5** (every earlier decision and order) stay identical. Explain what a leaking engine would do at Event 5.
10. **Fresh variation (unanswered):** Alternate tape where Event 6 fills only **5 of the 8 shares at 49** (fee 1), leaving 3 marked at **48** at the end of Event 6, and Event 7 fills the remaining **3 at 47** (fee 1). Reconcile cash, units, and equity on Events 6 and 7, and list the first row that diverges from the full-fill tape.

### Empty-folder rerun checklist

- [ ] Copy your own script and fixed inputs into an empty folder, run it from scratch, and confirm every check matches your first run.
- [ ] Hand-check all 7 rows of the Part 4 tape and the economic bridge (`capital + dividend − fees`).
- [ ] Confirm mutating Event 6 open (49 → 35) leaves Events 0..5 unchanged.
- [ ] Record the alternate partial-fill tape and first divergent row.
