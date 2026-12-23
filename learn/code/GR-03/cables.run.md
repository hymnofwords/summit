```output
| rooms | cables | networks tried | has a loop (true answer) | check A wrong | check B wrong | check C wrong |
|---:|---:|---:|---:|---:|---:|---:|
| 4 | 3 | 4000 | 3248 | 0 | 755 | 0 |
| 6 | 4 | 4000 | 3007 | 0 | 692 | 0 |
| 8 | 5 | 4000 | 2905 | 0 | 605 | 0 |
| 10 | 7 | 4000 | 3334 | 0 | 592 | 0 |

Check A still answers yes or no correctly, because the parent room meets the second cable later on its own list. Check B, the version that only trusts nodes on the current path (the version that can print the loop), misses loops made of two cables between the same pair of rooms. Skipping the parent cable by its number is right in every case.
```

Exit code: 0
