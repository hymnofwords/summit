# Lab · A put, node by node

Build a four-step tree and produce the full plan for an American put.

Setup: share 60, each step up × 1.1 or down × 0.9, cash grows by 1.01 per step, strike 62, no dividend, no fees.

1. Before any pricing, write the check that the tree is valid. Then show it rejects a growth factor of 1.12.
2. List the share prices at every node (dates 0 to 4).
3. Working backwards, record at every node before expiry: the wait value, the exercise value, the option value and your choice.
4. At every node before expiry, record the shares and cash that copy the put over the next step.
5. State the exercise frontier: on each date, the highest share price at which you exercise.
6. Price the European put on the same tree and explain the difference.
7. Follow the path down, up, down. At each node show that the old holding is worth enough to buy the new one. Is any money left over?

Do it by hand, or write a program and check one node by hand. Predict first: will the frontier rise or fall as expiry approaches?
