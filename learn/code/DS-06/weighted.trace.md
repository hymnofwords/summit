Five hikers, heights unknown. Each fact says how much taller hiker b is than hiker a. pot[x] is the height of x minus the height of its parent.

| step | fact | result | parent | pot |
|:---:|:---|:---|:---:|:---:|
| 1 | h2 - h1 = 5 | joined: root 2 under root 1 | 1 1 3 4 5 | 0 5 0 0 0 |
| 2 | h2 - h3 = 1 | joined: root 3 under root 1 | 1 1 1 4 5 | 0 5 4 0 0 |
| 3 | h4 - h3 = -4 | joined: root 4 under root 1 | 1 1 1 1 5 | 0 5 4 0 0 |
| 4 | h4 - h1 = 0 | known already: consistent | 1 1 1 1 5 | 0 5 4 0 0 |
| 5 | h4 - h1 = 2 | CONTRADICTION: known gap is 0 | 1 1 1 1 5 | 0 5 4 0 0 |

Facts 1 to 3 build one tree: hiker 2 is 5 taller than hiker 1, hiker 3 is 1 shorter than hiker 2, and hiker 4 is 4 shorter than hiker 3. So hiker 4 is 5 - 1 - 4 = 0 taller than hiker 1. Fact 4 repeats that and is accepted. Fact 5 claims a gap of 2, contradicts the known 0, and is refused; the table is unchanged.
