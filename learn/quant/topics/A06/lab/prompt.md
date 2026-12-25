# Lab · Two routes to one value

Payments: 100 on day 90, 100 on day 200, 1,100 on day 365. Effective annual rate 8%, actual/365.

1. Write `value_by_discounting(flows, rate)`: discount each payment to day 0 and add.
2. Write `value_by_rollback(flows, rate)`: start at the last date and walk backwards.
3. Before running, say what both should give at a rate of 0.
4. Check they agree to within 0.000001. Shuffle the input order and check again.
5. Reject a rate of -1 or below with a clear message.
