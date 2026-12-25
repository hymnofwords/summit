---
id: QT-D11.FRAME
title: "Numerical methods clinic"
---

You know the price today of money delivered in one year and in two years. A client needs the price for **eighteen months**. No quote exists, so you fill it in. You then work out how much of one bond offsets the risk of another, and send the order.

Every step there is an approximation. Usually the errors are harmless. Sometimes a change in the fourth decimal place of an input flips the answer, or the filled-in curve quietly offers free money to anyone who notices.

This topic is a clinic: how to **bound** an error, and, when a number looks wrong, how to tell which of three things is sick: the **code**, the **inputs**, or the **situation** itself, which may really be that sensitive.

![Known points on a curve, a value filled in between them, and a doubtful value extended beyond them.](figures/interp.svg)

### The five steps

1. **Taylor remainders.** How wrong can the shortcut be?
2. **Interpolation and extrapolation.** Filling in, and reaching out.
3. **Quadrature and change of variables.** Taming infinite ranges and spikes.
4. **Conditioning and regularisation.** Diagnosing unstable answers.
5. **Differentiating an algorithm.** Sensitivities of numbers found by iteration.

> [!pause] Guess first
> Money in 1 year is worth 0.95 today, in 2 years 0.89. Is 0.92 the only sensible value for 1.5 years?

<details class="answer">
<summary>Answer</summary>

No. It is one choice. Another sensible rule gives 0.9195. The data alone does not decide.

</details>
