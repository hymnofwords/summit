# Lab · Whole trades and a time bill

Work by hand, in a spreadsheet or with your own code.

### Part A · Five trades

The risk budget is 10. You may hold at most 3 trades, each completely or not at all.

| Trade | A | B | C | D | E |
|---|---|---|---|---|---|
| Expected gain | 7.0 | 6.2 | 6.0 | 3.0 | 1.4 |
| Risk | 6 | 5 | 5 | 3 | 1 |

1. **Greedy:** order the trades by gain per risk. Go down the list and take each one that still fits. Write the chosen trades, risk and gain.
2. **Exact:** list the subsets with up to 3 trades and a risk of at most 10. Find the best gain.
3. **Bound:** allow one fraction. Take the trades in the same order, and take only a part of the first one that does not fit. Check that this uses no more than 3 trades in total.
4. Report the exact gap in units and in percent, and the gap you would report if you did not know the exact answer.

### Part B · How long would a complete search take?

5. A program checks one million subsets per second. How long does it need for all subsets of 25 trades, and of 40? State what exactly you are counting.

### Part C · Sharing the work

100 tasks take 0.5 milliseconds each. Handing over one package costs 5 milliseconds, and there are 4 workers. Each worker handles its own packages.

6. Calculate the total time for one worker without packages, for 100 packages of one task, and for 4 packages of 25. Then run a real 1-worker vs 4-worker benchmark on the exact discrete search (checking subsets with up to 3 trades) and confirm both return the exact same feasible optimum (`B+C = 12.2`) while recording elapsed milliseconds and peak memory.
7. A fast version of one step needs a table with an entry for each pair of 20,000 rows, at 8 bytes per entry. How much memory is that? Suggest a way to use less.

### Failure case

Round the answer of step 3 to the nearest whole trades. Check it against both limits. Then write the line you would add to a program so that such an answer can never be sent as an order.

### Hand in

- the three results of Part A with both gaps;
- the two search times with your definition of what is counted;
- the three times and the memory estimate;
- the broken rule from the failure case and your check;
- a test plan of at most five lines for a supplier who says "our card solves this 50 times faster".
