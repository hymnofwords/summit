# Lab solution

q = (1.01 − 0.9) / 0.2 = 0.55. With growth 1.12, q = 1.1, so the run must be rejected (1.12 is above the up factor 1.1).

"Ups" is the number of up moves so far.

| Date | Ups | Price | Wait | Exercise | Value | Choice | Shares | Cash |
|---|---|---|---|---|---|---|---|---|
| 3 | 3 | 79.86 | 0 | 0 | 0 | wait | 0 | 0 |
| 3 | 2 | 65.34 | 1.42 | 0 | 1.42 | wait | −0.244 | 17.39 |
| 3 | 1 | 53.46 | 7.93 | 8.54 | 8.54 | exercise | −1 | 61.39 |
| 3 | 0 | 43.74 | 17.65 | 18.26 | 18.26 | exercise | −1 | 61.39 |
| 2 | 2 | 72.60 | 0.63 | 0 | 0.63 | wait | −0.098 | 7.75 |
| 2 | 1 | 59.40 | 4.58 | 2.60 | 4.58 | wait | −0.599 | 40.16 |
| 2 | 0 | 48.60 | 12.79 | 13.40 | 13.40 | exercise | −1 | 61.39 |
| 1 | 1 | 66.00 | 2.39 | 0 | 2.39 | wait | −0.299 | 22.12 |
| 1 | 0 | 54.00 | 8.46 | 8.00 | 8.46 | wait | −0.817 | 52.56 |
| 0 | 0 | 60.00 | 5.07 | 2.00 | 5.07 | wait | −0.507 | 35.46 |

Final prices: 39.37, 48.11, 58.81, 71.87, 87.85.

Frontier: date 0 and 1 none; date 2: 48.60; date 3: 53.46; date 4 (expiry): 58.81. It rises towards the strike.

American 5.07, European 4.70, difference 0.38 from early exercise (unrounded values).

At 54 the put is in the money, yet waiting (8.46) beats exercising (8.00).

Path down, up, down (totals use unrounded holdings):

- Start: −0.507 shares and 35.46. At 54: −0.507 × 54 + 35.46 × 1.01 = 8.46, the value needed.
- At 54 hold −0.817 and 52.56. At 59.40: −0.817 × 59.40 + 52.56 × 1.01 = 4.58.
- At 59.40 hold −0.599 and 40.16. At 53.46: −0.599 × 53.46 + 40.16 × 1.01 = 8.54.

At 53.46 the holder should exercise and takes 8.54. Nothing is left over. If the holder waits, the seller needs only 7.93 to carry on and keeps about 0.61.
