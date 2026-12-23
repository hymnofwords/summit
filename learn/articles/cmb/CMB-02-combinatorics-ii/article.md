## The 60-second version

**Combinatorics II is a small set of counting moves that turn a hard count into a few binomial coefficients.** Each move is a matching between what you want to count and something you already can.

- **Stars and bars.** `x1 + ... + xk = n` with `xi >= 0` has `C(n+k-1, k-1)` solutions: choose where the bars go ([[CMB-02.01]]).
- **Catalan numbers.** Balanced strings number `C(2n, n) - C(2n, n+1)`, by mirroring each bad start ([[CMB-02.02]]).
- **Inclusion–exclusion.** Add singles, subtract pairs, add triples ([[CMB-02.03]]).
- **Many conditions.** Sum over all `2^n` groups with sign by size; equal-sized groups collapse ([[CMB-02.04]]).
- **Derangements.** `D(n) = (n-1)(D(n-1) + D(n-2))`; exactly `k` fixed is `C(n, k) D(n-k)` ([[CMB-02.05]]).
- **Multinomials.** `n! / (k1! ... km!)` arrangements with repeats ([[CMB-02.06]]).
- **Blocked grids.** Subtract each path at its first blocked cell, `O(K^2)` ([[CMB-02.07]]).

## Use this when

**Identical items go into different boxes**, or you choose with repetition ([[CMB-02.01]]).

**Something must never go below zero**: brackets, queues with change, mountain paths ([[CMB-02.02]]).

**The question says "at least one of", "none of" or "exactly one of"** ([[CMB-02.03]], [[CMB-02.04]]).

**Nobody may get their own** ([[CMB-02.05]]).

**A word or team split has repeated parts** ([[CMB-02.06]]).

**A large grid has only a few forbidden cells** ([[CMB-02.07]]).

**Not this article:**
- The sum and product rules, permutations, combinations, `nCr` modulo a prime, and pigeonhole: [[CMB-01]].
- Ranking of permutations and Gray codes: CMB-03.
- Burnside's lemma, sum-over-subsets and generating functions: later articles.
- Grids with many blocked cells: an ordinary grid DP.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **Are the items identical and the boxes labelled?** Use stars and bars ([[CMB-02.01]]).
2. **Is there a prefix condition on up and down steps?** Think of mirrored paths ([[CMB-02.02]]).
3. **Is the property hard to count but its negation easy?** Count the complement ([[CMB-02.03]]).
4. **Are there several bad events whose overlaps are easy?** Inclusion–exclusion ([[CMB-02.04]]).
5. **Do only the number of events matter, not which?** Group terms by size.
6. **Are there repeated letters or group sizes?** Divide by factorials ([[CMB-02.06]]).
7. **Few obstacles, huge grid?** First-blocked-cell recurrence ([[CMB-02.07]]).
8. **Does a brute force on tiny inputs agree?** Compare the first ten values; they often identify the sequence.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Binomial mod p | `f[n] * inv[k] % MOD * inv[n-k] % MOD` |
| Shares with minimums | subtract them, then `C(rest+k-1, k-1)` |
| Shares with limit `u` | sum `(-1)^j C(k,j) C(n-j(u+1)+k-1, k-1)` |
| Catalan | `C(2n,n) - C(2n,n+1)` |
| Completions from height `h` | `C(L, up) - C(L, up+h+1)` |
| Union of multiples | `N/a + N/b - N/lcm(a,b)` |
| Surjections | sum `(-1)^j C(k,j) (k-j)^n` |
| Derangements | `d = i*d + (i odd ? -1 : 1)` |
| Multinomial | `f[n]` times each `inv[count]` |
| Blocked grid | `first[i] = paths(s,i) - sum first[j]*paths(j,i)` |

**Numbers to remember.** `C_10 = 16796` and `C_20 = 6,564,120,420`. `2^20` subsets is about a million. `D(10) = 1,334,961`, about `10!/e`. `20!` fits in 64 bits and `21!` does not.

**The three most common bugs.** A factorial table shorter than `n + k`. A wrong sign or a missing empty set in inclusion–exclusion. Negative values left after a subtraction under a modulus.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded, one fold each.

**Run your code locally.** Open `learn/work/CMB-02/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Shelf limits

Put `n` identical books on `k` different shelves so that no shelf holds more than `u` books (`0 ≤ n ≤ 200000`, `1 ≤ k ≤ 1000`, `0 ≤ u ≤ 200000`). Print the number of ways modulo `10^9 + 7`.

The only line holds `n k u`.

**Sample input**

```input
7 3 3

