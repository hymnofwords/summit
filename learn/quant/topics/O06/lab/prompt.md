# Lab · Monitoring grids and an average

Price 100, strike 100, volatility 20%, one year, no interest or dividends.

1. Price a down-and-out call with barrier 90 by simulation, checking the barrier every day (250 steps at `i/250`, `i = 1..250`) and every 25 days (10 checks at `i = 25, 50, ..., 250`) on the **same simulated paths** (common random numbers so the gap reflects monitoring frequency, not Monte Carlo noise).
2. Compare with the continuous formula: C(100, 100) - (100 / 90) x C(81, 100), where C(S, K) is the Black-Scholes call.
3. Price an arithmetic-average call on **50 equally spaced observations at `t_j = j/50` (`j = 1..50`, excluding `t = 0`)**. Use the exact discrete geometric-average call formula on the same 50 dates (`4.50074`) as a comparator.
4. Change the number of paths and report how the error bar moves.
5. State one model limit.
