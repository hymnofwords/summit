---
id: ADH-01.06
title: "Phase 4: look back"
level: L2
hard: false
prereqs: [LNG-10]
cues: ["I got Accepted, now what", "how to learn from a solved problem", "check the answer another way", "Lessons log", "is my formula right for big n", "solve it a second way", "reuse the method on another problem", "after the contest", "read other solutions"]
---
> [!story] Two minutes after Accepted
> You finally get Accepted on a problem that took forty minutes. The natural thing is to close the tab and open the next problem. Most people do.
>
> A week later, a new problem looks strangely familiar. You know you solved something like it, but you cannot remember the key step, so it costs you forty minutes again. Someone who spent two more minutes after that first Accepted, asking "what was the key step, and could I have done it faster?", solves the new one in ten. Looking back is the cheapest learning in problem solving, and it is the phase people skip most.

### The picture: the recipe card

> [!picture] Writing the card after the dish works
> A cook tries a new dish. It turns out well. Before washing up, a good cook **tastes it once more** to be sure, asks **what made it work** (the hot pan? the extra salt at the end?), thinks of **other dishes** the same trick would improve, and writes a short **recipe card**. Next time, they do not start from nothing.
>
> | The cook after the dish | You after Accepted |
> |---|---|
> | Tasting it once more | Checking the result again, in a new way |
> | Asking what made it work | Naming the key step of the solution |
> | Cooking it a second way | Solving it by a different method |
> | Using the trick in other dishes | Using the result or method on other problems |
> | The recipe card | The Lessons log entry |
> | Writing down what nearly went wrong | Recording the trap you avoided (or fell into) |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Pólya's last phase has two halves. The first half looks at **this** problem: is the answer really right? Can you check it differently? Can you see the whole solution at a glance now? The second half looks **forward**: can you use the result, or the method, for other problems? What will you remember?

In contests, the first half often happens before submitting (tests, extremes, overflow). The second half happens after: two to five minutes per problem, every time.

### A tiny example by hand

In [[ADH-01.03]] we found that an n × n grid holds n(n + 1)(2n + 1)/6 squares. Check it on cases you can count. n = 1: 1 · 2 · 3 / 6 = 1, and a 1 × 1 grid holds one square. n = 2: 2 · 3 · 5 / 6 = 5: four small squares and one big one. Both match. That took twenty seconds, and it already catches most slips in a formula, such as a wrong constant or a factor in the wrong place.

![One formula with three checks around it: by hand, by brute force, by size](img/three-checks.svg)

### The precise version: the look-back list

Before submitting:

1. **Check against cases you know.** The samples, n = 1, n = 2, the brute force on small inputs.
2. **Check the extremes.** The smallest input and the largest. Will the largest finish in time? Will any value overflow?
3. **Check the size of the answer.** Does it grow the way it should? A count of pairs grows like n², a count of squares like n³. If doubling the input should double the answer, does it?
4. **Check symmetry.** If two parts of the input play the same role, swapping them must not change the answer. Try it.
5. **Check with common sense.** A count can never be negative and never exceed the number of possible objects. A probability lies between 0 and 1.

After Accepted:

6. **Check the reasoning at its weakest point.** Do not reread the whole argument from the top; you would stumble past the same gap again. Go straight to the step you were least sure of.
7. **Derive it a second way**, if you can. Two methods that agree are much stronger than one.
8. **See it at a glance.** Can you now say the whole solution in one or two sentences?
9. **Use it again.** Change the problem slightly: n × m instead of n × n, "divisible by k" instead of "by 3", rectangles instead of squares. Does your method still work?
10. **Read other solutions.** The editorial or a few accepted solutions may show a shorter idea.
11. **Write one Lessons log entry**: the trigger, the idea, the trap.

> [!booknote] Looking back in the books
> Pólya lists the looking-back questions as: can you check the result, can you check the argument, can you derive the result differently, can you see it at a glance, can you use the result or the method for some other problem [[book:POLYA:fm4.html|("How to Solve It" list)]]. His dictionary adds checks for answers in letters (special cases, how the answer changes with the data, units), advice to recheck an argument starting from its weakest point rather than repeating it, and the remark that good problems grow in clusters, like mushrooms [[book:POLYA:part3.html|(Part III: Can you check the result?; Can you use the result?; Test by dimension)]]. Engel observes that a problem can change from impossible to trivial if a related problem was solved in training [[book:ENG:10|(p. vi)]].

### Why looking back pays

