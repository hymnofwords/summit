---
id: ADH-01.03
title: Small examples, tables and patterns
level: L2
hard: false
prereqs: [LNG-10]
cues: ["try small cases", "n = 1, 2, 3, 4", "find the pattern", "make a table", "print the answers for small n", "the answer looks like a formula", "I see a pattern but I don't know why", "make the problem easier", "special cases", "extreme cases"]
---
> [!story] The table that solves the problem
> A problem asks for some number when n is up to 10^9. You have no idea where to start. So you stop looking at 10^9 and look at n = 1 instead. Then 2, then 3, then 4. You write the answers in a row: 1, 5, 14, 30. Nothing yet. You write the gaps between them: 4, 9, 16. Those are square numbers. Suddenly the problem has a shape.
>
> This is the most useful single habit in problem solving. When a problem is too big to think about, make it small. When the answers of small cases sit in a table, patterns appear that no amount of staring at the statement would show. Mathematicians do it, from students to the famous: Gauss once counted, by hand, all the whole-number points inside a large circle to see how the count grows. This section shows how to do it well, and how not to be fooled by it.

### The picture: a scale model of a bridge

> [!picture] Test the model before you build the bridge
> Before building a real bridge, engineers build a small model and test it: they load it, shake it, blow wind at it in a tunnel. They measure how it bends and write the results in a table. From the table they guess a rule ("the bend grows with the square of the length"). Then they ask **why**, using physics, because some things that hold for a small model fail at full size. Only then do they build.
>
> | Engineers and the model | You and the problem |
> |---|---|
> | The small model | The same problem with n = 1, 2, 3, 4 |
> | Load tests and measurements | Solving the small cases, by hand or with a brute force |
> | The table of results | A table of n against the answer |
> | Guessing a rule from the table | Spotting a pattern: differences, ratios, known sequences |
> | Checking the rule with physics | Asking why the pattern holds, from the problem's structure |
> | Effects that appear only at full size | Patterns that hold for small n and then break |
> | Building the real bridge | Coding the formula or method for the full limits |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Make the problem small, solve the small versions, and put the answers in a table. Then look for what the answers have in common, and ask why. A pattern you can explain becomes a plan.

There are two sources for the small answers. For n = 1 and 2, use your hands: draw the case, count it. You learn how the problem behaves. From n = 3 or 4 on, hand counting gets slow and error-prone, so let a brute-force program fill the rest of the table. The brute force is slow, but n = 8 is small.

### A tiny example by hand

How many squares can you trace along the lines of an n × n grid of unit cells? Count squares of every size.

For n = 1 there is one square: the grid itself. For n = 2 there are four small 1 × 1 squares and one 2 × 2 square, so 5. For n = 3 you can still count: nine 1 × 1, four 2 × 2, one 3 × 3, so 14. Already you see sizes 9, 4, 1: square numbers, counting down. Keep that thought; the worked example finishes it.

![The squares of size 1, 2 and 3 in a 3 by 3 grid](img/grid-squares.svg)

### The precise version: how to use small cases

1. **Pick the parameter to shrink.** Usually n. Sometimes a value: make 10^9 into 10, or make 1000 lockers into 10 lockers.
2. **Solve n = 1, 2, 3 by hand.** Draw them. This is where you learn the mechanics of the problem.
3. **Write a brute force** that tries everything, and let it print the answers for n = 1 to 8 or 10.
4. **Look at the table** in several ways:
   - the differences between neighbours, and the differences of those;
   - the ratios between neighbours (doubling suggests powers of two);
   - parity, remainders, the last digit;
   - known sequences: squares 1, 4, 9, 16; triangular numbers 1, 3, 6, 10; powers of two; Fibonacci 1, 1, 2, 3, 5, 8;
   - a breakdown of each answer into parts (by size, by type).
5. **Guess a rule** and write it down exactly, as a formula or a short algorithm.
6. **Ask why.** Find the reason in the problem itself. A rule you can explain is very likely right; a rule you cannot explain is a suspect.
7. **Test the guess on new values** that you did not use to make it: n = 9, 10, a random n, the largest n your brute force can reach.
8. **Try special and extreme cases**: n = 1, all values equal, values already sorted, the biggest allowed values.

Two related moves help when even small cases are hard.

- **Make it easier.** Keep the problem but remove what makes it hard: smaller numbers, fewer rules, one dimension instead of two, a "nice" n such as 9, 99, 999. Solve the easy version, then work back towards the real one.
- **Wishful thinking.** Ask, "What makes this hard?" Then pretend the hard part is gone and solve what remains. Sometimes the solution of the easy version turns out to need only a small change to fit the original. Sometimes it shows you exactly where the difficulty lives, which is progress too.

