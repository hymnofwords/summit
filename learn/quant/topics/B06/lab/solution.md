# Lab solution

**Step 1.** 84/80 − 1 = 5%, 84/84 − 1 = 0%, 63/84 − 1 = −25%, 70/63 − 1 = 11.111%. Five prices give **4** returns. Their mean is −8.889 / 4 = **−2.222%**.

**Step 2.** There are now **5** returns. The first is 80/70 − 1 = **+14.286%**, which compares the first day with the last day. The other four are unchanged. The mean becomes 5.397 / 5 = **+1.079%**. One invented value turned a falling average into a rising one.

**Step 3.** Correct: 0.6 × 0.02 + 0.3 × (−0.04) + 0.1 × 0.05 = 0.012 − 0.012 + 0.005 = **0.005**, or 0.5%. The accidental result has shape **(3, 3)**. Its sum is (0.6 + 0.3 + 0.1) × (0.02 − 0.04 + 0.05) = 1 × 0.03 = **0.03**, or 3%. That is six times too large and still looks like a possible return.

**Step 4.** `raw` is **[80, 84, 84, 0, 70]**. `a` is a view, and its position 2 is position 3 of `raw`. `b` is a copy, so the 999 never reaches `raw`.

**Step 5.** MATLAB `p(2:4)` is `p[1:4]` in Python: 84, 84, 63. R `p[-1]` means "leave out the first", so it is `p[1:]`: 84, 84, 63, 70. Python's own `p[-1]` would give the single value 70.

**Step 6.** 5,000 × 400 × 8 bytes = **16 MB**. 50,000 × 50,000 × 8 bytes = **20 GB**, which does not fit in the memory of many computers.

**Check your own work.** The number of returns must be one less than the number of prices. The product of (1 + return) over the four correct returns must be 70/80 = 0.875.
