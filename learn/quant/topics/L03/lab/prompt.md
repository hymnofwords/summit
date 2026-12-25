# Lab · One change per run

Write your own script (Node). Build the two price paths with this code, so your numbers can be compared:

```js
let seed = 11;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const path = (drifts) => { let p = 100; return drifts.map((d) => (p += d + 0.5 * gauss())); };
const shock = path([...Array(150).fill(0.3), -12, ...Array(100).fill(-0.3)]);
const chop = path(Array.from({ length: 250 }, (_, i) => (Math.floor(i / 8) % 2 ? -1.2 : 1.2)));
```

- **shock:** a steady rise, one large fall, then a steady decline
- **chop:** the drift reverses every 8 periods

An exponential average with span n starts at the first price and moves 2 / (n + 1) of the way to each new price.

Rules: 05 long-only (16/64 exponential averages), 06 symmetric, 07 strength (gap / 4, capped at 2), 08 fast (4/16, gap / 1.5, capped at 2), 09 average of 07 and 08. A position decided at one price earns the next price change (nothing is held over the first change). Turnover is the sum of position changes after the first price. Cost 0.5 price units per unit traded.

1. Predict which rule does best on each path.
2. Report gross, turnover, net and average position size.
3. Separate size from timing: compare net divided by average size.
4. Repeat with costs doubled.