> [!why] Why spend time on a problem that is already solved?
> At the moment of Accepted, the whole solution is fresh in your head: the false starts, the key step, the trap. An hour later most of it is gone. Two minutes of looking back turn that fresh memory into something you can find again: a named idea with a trigger.
>
> Problems also come in families. A method that solved one problem is a tool for its relatives, and the relatives often appear weeks later. Pólya pointed out that a method used once is a trick; used twice, it becomes a method. Looking back is how a trick becomes a method.

There is a second, quieter reason. Checking a result a second way protects you from a kind of luck you cannot rely on. Sometimes a wrong idea passes the tests. If you check the reasoning after Accepted, you find the hole now, on a problem you have already solved, instead of in a contest where it costs you.

### Example: checking the squares formula three ways

A program checked the formula n(n + 1)(2n + 1)/6 against the brute force, against a second derivation (adding (n − k + 1)² over every size k), and against the expected size n³/3:

{{trace: ADH-01/lookback-checks.trace.md}}

Three different checks, three different kinds of evidence:

- **Small cases.** Formula and brute force agree up to n = 100. This catches arithmetic slips.
- **A second derivation.** Adding up the squares of each size, with no formula at all, gives the same numbers up to n = 1,000. This catches a wrong formula even where the brute force is too slow.
- **The size.** The ratio to n³/3 falls towards 1: 1.1550 at n = 10, 1.0151 at n = 100, 1.0015 at n = 1,000. A count of squares in an n × n grid **should** grow like n³ (about n² positions, n sizes, each size fitting fewer times), so this matches the picture. If the ratio had grown or shrunk without limit, the formula would have the wrong shape.

The last check is the program version of Pólya's **test by dimension**: in physics, every term of a formula must have the same unit. In counting, the answer must grow at the speed the objects allow.

### Example: reusing the method for rectangles

Now use the method on a relative: how many **rectangles** (squares included) can be traced in an n × n grid?

The squares solution worked by fixing the shape (the size k) and counting positions. A shorter way to see rectangles: a rectangle is fixed by its left and right edges and its top and bottom edges. The edges lie on grid lines, and there are n + 1 vertical and n + 1 horizontal lines. Choosing 2 of n + 1 lines can be done (n + 1)n/2 ways. So the count is ((n + 1)n/2)², using "choose 2" from [[CMB-01.03]].

{{code: ADH-01/rect.teach.cpp region=rect}}

A program compared it with a brute force that tries every corner, width and height:

{{trace: ADH-01/lookback-rect.trace.md}}

The last column is the squares count from before, now sitting inside the rectangles count: 30 of the 100 rectangles in a 4 × 4 grid are squares. A stress run compared the formula with the brute force on 500 random n up to 60 and four hand-picked values. The method grew a second problem out of the first, which is exactly what Pólya means by "can you use the method?"

Look at the type, too. At n = 5·10^4 the count is about 1.56·10^18, close to the top of `long long`. At n = 10^5 it would overflow. The look-back step "check the extremes" is where that is found.

### Example: a Lessons log entry

The entry is short, so you will actually write it, and it is phrased so you can **find** it again. Three parts:

- **Trigger**: what in the statement should remind you. Not the problem's name.
- **Idea**: the key step in one sentence.
- **Trap**: what went wrong, or nearly did.

Here are entries for the examples in this article:

| Trigger | Idea | Trap |
|---|---|---|
| Count pairs whose sum has a property | Group numbers by what matters (parity, remainder), count pairs inside and between groups | The answer can reach about n²/2: use `long long` |
| A step with several actions ("leave, then board") | Write the actions as a numbered list in the stated order | Checking in the wrong order gives a different answer, and it passes many tests |
| Largest product of two numbers | Compare the two largest and the two smallest | Two negatives multiply to a positive |
| Fewest moves from 1 to n with simple moves | Walk back from n; the goal limits the choices | A rule like "always halve" needs a reason and a brute-force check |

Compare a weak entry: "Problem 1234B: used long long." It names the problem, not the trigger, so you will never find it when you need it, and it gives no idea at all.

### Where the picture breaks

- **A dish repeats exactly; a problem never does.** The cook's card is used for the same dish. Your card will be used for a **different** problem that shares an idea. So write the idea and the trigger, not the steps.
- **Tasting is quick; checking a proof is not.** A cook knows in one bite. Checking a reason properly can take real thought, which is why you aim at the weakest step instead of rereading everything.
- **The cook learns from success; you also learn from failure.** A failed dish is thrown away. A failed attempt is often the richest look-back of all: why did the first idea fail, and what in the statement should have warned you?

