# Lab · Try to kill it (Project P4: Research protocol)

Gross return **12%** a year, turnover **100** (so 1 bp costs 1% a year), estimated cost **5 bp**. Trade size `x` has net edge `25 − 200√x` bp.

**Pre-registered protocol (written before seeing results):**
- Chronological split: 60% development, 20% selection, 20% sealed final.
- **Kill threshold 1:** net return at **double cost (10 bp)** must be at least **+4.0%**.
- **Kill threshold 2:** single-gap loss at trading leverage must not exceed **20%**.

1. Write your kill test first, keeping both thresholds above fixed before evaluating results.
2. Compute net return at **5 bp**, **10 bp**, and **15 bp**, plus the break-even cost. Check Kill threshold 1.
3. Find the capacity where net edge hits zero (break-even size `x`) and the size that earns the **most cash** (`x` maximising `x(25 − 200√x)`). Confirm the 4/9 ratio.
4. Apply a **10% overnight gap** at **3× gross exposure** during a **3-day trading halt**. Check Kill threshold 2.
5. **Failure case & rejection memo:** Write a five-line **REJECT** decision against `no trade` (0% return, 0% gap risk). Explain why lowering Kill threshold 1 from +4% to +1% after seeing +2% invalidates the protocol.

### Step 6 · Fresh variation (unanswered)

Do **not** look for an answer key for Step 6:

6. A reviewer removes the best month (**−2.5%** off gross return), changes the comparator to a **+3.0%** cash benchmark, and re-runs with turnover **80** and base cost **6 bp**. Recompute net at 1× and 2× cost and write your verdict.

### Empty-folder rerun checklist

- [ ] Pre-registered thresholds recorded with date before checking cost ladder.
- [ ] Net returns computed across the cost ladder (5, 10, 15 bp) and break-even cost found.
- [ ] Break-even size and profit-maximising size computed and their ratio checked.
- [ ] Gap stress and formal rejection memo completed; Step 6 answered independently.
