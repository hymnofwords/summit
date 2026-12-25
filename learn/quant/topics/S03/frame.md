---
id: QT-S03.FRAME
title: "Batch and stream parity"
version: 2
---

During the day a program adds up your fills as they arrive. It says you own 12 shares. At night a second program reads the whole day again and says 10.

One of them is wrong. If the two were written separately, by different people, you may search for days. If they share the same list of events and the same rules, you can find the first event where they part.

### The five steps

1. **One log.** Keep what happened, and work out the totals from it.
2. **Two times.** When something happened, and when you heard about it.
3. **Late news.** Correct a result without hiding what you believed before.
4. **Crashes.** Read an event twice and count it once.
5. **Keeping.** How long the log must live, and what may be thinned out.

### Can you skip this?

> [!pause] Try it
> A program books a fill, tells the broker to place a hedge, and crashes before it saves how far it had read. After the restart it reads the same fill again. It remembers fill IDs, so the fill is not booked twice. What can still go wrong?

<details class="answer">
<summary>Answer</summary>

The **hedge**. The message has already left the machine, and your own list cannot take it back or tell you what became of it. Ask the broker about it before sending anything again.

</details>
