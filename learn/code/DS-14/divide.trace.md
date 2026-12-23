Edges e0..e3: which are present while solving each half.

| call | already united | then solves |
|:---:|:---:|:---:|
| [0,3] | nothing | [0,1] with e2, e3 added |
| [0,1] | e2, e3 | [0,0] with e1 added |
| [0,0] | e1, e2, e3 | answer without e0 |
