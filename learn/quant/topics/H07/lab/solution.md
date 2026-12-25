# Lab solution

1. Kill test fixed in advance: `net @ 10 bp ≥ +4.0%`, single-gap loss `≤ 20%`.
2. **Cost ladder** (gross `12%`, turnover `100`, so `c bp` costs `c%`):
   - `5 bp`: `12% − 5% =` **`+7.0%`**
   - `10 bp` (double cost): `12% − 10% =` **`+2.0%`** — **fails** Kill threshold 1 (`< +4.0%`)
   - `15 bp`: `12% − 15% =` **`−3.0%`**
   - Break-even cost: **`12 bp`**.
3. **Capacity curve** (`profit ∝ x(25 − 200√x)`):
   - Break-even size: `25 − 200√x = 0 → √x = 1/8 → x =` **`1/64 = 0.015625`**.
   - Profit-maximising size: `d/dx[25x − 200x^(3/2)] = 25 − 300√x = 0 → √x = 1/12 → x =` **`1/144 ≈ 0.006944`** (`4/9` of break-even), earning `0.05787` bp-size units.
4. **Gap & halt stress:** `10% × 3 =` **`−30%`** loss — **fails** Kill threshold 2 (`> 20%`), and the 3-day halt blocks reducing exposure until the market reopens.
5. **Verdict: REJECT** compared with `no trade` (`0%`, no gap risk). Both pre-registered kill limits fail. Changing the double-cost hurdle from `+4%` to `+1%` after seeing `+2%` is post-hoc goal-post moving and turns the protocol into decoration.

Step 6 is left open for your independent review.
