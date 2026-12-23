The same roads, one cost class at a time. A road is a **candidate** when its ends are in different groups *before the class starts*; the class **takes** as many as it can without a cycle.

| cost | roads of this cost | groups before the class | candidates | taken | ways to choose | groups after |
|:---:|:---|:---|:---:|:---:|:---:|:---|
| 2 | 2-3 | {1} {2} {3} {4} {5} {6} | 1 | 1 | 1 | {1} {2,3} {4} {5} {6} |
| 3 | 1-2, 1-3 | {1} {2,3} {4} {5} {6} | 2 | 1 | 2 | {1,2,3} {4} {5} {6} |
| 4 | 4-5, 5-6 | {1,2,3} {4} {5} {6} | 2 | 2 | 1 | {1,2,3} {4,5,6} |
| 5 | 3-4 | {1,2,3} {4,5,6} | 1 | 1 | 1 | {1,2,3,4,5,6} |
| 6 | 3-5 | {1,2,3,4,5,6} | 0 | 0 | 1 | {1,2,3,4,5,6} |
| 7 | 2-4 | {1,2,3,4,5,6} | 0 | 0 | 1 | {1,2,3,4,5,6} |
| 9 | 4-6 | {1,2,3,4,5,6} | 0 | 0 | 1 | {1,2,3,4,5,6} |

The product of the "ways to choose" column is the number of cheapest networks: 2. Cost 3 has two candidates and room for one, so there are two choices (road 1-2 or road 1-3); every other class has exactly as many candidates as it takes. Cost 6, 7 and 9 have no candidates at all: by then everything is one group.
