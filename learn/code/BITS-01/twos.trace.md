| pattern | as unsigned | as signed (4 bits) |
|---|---:|---:|
| 0000 | 0 | 0 |
| 0001 | 1 | 1 |
| 0010 | 2 | 2 |
| 0011 | 3 | 3 |
| 0100 | 4 | 4 |
| 0101 | 5 | 5 |
| 0110 | 6 | 6 |
| 0111 | 7 | 7 |
| 1000 | 8 | -8 |
| 1001 | 9 | -7 |
| 1010 | 10 | -6 |
| 1011 | 11 | -5 |
| 1100 | 12 | -4 |
| 1101 | 13 | -3 |
| 1110 | 14 | -2 |
| 1111 | 15 | -1 |

Negating 43 in 8 bits by hand:

| step | bits |
|---|---|
| 43 | 00101011 |
| invert every bit | 11010100 |
| add one | 11010101 |

The pattern 11010101 read as an unsigned number is 213 = 256 - 43, and read as a signed number it is -43.

| 8-bit sum | result pattern | signed value |
|---|---|---:|
| 100 + 27 | 01111111 | 127 |
| 127 + 1 | 10000000 | -128 |
| 200 + 100 | 00101100 | 44 |
| 255 + 1 | 00000000 | 0 |

| x | x >> 1 | x / 2 |
|---:|---:|---:|
| 7 | 3 | 3 |
| 6 | 3 | 3 |
| -6 | -3 | -3 |
| -7 | -4 | -3 |
| -1 | -1 | 0 |

In 32 bits, -1 is the pattern 11111111111111111111111111111111, and ~x equals -x - 1: ~29 = -30.

Reading, negating and adding patterns matched int8_t, int16_t and plain arithmetic on 3000 random cases.
