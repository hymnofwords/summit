# Lab · Two books, one truth

### Part 1: by hand

Prices in ticks. Write down fills and book after each message.

| # | Message |
|---|---|
| 1 | sell 5 at 101 |
| 2 | sell 4 at 100 |
| 3 | sell 6 at 100 |
| 4 | buy 7 at 100 |
| – | cancel 3, then cancel 2 |
| 5 | buy 8 at 102 |

### Part 2: the simple book

Write `add`, `cancel` and `best` with `std::map`, `std::list` and `std::unordered_map`. Give yourself 45 minutes, as in an interview, and speak aloud while you do it. Your table is the first test.

### Part 3: the fast book

Prices from 1 to 2,000, ids consecutive from 0.

1. Array of levels, array of orders, chains by index.
2. Write a *single* function that takes an order out, and use it for cancelling and for complete fills.

### Part 4: the proof

3. Generate random messages: 10 to 45% cancels, prices close to a middle that wanders, quantities 1 to 9. Compare fills, cancel answers and best prices after **each** message. 200 runs with 5,000 messages.
4. Plant these errors one at a time in the fast book: (a) a partial fill does not reduce the total of the level; (b) a fill at the price of the incoming order; (c) a new order does not store its predecessor; (d) a buyer trades only below the limit. At which message does the comparison stop?

### Part 5: the clock

5. Time both with 2 million messages in blocks of 200. Compare the traded quantity as well. Where does the time go in the simple book?