```

**Sample output**

```output
6
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count all shares first. Then exclude the shares where some chosen shelves hold at least `u + 1` books, with alternating signs. Stop when the chosen shelves already need more than `n` books.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — No limit in effect

```input
10 3 4

```

```output
6
```

**Test 2** — Nothing to place

```input
0 5 0

```

```output
1
```

**Test 3** — Too many books for the shelves

```input
5 2 1

```

```output
0
```

**Test 4** — A hundred books

```input
100 4 100

```

```output
176851
```

**Test 5** — Large input

```input
200000 1000 500

```

```output
173672885
```

**Test 6** — Exactly full shelves

```input
12 4 3

```

```output
1
```

</details>

<details class="spoiler">
<summary>Task 02 · The k-th string</summary>

#### 02 · The k-th string

List all balanced bracket strings with `n` pairs in dictionary order, with `(` before `)` (`1 ≤ n ≤ 30`, `1 ≤ k ≤ 4·10^15`). Print the `k`-th, or `-1` if there are fewer than `k`.

The only line holds `n k`.

**Sample input**

```input
3 4

```

**Sample output**

```output
()(())
```

<details class="spoiler">
<summary>Hint for 02</summary>

At each position count the strings that continue with `(`. A small table `ways[left][height]` gives that count exactly in `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The only string for one pair

```input
1 1

```

```output
()
```

**Test 2** — Past the end

```input
3 6

```

```output
-1
```

**Test 3** — The last string for four pairs

```input
4 14

```

```output
()()()()
```

**Test 4** — The first of thirty pairs

```input
30 1

```

```output
(((((((((((((((((((((((((((((())))))))))))))))))))))))))))))
```

**Test 5** — The last of thirty pairs

```input
30 3814986502092304

```

```output
()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()
```

**Test 6** — Far past the end

```input
30 2000000000000000

```

```output
(()((()(())(()((()()())(())())()()()()())))(()()(())))(())()
```

**Test 7** — A string in the middle

```input
18 477638700

```

```output
()()()()()()()()()()()()()()()()()()
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Exactly one bell</summary>

#### 03 · Exactly one bell

Three bells ring at every multiple of `a`, `b` and `c` seconds (`1 ≤ a, b, c ≤ 2000`, `1 ≤ L ≤ R ≤ 10^12`). Count the seconds from `L` to `R` at which exactly one bell rings.

The only line holds `L R a b c`.

**Sample input**

```input
1 30 2 3 5

```

**Sample output**

```output
14
```

<details class="spoiler">
<summary>Hint for 03</summary>

Write the count up to `N` as singles minus twice the pair overlaps plus three times the triple overlap. Answer with two such counts.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A later window

```input
10 30 2 3 5

```

```output
8
```

**Test 2** — All bells every second

```input
1 1 1 1 1

```

```output
0
```

**Test 3** — One second, two bells

```input
5 5 5 5 7

```

```output
0
```

**Test 4** — A huge window

```input
1 1000000000000 4 6 10

```

```output
233333333332
```

**Test 5** — Two equal bells

```input
999 1000000 7 7 3

```

```output
285429
```

**Test 6** — Large coprime periods

```input
1 2000000 1999 1000 1998

```

```output
3995
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Every letter used</summary>

#### 04 · Every letter used

Count strings of length `n` over `k` letters that use every letter at least once (`0 ≤ n ≤ 10^18`, `1 ≤ k ≤ 100000`). Print the answer modulo `10^9 + 7`.

The only line holds `n k`.

**Sample input**

```input
4 3

```

**Sample output**

```output
36
```

<details class="spoiler">
<summary>Hint for 04</summary>

Exclude the strings that miss a chosen set of letters. Only the size of the set matters. The exponent `n` is huge but fast powering takes it as it is.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Too short to use every letter

```input
2 3

```

```output
0
```

**Test 2** — Empty string

```input
0 1

```

```output
0
```

**Test 3** — A huge length

```input
1000000007 2

```

```output
0
```

**Test 4** — Length just above the modulus

```input
1000000012 3

```

```output
540
```

**Test 5** — As long as the alphabet

```input
5 5

```

```output
120
```

**Test 6** — Very large values

```input
1000000000000000000 100000

```

```output
0
```

**Test 7** — Two letters

```input
10 2

```

```output
1022
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Reserved seats</summary>

#### 05 · Reserved seats

There are `n` guests with one hat each. Count the ways to return the hats so that none of guests `1..m` receives their own (`0 ≤ m ≤ n ≤ 10^6`). Print the answer modulo `10^9 + 7`.

The only line holds `n m`.

**Sample input**

```input
3 2

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

The conditions are only the `m` restricted guests. Choosing `j` of them to be wrong on purpose leaves `(n - j)!` arrangements.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — Everyone restricted

```input
4 4