> [!booknote] Small cases in the books
> Zeitz calls this "get your hands dirty": plug in numbers, make tables, keep playing until a pattern appears, then play more to see why; he warns, "don't skimp on experimentation" [[book:ZTZ:40|(pp. 24–31)]]. He also gives "make it easier" and "wishful thinking" as starting strategies [[book:ZTZ:30|(pp. 14–15)]], and two cautionary tales where a pattern from a few cases fails [[book:ZTZ:52|(pp. 36–37)]]. Pólya separates **induction**, finding a law by looking at cases, from **mathematical induction**, the proof method; and he shows how special and extreme cases test a claim [[book:POLYA:part3.html|(Part III: Induction and mathematical induction; Specialization)]].

### Why small cases work

> [!why] Why does looking at tiny inputs tell you about huge ones?
> A problem's rules are the same at every size. The structure that produces the answer for n = 10^9 also produces it for n = 3, and at n = 3 you can see all of it at once. Small cases let you watch the rules work.
>
> A table also turns a vague question ("what is going on?") into a precise one ("why are the gaps square numbers?"). Precise questions are much easier to answer. That is why the step "ask why" is in the routine: the table gives you the question, and the problem's structure gives you the answer.

### Example: squares hiding in a grid

Here is the brute force. It tries every size k and every top-left corner, and counts:

{{code: ADH-01/squares.brute.cpp region=brute}}

It printed this table, with the differences added:

{{trace: ADH-01/small-table.trace.md}}

Read the columns. The first differences are 4, 9, 16, 25, 36, 49, 64: the square numbers 2², 3², …, 8². The second differences are 5, 7, 9, 11, 13, 15: the odd numbers. So the guess is: the count for n is the count for n − 1 plus n², which means 1² + 2² + … + n².

Now **why**. Split the count for n = 4 by square size:

{{trace: ADH-01/small-bysize.trace.md}}

A k × k square fits in n − k + 1 positions across and n − k + 1 positions down. So there are (n − k + 1)² squares of size k. As k goes from 1 to n, the value n − k + 1 goes from n down to 1, and the total is n² + (n − 1)² + … + 1². The pattern is explained, so we trust it. The sum of the first n squares has a known formula, n(n + 1)(2n + 1)/6, which gives an O(1) answer:

{{code: ADH-01/squares.teach.cpp region=squares}}

A stress run compared it with the brute force for 500 random n up to 300 and five hand-picked ones, with no difference. Note the type: for n = 10^6 the product n(n + 1)(2n + 1) is about 2·10^18, which still fits in `long long`, but only just.

### Example: a pattern that lies

Here is a guess with a long history. Take a prime p and compute 2^p − 1. Is the result always prime? A program checked the first primes:

{{trace: ADH-01/small-mersenne.trace.md}}

For p = 2, 3, 5 and 7 the answer is prime: 3, 7, 31, 127. Four cases in a row. Then p = 11 gives 2047 = 23 · 89, which is not prime. And p = 13 gives a prime again, which makes the failure even easier to miss.

Four agreeing cases felt like proof, and they were not. What should have warned you? You had no **reason**. Nothing in "p is prime" explains why 2^p − 1 should be prime. Compare the squares example, where the breakdown by size explained every number. A pattern with a reason deserves trust. A pattern without one deserves more tests, and ideally a reason, before you build on it.

### Example: make it easier first

Find the total of the digit sums of all numbers from 1 to n. For n = 12 that is 1 + 2 + … + 9 + (1 + 0) + (1 + 1) + (1 + 2) = 51.

General n is awkward. So make it easier: choose "nice" n made only of nines. A program computed both kinds:

{{trace: ADH-01/small-digitsum.trace.md}}

The nice values are 45, 900, 13,500, 180,000, 2,250,000. Divide each by 45: 1, 20, 300, 4,000, 50,000. That is k · 10^(k − 1) for k = 1, 2, 3, 4, 5 digits. **Why?** List the numbers from 0 to 999 with three digits each (007, 042, …). In each digit position, every digit 0–9 appears equally often, 100 times. So each position contributes 45 · 100, and three positions give 3 · 4,500 = 13,500.

The easy case does not finish the problem. But it gives a tool, "each digit appears equally often in a full block", and the general n (like 345 or 2,026 in the table) can be cut into full blocks plus a remainder. Making it easier turned a blank page into a plan.

### Where the picture breaks

- **Numbers are cheaper than models.** Engineers can build only a few models. You can compute a thousand small cases in a second. So test far more than seems needed.
- **A bridge rule is never perfectly proven; a pattern can be.** Physics gives very good reasons, but the real bridge can still surprise. In a counting problem, a reason (like the breakdown by size) can be complete and exact. Aim for that.
- **One failing case ends a pattern.** A model that bends 1 percent more than predicted may still be fine. A formula that is wrong for one n is wrong. That is why 2047 matters so much.

### Mistakes and misconceptions

