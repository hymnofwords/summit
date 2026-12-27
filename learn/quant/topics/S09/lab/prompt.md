# Lab · Lose, repair, prove

### Part 1: lose

Two threads each increase the same `std::atomic<long long>` a million times with `n.store(n.load() + 1)`. Run it five times and write down the results. What is the largest possible value, and which one do you never see? Then repair it.

### Part 2: a queue

Write a ring for one producer and one consumer, with N = 256.

1. Which thread writes `head`, which `tail`? Write it into the code as a comment.
2. Which `store` is `release`, which `load` is `acquire`? For each pair, finish the sentence: "If the other side sees this value, it also sees …"
3. Send 500,000 numbered messages. Calculate a fingerprint over all fields in the order in which they arrive. Compare it with that of the input, 20 times, with random pauses.

### Part 3: a message

The message `Add` has 25 bytes, big-endian: type `A`, sequence number (8), id (8), price in 1/10,000 (4), quantity (4).

```input
41 00 00 00 00 00 00 00 2A 00 00 00 01 A1 3B 86 01 00 0F 73 14 00 00 01 2C
```

4. Decode by hand: sequence number, price and quantity.
5. Write `parse_add`. What does it do with 24 bytes?
6. The sequence numbers arrive as 1, 2, 4, 5, 2, 3. Write a class that says for each: in order, waiting, or old.

### Part 4: think

7. Your test is green 20 times. A colleague now wants *two* threads to call `push`. What do you answer, and does your test help you?
