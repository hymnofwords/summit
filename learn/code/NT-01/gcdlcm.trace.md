Euclid on consecutive Fibonacci numbers is the slowest case for its size.

| a | b | gcd | steps | digits of a |
|---:|---:|---:|---:|---:|
| 55 | 34 | 1 | 8 | 2 |
| 6765 | 4181 | 1 | 18 | 4 |
| 102334155 | 63245986 | 1 | 38 | 9 |
| 1548008755920 | 956722026041 | 1 | 58 | 13 |
| 23416728348467685 | 14472334024676221 | 1 | 78 | 17 |

The largest number of steps seen on 20000 random pairs up to 10^18 was 53.

gcd and lcm facts hold for every pair in 1..120: g * lcm = a * b, gcd(a, b + k * a) = g, gcd(a, a + 1) = 1, and more.

With steps of 12 and 18 in either direction, the reachable positions near 0 are exactly the multiples of 6.

Largest m such that all the numbers leave the same remainder.

| numbers | gcd of differences | remainder |
|---|---:|---:|
| 17, 29, 41 | 12 | 5 |
| 10, 25, 40, 100 | 15 | 10 |
| 5, 5, 5 | 0 | any m |
| 7, 22 | 15 | 7 |

The gcd of differences matched a search over every m up to 60 on 500 random lists.

Pouring with two jugs.

| jugs | wanted | possible by the rule | possible by search |
|---|---:|:---:|:---:|
| 3 and 5 | 4 | yes | yes |
| 2 and 6 | 5 | no | no |
| 4 and 6 | 2 | yes | yes |
| 4 and 6 | 3 | no | no |
| 5 and 7 | 1 | yes | yes |

The rule matched the search for every pair of jugs up to 9 and every target up to 9.

lcm of 1..n grows fast.

| n | lcm(1..n) |
|---:|---:|
| 1 | 1 |
| 2 | 2 |
| 3 | 6 |
| 4 | 12 |
| 5 | 60 |
| 6 | 60 |
| 7 | 420 |
| 8 | 840 |
| 9 | 2520 |
| 10 | 2520 |
| 20 | 232792560 |
| 40 | 5342931457063200 |
| 41 | 219060189739591200 |
| 42 | 219060189739591200 |

lcm(1..n) first passes 10^18 at n = 43.

Reduced fractions.

| fraction | lowest terms |
|---|---|
| 6 / 8 | 3 / 4 |
| -6 / 8 | -3 / 4 |
| 6 / -8 | -3 / 4 |
| 0 / 5 | 0 / 1 |
| 9 / 3 | 3 / 1 |