> [!watch] Too few cases
> Three values fit many patterns. 1, 2, 4 could be doubling (next 8) or something else entirely (next 7). Get at least five or six values before guessing, and keep a few more values aside to test the guess.

> [!watch] Only nice cases
> If you only try n = 2, 4, 8, a pattern about powers of two will look perfect. If you only try sorted arrays, a rule that needs sorted input will look correct. After a guess, try ugly cases: odd n, primes, unsorted arrays, repeated values.

> [!watch] Counting large cases by hand
> Hand counting at n = 5 or 6 is where slips happen, and one slip ruins the pattern. Use your hands for n = 1 to 3 to learn the problem, then let the brute force produce the rest.

> [!watch] A pattern without a reason
> The 2^p − 1 table looked perfect four times. Before coding a pattern, look for the reason. If you cannot find one in time (it happens in contests), at least check the pattern against the brute force on every n the brute force can handle.

> [!watch] Forgetting the smallest cases in the formula
> A formula found from n = 3 to 8 may fail at n = 1 or n = 0. Check the very first rows, and check what the problem says the smallest n is.

> [!watch] Shifting the index of the table
> If your table starts at n = 1 but you write the rule as if the first row were n = 0, every value is off by one step. When you write the guessed rule, plug in the first two rows of the table and check both.

> [!watch] Comparing only the final answers
> The table 1, 2, 5, 14 looks like nothing special, and you give up. If you also write down **which** objects were counted, you see that each one is split at its first element into two smaller ones. The structure is often in the lists and not in the numbers.

### Check yourself

**Small cases that disagree** You suspect the largest element always belongs to the adjacent pair with the largest sum. Try three positive values, then four. Why is the fourth position useful?

<details class="answer">
<summary>Show the reasoning</summary>

With three values the two pairs share the middle. If the largest is at an end, pairing it with the middle is at least as good as using the other end. Four values let a pair avoid both the largest and its neighbour. In [9, 1, 8, 8], the last pair scores 16 against 10.

</details>

**1. Find the rule.**
A brute force prints 2, 6, 12, 20, 30 for n = 1 to 5. Guess the rule and test it on n = 6.

<details class="answer">
<summary>Answer</summary>

Differences are 4, 6, 8, 10, second differences all 2, so the rule is a quadratic. The values are 1·2, 2·3, 3·4, 4·5, 5·6, so the guess is n(n + 1). For n = 6 it predicts 42. You would then check 42 against the brute force, and look for the reason in the problem.

</details>

**2. Predict the output.**
How many squares are in a 10 × 10 grid?

<details class="answer">
<summary>Answer</summary>

10 · 11 · 21 / 6 = 385. The look-back section [[ADH-01.06]] checks this against the brute force; they agree.

</details>

**3. Spot the trap.**
A friend sees 1, 2, 4, 8, 16 for n = 1 to 5 and codes 2^(n − 1). What should they do first?

<details class="answer">
<summary>Answer</summary>

Compute n = 6 and n = 7 with the brute force, and look for a reason that would make the count double each time. Many sequences start 1, 2, 4, 8, 16 and then do something else; a well-known one continues with 31. Without a reason, five values are not enough.

</details>

**4. Make it easier.**
You must count the numbers from 1 to n whose digits are all odd, with n up to 10^18. What easier version would you try first?

<details class="answer">
<summary>Answer</summary>

Take n = 9, 99, 999 (all numbers with up to k digits). With exactly d digits, each digit has 5 odd choices, so there are 5^d such numbers, and up to k digits there are 5 + 25 + … + 5^k. That gives the tool; a general n is then cut digit by digit into such blocks.

</details>

**5. Explain to a friend.**
Why should you ask "why" even when the pattern fits ten values?

<details class="answer">
<summary>Answer</summary>

Because a pattern can hold for many small values and fail later, as 2^p − 1 does at p = 11. The reason is what connects the small cases to the large ones. If the reason comes from the problem's structure, it holds at every size; ten agreeing values alone do not.

</details>

**6. What changes if …**
… the grid is n × m instead of n × n? Use the "why" from the worked example.

<details class="answer">
<summary>Answer</summary>

A k × k square fits in (n − k + 1) positions down and (m − k + 1) across, for k up to the smaller side. So the count is the sum over k from 1 to min(n, m) of (n − k + 1)(m − k + 1). The breakdown by size carries over directly; only the formula changes.

</details>

### Variants and next steps

- **Turning a pattern into a plan**, and other ways to find one: [[ADH-01.04]].
- **Checking an idea against the brute force** on all small inputs: [[ADH-01.05]].
- **Proving a pattern for every n**, by mathematical induction: MTH-02 (Proof basics).
- **Small cases for constructive problems** ("print any valid answer"): ADH-03.
- **Guessing formulas in harder problems**, by fitting polynomials or looking up sequences: ALG-05 at a much later level.
