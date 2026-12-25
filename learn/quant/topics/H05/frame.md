---
id: QT-H05.FRAME
title: "Resampling a strategy"
---

You tried 100 rules and kept the best. It made 18% a year in the test. Is it good?

History happened once, so you cannot rerun 2019 to see whether the rule was lucky. But you can **manufacture alternative histories** that keep the awkward features of real data and remove the thing you are testing for. Then run your whole procedure on each one.

If your 18% turns up often in worlds where no rule can work, you have found nothing.

![The real result compared with a spread of results from many shuffled histories.](figures/null.svg)

### The five steps

1. **Return per time or per trade.** Choose what you are resampling.
2. **Paired bootstrap bounds.** How low might the true edge be?
3. **Null worlds that keep dependence.** Removing only the thing you test.
4. **Fixed rule or whole search.** The step most people skip.
5. **Drawdown distributions.** The path you did not happen to get.
