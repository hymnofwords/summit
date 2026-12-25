# Lab · Quote to price and back

1. Write `black(F, K, sigma, T, call)` and `bachelier(F, K, sigma_n, T, call)` returning undiscounted value per unit.
2. Price the caplet in lesson 2 and check caplet minus floorlet.
3. Invert the price to Black volatility and to normal volatility by bisection.
4. Move the forward to -0.2%. Which function must refuse? What does a 2% shift give?
5. Recompute the quanto forward for correlations -0.5, 0 and 0.5.
