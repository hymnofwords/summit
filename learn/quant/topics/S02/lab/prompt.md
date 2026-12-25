# Lab · Two owners, one account

Work through this on paper first. You may then write a small program that plays the same steps.

### Part 1: the old copy

1. The main machine has made changes up to number 81. The copy has reached 78. Your last fill was change 80. May a cash check use the copy? What would it miss?
2. The main machine dies now and the copy takes over. How many changes are lost? Where could you find them?

### Part 2: the lost update

3. An account holds 800. One program takes out 150 and another adds 60. Both read 800 first. Write down every possible ending and the right one.
4. Give the account a version number and play it again, step by step. Which write is refused, and what does that program do next?

### Part 3: silence and two owners

The ledger starts with 5,000 in cash. The highest owner number it has seen is 4. These messages arrive in this order:

| # | Owner number | Message |
|---|---|---|
| 1 | 4 | order K1, cost 1,200 |
| 2 | 4 | order K2, cost 500 |
| 3 | 5 | "I am the new owner" |
| 4 | 5 | order K3, cost 900 |
| 5 | 4 | order K4, cost 300 |
| 6 | 5 | order K3, cost 900, sent again because no reply came |

Message 2 was sent by the old owner after it had already been replaced, but it arrived before message 3.

5. For each message give the ledger's answer and the cash afterwards.
6. **Break it.** Suppose the new owner read the cash after message 1 and before message 2, and only then announced itself. What cash does it believe in, and how far off is it?
7. The reply to K1 never reached the old owner. Write the steps it should have taken. What may it do if the broker answers "K1 is unknown"?

### Part 4: a burst

8. One stock sends 1,300 messages a second to a machine that handles 800. This lasts 20 seconds. Then 300 a second arrive. How many are waiting at the worst moment, and how long until none are?

**Hand in:** the table for step 5, the error in step 6, and your steps for the missing reply.
