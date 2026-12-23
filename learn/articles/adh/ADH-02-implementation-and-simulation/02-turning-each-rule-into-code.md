---
id: ADH-02.02
title: "Turning each rule into code"
level: L2
hard: false
prereqs: [ADH-02.01]
cues: ["turning each rule into code", "one rule one function", "order of rules", "rule pipeline", "if else chain", "first match wins", "clamp with min and max", "every kth item", "rule priority", "apply rules in the statement order", "overlapping rules", "rule list to code"]
---

### From the list on paper to the code on screen

After [[ADH-02.01]] you have a numbered rule list and a sample that agrees with it. The next risk is a slip in the translation. Programmers who read a statement correctly still lose points here: a rule is coded in the wrong place, two rules are merged into one confusing expression, or two rules that overlap are applied in the wrong order.

The cure is a habit that fits in one sentence: **one rule, one small piece of code, in the order of the statement, and nothing else in that piece**. This section shows what the habit looks like for five kinds of rule, what goes wrong when you break it, and how the order of rules changes the answer.

> [!picture]
> **Everyday picture: the supermarket till with coupons.** A till does not understand shopping. It follows a card of rules. *Take 10% off the basket. Take 5.00 off with the coupon, but never go below zero. Charge delivery unless the total is 50.00 or more.* Each rule is one line on the card, and the till applies the lines top to bottom. If somebody shuffles the card, the same basket can cost a different amount, and the till will not complain, because it only does what the card says.
>
> | At the till | In the program |
> |---|---|
> | a line on the rule card | one rule of the statement |
> | the running total on the display | the variable that every rule reads and changes |
> | applying the lines top to bottom | applying the rules in the order the statement gives |
> | "unless the total is 50.00 or more" | a condition that reads the total **at that moment** |
> | a shuffled card | the same rules in a different order: a different answer |
> | the till tape | a trace you can print to see each rule's effect |

![Two receipts side by side for a basket of 52.00. In the first order the ten percent, the coupon and the delivery charge give 44.80. In the second order delivery is checked first, it is free, and the same rules give 41.80.](img/till.svg)

### The idea in plain words

Rules in a statement come in a few shapes. Name the shape and the code almost writes itself.

| Shape of the rule | Words to look for | How to code it |
|---|---|---|
| **Choose one** | *if … then … otherwise*, *depending on* | an `if / else if / else` chain, or a `switch` |
| **Tiers** | *the first 3 days are free, days 4 to 10 cost …* | an `if` chain with the largest threshold first, or `min` and `max` arithmetic |
| **Adjust the running value** | *take 10% off*, *add a delivery charge* | one statement that updates a variable |
| **Limit** | *never more than*, *at least*, *cannot go below* | `min` or `max` at that point |
| **Every k-th** | *every third ticket*, *the 4th and later* | the item number (counted from 1) and `%` or a comparison |

Then three working rules:

1. **Follow the statement's order.** If the text says *then* or *after*, the code runs in that order. If the text lists rules with no order, look for a sentence that gives one. If there is none, the sample is your referee.
2. **Give each rule its own place.** A short function per rule, or at least one commented block, so a rule can be read, tested and changed alone.
3. **Test the rule where it changes.** Each rule has an edge: a threshold, a cap, a rounding. Put one assert on each side of the edge.

### The precise version

Here is the till, with each rule as a function from an amount in cents to an amount in cents:

{{code: ADH-02/till.cpp region=rules}}

The three functions are tiny and each can be checked on paper. `tenPercentOff` rounds down because integer division of a positive number does. `fiveOff` uses `max` so that a basket of 3.00 does not turn into a negative bill. `freeDelivery` reads the amount it is given, which is the amount **at that point in the card**, and not the original basket.

The pipeline then applies a list of rules in a stated order:

{{code: ADH-02/till.cpp region=pipeline}}

The function does no arithmetic of its own. It only decides *which rule next*. That is what makes it safe: to change the order, you change the list, not the rules.

Now run all six orders of the three rules on three baskets and look at the table:

{{trace: ADH-02/till.trace.md}}

Read the middle column, basket 5200. The first two rows (percentage and coupon in either order before delivery) give 4480, because after the discount the total drops below 5000 and delivery is charged. The last two rows check delivery first, on the full 5200, and find it free. They end at 4180 or 4230, depending on whether the percentage or the coupon comes next. The same shop, the same basket and three rules, and the bill differs by 3.00 only because of the order. So **the order is part of the statement**, and the statement must give it. When it does, the code must copy it.

### Example 1 · Tiers: a chain or arithmetic

The library fine from [[ADH-02.01]] has tiers: days 1–3 free, days 4–10 at 2 coins, day 11 on at 5 coins. There are two good ways to code it. The first is an `if` chain that tests the **largest threshold first**, so the first condition that matches is the right one:

{{code: ADH-02/snippets.cpp region=tier-chain}}

