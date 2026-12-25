---
id: QT-F02.FRAME
title: "Estimation and uncertainty"
---

You have a sample and you want to know something about the population. Say, the true average daily return of a strategy. You will never see it. You can only **estimate** it, and a different sample would have given a different answer.

The useful question is not "what did I get?" but "**how far could it be from the truth?**"

![Many samples from one population give many estimates scattered around the true value.](figures/scatter.svg)

E06 gave the tools: averages settle down, and their errors have a predictable size when observations are independent.

### The five steps

1. **What you are estimating.** Targets, bias and consistency.
2. **Standard errors.** The typical size of the miss.
3. **Likelihood.** Choosing the value that best explains the data.
4. **Two kinds of interval.** For an average and for the next case.
5. **Paired differences.** A simple trick that sharpens comparisons.

### Can you skip this?

> [!pause] Try it
> 100 independent daily results have mean 5 and standard deviation 40. Is the true mean clearly above zero?

<details class="answer">
<summary>Answer</summary>

**No.** The standard error is 40 ÷ 10 = 4, so 5 is only about 1.25 errors from zero.

</details>
