---
id: QT-R06.FRAME
title: "Frame · Survival and competing outcomes"
level: L2
version: 2
status: numerically_verified
---

You place a limit order and wait. "Will it fill?" is half of the question. The other half is **how long it takes**. And some orders never give you the answer: the session ends, or you cancel first.

Throwing those orders away keeps only the quick successes. Counting them as failures is also wrong. **Survival analysis** is the set of tools for waiting times that are sometimes cut short.

### The five steps

1. **Censoring and risk sets.** Who was still waiting at each moment?
2. **Kaplan–Meier.** A curve for the chance of still waiting.
3. **Log-rank comparison.** Compare two such curves over their whole length.
4. **Proportional hazards.** How a feature raises or lowers the rate, and what that says about waiting time.
5. **Cancellation versus fill.** Two endings that exclude each other.

Before every calculation, write down **what you want to know** and **who counts as still waiting**. A cancelled order is not automatically an order that was "simply not observed long enough".
