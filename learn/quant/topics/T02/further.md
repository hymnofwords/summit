# Going further · A mock interview with a mark sheet

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### T02.05.b · Rehearse the conversation, not just the solution

You can solve problems on your own? In an interview you have to do it while someone watches, interrupts and changes the question. This can only be practised with a second person. Here is a complete script for 45 minutes.

| Minutes | Part |
|---|---|
| 0 to 3 | The candidate says in two sentences what they are working on |
| 3 to 18 | A probability question in three stages |
| 18 to 38 | A coding question, with a follow-up |
| 38 to 45 | Feedback according to the mark sheet |

### For the interviewer: the question in three stages

Read out one stage at a time. Give a hint only after two minutes of silence, and note it down.

**Stage 1.** "A coin is tossed until two heads come in a row. How many tosses does it take on average?"

**Stage 2.** "Now until heads is *directly* followed by tails. More, fewer or the same number?"

**Stage 3.** "We play against each other: I win if heads-heads comes first, you win if tails-heads comes first. What is your chance?"

<details class="spoiler">
<summary>Solutions, for the interviewer only</summary>

**Stage 1.** Let x be the average from the start, y after one heads. x = 1 + ½y + ½x, and y = 1 + ½ × 0 + ½x. So y = 1 + ½x and x = 1 + ½ + ¼x + ½x, x = **6**.

**Stage 2.** x = 1 + ½x + ½y, y = 1 + ½y (a further heads costs nothing, you are still waiting for tails). So y = 2, x = **4**. *Fewer*, although both patterns have the chance ¼ at any fixed place. With heads-heads a failure throws you back to the start.

**Stage 3.** Heads-heads comes first only if the first two tosses are both heads. As soon as there has been one tails, heads-heads can only come after tails-heads. So you win with **¾**.

</details>

### The coding question

"Prices come in one after another. After each one, tell me the median of all of them so far."

A good conversation goes like this:

1. **Ask.** How many? What about an even number of values? May I keep all of them?
2. **The simple version**, aloud: sort each time, n log n per price.
3. **A better one:** keep a sorted list and insert in the right place.
4. **The good one:** two heaps (B03), the lower half with its maximum on top, the upper half with its minimum on top. Their sizes differ by at most 1. Cost log n per price.
5. **Test** with 5, 1, 4, 4: medians 5, 3, 4, 4.

**Follow-up:** "Now only of the last 1,000." The oldest value has to leave the middle of a heap. Lazy deletion works, a sorted list is simpler. An honest "With 1,000 values I would take the sorted list and measure" is a good answer.

### The mark sheet

| | 0 | 1 | 2 |
|---|---|---|---|
| **Asks** about the rules | starts calculating | one question | clarifies all that matters |
| **Says** what they are doing | silence | on request | throughout, briefly |
| **Checks** | no | when prompted | on their own, a small case |
| **Reacts** to a hint | defends the mistake | accepts it | uses it, and says what it changes |
| **Result** | none | with help | correct, without help |

Jane Street names the same four things for its interviews: proceed methodically, communicate clearly, correct mistakes, ask why. The right number is only *one* of five rows.

### Afterwards

The candidate writes down three things on the same day: the most expensive minute, the hint that helped, and one *changed* question for next week. A suitable variation for stage 2: "Until heads, tails, heads come in this order" (average 10).

> [!watch] Without a partner
> Record yourself. Play the three stages from the page, cover the solutions, and mark yourself while listening the *next day*. That is worse than a partner, but far better than silent solving. For comparison there is a published mock interview by Jane Street: stop the video after each question and answer first yourself.

### Exercises

**1.** Check stage 1 with a second method: how likely is it that heads-heads is completed exactly on toss 2, 3 or 4?

<details class="answer">
<summary>Solution</summary>

HH: ¼. THH: ⅛. xTHH: the first is arbitrary (H or T), so 2/16 = ⅛. Together ½ after 4 tosses. With an average of 6 this fits: half are finished early, the rest takes long.

</details>

**2.** In stage 3: why is it not ½, although both patterns are equally frequent?

<details class="answer">
<summary>Solution</summary>

The patterns *overlap*. Tails-heads can be on its way as soon as one tails occurs, and heads-heads cannot get past it any more.

</details>

**3.** Solve the variation: average waiting time for heads-tails-heads.

<details class="answer">
<summary>Solution</summary>

States: nothing (x), H (y), HT (z). z = 1 + ½ × 0 + ½x. y = 1 + ½y + ½z. x = 1 + ½y + ½x. From this y = 2 + z, x = 2 + y = 4 + z, z = 1 + 2 + ½z, so z = 6, x = **10**.

</details>

**4.** The candidate says after 10 seconds "¾", correctly. What does the interviewer ask next?

<details class="answer">
<summary>Solution</summary>

"Why?" and then a change: "And heads-tails against tails-heads?" (½, the first toss decides.) A quick right number says nothing about whether the person can also solve the next question.

</details>
