---
id: QT-A07.FRAME
title: "Geometry for signals"
---

How far apart are 23:59 and 00:01?

Two minutes, obviously. Now ask a computer that stores time as "minutes since midnight". It sees 1439 and 1, and answers **1,438 minutes**. To it, the last minute of the day and the first are as far apart as they can possibly be.

Any model fed that number learns something false. The cure is to stop drawing the day as a line and draw it as a **circle**, where the end joins the beginning.

![A clock drawn as a circle. 23:59 and 00:01 sit next to each other at the top.](figures/clock.svg)

Much of the data you will handle repeats: time of day, day of week, month of year. A small amount of geometry lets you describe those properly, measure how alike two situations are, and notice when a pretty wave is telling you nothing.

### The five steps

1. **Angles and the circle.** Turning a clock time into two numbers.
2. **Waves.** Height, length and starting point of a repeating shape.
3. **Identities and rotations.** Shifting a wave without refitting it.
4. **Distance and ellipses.** "Close" depends on your units.
5. **Polar, complex and vector views.** Getting the angle back, and comparing directions.

> [!watch] Keep this in mind throughout
> A quantity can repeat very reliably and still say **nothing** about whether a price will rise.
