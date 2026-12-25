---
id: QT-P04.FRAME
title: "Clustered order flow"
---

Trades do not arrive like raindrops. There is silence, then forty in a second, then silence again. One order triggers cancellations, which trigger more orders, which move the price, which triggers more.

A model with a steady random rate says a burst like that should almost never happen. In markets it happens all day. If your system, your risk limit or your fill estimate assumes steady flow, it will be wrong exactly when it matters.

![Two timelines of events: evenly scattered on top, bunched in clusters below.](figures/bursts.svg)

### The five steps

1. **Conditional intensity.** A rate that depends on what just happened.
2. **Self and cross excitation.** Events causing events.
3. **Stability and simulation.** When bursts die out, and when they do not.
4. **Persistent trade signs.** Why buys follow buys.
5. **Long memory or daily pattern?** Two things that look alike.
