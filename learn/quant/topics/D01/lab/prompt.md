# Lab · How sensitive is a promise of future cash?

You will receive **10,000 in 7 years**. The yearly rate is **5%**. Its value today is V(r) = 10,000 / (1 + r)^7.

1. Before calculating, predict: if the rate rises, does V rise or fall?
2. Write V as a chain of small steps. Differentiate it by hand with the chain rule and evaluate at r = 0.05.
3. Turn your answer into "cash per basis point" (one basis point is 0.0001).
4. In code, estimate the same derivative with a central difference. Try h = 0.01, 0.001, 0.0001.
5. Now try h = 10^-1, 10^-2, ... down to 10^-16 for both forward and central differences. Print the error against your hand result. Mark the range where making h smaller makes the answer worse, and explain why.
6. Make a payoff of your own that has no derivative at some price, and show it using left and right quotients.
7. Say in two or three sentences when you would not trust the one-number sensitivity.
