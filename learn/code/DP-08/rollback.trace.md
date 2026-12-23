A path root, child, grandchild: push a line going down, undo going up.

| step | lines present | changes logged |
|:---|:---|:---:|
| enter root | A | 1 |
| enter child | A, B | 2 |
| enter grandchild | A, B, C | 3 |
| leave grandchild | A, B | 2 |
| leave child | A | 1 |

The counts are of an example where each line wins at one node.
