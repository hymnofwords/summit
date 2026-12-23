| step | tree (key(left,right)) | in-order | height |
|---|---|---|---:|
| start: keys inserted 1, 2, 3 | `1(.,2(.,3))` | 1 2 3 | 3 |
| rotate left at the root | `2(1,3)` | 1 2 3 | 2 |
| rotate right at the new root | `1(.,2(.,3))` | 1 2 3 | 3 |
