| a | b | compare | std::string says |
|---|---|:---:|:---:|
| apple | apply | -1 | -1 |
| ab | abc | -1 | -1 |
| b | abc | 1 | 1 |
| Zebra | apple | -1 | -1 |
| 10 | 9 | -1 | -1 |
| same | same | 0 | 0 |

parts b ba a ab

| order rule | result |
|---|---|
| plain sort | aabbba |
| x + y < y + x | aabbab |
| best over all orders | aabbab |

numbers as text, sorted: 10 100 7 85 9 
numbers as numbers, sorted: 7 9 10 85 100

the x + y < y + x rule matches a search over all orders on 600 random cases