```

```output
9
```

**Test 2** — Nothing at all

```input
0 0

```

```output
1
```

**Test 3** — Nobody restricted

```input
5 0

```

```output
120
```

**Test 4** — One restricted

```input
6 1

```

```output
600
```

**Test 5** — Large, half restricted

```input
1000000 500000

```

```output
889125034
```

**Test 6** — Large, all restricted

```input
1000000 1000000

```

```output
102701088
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · One wet crossing</summary>

#### 06 · One wet crossing

In an `H x W` grid, moving only right or down from `(1,1)` to `(H,W)`, count the paths that pass through exactly one of the `K` blocked cells (`1 ≤ H, W ≤ 100000`, `0 ≤ K ≤ 2000`; blocked cells are distinct and never the start or goal). Print the answer modulo `10^9 + 7`.

The first line holds `H W K`. Each of the next `K` lines holds a row and a column.

**Sample input**

```input
3 4 2
1 3
2 2

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 06</summary>

For each blocked cell, count dry paths from the start to it, and dry paths from it to the goal. The second set comes from the same recurrence run backwards. Add the products.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — No blocked cells

```input
1 1 0

```

```output
0
```

**Test 2** — The centre of a small square

```input
3 3 1
2 2

```

```output
4
```

**Test 3** — Three blocked cells

```input
4 4 3
2 2
3 3
4 2

```

```output
8
```

**Test 4** — A strip with two blocked cells

```input
1 5 2
1 4
1 2

```

```output
0
```

**Test 5** — A 200 by 200 grid

```input
200 200 300
84 142
118 98
174 138
10 102
153 117
82 123
17 200
52 81
38 21
122 167
154 142
81 161
125 155
179 37
34 84
189 15
82 142
5 61
72 5
134 150
92 118
60 134
128 124
53 61
24 116
46 96
146 154
42 105
44 68
1 118
2 150
69 128
71 123
55 71
55 112
95 161
103 157
66 36
177 140
68 22
60 107
65 104
126 116
98 183
8 15
119 72
136 193
55 78
48 150
87 91
22 70
109 150
99 151
198 127
193 15
2 23
196 60
111 146
22 128
102 115
117 90
101 60
158 108
104 97
61 111
158 139
155 170
58 144
19 137
84 191
8 100
118 40
133 97
6 186
180 185
138 50
120 200
124 67
190 115
3 196
149 78
16 64
60 58
65 81
40 2
81 129
152 93
113 171
168 188
117 53
172 188
83 44
152 135
36 83
194 52
121 73
97 191
13 2
142 177
30 177
69 65
112 132
169 14
119 167
49 114
112 81
91 68
179 128
31 36
103 78
104 163
101 67
59 33
26 126
49 158
102 72
159 107
53 187
16 183
27 107
197 166
175 167
134 2
11 87
78 156
195 127
113 135
82 199
150 64
139 42
48 145
19 52
11 146
162 148
110 103
68 171
43 159
185 167
44 103
136 122
35 190
56 65
143 81
123 46
49 182
20 53
138 169
97 122
47 55
149 99
56 96
172 24
149 125
160 193
105 22
157 196
90 161
96 74
155 9
133 64
49 3
37 178
124 109
175 50
59 158
164 125
111 184
60 6
30 43
162 36
90 48
169 164
180 122
165 155
119 81
21 137
117 113
193 103
12 51
101 36
120 19
184 57
93 7
160 31
87 159
97 59
112 89
59 109
191 56
4 160
156 85
180 49
83 31
107 160
90 138
152 141
95 130
164 192
117 170
114 200
90 150
114 50
134 171
115 142
57 105
148 79
120 75
110 113
170 158
47 98
174 92
55 92
66 20
119 127
157 78
93 139
26 168
137 106
57 62
191 68
170 48
138 179
100 37
182 57
89 142
10 12
65 20
53 89
193 35
145 107
60 47
72 156
60 33
14 145
155 107
75 29
55 64
18 150
44 152
37 65
104 199
60 99
159 33
64 74
180 136
12 138
137 31
153 97
116 11
125 125
24 119
194 79
67 195
78 189
123 113
1 45
115 173
133 168
92 55
135 74
38 143
180 66
123 104
12 165
181 42
99 153
32 16
97 153
179 133
168 198
112 43
191 71
97 16
116 45
43 66
138 68
135 22
185 159
177 85
122 13
154 38
47 115
52 76
196 57
126 85
185 155
157 64
66 53
44 117
200 87
30 154
116 12
1 64
126 27
36 74
107 169
186 83
177 153
47 22
107 130

