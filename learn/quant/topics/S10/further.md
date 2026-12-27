# Going further · One day, one bottleneck, one change

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### S10.05.b · From a recorded day to a proof

The fast book from lesson 3 takes about 12 ns per message. In the complete program it is 84. Where is the rest? And how do you repair it without anyone having to fear that fills have changed?

The method always consists of the same five steps:

1. **Record.** The input is a file, not a live market. So it can be repeated.
2. **Measure**, median *and* p99.
3. **Isolate** a single bottleneck.
4. **Change** only that.
5. **Compare** the fills, byte for byte.

### The bottleneck

Our engine writes a line of text for every fill, for the evening report. We replay 400,000 messages three times: without any log, with text, and with a raw log.

```output
400,000 messages, 110731 fills, both logs byte for byte the same
ns per message (blocks of 50)   p50    p99    burst of 20,000, one every 60 ns: p99 delay
book alone, nothing logged       12     16                0.8 us
before: text per fill            84    220              326.6 us
after: raw 16 bytes              12     20                1.4 us
average in the
```

First line: the book alone, 12 ns. Second line: with text, 84, and the p99 rises from 16 to 220. So the *log* costs far more than the matching. Converting a number into decimal digits is slow, and the messages with many fills pay for it several times.

**The change.** During trading, store only the 16 raw bytes of the fill, into memory reserved beforehand. The text is written later, when nobody is waiting:

{{code: lab/further.cpp region=logs}}

p50 is 12 again, p99 is 20. And the text written *afterwards* is byte for byte the same as before. Not "looks the same": the program compares and stops at the slightest difference.

### Why the p99 is decided in the burst

Now 20,000 messages arrive in one burst, one every 60 ns. With text each needs 76 on average, 16 too many. So the program *falls behind* with every message: after 20,000 messages by about 320 µs. With 12 ns it keeps up, and the delay remains at 1.4 µs.

The gain per message is a factor of 7. In the burst it is more than **200**. This is not a peculiarity of our numbers: as soon as the work takes longer than the interval between messages, the queue grows for as long as the burst lasts (S05).

### S10.05.c · A number is missing

UDP packets can get lost, in the burst of all places. Each message carries a sequence number. Our recording is given an accident: message 5,001 is missing, and arrives 300 messages later. In addition ten messages come twice.

{{code: lab/further.cpp region=sequencer}}

```output
burst with text: 76 ns per message, so 16 ns too slow for each one

burst with message 5001 missing for 300 messages
  with sequence check: up to 300 messages waited, fills identical to the recording
  without: first wrong fill is number 849 of 110731; 110738 fills in total
```

![Later messages wait until the missing one arrives.](figures/gap.svg)

**With the check** 300 messages wait, then everything is processed in the right order, and the fills are identical to those of the undisturbed recording.

**Without the check** the program carries on. No crash, no warning. From fill 849 on the fills are wrong, and at the end there are seven more than there should be. *One* lost message.

> [!why] What do you do in the meantime?
> While 300 messages are waiting, your book is out of date, and you *know* it. This is the crucial moment: withdraw your own quotes, or at least do not send new ones. Waiting is correct for the *book*, but not for the *risk*. And set a limit: if the gap is not closed after a few milliseconds, load a fresh complete picture of the book (a snapshot) and carry on from its sequence number.

> [!watch] Limits of this measurement
> One computer, no real network, the best of 7 runs for each block of 50 messages. This filters out disturbances from the operating system, which exist in practice. The burst delay is calculated from these times. For a statement about a live system you need timestamps at the network card.

### Exercises

**1.** A burst of 10,000 messages, one every 50 ns, work 80 ns each. How late is the last one?

<details class="answer">
<summary>Solution</summary>

Each message adds 30 ns: 10,000 × 30 = **300 µs**.

</details>

**2.** How large may the work per message be so that the queue does not grow at all in this burst?

<details class="answer">
<summary>Solution</summary>

At most **50 ns**, as much as the interval. On average! A few slow ones are caught up again if the average is below.

</details>

**3.** A new message costs 12 ns, but every thousandth one takes 40 µs because memory is being requested. What does this do to the median, the p99 and the burst?

<details class="answer">
<summary>Solution</summary>

The median and the p99 remain at 12 ns: only 0.1% are affected. But the average rises to 52 ns, and in the burst a jam of 40,000/60 ≈ 670 messages forms each time. So also look at the p99.9 and the maximum.

</details>

**4.** Your comparison shows identical fills, but the new version reports the *cancel confirmations* in a different order. Is the change permissible?

<details class="answer">
<summary>Solution</summary>

Not without further ado. "The same" must cover everything that others see: fills, confirmations, rejections and their *order*. Extend the comparison to the entire output, and then decide.

</details>

**5.** Why does the raw log use `reserve`?

<details class="answer">
<summary>Solution</summary>

Without it the vector has to move to a larger place when it is full and copy everything. This is rare, but costs milliseconds just then (S08.02). If the reserved space is not enough, the engine should report it, not silently slow down.

</details>
