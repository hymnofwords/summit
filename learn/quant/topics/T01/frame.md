---
id: QT-T01.FRAME
title: "Trading interviews"
---

"You have a minute. What is 37 × 48? Good. Now here is a game."

A trading interview is not mainly a memory test. The interviewer watches how you work when the question is new, the clock is running and someone pushes back. They want to hear your reasoning, see you check it, and see what you do when it is wrong.

![Five moves for any interview question: ask, estimate, solve, check, say.](figures/moves.svg)

E10 taught you to make and revise a quote, so that game is not repeated here. B03 taught the cost of code. This topic is about using what you know when someone is watching.

### The five steps

1. **Numbers under time.** Quick methods, quick checks, and when not to guess.
2. **Bounds and invariants.** Prove what cannot happen.
3. **Probability games.** Work backwards from the end.
4. **Coding.** Slow and correct first, then faster.
5. **Correction.** Find your mistake and repair it in the open.

### Can you skip this?

> [!pause] Try it
> A screen shows 4. One button adds 10, another subtracts 25. Can it ever show 57? Say why in one sentence.

<details class="answer">
<summary>Answer</summary>

**No.** Both buttons move by a multiple of 5, so the number always leaves remainder 4 when divided by 5, and 57 leaves remainder 2.

</details>
