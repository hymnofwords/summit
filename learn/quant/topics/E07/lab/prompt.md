# Lab · Ruin three ways

Start with 2 chips, stop at 0 or 4, win chance p = 0.45.

1. Solve h(1), h(2), h(3) by repeating h(i) = p h(i+1) + (1-p) h(i-1) until the values stop changing. Check the boundaries.
2. Compare with the closed formula.
3. Push the state distribution forward 2, 4 and 100 rounds and record the chance of ruin so far.
4. Enumerate all 16 paths of length 4 and check the 4-round figure.
5. Predict what changes at p = 0.5, then run it.
