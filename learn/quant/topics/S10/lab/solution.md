# Solution

### Part 1

Message 4: 4 shares from order 2 and 3 from order 3, both at 100. Cancel 3 works (3 shares), cancel 2 does not (already filled). Message 5: 5 shares from order 1 at **101**; the remaining 3 become the best bid at 102.

### Part 2

{{code: lab/book.hpp region=simple}}

### Part 3

{{code: lab/book.hpp region=fast}}

### Part 4

{{code: lab/book.cpp region=messages}}

{{code: lab/book.cpp region=compare}}

1,000,000 messages without a difference. With planted errors, first difference for the seeds 1, 2 and 3:

| Error | Message |
|---|---|
| (a) total not reduced | 20, 203, 6 |
| (b) wrong price | 3, 203, 4 |
| (c) predecessor missing | 43, 74, 58 |
| (d) only below the limit | 20, 43, 6 |

Each was found in 200 of 200 runs. Your numbers depend on your generator.

### Part 5

About 95 to 115 ns against 14 to 15 ns per message on our computer, with the same 1,014,844 shares traded. In the simple book the time goes into requests for memory (a list node and a hash entry per order), into jumps to distant memory, and into the hash table.

Files: `learn/quant/topics/S10/lab/book.hpp` and `book.cpp`. The program ends with `S10 book PASS`.
