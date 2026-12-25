# Lab · Matcher and reader

Write a price-time matcher that also emits messages, and a separate reader that only applies them. Compare the two books after every instruction.

Instructions, in order (prices in ticks):

1. buy b1 100 at 99
2. buy b2 200 at 99
3. sell s1 150 at 101
4. sell s9 150 at 99
5. cancel 50 of b2
6. replace s1 with s2, 80 at 100
7. buy b3 100 at 100
8. sell s3 60 at 102

Report every fill and the final book. Then drop one message from the reader's input and show that the gap is detected.