```

```output
464819617
```

**Test 6** — A wide grid

```input
400 500 400
331 10
296 428
198 28
226 14
227 165
119 334
259 346
153 415
252 219
372 178
200 59
202 136
84 190
313 190
312 202
137 113
389 257
158 355
261 105
132 318
218 420
11 158
168 165
162 108
258 412
151 79
76 64
251 27
13 234
64 453
347 32
326 473
233 254
129 358
154 337
21 481
72 268
206 364
7 463
252 408
280 110
294 385
144 273
128 326
249 331
20 139
129 400
257 483
141 174
82 72
379 127
150 404
154 359
259 46
319 395
249 423
272 350
339 52
317 298
390 399
62 481
9 241
399 335
67 40
158 326
149 17
280 355
372 107
177 114
322 346
156 312
384 201
278 403
14 479
244 225
184 190
190 146
358 221
391 303
310 377
70 230
20 51
2 245
133 173
291 27
239 438
360 262
57 208
361 205
287 25
101 118
8 318
226 137
225 129
312 449
302 403
362 123
372 147
332 238
341 97
253 323
203 51
250 209
206 227
358 370
378 143
104 4
156 214
244 421
398 258
35 317
160 102
2 347
365 92
227 463
306 99
151 69
340 474
248 351
164 15
75 405
87 373
251 414
365 253
288 444
261 466
174 202
283 20
81 248
224 60
308 79
284 428
26 230
36 437
385 57
121 300
141 48
45 335
33 495
348 461
14 200
175 309
379 426
226 49
37 12
213 238
368 329
256 85
26 318
65 344
65 77
115 472
323 104
339 278
59 140
374 264
71 293
154 177
371 16
230 313
79 252
96 496
321 70
98 73
218 12
85 254
36 125
327 161
112 375
23 421
292 125
57 369
347 72
199 406
391 437
38 377
147 368
31 91
300 213
302 301
63 27
390 101
209 474
328 6
71 216
6 115
227 161
48 471
165 464
360 195
315 345
257 306
257 342
186 144
345 9
197 95
30 116
73 238
366 294
155 262
80 114
299 69
332 5
356 221
266 105
153 85
291 463
289 150
326 261
116 328
139 10
34 65
290 120
124 271
134 136
394 261
149 304
272 29
71 71
123 453
195 313
238 341
387 137
204 450
95 9
69 390
374 488
10 401
344 209
180 51
45 348
301 269
351 101
19 425
48 403
66 215
266 269
312 208
238 384
126 45
205 199
243 279
252 453
170 249
57 201
279 122
16 225
285 110
381 58
202 327
29 68
80 33
358 51
117 483
394 7
61 431
44 463
349 344
258 331
111 445
74 140
368 393
328 288
198 33
186 379
124 110
152 471
175 365
322 394
370 398
183 404
203 123
199 128
72 265
379 459
188 431
340 342
156 73
332 4
228 113
190 455
272 159
20 31
311 355
301 278
113 331
389 30
95 328
208 182
34 90
51 429
20 228
18 196
98 350
107 61
103 276
21 344
257 460
253 91
347 344
399 322
183 363
1 117
224 434
247 258
158 288
325 391
225 368
170 242
245 49
243 85
53 150
101 229
82 48
343 276
84 193
38 164
197 210
203 99
247 120
80 377
290 222
134 104
58 399
146 229
85 348
394 206
151 251
353 159
124 149
18 192
253 364
17 415
181 257
395 133
194 224
166 356
31 440
361 282
12 201
354 138
240 212
248 163
82 388
62 412
351 262
171 12
153 312
238 483
354 309
126 403
383 183
86 291
18 292
106 198
375 384
14 37
302 161
121 418
345 91
42 2
324 397
211 140
371 262
191 488
357 397
164 248
97 361
246 195
190 256
149 226
36 33
384 482
377 202
86 324
127 56
93 46
353 211
110 229
24 15
339 313
320 64
226 393
381 429
142 467
4 146
243 90
32 457
238 262
358 107
216 25
90 2
24 284
18 223
288 266
273 38
297 165
184 255
50 94
376 337

```

```output
821486339
```

</details>

</details>

### Where to return if you get stuck

- Task 01: upper limits in [[CMB-02.04]] and the share rule in [[CMB-02.01]].
- Task 02: the worked unranking in [[CMB-02.02]].
- Task 03: "exactly one" in [[CMB-02.03]].
- Task 04: surjections in [[CMB-02.04]].
- Task 05: partial restrictions in [[CMB-02.05]].
- Task 06: first-blocked-cell recurrence in [[CMB-02.07]].
- If a program passes the sample but fails a large case, check table sizes and negative remainders.
