---
id: QT-P06.FRAME
title: "Persistent impact models"
---

A puzzle from P04: buys are followed by buys, predictably, for hours. And each buy pushes the price up a little. Put those together and the price should climb in an obvious way. It does not. Prices stay close to unpredictable.

Something has to give. Either each push **fades** over time, or a buy that everyone expected pushes **less** than a surprise. This topic turns both ideas into models you can fit and test.

![The price effect of one trade jumping up then slowly fading.](figures/kernel.svg)

### The five steps

1. **Propagators.** One trade's effect over time.
2. **History-dependent impact.** Surprise is what moves price.
3. **Latent liquidity.** Orders that are intended but not shown.
4. **Continuous auction dynamics.** A model of that hidden book.
5. **Information and efficiency.** What prices reflect.
