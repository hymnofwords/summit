| Computation | Result |
|---|---:|
| n mod p | 1 |
| n mod p x 2^(n - 1) mod p, exponent kept whole | 2 |
| n mod p x 2^((n mod p) - 1) mod p, exponent reduced mod p | 1 |
| n mod p x 2^((n - 1) mod (p - 1)) mod p, exponent reduced mod p - 1 | 2 |
