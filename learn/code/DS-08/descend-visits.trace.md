| Method (n = 200000, 200000 random questions) | Average nodes visited | Most nodes visited |
|---|---:|---:|
| k-th 1 by binary search on r, one sum query per round | 456 | 484 |
| k-th 1 by walking down | 19 | 19 |
| first(x, from p) with both tests | 28.6 | 53 |
| first(x, from p) without the maximum test (200 questions) | | 1424 |
| first(10^9, from 0), larger than every value: with both tests | | 1 |
| the same question without the maximum test | | 399999 |

Both k-th methods gave the same answers: yes.
