n = 9, k = 3. The k ones need k - 1 = 2 zeros between them, so the right-hand part is 5 characters long: 1 0 1 0 1.

| step | text so far |
|---:|---|
| zeros for the 4 free places | 0000 |
| after block 1 (a one, then a zero) | 000010 |
| after block 2 (a one, then a zero) | 00001010 |
| last one | 000010101 |

Answer: 000010101. A smaller string would need a 0 in place 5, where this one has its first 1, and then 3 separated ones would have to fit in the last 4 places. They need 5.
