# Lab · Two solvers, one yield

A bond pays 6 at the end of each of the next 5 years, and 100 more with the last payment. It is quoted at **103.75**.

1. Before calculating: is the yield above or below 6%? Why?
2. Write `price(y)` and `miss(y) = price(y) - 103.75`. Find a bracket and show the two signs.
3. Solve with **bisection**. Record the number of steps, the final bracket, the yield and the residual.
4. Differentiate `price` by hand, then solve with **Newton** from 10%. Record the same things.
5. Compare. How far apart are the two yields? Which residual is smaller, and after how many price calculations?
6. Turn your residual into a bound on the yield error, using the smallest slope size on your bracket.
7. Now quote 135 and bracket 0% to 20%. Your program must return a clear failure and no number. Explain what the quote implies about the yield.
8. Build one case where a step-size test alone stops at a wrong answer, and show the check that catches it.
