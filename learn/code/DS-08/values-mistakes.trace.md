| Mistake | Smallest input that breaks it | Wrong answer | Right answer |
|---|---|---|---|
| Counting earlier elements that are bigger **or equal** | {0, 0} | 1 | 0 |
| Nested pairs: counting earlier segments that end **earlier** | [0, 1] [2, 3] | 1 | 0 |
| Leaderboard: the old score is not removed on "set" | scores {1}; set 0 2; top 1 | 1 | 2 |
| Leaderboard: "top k" reads the k-th mark from the bottom | scores {1, 0}; top 1 | 0 | 1 |
| Leaderboard: only the starting scores get boxes | scores {0}; set 0 2; above 1 | 0 | 1 |
| Leaderboard: "above x" starts at the first box >= x | scores {1}; above 1 | 1 | 0 |