For `late = 12` the first test `late > 10` succeeds, and the result is 14 for the seven days at 2 coins plus 5 for each of the 2 days after the tenth. For `late = 5`, the first test fails, the second succeeds and gives `2 * (5 - 3) = 4`. For `late = 2`, both fail and the answer is 0. If you wrote the chain in the other order (`late > 3` first), every late book would match the first branch and the second tier would never run: a very common slip, and one that the sample often does not reveal if its numbers sit in the first tier.

The second way is arithmetic with named constants, which avoids the chain altogether:

{{code: ADH-02/snippets.cpp region=named-constants}}

Here `cheap` is the number of days in the middle tier, clamped between 0 and 7, and `dear` is what is left. Both versions agree on every value (an assert in the program checks late days from 0 to 59). Which one is better? The chain is easier to read against the text of the statement. The arithmetic version survives a change of the thresholds better, because the three numbers sit at the top as constants. Choose the one you can get right under time pressure, and use the other as a cross-check while you test.

### Example 2 · A rule that reads the current total

The delivery rule in the till does not say "if the basket is 50.00". It says "if the *total* is 50.00 or more", and the total changes as the earlier rules act. This is the most common source of order bugs: a rule whose condition reads a value that other rules also change.

To code such a rule safely, ask of every condition: **which value does it read, and at which moment?** Write the answer as a comment:

- `tenPercentOff`: reads the running total.
- `fiveOff`: reads the running total and never goes below zero.
- `freeDelivery`: reads the running total *after* whatever came before it in the list.

Now compare with a statement that says *"delivery is free if the basket is worth at least 50.00 before any discount"*. This is a different rule: it reads the **original basket**, so the function has to receive both the original and the current value. A single wrong word, *total* against *basket*, changes the signature of the function. That is why the rule list from [[ADH-02.01]] records the arithmetic and also what each rule reads.

### Example 3 · Every k-th item and counting from 1

Statements love rules such as *every third ticket is free* or *the fourth and all later trips are half price*. Three words decide the code: **every**, **the n-th** and **and later**.

- *Every third ticket*, with tickets numbered from 1 in order of purchase, is the ticket whose number `i` satisfies `i % 3 == 0`. Counting from 1, tickets 3, 6, 9 and so on are free.
- *The fourth and all later* is `i >= 4`, again with `i` counted from 1.
- If your loop counts from 0, the same ticket has index `i = number - 1`, and the test becomes `(i + 1) % 3 == 0`. Mixing the two is the classic off-by-one.

A small function and a total keep the idea in one place:

{{code: ADH-02/snippets.cpp region=every-kth}}

Check it on paper first: with 7 tickets at price 10, tickets 3 and 6 are free, so five are paid and the total is 50. The assert in the program says the same. Notice that the function takes the **ticket number as the statement counts it**, not a loop index. That choice makes the code read like the sentence it implements.

> [!why]
> **Why one rule per piece pays off.** A bug in an implementation problem is nearly always in one rule, and the failing test usually shows only that the *total* is wrong. When every rule has its own function, you can call each one alone on a value you computed by hand and see which one disagrees. When all the rules are folded into one long expression, you cannot tell which part is wrong, and you end up re-reading the whole thing. Small pieces also make the order explicit, which is the second most common source of mistakes after misreading the text. The extra lines are cheap: three one-line functions take less than a minute to type.

### What it costs

The cost is a few more lines and one more level of names. With ten rules you will write ten small functions or ten commented blocks, and a main routine that calls them. That is perhaps three or four extra minutes in a contest, and it usually saves more than that in debugging.

The run time is not affected in a way that matters. A call to a tiny function inside a loop is inlined by the compiler at `-O2` ([[LNG-09.06]]), and anyway the number of rules is small and the number of items is what sets the cost ([[CPX-01.03]]).

### Where the picture breaks

The till is a good picture for order, and it differs from a program in four ways:

- **The card is always given in full.** A statement may state some rules in the middle of a paragraph, and some in the input description. Gather them all before coding.
- **The till has no memory between customers.** A program often does: the *fourth* trip of the day depends on the earlier trips. Rules about the n-th item need a counter ([[ADH-02.03]]).
- **A till never rounds differently.** In code, integer division, rounding up and floating-point can all give different cents. The statement's words *rounded down* and *rounded up* must be turned into code literally ([[LNG-05.04]]).
- **The card has one running total.** Many problems have several quantities, and a rule may change one and read another. Name each quantity, as you would name each display on a till.

### Common mistakes

> [!watch]
> **Putting the rules in the wrong order.** Symptom: the answer is close to the sample, but not equal. Cause: the code applies the rules in the order you thought of them, not the order of the text. Fix: write the rule list in order, number the code blocks the same way, and tick each off.

> [!watch]
> **An** `if` **chain with the smallest threshold first.** Symptom: the higher tiers never run. Cause: `late > 3` matches every late book, so `late > 10` is never reached. Fix: test the largest threshold first, or use `else if` and read the chain from the top as a sentence.

