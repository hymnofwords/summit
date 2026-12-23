LCA of 8 and 5. First lift the deeper node, then try jumps from big to small.

| phase | j | a | b | decision |
|:---|:---:|:---:|:---:|:---|
| start | | 8 | 5 | depths 4 and 2 |
| level | 1 | 6 | 5 | lift a by 2 |
| together | 2 | 6 | 5 | targets equal (0): skip |
| together | 1 | 6 | 5 | targets equal (1): skip |
| together | 0 | 3 | 2 | targets differ: jump |

The answer is the parent of a: 1.
