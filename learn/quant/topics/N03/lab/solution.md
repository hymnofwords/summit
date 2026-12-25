# Lab solution

**Method.** Work out the profit at price 0 and at every strike. Between two neighbouring points the line is straight, so a change of sign gives one crossing by proportion. Beyond the last strike, use the end slope: there is a crossing only if the line is heading towards zero. If two neighbouring points are both zero, report the whole stretch.

The slope above the top strike is the signed number of calls plus shares. The slope below the bottom strike is the signed number of shares minus the signed number of puts.

| | Kinks | Slope below / above | Break-evens | Worst | Best |
|---|---|---|---|---|---|
| A | 200, 220 | 0 / 0 | 206 | −6 | +14 |
| B | 190, 210 | +1 / −1 | 180 and 220 | unlimited | +10 |
| C | 200, 210 | 0 / −1 | 222 | unlimited | +12 |
| D | 190, 215 | 0 / 0 | 202.30 | −12.30 | +12.70 |
| E | 190, 210 | +1 / +1 | every price from 190 to 210 | −190 | unlimited |
| F | 200, 210, 230 | 0 / +1 | 201, 219 and 241 | −11 | unlimited |

Points to notice:

- **C** receives 2.00 at the start, so it makes money on a fall, and has no lower break-even.
- **E** costs nothing, so the whole middle stretch breaks even. A method that only looks for sign changes would miss it. Its worst loss, 190, is at a share price of zero.
- **F** has three crossings. Code that assumes "at most two" is wrong.

**Calendar question.** The engine should refuse, or ask for a value of the far option on the near expiry date. The far option is still alive then, so its worth depends on time left and volatility. Treating it as intrinsic value gives a wrong profit.

The file check.mjs is a reference engine with a grid test as a second method.
