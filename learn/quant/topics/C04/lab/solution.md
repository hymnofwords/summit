# Lab solution

1. **The 5.20 ask.** The market is at 52, so the number is off by a factor of ten, it lasts for one message, and nothing trades there. Test it: compare the venue's own record and a second feed, and look for a gap in the sequence numbers. Keep the raw message and mark it. Do not delete it.
2. The two sequences of account K need a second pair of eyes.

| | |
|---|---|
| **Observed** | a buy of 9,000 at 51.99; one second later a sale of 100 at 52.02; one second later the 9,000 is cancelled. The same again with 8,000. |
| **Inferred** | the large buys may have made others believe that demand was strong, so that somebody paid 52.02 |
| **Unknown** | what K intended, what K traded elsewhere, whether there is an honest reason, whether other accounts do the same |

Pass it to the compliance team with the messages and the rulebook version (version 3).

3. At 10:03 your system stops sending orders in ORC. Then it finds out which of its orders are still live and which were cancelled by the venue, records the time of the halt, and marks the last price as **old**. A price before the halt is not a price at which you can trade.
4. You must not write "K spoofed the market". Two cases and a fast cancel are a **pattern worth checking**. The sentence you can defend is: "This happened twice within 70 seconds; I could not explain it from the data I have."
