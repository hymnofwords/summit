coins 25 10 5 1

| amount | greedy coins | best possible |
|---:|---:|---:|
| 6 | 2 | 2 |
| 30 | 2 | 2 |
| 41 | 4 | 4 |
| 99 | 9 | 9 |

greedy equals the best possible for every amount from 1 to 100: yes

items (kilos, value): (10,60) (20,100) (30,120); bag holds 50 kilos

| item | value per kilo | taken |
|---|---:|---:|
| (10,60) | 6 | 10 kilos |
| (20,100) | 5 | 20 kilos |
| (30,120) | 4 | 20 kilos |

best value: 240

road 140 km, range 40 km, stations at 10 25 40 60 70 85 100

| refuel number | stop at | the tank then reaches |
|---:|---:|---:|
| 1 | 40 | 80 |
| 2 | 70 | 110 |
| 3 | 100 | 140 |

refuels needed: 3

fuel greedy agrees with a search over all subsets of stations on 400 random roads
