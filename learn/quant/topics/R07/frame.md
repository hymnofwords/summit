---
id: QT-R07.FRAME
title: "Frame · Sequence and foundation models"
level: L2
version: 2
status: numerically_verified
---

Neural networks can read a whole sequence of prices, orders or text. Some come already trained on huge collections of data. That power brings two easy ways to fool yourself:

1. **The model sees the future.** One layer without the right mask lets Monday's forecast use Friday's price.
2. **The model has already seen the test.** A model trained on data up to 2024 is not being tested when you try it on 2023.

### The five steps

1. **Network and gradient mechanics.** One learning step by hand, and two ways training breaks.
2. **Feed-forward, convolution and recurrence.** Three ways to read time.
3. **Attention and masks.** Keep the future out, and prove it with a test.
4. **Pretraining and contamination.** What was the model trained on, and until when?
5. **Fair comparisons.** Simple baselines, equal effort, all costs.
