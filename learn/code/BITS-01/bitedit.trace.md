Starting from x = 01101001 (105):

| operation | mask used | result | value |
|---|---|---|---:|
| test bit 3 | 00001000 | 00000001 | 1 |
| set bit 2 | 00000100 | 01101101 | 109 |
| clear bit 0 | 11111110 | 01101000 | 104 |
| toggle bit 7 | 10000000 | 11101001 | 233 |
| assign bit 6 = 0 | 01000000 | 00101001 | 41 |

| field | bits | value |
|---|---|---:|
| 3 bits from bit 2 | 010 | 2 |
| after writing 110 there | 01111001 | 121 |
| bits 1 to 4 set (setRange) | 00011110 | 30 |

Swapping bits 0 and 3 of 01101001 gives 01101001 (both were 1, nothing changes); swapping 0 and 1 gives 01101010.

The one bits of 105 are at positions: 0 3 5 6.

A BitArray of 1000 flags uses 16 words (128 bytes). Flags 0, 64, 500, 999 are set: 1111; flag 63 is 0.

Edits, fields, swaps and the BitArray matched std::bitset and a vector of bools on thousands of random operations.
