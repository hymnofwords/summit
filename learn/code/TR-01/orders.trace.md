tree: 1 has children 2 and 3; 2 has 4 and 5; 3 has 6 and 7

| action | stack (top on the right) | output so far |
|:---|:---|:---|
| dive left to 1 | [1] | [] |
| dive left to 2 | [1, 2] | [] |
| dive left to 4 | [1, 2, 4] | [] |
| take 4, then go right | [1, 2] | [4] |
| take 2, then go right | [1] | [4, 2] |
| dive left to 5 | [1, 5] | [4, 2] |
| take 5, then go right | [1] | [4, 2, 5] |
| take 1, then go right | [] | [4, 2, 5, 1] |
| dive left to 3 | [3] | [4, 2, 5, 1] |
| dive left to 6 | [3, 6] | [4, 2, 5, 1] |
| take 6, then go right | [3] | [4, 2, 5, 1, 6] |
| take 3, then go right | [] | [4, 2, 5, 1, 6, 3] |
| dive left to 7 | [7] | [4, 2, 5, 1, 6, 3] |
| take 7, then go right | [] | [4, 2, 5, 1, 6, 3, 7] |

Inorder: 4 2 5 1 6 3 7 
