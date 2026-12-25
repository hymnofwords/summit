# Lab solution

**Step 1.** Three cells are empty: DUNE on Monday and Tuesday, and RIVR on Wednesday.

| Day | DUNE | OAKS | RIVR |
|---|---:|---:|---:|
| Mon | empty | 20.00 | 50.00 |
| Tue | empty | 19.00 | 52.00 |
| Wed | 8.00 | 19.00 | empty |
| Thu | 8.40 | 20.90 | 53.00 |

**Step 2.** One-day returns from the wide table:

| Day | DUNE | OAKS | RIVR |
|---|---:|---:|---:|
| Tue | gap | −5.00% | +4.00% |
| Wed | gap | 0.00% | gap |
| Thu | +5.00% | +10.00% | gap |

**Step 3.** Every return is the same except RIVR on Thursday. The long table has no Wednesday row for RIVR, so Thursday is compared with Tuesday: 53/52 − 1 = **+1.92%**. That is a correct **two-day** return. It becomes a mistake if you treat it as a one-day return, for example when you calculate daily volatility.

**Step 4.** RIVR has 3 rows × 1 match = 3. OAKS has 4 rows × 2 matches = 8. DUNE has 2 rows and no match, and a left join keeps them, so 2. That makes **13 rows** instead of 9. After the repair there are **9** again. **DUNE** still has no sector on its 2 rows. A row count cannot show this, so count the empty sectors as well.

Which sector to keep for OAKS is a real decision. Look it up. Do not simply keep the first one.

**Step 5.** RIVR falls −100% on Wednesday and rises by an infinite amount on Thursday. DUNE rises by an infinite amount on Wednesday, although it had only just started trading. All three are false.

**Check your own work.** Three symbols on four days make 12 cells. With 9 prices, 3 cells must be empty.
