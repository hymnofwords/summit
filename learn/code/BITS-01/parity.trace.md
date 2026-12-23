Folding the 8-bit value 10110100 (it has 4 ones):

| step | value | after x ^= x >> shift |
|---|---|---|
| shift 4 | 10110100 | 10111111 |
| shift 2 | 10111111 | 10010000 |
| shift 1 | 10010000 | 11011000 |

Bit 0 of the last row is 0, so the parity is 0 (even number of ones).

| x | ones | loop | fold | table | builtin |
|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 0 | 0 | 0 | 0 |
| 1 | 1 | 1 | 1 | 1 | 1 |
| 7 | 3 | 1 | 1 | 1 | 1 |
| 255 | 8 | 0 | 0 | 0 | 0 |
| 17361641481138401520 | 32 | 0 | 0 | 0 | 0 |
| 9223372036854775809 | 2 | 0 | 0 | 0 | 0 |
| 18446744073709551615 | 64 | 0 | 0 | 0 | 0 |
| 3735928559 | 24 | 0 | 0 | 0 | 0 |

Message 01101011 is sent as 011010111 (intact: 1). After one flipped bit, 011000111 (intact: 0). Two flipped bits: 011110101 (intact: 1).

A 4 x 4 grid with row parities 1110 and column parities 0100. Bit 9 flips in transit; the receiver finds position 9 (row 2, column 1).

Loop, fold and table agree with the builtin, and the checks found every single flipped bit in 3000 random cases.
