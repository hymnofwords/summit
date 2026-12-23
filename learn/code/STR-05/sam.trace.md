Building the automaton of abb.

| letter | new states | suffix link of the new state | lengths each state stands for |
|:---:|:---|:---|:---|
| a | A (len 1) | root | A: 1 |
| b | B (len 2) | root | B: 1 to 2 |
| b | C (len 3), clone D (len 1) | D | B: 2, C: 2 to 3, D: 1 |
