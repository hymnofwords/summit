# Solution

### Part 1

The largest possible value is 2,000,000, and it practically never appears. We saw 1,736,641 and 1,538,510. Repair: `n.fetch_add(1)`.

{{code: lab/threads.cpp region=lost}}

### Part 2

{{code: lab/threads.cpp region=spsc}}

- "If the consumer sees the new `tail`, it also sees the **message** in the place before it."
- "If the producer sees the new `head`, the consumer has **finished reading** that place."

The comparison with a fingerprint:

{{code: lab/threads.cpp region=replay}}

20 of 20 identical.

### Part 3

4. Sequence number 0x2A = **42**. Price 0x000F7314 = 1,012,500 = **101.25**. Quantity 0x012C = **300**.

{{code: lab/threads.cpp region=message}}

5. With 24 bytes it returns `nullopt` before it reads anything.

{{code: lab/threads.cpp region=gap}}

6. In order, in order, waiting, waiting, old, in order (and 4 and 5 with it). Next expected: 6.

### Part 4

7. **No.** Two producers can read the same `tail` and write into the same place. The test helps only if it is rebuilt with two producers, and even then a green result would prove nothing. The argument "each counter has exactly one writer" no longer holds, and that is enough. Give each producer its own queue.

The complete program is `learn/quant/topics/S09/lab/threads.cpp`. It ends with `S09 threads PASS`.
