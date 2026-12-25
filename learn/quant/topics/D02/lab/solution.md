# Lab solution

1. Below 6%. At exactly 6% the price is 100; a price above 100 means a lower yield.
2. For example, miss(0%) = 130 - 103.75 = +26.25, and miss(10%) is negative.
3. and 4. Both give a yield of about **5.1307%**. Step counts depend on the bracket, tolerance and start; Newton needs only a few, bisection a few dozen for tight tolerances.
5. The yields should agree to within the tolerances. Newton also needs a derivative at each step, so count that too.
6. The price falls and its curve flattens as the yield rises, so the smallest slope size is at the high end of the bracket. Error is at most residual divided by that.
7. At 0% the price is only 130, so a price of 135 needs a yield below zero. Both ends give a negative miss: report "no bracket".
8. Any valid example, such as Newton on x to the power 10, or bisection across a jump. The catch is a residual check, plus a slope or continuity check.
