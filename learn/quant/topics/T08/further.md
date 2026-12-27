# Going further · From the evidence to the application

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### T08.05.b · One vacancy, one page, one proof

You have finished projects. An employer does not see them. They see one page, for a few seconds. This sheet turns what you can *prove* into an application, without a single sentence that you would have to take back in the interview.

### Step 1: read the vacancy like a specification

Choose *one* real vacancy. Copy its requirements into a table and put a proof next to each. Three typical directions:

| Direction | They typically ask for | Your proof here |
|---|---|---|
| Researcher | statistics, clean tests, Python | T03: registered search with a sealed holdout; T07: learned model against a simple one |
| Trader | probability, quick decisions, clear speech | T01 and T02: log of the timed rounds; T06: calm conduct in the account incident |
| Developer | C++, data structures, tests, speed | S10: two books, one truth; measured bottleneck with identical fills |

For each requirement one of three words: **proven** (link), **partly** (what is missing), **no**. Do not hide a "no". Decide whether you can close it in two weeks, or say so openly.

> [!watch] Requirements change
> Vacancies come and go and differ from company to company. The table above is an example, not a survey. Save the text of the vacancy with the date: when the interview comes, the page is often gone.

### Step 2: lines that stand up to questioning

A good line says **what** you did, **with what**, and **what came of it**, with a number:

| Weak | Better |
|---|---|
| "Worked on trading strategies" | "Tested 360 variants of trend rules on nine currencies; showed by 400 searches on signal-free data that the best (Sharpe 0.48) is no evidence; kept the last 1,430 days sealed" |
| "Improved the performance of a matching engine" | "Found the bottleneck in a C++ order book replay (text log); reduced p99 per message (blocks of 50) from 220 to 20 ns with byte-identical fills over 400,000 messages" |
| "Machine learning for finance" | "Compared a pre-trained representation with a four-number baseline on the same dates; no improvement (0.359 against 0.365), so rejected" |

These figures come from this course's programs. Use **your own**, from your own runs: you will be asked how you obtained them.

Note the first and the third line: a *negative* result, cleanly established, is a strong line. It shows the judgement that companies are looking for.

**The test for each line.** Who could ask what? Can you explain it in one minute, including the biggest weakness? If not, delete it.

### Step 3: a project that others can run

One project is enough if it is complete. The folder needs:

1. a README with the question, the answer and one figure on the first screen;
2. a single command that produces everything;
3. where the data comes from, and whether it may be passed on (otherwise a small artificial sample);
4. the versions of the software and the running time;
5. the limits, and what you would do next.

Give it to someone who does not know it. If they have not produced the main figure after 15 minutes, the project is not finished.

### Step 4: the short letter

Four sentences, no more:

> Which position, and why this one. The one proof that fits it best, with a number and a link. What you would like to learn there. When you can start.

### Step 5: the mock defence

Someone reads your page and gets ten minutes. Their only task: **mark every unsupported claim.** Then the questions that always come:

- "What is the greatest weakness of this result?"
- "How many variants did you try?"
- "What did you do yourself, and what came from a course or from a tool?"
- "What would have changed your mind?"

Answer the third one without being asked. "The task and the test data come from a course; the program, the measurement and the error I found are mine" is a strong sentence. The opposite, discovered in the interview, ends it.

### The last check

- Each number on the page exists in a file, with the date and the command.
- No word such as "expert", "profitable" or "state of the art" without proof.
- Backtest results are called backtest results, with costs and period.
- Nothing confidential from a former employer.
- Contact details correct, one page, readable as a PDF.
- You only pass on personal data through the company's own page. Real recruiters do not ask for money or bank details.

### Exercises

**1.** Rewrite: "Developed a profitable algorithm with a Sharpe ratio of 2.1." The facts: best of 60 variants, 3 years, without costs.

<details class="answer">
<summary>Solution</summary>

For example: "Tested 60 rules on 3 years of daily data; best Sharpe 2.1 *before costs*. Compared it with the best of 60 on signal-free data and …" and here follows the honest result. Without this comparison the line does not belong on the page: the best of 60 independent rules without any skill reaches about 2.3/√3 = 1.3 on average.

</details>

**2.** A vacancy demands "3 years of C++". You have the S track and one project. Apply?

<details class="answer">
<summary>Solution</summary>

Yes, if the rest fits, with an honest "partly": the project, what it proves (tests, measured speed, sanitiser runs), and that you have no professional experience. The company decides whether that is enough. Do not turn it into "3 years".

</details>

**3.** The reviewer marks "robust strategy". What do you put in its place?

<details class="answer">
<summary>Solution</summary>

The *measurement* behind it: "result remained positive in both halves of the data and with doubled costs". If there is no such measurement, delete the word.

</details>

**4.** You are asked about a gap in your page: "You have no internship." A good answer in two sentences?

<details class="answer">
<summary>Solution</summary>

Confirm, then proof: "That is right, I have not worked in a company yet. What I can show is a project that a stranger reran from my instructions, including the two mistakes they found in the process." No excuse, no attack.

</details>