### Mistakes and misconceptions

> [!watch] Stopping at Accepted
> Accepted means your code passed this judge's tests. It does not mean you could solve a relative of the problem next week. The two minutes of looking back are where that ability comes from.

> [!watch] Checking only the sample
> The sample was already used to understand the problem. Checking against it again catches almost nothing new. Check things the sample does not cover: n = 1, the largest input, ties, the size of the answer.

> [!watch] Rereading as checking
> Reading your own argument again feels like checking, but you read what you meant, not what you wrote, and you skip the same gap. Check in a different way: another derivation, a brute force, or starting from the step you trust least.

> [!watch] Logging facts instead of triggers
> "Used a map" or "problem 1234B" cannot be found when you need it. Write what in the **statement** should make you think of the idea: "count pairs with a property of the sum", "fewest moves with simple moves".

> [!watch] Reading the editorial before improving your own solution
> After Accepted, first ask whether you can make your own solution shorter or clearer. Then read the editorial and compare. Reading it first replaces your thinking with someone else's, and you lose the comparison.

> [!watch] Forgetting the extremes when checking
> The look-back checks that matter most are often the ones at the edges: n = 1 (empty loops, division by n − 1) and the largest n (time, overflow). The rectangles formula is right everywhere, but its type breaks above n = 5·10^4.

> [!watch] Writing the note much later
> On Sunday you want to write down what you learned on Tuesday. The solution is still there, but the moment when it clicked is forgotten. Write two lines directly after solving: what blocked me, and which sign would have shown the way?

### Check yourself

**1. Check by size.**
A friend's formula for the number of pairs (i, j) with i < j in an array of n elements is n²/2. Check it at n = 1 and n = 2. What is wrong, and what is the right formula?

<details class="answer">
<summary>Answer</summary>

At n = 1 it gives 0.5, but there are 0 pairs. At n = 2 it gives 2, but there is 1 pair. The right formula is n(n − 1)/2, which gives 0 and 1. The friend had the right size (about n²/2) but the wrong exact form: small cases catch what the size check cannot.

</details>

**2. Predict the output.**
How many rectangles does a 3 × 3 grid hold, and how many of them are not squares?

<details class="answer">
<summary>Answer</summary>

A grid of three rows and three columns of cells has four horizontal and four vertical boundary lines. Choose two of each to get `6 · 6 = 36` rectangles. The squares comprise nine of side 1, four of side 2 and one of side 3. Subtracting those 14 leaves 22 rectangles that are not squares.

</details>

**3. Use the method.**
How many rectangles does an n × m grid hold (n rows, m columns)?

<details class="answer">
<summary>Answer</summary>

Choose 2 of the n + 1 horizontal lines and 2 of the m + 1 vertical lines: (n + 1)n/2 · (m + 1)m/2. For n = m it becomes the square formula above, which is a symmetry check on the new formula.

</details>

**4. Write a log entry.**
You solved a problem where the answer was "the number of stretches with an even product", and the key was counting the stretches with an odd product and subtracting. Write the three parts.

<details class="answer">
<summary>Answer</summary>

Trigger: "count the stretches (or subsets) with property P, and not-P is easier to describe". Idea: count all, subtract those without the property. Trap: the product itself overflows, so track only its parity. This is the problem of [[ADH-01.07]].

</details>

**5. Explain to a friend.**
Why check a result a second way, if it is already Accepted?

<details class="answer">
<summary>Answer</summary>

Because judges' tests can miss a wrong idea, and because the check teaches you more than the solving did. A second derivation either confirms the reasoning (and gives you two methods for the future) or finds a hole now, on a solved problem, instead of in a contest.

</details>

**6. What changes if …**
… the squares in the grid may also be tilted (corners on grid points, sides not along the lines)? Which look-back check would warn you that the old formula no longer fits?

<details class="answer">
<summary>Answer</summary>

Small cases: a 2 × 2 grid now also holds one tilted square, whose corners are the midpoints of the four outer sides, so the count is 6, not 5. Any check against a brute force that includes tilted squares would show the old formula is too small. The method "fix the shape, count positions" still works, but there are more shapes to count.

</details>

### Variants and next steps

- **When you could not solve the problem at all**: the stuck ladder and reading editorials, [[ADH-01.07]].
- **Making looking back a weekly habit** (Lessons log, Rating log, upsolving every contest): CON-02 (How to practise).
- **The counting tools used here**: choosing 2 from a set in [[CMB-01.03]], and counting the same thing two ways in [[CMB-01.05]].
