Arrows: 1->2, 1->3, 2->4, 3->4, 4->5, 5->3, 6->1. The search starts at node 1.

| event | colours of nodes 1 to 6 (white, grey, black) | note |
|:---|:---|:---|
| enter 1 | g w w w w w | node 1 turns grey: it is on the path |
| enter 2 | g g w w w w | node 2 turns grey: it is on the path |
| enter 4 | g g w g w w | node 4 turns grey: it is on the path |
| enter 5 | g g w g g w | node 5 turns grey: it is on the path |
| enter 3 | g g g g g w | node 3 turns grey: it is on the path |
| see arrow 3->4 | g g g g g w | node 4 is GREY: a cycle |

The walk went 1, 2, 4, 5, 3, so the grey nodes were exactly the current path. The arrow 3->4 points to node 4, which is grey, so following arrows from 4 leads to 5, then 3, then back to 4: the cycle 4, 5, 3. Node 6 was never visited, and the search stopped as soon as the cycle appeared.