> [!watch]
> **A rule that reads the wrong value.** Symptom: a condition uses the original input where the statement means the running total, or the other way round. Cause: both are variables called something like `price`. Fix: name them `basket` and `total`, and write on each rule what it reads.

> [!watch]
> **Rounding where the statement does not say so.** Symptom: results off by one after a discount. Cause: rounding at every step instead of once at the end, or the other way round. Fix: find the sentence about rounding, and round at exactly the point and in the direction it names.

> [!watch]
> **Mixing counted-from-1 and counted-from-0.** Symptom: *every third item* hits the wrong items. Cause: the loop index is 0-based and the rule is 1-based. Fix: pass the number the statement uses, or convert once at the top of the loop (`int number = i + 1;`).

> [!watch]
> **Merging two rules into one clever expression.** Symptom: the code is short and nobody, including you, can tell which part serves which rule. Cause: wanting to save lines. Fix: write the rules plainly first. Compress only if the plain version passes and time allows.

> [!watch] **Leaving a gap between two conditions.** Symptom: one single value gives an old or random result. Cause: "below 100" and "above 100" are both coded, but 100 itself belongs to neither. Fix: use `if … else if … else`, so that every value falls into exactly one branch, and test the limits themselves: 99, 100 and 101.


### Check yourself

1. **Q1:** A tiered rule says "up to 100: free, 101 to 500: 3 per unit, above 500: 2 per unit". In which order do you test an `if` chain?

<details class="answer">
<summary>Show answer</summary>

Test the largest threshold first (`> 500`), then `> 100`, then the free case as the fall-through. Each branch then only runs when the higher ones failed. The unit price applies to the units *in* that tier, so remember to count only those units.

</details>

2. **Q2:** The same three rules give 4480 in one order and 4180 in another. What must the statement say, and what must your code do?

<details class="answer">
<summary>Show answer</summary>

The statement must give the order. The code must apply the rules in that order and nowhere else. If the statement is silent, the sample decides.

</details>

3. **Q3:** "Every fourth parcel is free", with parcels numbered from 1. Which numbers are free, and what is the test for a loop index `i` that starts at 0?

<details class="answer">
<summary>Show answer</summary>

Parcels 4, 8 and 12 have zero-based indices 3, 7 and 11. Convert the index to a parcel number before testing it with `(i + 1) % 4 == 0`. Testing `i % 4 == 0` would make the first parcel free.

</details>

4. **Q4:** What does `max(0LL, cents - 500)` express that `cents - 500` does not?

<details class="answer">
<summary>Show answer</summary>

The coupon never takes the bill below zero. Without `max`, a basket of 3.00 would give a negative amount.

</details>

5. **Q5:** Why is a function per rule better than one long expression when a hidden test fails?

<details class="answer">
<summary>Show answer</summary>

You can call each function alone on a value you computed by hand, and find the rule that disagrees. A long expression hides which rule is wrong.

</details>

6. **Q6:** A parking fee is "2 per started hour". Write the formula for `m` minutes, and check it for 60 and 61.

<details class="answer">
<summary>Answer</summary>

`2 * ((m + 59) / 60)`. For 60 it gives `2 * 1 = 2`, for 61 `2 * 2 = 4`. With `m / 60 + 1`, exactly 60 minutes would cost 4, which is wrong.

</details>

### Variants and extensions

- **Priorities.** Some statements say *rule A beats rule B*. Test A first and return, so B only runs when A did not apply.
- **Rules as data.** When there are many tiers, store the thresholds and rates in a small table (`vector` of pairs) and loop over it.
- **Rules over time.** A rule whose effect depends on earlier events (a streak, a quota) uses a counter or a flag ([[ADH-02.03]]).
- **Rules over a grid or an array.** The same habit holds: one rule is one small function on a position ([[LNG-12.06]], [[ADH-02.05]]).
- **Exact money.** Keep money in whole cents in an integer type, and convert only for printing ([[LNG-04.06]]).
- **Dispatch by character.** Command letters in the input (`F`, `L`, `R`) are rules too, one `case` for each, which [[ADH-02.04]] tidies further.

### What to practise next

- **Drill 1:** write a function for each of five rules from any old statement, with one assert on each side of every threshold.
- **Drill 2:** take the till program and add a fourth rule, *a 2.00 loyalty discount when the total is above 30.00*. Try all 24 orders and see which differ.
- **Drill 3:** code the same tiered rule both as a chain and with `min` and `max`, and compare them on all values up to a limit.

### Quick recap

- One rule becomes one small piece of code, in the order the statement gives.
- Know the shape of each rule: choose, tiers, adjust, limit, every k-th.
- The order of rules is part of the problem, and the sample can settle it.
- In an `if` chain, test the largest threshold first.
- For each condition, write down which value it reads and at what moment.
- Count items the way the statement does, and convert once if your loop starts at 0.
- Put an assert on each side of every edge.
