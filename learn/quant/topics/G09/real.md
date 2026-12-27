# Real data · Audit of the ECB exchange-rate file

*Real market data: ECB reference rates, up to 30 November 2026. The files are in `learn/quant/shared/real/`, the sources in `SOURCES.txt` there. This sheet does not count towards completing the topic.*

### The case

The European Central Bank publishes a file with its reference rates since 1999. It is official, free, and many programs load it without a second look. You are the person who must release it for use.

![The Icelandic krona has no rates between December 2008 and February 2018.](figures/real-gap.svg)

### Your task

1. For each currency: first day, last day, number of values, longest gap in days, largest daily move.
2. Explain every gap longer than a week and every move above 10%. Error, or event?
3. Decide for each currency: release, release with a note, or withhold.

### The result

```output
rows 7147 from 1999-01-04 to 2026-11-30
weekend rows 0 | duplicate days 0

code   first       last        values  longest gap (days)  largest daily move
USD   1999-01-04  2026-11-30    7147           5             -4.7% on 2008-12-19
JPY   1999-01-04  2026-11-30    7147           5             -6.1% on 2016-06-24
GBP   1999-01-04  2026-11-30    7147           5              5.3% on 2016-06-24
CHF   1999-01-04  2026-11-30    7147           5            -15.6% on 2015-01-15
AUD   1999-01-04  2026-11-30    7147           5              6.4% on 2008-10-08
CAD   1999-01-04  2026-11-30    7147           5              4.5% on 2000-09-22
NOK   1999-01-04  2026-11-30    7147           5              5.1% on 2020-03-19
SEK   1999-01-04  2026-11-30    7147           5              2.8% on 2009-02-11
NZD   1999-01-04  2026-11-30    7147           5              4.8% on 2007-08-16
PLN   1999-01-04  2026-11-30    7147           5              4.2% on 2008-10-22
ZAR   1999-01-04  2026-11-30    7147           5             -8.5% on 2001-12-21
MXN   2008-01-02  2026-11-30    4843           5             10.5% on 2008-10-10
DKK   1999-01-04  2026-11-30    7147           5              0.2% on 2015-02-20
ISK   1999-01-04  2026-11-30    4806        3341            -84.1% on 2018-02-01
TRL   1999-01-04  2004-12-31    1537           5             52.0% on 2001-02-22
TRY   2005-01-03  2026-11-30    5610           5            -30.9% on 2021-12-21
ROL   1999-01-04  2005-06-30    1664           5             11.2% on 1999-03-17
RON   2005-07-01  2026-11-30    5483           5              3.3% on 2005-08-12
RUB   2005-04-01  2022-03-01    4333           5             22.1% on 2022-02-28
HRK   2005-04-01  2022-12-30    4548           5             -1.5% on 2009-02-25

Turkey: last old lira 1,836,200, first new lira 1.8150, ratio 1,011,680
Romania: last old leu 36,030, first new leu 3.6030, ratio 10,000

share of days without any change: {'USD': '0.8%', 'CHF': '2.1%', 'PLN': '0.4%', 'ZAR': '0.1%'}
```

### What it says

**The gap of 3,341 days.** During the crisis of 2008 the Icelandic krona could no longer be traded freely. The ECB stopped publishing in December 2008 and began again in February 2018. The file simply contains nothing for nine years. A program that calculates "return = today ÷ last value" reports a change of −84% on 1 February 2018. No one ever earned or lost that on that day.

**The new money.** On 1 January 2005 Turkey struck six zeros off its currency, on 1 July 2005 Romania struck off four. The ratio of the old to the new rate is 1,011,680 in Turkey instead of exactly 1,000,000, because the rate also moved by 1.2% over the New Year. The ECB uses a new code (TRL and TRY). Other vendors continue the old column, and there the "crash" of 99.9999% is in the data.

**The large moves that are real.** The franc on 15 January 2015, the lira in February 2001 and December 2021, the rouble at the end of February 2022, the Mexican peso in October 2008. (The Romanian leu fell by 11% in March 1999, in a time of high inflation.) A filter "delete everything above 10%" would remove exactly the days on which people went bankrupt.

**The ends.** The rouble stops on 1 March 2022 because the ECB suspended it. The Croatian kuna stops at the end of 2022 because Croatia introduced the euro. The first is a warning about the market; the second is harmless.

> [!watch] Not a price at which one could trade
> The rates are set once a day around 14:15 and published for information. They have no bid and no ask. For studying behaviour they are excellent, for calculating the profit of a fast strategy they are not.

### Questions

**1.** The ratio in Turkey is 1,011,680. By what percentage did the lira move between 31 December 2004 and 3 January 2005, in which direction?

<details class="answer">
<summary>Solution</summary>

Old: 1,836,200 = 1.8362 in new lira. New: 1.8150. Fewer lira for a euro: the lira **rose by about 1.2%** against the euro.

</details>

**2.** A colleague fills the Icelandic gap with the last value (`ffill`). What happens to volatility and to the risk limit in 2017?

<details class="answer">
<summary>Solution</summary>

Nine years with a change of zero: the volatility becomes **0**, and every position sized by "risk ÷ volatility" becomes infinite. Leave the gap empty and exclude the currency in that period.

</details>

**3.** The Danish krone moves by at most 0.2% a day. Data error?

<details class="answer">
<summary>Solution</summary>

No. Denmark keeps its currency in a **narrow band** around the euro. That is a feature of the market, and one that can end (see the franc). A note belongs in the documentation.

</details>

**4.** You test a strategy on "all currencies in the file today". Which bias do you obtain, and which currencies show it?

<details class="answer">
<summary>Solution</summary>

**Survivorship bias**: rouble and krona drop out, precisely those with the great losses. Choose the list as it was known *on each day*.

</details>

**5.** Write three automatic checks that would have caught all the problems above.

<details class="answer">
<summary>Solution</summary>

For example: (1) gap longer than 7 days → no return across it, report; (2) change above 10 robust standard deviations → do not delete, but demand a second source; (3) last value older than 5 days → mark the series as stopped.

</details>

### The whole program

Run it with `python learn/quant/topics/G09/lab/real.py` from the project folder (needs numpy and pandas). Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Audit of a real vendor file: ECB reference rates."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

rates = fx()
print("rows", len(rates), "from", rates.index[0].date(), "to", rates.index[-1].date())
print("weekend rows", int((rates.index.dayofweek > 4).sum()), "| duplicate days", int(rates.index.duplicated().sum()))
print("\ncode   first       last        values  longest gap (days)  largest daily move")
for code in rates:
    s = rates[code].dropna()
    gap = int(np.diff(s.index.values).astype("timedelta64[D]").astype(int).max())
    move = np.log(s).diff()
    worst = move.abs().idxmax()
    print(f"{code:4}  {s.index[0].date()}  {s.index[-1].date()}  {len(s):6}  {gap:10}  {move[worst] * 100:15.1f}% on {worst.date()}")

old, new = rates["TRL"].dropna().iloc[-1], rates["TRY"].dropna().iloc[0]
print(f"\nTurkey: last old lira {old:,.0f}, first new lira {new:.4f}, ratio {old / new:,.0f}")
old, new = rates["ROL"].dropna().iloc[-1], rates["RON"].dropna().iloc[0]
print(f"Romania: last old leu {old:,.0f}, first new leu {new:.4f}, ratio {old / new:,.0f}")
ends = np.log(rates[["USD", "CHF", "PLN", "ZAR"]]).diff()
print("\nshare of days without any change:", {c: f"{(ends[c] == 0).mean():.1%}" for c in ends})
```

</details>
