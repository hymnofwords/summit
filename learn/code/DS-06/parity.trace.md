Six players. Each rivalry puts its two players on opposite sides. The table shows parent[1..6] and flip[1..6], where flip is 0 if a player is on the same side as their parent and 1 if on the opposite side.

| step | rivalry | result | parent | flip |
|:---:|:---:|:---|:---:|:---:|
| 1 | 1-2 | joined: root 2 goes under root 1 | 1 1 3 4 5 6 | 0 1 0 0 0 0 |
| 2 | 3-4 | joined: root 4 goes under root 3 | 1 1 3 3 5 6 | 0 1 0 1 0 0 |
| 3 | 2-3 | joined: root 3 goes under root 1 | 1 1 1 3 5 6 | 0 1 0 1 0 0 |
| 4 | 5-6 | joined: root 6 goes under root 5 | 1 1 1 3 5 5 | 0 1 0 1 0 1 |
| 5 | 1-4 | already on opposite sides: fine | 1 1 1 1 5 5 | 0 1 0 1 0 1 |
| 6 | 1-3 | SAME side already: odd cycle | 1 1 1 1 5 5 | 0 1 0 1 0 1 |

The first five rivalries fit two sides. Rivalry 6 asks players 1 and 3 to be opposite, but rivalries 1 and 3 already put them on the same side (1 opposite 2, 2 opposite 3). The first impossible rivalry is number 6.
