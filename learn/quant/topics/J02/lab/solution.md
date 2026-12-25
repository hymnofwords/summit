# Lab solution

**Scalars.** A averages 7/12 in absolute size, so its scalar is 120/7 = 17.14. B averages 23/12, so its scalar is 120/23 = 5.22. After scaling, only A on day 4 (24 before the cap) is clipped to 20.

Scaled values, to two decimals:

| Day | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A | 5.14 | 8.57 | 15.43 | 20 | 12.00 | 3.43 | −6.86 | −10.29 | −8.57 | 6.86 | 10.29 | 8.57 |
| B | 10.43 | −5.22 | 5.22 | 10.43 | −10.43 | −15.65 | 5.22 | −10.43 | 15.65 | 15.65 | −5.22 | 10.43 |
| A with B, final | 10.74 | 2.31 | 14.24 | 20 | 1.08 | −8.43 | −1.13 | −14.29 | 4.88 | 15.52 | 3.49 | 13.11 |

**Identical pair.** Correlation 1, multiplier 1, and the combined forecast equals A on every day. The copy changed nothing.

**Complementary pair.** Correlation about 0.05, multiplier about 1.38. Day 4 is capped. B pulls A's view towards zero or past it on days 2, 5, 6, 7, 9 and 11: these are the days when the signs differ. On day 9 the combined sign flips to a buy.

**Three rules.** (A + A + B) ÷ 3 is the same as two thirds A plus one third B. The multiplier is about 1.31. Three lines of code, two opinions.

**10% band.** Holdings: 60, 60, 60, 60, 60, 68, 68, 68, 77, 77, 52, 52, 52, −30. Contracts traded: 124 with the band, 144 without. You were late whenever the holding differed from the target: days 2 to 5, 7, 8, 10, 12 and 13. Days 2 to 5 show the delay most clearly: the target climbed to 65 while you stayed at 60.

**25% band.** Holdings stay at 60 for thirteen days and then go to −30. Contracts traded: 90. It saved trades, but you stayed at 60 while the target rose to 79, a gap of 19 contracts, and again while it fell back to about 50. Whether that was worth it depends on costs and on what the price did, which this lab does not contain.
