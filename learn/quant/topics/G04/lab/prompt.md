# Lab · Clean a tape and cut it into bars

| No. | Minute | Message |
|---|---|---|
| 1 | 0 | quote: buy 200 at 80.00, sell 600 at 80.08 |
| 2 | 0 | trade: 50 at 80.08 |
| 3 | 0 | trade: 150 at 80.00 |
| 4 | 1 | trade: 100 at 80.00 |
| 5 | 1 | quote: buy 100 at 80.10, sell 100 at 80.06 |
| 6 | 1 | trade: 300 at 79.80, happened before minute 0 |
| 8 | 3 | quote: buy 300 at 80.04, sell 100 at 80.08 |
| 9 | 3 | trade: 250 at 80.08 |
| 10 | 3 | trade: 100 at 80.04 |
| 11 | 3 | cancel trade 4 |

### Part 1: clean

1. List the messages that need care and say what you do with each. One problem is not a message at all.
2. For each good quote, work out the mid and the microprice.
3. List the trades you keep and give each a sign, using the last good quote before it.

### Part 2: cut

4. Build one-minute bars for minutes 0 to 3, with open, high, low, close and shares.
5. Build volume bars of 200 shares without splitting trades. Mark any unfinished bar.
6. Add up shares and money for the kept trades, and for both sets of bars. All three must agree.

### Part 3: count and doubt

7. Give the net, the larger side and the longest streak of your signs.
8. You go long at 80.04 in minute 3 with a target of 80.08 and a stop at 80.00. A second feed says that minute's low was 80.00. What can you say about the result?

**Hand in:** the cleaned trades with signs, both sets of bars with matching totals, and your answer to step 8 in one sentence.
