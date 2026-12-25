# Lab solution

### Part 1

1. Each fill once:

| Event | Cash | Shares |
|---|---|---|
| F1 | 7,499.00 | 10 |
| F2 | 7,238.00 | 15 |
| F2 again | 7,238.00 | 15 |
| F3 | 7,649.00 | 7 |
| F4 | **7,844.00** | **3** |

### Part 2

2. F3 is read again and skipped, because its ID is known. **7,844.00 and 3 shares**, the same as at night.
3. F2 and F3 are both booked twice: **7,994.00 and 0 shares**. It looks as if you own nothing, and a position of zero is the last place where anyone looks for a mistake. In truth you own 3 shares that nobody watches.
4. F3 is never booked: **7,433.00 and 11 shares**. The IDs do not help. They protect against counting twice, not against skipping. Save the books and the place in one step, or save the books first.
5. H3 has left the machine. Ask the broker about H3 by its ID. If the broker knows it, take over its state and send nothing. If not, send it again only with the same ID, and only if a repeat would be refused or the first can no longer arrive. The log says that F3 happened and that you **wanted** to send H3. It does not know what the broker received.

In our simulation the program sent H3 again after the restart without asking, and the broker received it twice.

### Part 3

6. By arrival: 30 + 20 = **50**. With a wait of 5 seconds, the bar closes when the trade from 10:01:06 is seen, because 10:01:06 minus 5 seconds is 10:01:01. It holds 30 + 20 + 50 = **100**, and 40 come too late. Complete: **140**.
7. **7 seconds.** With 6 seconds the watermark reaches exactly 10:01:00 when the trade from 10:01:06 arrives, and the bar closes. With 7 it is 10:00:59 and the bar is still open. The cost: every bar, on every day, is finished later. And this is one minute of one day. Another trade may be 20 seconds late.

### Part 4

8. Take F1 back: +501.00 in cash and −10 shares. Book it again at the right price: −503.00 and +10 shares. The cash falls by **2.00** and the shares stay the same.
