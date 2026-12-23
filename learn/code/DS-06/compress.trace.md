Six cities in a chain: 1 points to 2, 2 to 3, and so on, and city 6 is the root. The table shows parent[1] to parent[6].

| moment | parent of 1 2 3 4 5 6 |
|:---|:---:|
| start | 2 3 4 5 6 6 |
| after find(1) with compression | 6 6 6 6 6 6 |

find(1) climbed 5 links to reach root 6, and every city on the way now points straight at it.

| next call | links climbed |
|:---|:---:|
| find(1) | 1 |
| find(3) | 1 |
| find(5) | 1 |
| find(6) | 0 |

The first call paid for the whole chain. Every later call needs at most one link.
