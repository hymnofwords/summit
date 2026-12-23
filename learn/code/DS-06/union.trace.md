Six cities, each its own set. Ties keep the first root. The last two columns show parent[1..6] and, for roots, the size of the set ('-' for non-roots).

| step | call | what happens | parent of 1..6 | size at roots |
|:---:|:---|:---|:---:|:---:|
| 1 | unite(1,2) | root 2 goes under root 1 | 1 1 3 4 5 6 | 2 - 1 1 1 1 |
| 2 | unite(3,4) | root 4 goes under root 3 | 1 1 3 3 5 6 | 2 - 2 - 1 1 |
| 3 | unite(5,6) | root 6 goes under root 5 | 1 1 3 3 5 5 | 2 - 2 - 2 - |
| 4 | unite(2,4) | root 3 goes under root 1 | 1 1 1 3 5 5 | 4 - - - 2 - |
| 5 | unite(6,1) | root 5 goes under root 1 | 1 1 1 3 1 5 | 6 - - - - - |
| 6 | unite(3,5) | already in one set | 1 1 1 3 1 5 | 6 - - - - - |

After step 5 all six cities are in one set whose root is city 1, and the deepest city is only 2 link(s) below it. Step 6 finds nothing to do. A tree built this way can never be deeper than log2 of its size, and for six cities that means at most 2 links.
