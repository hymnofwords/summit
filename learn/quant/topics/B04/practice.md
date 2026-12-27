# Practice · 6 problems

### Warm-up

**1.** "1.234,56" (German) as a number?

<details class="answer">
<summary>Solution</summary>

Remove dots, comma → dot: **1234.56**. `float("1.234,56")` fails, and that is good. "1.234" would silently become 1.234.

</details>

**2.** `03/04/2024`: which day?

<details class="answer">
<summary>Solution</summary>

Ambiguous. Demand **2024-04-03** (ISO), or the documentation of the source.

</details>

### Core

**3.** A regular expression for tickers of 1 to 5 capital letters, optionally with a dot and one letter?

<details class="answer">
<summary>Solution</summary>

`^[A-Z]{1,5}(\.[A-Z])?$`

</details>

**4.** A programming interface delivers 100 per page and 250 in all. How many requests? What do you do on "429"?

<details class="answer">
<summary>Solution</summary>

**3**; wait (as long as `Retry-After` says) and repeat, with a limited number of attempts.

</details>

**5.** Two of 10,000 lines cannot be read. Continue?

<details class="answer">
<summary>Solution</summary>

Put them into a rejects file with line number and reason, count them, stop above a limit (say 0.1%). Never drop them silently.

</details>

### Think further

**6.** Why do you save the raw answer *before* reading it?

<details class="answer">
<summary>Solution</summary>

You can repeat the reading after an error in your code. The provider's answer from today will not come again.

</details>
