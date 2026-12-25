# Lab · Two kernels

1. Make trade signs that persist: flip the previous sign with probability 0.2.
2. Build prices with G(k) = k^(−0.25) and with G(k) = 0.9^k, plus noise.
3. Recover each kernel by regressing price changes on lagged signs, on the first half.
4. Predict changes on the second half.
5. Show that the surprise model with E[ε] = 0.6 × previous sign gives price changes with no correlation.
