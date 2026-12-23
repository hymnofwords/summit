Five cities with values 4, 7, 1, 9, 3. Each root stores size, sum, smallest and largest value of its set.

| step | call | new root | size | sum | smallest | largest |
|:---:|:---|:---:|:---:|:---:|:---:|:---:|
| 1 | unite(1,2) | 1 | 2 | 11 | 4 | 7 |
| 2 | unite(3,4) | 3 | 2 | 10 | 1 | 9 |
| 3 | unite(2,3) | 1 | 4 | 21 | 1 | 9 |
| 4 | unite(5,1) | 1 | 5 | 24 | 1 | 9 |

Each unite does one find per side and then merges two small records into one, so a unite costs about the same as without the extra data. At the end the whole set has size 5, sum 24, smallest 1 and largest 9, and any city can read this by calling find and looking at its root.
