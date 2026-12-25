# What a passing card looks like

Your hunch is your own, so there is no single right answer. Here is one hunch before and after, so you can compare.

| Line | Too vague | Good enough to test |
|---|---|---|
| question | do shares bounce after bad days? | after a fall of more than 4% in one day, does the share beat the list average on the **next** day? |
| reason | they usually recover | funds that must sell push the price too far |
| rival | (missing) | the news was bad and the price is right; or the companies that failed are missing from the list |
| data | the last years | 2016–2021 to build, 2022–2024 not opened yet |
| inputs and when known | closing prices | the close of day t, known at 16:00 of day t; the list of members as it was on that day |
| benchmark | the market | equal-weight average of the same list, same day |
| horizon | short | buy at the open of day t + 1, sell at that day's close |
| cost | low | 0.10% for the round trip |
| reject if | it does not work well | fewer than 100 events, **or** average gain after cost of 0.05% or less |
| tries allowed | (missing) | 1 |

### Test your own card

For each rejection line, ask a stranger's question: with **exactly** the limit value, is it a yes or a no? "0.05% or less" answers that. "About 0.05%" does not.

A card is not finished while any of these is true:

- a word such as "sharp", "good", "usually" or "strong" stands without a number,
- an input has no time at which it was known,
- there is no rival explanation, or the test could not tell the rival from your own,
- a line can be read in two ways by two people.

### The guess

Write something like: "I expect +0.10% after cost. I would put the chance that the card survives at 25%." If you write 90% on every card and most of them fail, you learn something about yourself that no chart can show.
