# Solution

### Measured on one ordinary desktop computer

| | A | B | Reason |
|---|---|---|---|
| 1 | 2.2 ns | 0.45 ns | eight useful prices per cache line instead of one |
| 2 | 33 ns | 2.4 ns | request and return of memory |
| 3 | 2.9 ns | 0.2 ns | wrong guesses: half against almost none |
| 4 | 0.83 ns | 0.42 ns | without a call the compiler sees everything in one piece |
| 5 | 1.0 ns | 27 ns | L1 cache against main memory |

Your numbers will be different. If the *order* is different, look for the reason; that is the most instructive case.

### The helpers

{{code: lab/fast.cpp region=timer}}

### The branch

{{code: lab/fast.cpp region=branch}}

### The questions

1. Memory: 1, 2 and 5. Branch: 3. The compiler's view: 4.
2. If random and sorted take the *same* time, there is no real jump any more: the compiler has made a selection out of it. With GCC this is what happened to our plain `if`.
3. On Windows we found **100 ns**. Read the clock until its value changes, and take the smallest difference of 1,000 attempts.
4. Without `reserve` the largest block took 1.4 **milliseconds**, because the vector moved. With `reserve` this peak disappears; p50 hardly changes. Small peaks remain, from other programs and from memory touched for the first time.

The complete program is `learn/quant/topics/S08/lab/fast.cpp`. It ends with `S08 fast PASS`.
