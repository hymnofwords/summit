The cycle rule at work: examine the roads from the dearest to the cheapest and close a road when the others still connect every town (equal costs: the later road first).

| step | road | cost | a cycle through it, all of whose other roads are no dearer | verdict |
|:---:|:---:|:---:|:---|:---|
| 1 | 4-6 | 9 | 4-6 + 4-5 + 5-6 | close (it is a heaviest road of that cycle) |
| 2 | 2-4 | 7 | 2-4 + 2-3 + 3-4 | close (it is a heaviest road of that cycle) |
| 3 | 3-5 | 6 | 3-5 + 3-4 + 4-5 | close (it is a heaviest road of that cycle) |
| 4 | 3-4 | 5 | none: it is the only way across some cut | keep |
| 5 | 5-6 | 4 | none: it is the only way across some cut | keep |
| 6 | 4-5 | 4 | none: it is the only way across some cut | keep |
| 7 | 1-3 | 3 | 1-3 + 1-2 + 2-3 | close (it is a heaviest road of that cycle) |
| 8 | 1-2 | 3 | none: it is the only way across some cut | keep |
| 9 | 2-3 | 2 | none: it is the only way across some cut | keep |

Four roads were closed, saving 25, and five roads remain: 1-2, 2-3, 3-4, 4-5, 5-6 (roads 1-2 and 1-3 cost the same; 1-3 was examined first and closed, so 1-2 stayed). Road 3-4 was kept because every road across the cut between towns {1,2,3} and {4,5,6} was gone except it.
