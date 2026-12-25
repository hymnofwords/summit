---
id: QT-M06.FRAME
title: "Calibration and independent model checks"
---

Two colleagues each fit a model to the same three option quotes. Both match all three within the bid–ask spread. Then a client asks for a price on a fourth, further out.

One says **20%** volatility. The other says **11%**.

Both fits were "good". The quotes simply did not contain the answer, and each model filled the gap with its own shape. Fitting is the easy part of the job. The valuable part is finding out what your fit **does not know**, before money depends on it.

![Two curves pass through the same quoted region and then part far apart.](figures/split.svg)

### The five steps

1. **Fitting several parameters.** How it is done.
2. **Quote uncertainty and weights.** Trusting some data more.
3. **Constraints and identifiability.** What the data cannot settle.
4. **Out-of-grid error.** Testing away from the fit.
5. **Early exercise by simulation.** A rule that must be tested on fresh paths.
