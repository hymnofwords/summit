7 hamlets, no roads: 7 separate groups.

| road added | hamlets already joined? | groups after | what it means |
|:---|:---|---:|:---|
| 1-2 | no | 6 | joins two groups: a needed road |
| 2-3 | no | 5 | joins two groups: a needed road |
| 4-5 | no | 4 | joins two groups: a needed road |
| 3-1 | yes | 4 | closes a cycle: a wasted road |
| 5-6 | no | 3 | joins two groups: a needed road |
| 2-4 | no | 2 | joins two groups: a needed road |
| 6-7 | no | 1 | joins two groups: a needed road |
| 7-1 | yes | 1 | closes a cycle: a wasted road |

Needed roads: 6. A group count that falls from 7 to 1 needs exactly 6 joining roads, which is n - 1.
