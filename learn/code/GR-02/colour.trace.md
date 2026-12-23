five nodes; graph 1 has the roads 1-2, 2-3, 3-4, 4-1, 1-5; graph 2 has one more road, 2-4

**Graph 1**

| take from queue | looks at | result |
|:---:|:---:|:---|
| 1 | 2 | new: gets colour B |
| 1 | 4 | new: gets colour B |
| 1 | 5 | new: gets colour B |
| 2 | 1 | already A while 2 has B: fine |
| 2 | 3 | new: gets colour A |
| 4 | 1 | already A while 4 has B: fine |
| 4 | 3 | already A while 4 has B: fine |
| 5 | 1 | already A while 5 has B: fine |
| 3 | 2 | already B while 3 has A: fine |
| 3 | 4 | already B while 3 has A: fine |

No clash: colours A and B split the nodes into two sides.

**Graph 2**

| take from queue | looks at | result |
|:---:|:---:|:---|
| 1 | 2 | new: gets colour B |
| 1 | 4 | new: gets colour B |
| 1 | 5 | new: gets colour B |
| 2 | 1 | already A while 2 has B: fine |
| 2 | 3 | new: gets colour A |
| 2 | 4 | both have colour B: clash, stop |

A clash proves an odd cycle. Here it is the triangle 1 - 2 - 4 - 1: three roads, so the colours cannot alternate.

