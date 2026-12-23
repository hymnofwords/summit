40 tickets, 3 priorities: stable_sort keeps arrival order inside each priority: yes; sort keeps it: no

| job (n = 200000) | tool | comparisons made | other work |
|---|---|---:|---|
| any values | sort | 4237368 | |
| any values, stable | stable_sort | 3389356 | extra memory |
| values 0..99 | counting | 0 | 200100 steps |
| values 0..99 | sort | 3320712 | |
| the middle value only | nth_element | 627654 | |
| the 10 smallest, in order | partial_sort | 200440 | |

reference: n log2 n = 3521928, n = 200000
