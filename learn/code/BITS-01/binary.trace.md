| decimal | binary (8 bits) | place values added |
|---:|---|---|
| 0 | 00000000 | nothing |
| 1 | 00000001 | 1 |
| 2 | 00000010 | 2 |
| 5 | 00000101 | 4 + 1 |
| 10 | 00001010 | 8 + 2 |
| 43 | 00101011 | 32 + 8 + 2 + 1 |
| 100 | 01100100 | 64 + 32 + 4 |
| 255 | 11111111 | 128 + 64 + 32 + 16 + 8 + 4 + 2 + 1 |

Writing 43 by dividing by 2 and keeping the remainders:

| step | number | remainder (next bit from the right) |
|---:|---:|---:|
| 1 | 43 | 1 |
| 2 | 21 | 1 |
| 3 | 10 | 0 |
| 4 | 5 | 1 |
| 5 | 2 | 0 |
| 6 | 1 | 1 |

Read the remainders from the last to the first: 101011.

| n | binary | bitLength | floor(log2 n) + 1 |
|---:|---|---:|---:|
| 1 | 1 | 1 | 1 |
| 2 | 10 | 2 | 2 |
| 3 | 11 | 2 | 2 |
| 4 | 100 | 3 | 3 |
| 7 | 111 | 3 | 3 |
| 8 | 1000 | 4 | 4 |
| 1000 | 1111101000 | 10 | 10 |
| 1000000 | 11110100001001000000 | 20 | 20 |
| 1000000000 | 11101110... | 30 | 30 |

| x | power of two? | next power of two |
|---:|:---:|---:|
| 1 | yes | 1 |
| 6 | no | 8 |
| 8 | yes | 8 |
| 9 | no | 16 |
| 64 | yes | 64 |
| 100 | no | 128 |

The largest int is 2147483647 = 2^31 - 1, the largest unsigned int is 4294967295 = 2^32 - 1, and the largest long long is 9223372036854775807 = 2^63 - 1.

Conversions, lengths and powers matched std::bitset and the builtins on 3000 random numbers.
