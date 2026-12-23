| word | count |
|---|---:|
| apple | 1 |
| fig | 3 |
| kiwi | 1 |
| pear | 2 |

| id | count |
|---:|---:|
| 5 | 1 |
| 17 | 2 |
| 4000000000000 | 3 |
| 999999999999999999 | 1 |

Entries before the queries: 4. After four queries with find: 4. After the same four with operator[]: 7.

| position | value | rank |
|---:|---:|---:|
| 0 | 4000000000000 | 2 |
| 1 | 17 | 1 |
| 2 | 4000000000000 | 2 |
| 3 | 999999999999999999 | 3 |
| 4 | 17 | 1 |
| 5 | 4000000000000 | 2 |
| 6 | 5 | 0 |

map, unordered_map and compression gave the same counts on 300 random lists.

Values up to 10^18 would need an array of 1000000000000000000 slots; the map above holds 4 entries.
