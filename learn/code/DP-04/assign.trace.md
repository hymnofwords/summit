Costs: worker A 4 2 8, worker B 4 3 7, worker C 3 1 6 for jobs 1, 2, 3.

| mask (jobs 3 2 1) | jobs given | workers used | best cost | last step |
|:---:|:---|:---:|:---:|:---|
| 000 | none | 0 | 0 | |
| 001 | 1 | 1 | 4 | worker A takes job 1 |
| 010 | 2 | 1 | 2 | worker A takes job 2 |
| 011 | 1, 2 | 2 | 6 | worker B takes job 1 |
| 100 | 3 | 1 | 8 | worker A takes job 3 |
| 101 | 1, 3 | 2 | 11 | worker B takes job 3 |
| 110 | 2, 3 | 2 | 9 | worker B takes job 3 |
| 111 | 1, 2, 3 | 3 | 12 | worker C takes job 1 |
