# Lab solution

### Part A

1. The first false entry is **8**. The report F3 has the same number as in 7, so it is the same purchase, booked twice. Entries 9 to 11 are consequences: the ledger seemed to exceed the limit, and risk control sold 10 lots that were not too many. The broker's statement at 12 made the difference visible.

2. Each report counts once.

| Report | Lots | Price | Cash (10 shares per lot) | Fee |
|---|---|---|---|---|
| F1 | +12 | 50.00 | −6,000 | 24 |
| F2 | +8 | 50.50 | −4,040 | 16 |
| F3 | +10 | 52.00 | −5,200 | 20 |
| F4 | +5 | 52.20 | −2,610 | 10 |
| F5 | −10 | 51.50 | +5,150 | 20 |
| **Together** | **25** | | **−12,700** | **90** |

The 25 lots are worth 25 × 10 × 53 = 13,250. Result: 13,250 − 12,700 − 90 = **460**.

3. The false ledger shows 35 lots and a result of **540**, which looks better and is wrong. Without the mistake there would have been no sale: 35 lots and a result of **630**. The mistake cost 170, made up of 10 lots × 10 shares × 1.50 plus 20 in fees.

4. Not yet. First correct the ledger with a visible reversing entry for the second F3, compare it with the broker again, and make the program ignore a report number it has already booked. Test this with a repeated report, and search for other repeats. Then the purchase is a **new** decision, with the target and prices of Thursday and its own order number. If the cause is not found by the opening, stay stopped.

### Part B

5. Standard error 1.8 ÷ √36 = **0.30%**. Range **−0.30% to 0.90%**. With doubled costs 0.30 − 0.25 = **0.05%**, still positive. Zero lies inside the range and its upper end is above 0.10%, so the rule says **hold**. That is neither a success nor a negative result. (Precedence check: a wholly positive interval below 0.10% rejects; a positive interval whose mean fails `mean − extra_cost > 0` holds. On the Part A rehearsal fills, doubling the fee adds 45 × 2 = 90 cost, moving the ledger from 460 to 370 — a ledger shock never substitutes for a monthly research decision.)

6. After 39 months it is 1.8 ÷ √39 = **0.288%**. Nothing will change. For 0.15% you need (1.8 ÷ 0.15)² = **144 months**. Better proposals: the same rule in other markets that do not move together with this one, or a test of one part of the idea that gives many observations, such as the assumed costs.

### Part C

| | Papers complete? | What the rule gives | Decision supported? |
|---|---|---|---|
| P | **no**, almost everything is missing | no numbers | no |
| Q | yes | −0.18 to −0.02: reject | **yes** |
| R | yes | −0.30 to 0.70: hold | **no**, "try on paper" does not follow |
| S | **no**: undeclared source, simulation called live, author checked their own work | 0.50 to 1.30 would allow a paper trial | not until the papers are in order |

Q is a good piece of work with a negative result. R shows why a completed checklist is not a defence. S has the best numbers, and they cannot be relied on.

### Failure case

In a program the usual cause is a line such as "take the value, or 0 if it is missing". Each count must be present, must be a whole number and must have been entered by somebody. A next test needs its four parts. Even then a program cannot judge whether the test is a sensible one. That stays with the reader.

### How to check your own project

A fair assessor can answer yes to all of these:

- Does the date of the registration come before the first look at the test period?
- Can the second person show their own positions, made from an empty folder?
- Did they change one core assumption, and is the effect stated as a number?
- Do ledger and broker statement agree on every day, or is every difference explained?
- Does the decision follow from the registered rule, also when it is unwelcome?
- Is every simulated number called simulated?
- Could the next test change the decision?

There is no recorded output for your project. The recorded output covers Parts A to C only.
