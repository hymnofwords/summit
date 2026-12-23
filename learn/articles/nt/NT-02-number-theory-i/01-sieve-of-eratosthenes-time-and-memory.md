---
id: NT-02.01
title: "Sieve of Eratosthenes (time and memory)"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["many primality queries", "primes up to N", "prime counting", "sieve of Eratosthenes"]
---

> [!story] A long list of questions about primes
> A puzzle organiser has numbered tickets from 1 to 1,000,000. You receive 100,000 requests asking how many prime-numbered tickets lie in a given interval. You have already learnt how to test whether one number is prime. You could scan each interval and perform that test for every ticket.
>
> Imagine that all the requests cover the entire range. You would visit 100 billion ticket positions. Even before testing a single divisor, that is far too much work for a typical contest limit. The same tickets appear in query after query. Can you do the expensive work once and keep the result?

A prime is an integer greater than one whose only positive divisors are one and itself (see [[MTH-01]]). A composite integer is greater than one and has another positive divisor. The integers zero and one belong to neither group.

Testing one number by trial division takes at most a number of divisions proportional to its square root. Even if you stored the results of those tests for every ticket, you would still spend time rediscovering the same factors. For example, testing 24, 26 and 28 independently rediscovers divisibility by two. The sieve takes advantage of the fact that multiples occur at regular intervals.

### The picture of the numbered board

> [!picture] Crossing numbers off a board
> Draw a board with one square for every number from two through thirty. Pick the smallest number that you have never crossed off. Leave that number alone and cross off its larger multiples. Repeat with the next unmarked number.
>
> | In the story | In the algorithm |
> |---|---|
> | A numbered square | An array index |
> | An unmarked square | A candidate for being prime |
> | A crossed square | A known composite |
> | The next unmarked number | The next prime used as a factor |
> | A hop of the same length each time | Adding the factor to the current multiple |
>
> Try this with a pen or by moving your finger across a row. When you cross a square for the second time, leave it crossed. You do not need to remember which factor first reached it.

The powerful idea is that every composite number has a smaller prime factor. When you discover a prime, you can eliminate all the composite numbers that have it as a factor. A square that survives every necessary round has no such factor.

### Tiny example by hand

Use numbers from two to eleven. The first candidate is two. Cross out four, six, eight and ten. Next comes three, and you cross out nine. Six was handled in the previous round.

The next unmarked number is five. Stop here because five squared is greater than eleven. The surviving numbers are two, three, five, seven and eleven.

![Two passes on the numbers 2 through 11, with composite numbers labelled and primes left standing](img/sieve.svg)

Notice that a number may stay alive while the algorithm is still running. Before processing three, nine is still unmarked. We can call it prime only after we have ruled out every smaller possible prime factor. This distinction matters when you write the outer loop.

### Example of a larger board

The prepared trace checks the board up to fifty. Follow which numbers disappear for the first time in each round.

| Prime used | Newly crossed | Candidates left |
|---:|---|---:|
| 2 | 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30, 32, 34, 36, 38, 40, 42, 44, 46, 48, 50 | 25 |
| 3 | 9, 15, 21, 27, 33, 39, 45 | 18 |
| 5 | 25, 35 | 16 |
| 7 | 49 | 15 |

The survivors are 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43 and 47.

There are some instructive gaps between the numbers newly crossed by five. The loop for five visits 25, 30, 35, 40, 45 and 50. Thirty, forty and fifty were crossed by two. Forty-five was crossed by three. Only 25 and 35 change the array. The computer still performs the other visits. Remember this when calculating the runtime.

### The precise rule

Let the inclusive upper bound be $N$, with $N$ at least one. Make an array with $N+1$ positions. Use one to indicate a candidate and zero to indicate that a number cannot be prime.

1. Initially set every position to one.
2. Set positions zero and one to zero.
3. Visit integers $p$ from two while $p^2 \le N$.
4. If position $p$ is still one, visit each multiple from $p^2$ through $N$, adding $p$ each time. Set each visited position to zero.
5. The values left as one are exactly the primes through $N$.

Here is pseudocode for the marking phase. The symbols in a for loop are inclusive in this pseudocode.

1. Set `alive[0..N]` to 1, then set `alive[0]` and `alive[1]` to 0.
2. For `p = 2, 3, ...` while `p * p <= N`:
3. If `alive[p]` is 1, set `alive[m] = 0` for `m = p * p, p * p + p, ...` up to `N`.

If you also need a list of primes, scan the table after the marking phase. Append a number whenever its position is one. If you only need membership questions, retain the table itself. These are two different forms of the same information. A list is good for iterating over the primes. An indexed table is good for checking a particular number.

### Why starting at the square works

> [!why] Two facts do the heavy lifting
> Every crossed number is composite because it is a product of two integers greater than one. Every composite has a smallest prime factor at most its square root. The loop reaches that factor and crosses the number.

The first fact means we never accidentally remove a prime. A visited multiple has the form $p \cdot k$ where $k$ is at least $p$, which is at least two. Neither factor is one. This argument also covers repeat visits to the same number.

For the second fact, consider any composite $x$. It can be written as a product $a \cdot b$, where both factors exceed one. Put the smaller factor first. Then $a^2 \le a b = x$. If $a$ is itself composite, one of its prime divisors is no larger than $a$. So a prime divisor of $x$ exists at or below $\sqrt{x}$.

Let $p$ be the smallest prime divisor of $x$. Because $p$ is prime, the algorithm cannot have crossed it. The outer loop reaches $p$, since $p^2 \le x \le N$. The quotient $x/p$ must be at least $p$. If it were smaller, it would contain a prime factor smaller than $p$. That factor would also divide $x$, contradicting our choice of $p$. So $x$ is one of the multiples in the marking loop starting at $p^2$.

This proves that all composites are removed, including squares of primes. At the end, one survives precisely when it represents a prime.

Why skip the earlier multiples of $p$? Take a number $p k$ with $2 \le k < p$. The integer $k$ has a prime divisor smaller than $p$. The earlier round for that divisor already eliminated $pk$. Starting at twice $p$ would work too, but it repeats work we have already done.

Return to the board up to fifty. The round for seven starts at forty-nine. All earlier composite multiples of seven have a smaller prime factor. Forty-nine is exactly the boundary case where the factors are equal, so the square must be included.

### What the preprocessing costs

One pass sets up $N+1$ positions. Each prime $p$ then visits no more than $N/p$ positions. Adding these quantities for the primes through $\sqrt N$ bounds the marking work.

A tempting estimate is $N$ times the harmonic series over every positive integer. That gives a correct upper bound of $O(N\log N)$. Our loop skips composite factors, so the bound can be sharpened.

The sum of the reciprocals of primes up to $N$ grows like $\log\log N$ plus a constant. This is a fact about the distribution of primes. We use it here as an established result, without needing its deeper proof. Multiplying by $N$ gives the familiar sieve time bound $O(N\log\log N)$ for growing $N$.

The extra logarithm grows slowly. That is one reason a sieve is useful at upper bounds where repeated trial division struggles. Big-O describes growth, and measurements depend on the machine and representation. A packed bit array and a byte array can perform differently even though they have the same marking bound.

Membership queries take constant time after preprocessing. Scanning all indices to make a list adds $O(N)$ time. A prefix count table adds another $O(N)$ pass and allows constant-time interval counts.

#### Memory is part of the decision

For the typed arrays used in this topic, a char occupies one byte and an int occupies four bytes on the contest compiler. At $N=10^7$, a byte per candidate requires roughly ten million bytes. An int per candidate would require about forty million bytes. Neither estimate includes allocator overhead.

A packed representation using `vector<bool>` occupies roughly one bit per position, or about 1.25 million bytes for ten million candidates. It has special proxy element semantics, so you cannot treat its elements as ordinary bool references. This is a useful trade when the memory limit is tight.

There is another easy saving. Every even number greater than two is composite. Keep the answer for two separately and store odd candidates only. Combining the odd-only layout and packed bits reduces the candidate storage to about one sixteenth of the byte-per-number layout.

> [!pause] Choose the structure from the requested answer
> A membership table, a list of primes and a prefix count table have different memory requirements. If the task asks for a yes or no answer, you can omit the prefix count array.

### Example problem E1 — Tickets in a range

The organiser gives you $Q$ queries, where $1 \le Q \le 100000$ and $1 \le l \le r \le 1000000$. Count the prime numbers in every closed interval $[l,r]$. Print one answer per line.

Try this input before looking at the output: five queries, `1 10`, `11 19`, `20 28`, `1 1` and `29 29`.

The prime tickets in the first interval are 2, 3, 5 and 7. The second interval contains 11, 13, 17 and 19. The third contains only 23. The fourth contains one, which is outside the definition of a prime. The final interval contains a single prime.

The five answers, one per line, are 4, 4, 1, 0 and 1.

#### From membership to counting

The sieve turns each number into a one or a zero. Counting primes in a range becomes the familiar problem of summing a range of array entries. Recall the prefix sums in [[DS-02]]. Build countUpTo[x] as the number of primes from one through x, including x if it is prime.

If you want the interval from eleven through nineteen, count all primes through nineteen and remove the count through ten. The latter count includes every number before the left endpoint. Subtracting the prefix at eleven would incorrectly remove eleven itself.

After reading all the queries, find the largest right endpoint. Only build the sieve through that endpoint. There is no benefit in marking numbers the input never asks about.

#### Teaching code

{{code: NT-02/primecount.teach.cpp region=solve}}

The vector called sieve is the candidate board. The two assignments for zero and one handle the definitions at the beginning. The loops use long long for the products and the walking index. That protects the square comparison in this problem even when the upper bound is stored in an int.

The second vector is the prefix count table. Its first element is zero. Each following entry adds either one or zero to the preceding total. The function returns that table, and the caller subtracts the two relevant entries. In particular, a query whose left endpoint is one reads index zero, which exists.

Time for the complete solution is $O(N\log\log N+Q)$, where $N$ is the largest requested endpoint. Space is $O(N+Q)$ including the stored queries. For one million candidates, the sieve and prefix table together need about five million bytes of element storage during the function. The pair of endpoints for each query needs its own space too.

#### Contest code with odd candidates

{{code: NT-02/primecount.contest.cpp region=snippet}}

This form stores candidate flags in packed bits. Index i stands for odd number $2i+1$. For example, index four means nine. To move between successive odd multiples of an odd prime, add twice that prime. A step by the prime itself would alternate between odd and even numbers.

The prefix table also counts odd primes only. Two is handled by adding one for any upper endpoint at least two. Before performing the lookup, the lambda handles all smaller endpoints. Position zero stands for one, so the prefix construction requires i to be at least one for an odd candidate to count.

There is an extra allocated position in this implementation. Its value never enters the answer because the query uses the index of the largest odd number at most x. This keeps the prefix indexing straightforward at the inclusive boundary.

Here the prefix entries still take much more space than the packed flags. Optimising only the candidate bits cannot reduce the entire solution to a bit per number. If the task needs to print a list or answer primality queries, you can use a smaller representation.

### Where the picture breaks

On paper you might only cross a number when it is still unmarked. In code the loop still has to visit multiples that were handled before. A second pencil mark is redundant, but the array assignment costs work anyway.

A paper board is also limited by the number of squares you can draw. Programming arrays have a similar restriction, except that the memory limit is measured in bytes. For large upper bounds, choosing a different algorithm or representation can matter more than writing a shorter loop.

### Variants and when to use them

#### Odd-only membership

{{code: NT-02/snippets.cpp region=sieve-bits}}

The OddSieve class separates membership from interval counting. The constructor marks odd composites. Its query method assumes that the integer queried is at most n. It answers zero, one and the even numbers without looking at the bit array. In particular, two returns true even when represented outside the odds.

For odd numbers, integer division by two maps consecutive odd numbers to consecutive indices. The numbers five and seven map to two and three respectively. Check that mapping before mixing this code with a conventional sieve where index x means x itself.

#### When the range starts far from zero

Suppose you need primes in a short interval near a trillion. An array from zero to the upper endpoint would be enormous. Instead, sieve the small primes through the square root of the upper endpoint. Use them to cross out their multiples inside the requested interval.

{{code: NT-02/snippets.cpp region=segmented}}

This implementation is intended for nonnegative bounds lo and hi with lo at most hi, a manageable interval width, and hi at most $10^{12}$. For these limits, the square-root loop and the ceiling calculation fit in long long. The square-root table requires about a million candidate bytes at the largest permitted bound. The interval uses one byte for each requested number, with additional space for the returned primes.

The first multiple in the interval is the ceiling of lo divided by p, times p. Taking the maximum with p squared prevents us from crossing the prime itself if it lies inside the interval. Marking uses index m minus lo because the array begins at lo. At the final scan, the lower bound of two excludes zero and one.

The same correctness argument applies. Every composite inside the interval has a prime factor at most the square root of hi. Every crossed number is a product with at least two factors greater than one.

### Common mistakes and small counterexamples

> [!watch] Leaving one marked as prime
> With N equal to one, the correct count is zero. The initial fill must be followed by explicitly clearing positions zero and one. Zero is also outside the definition.

> [!watch] Starting the loop at p
> For N equal to two, crossing the multiples from two would eliminate the prime two itself. Start at the square or twice the prime.

> [!watch] Stopping with a strict square comparison
> With N equal to four and p equal to two, a condition p*p < N fails to run the needed round. Four incorrectly survives. Include equality.

> [!watch] Allocating only N elements
> The last valid index of a vector containing N elements is N minus one. A write to position N is out of bounds. Allocate an extra position when N is inclusive.

> [!watch] Mixing the conventions for the flag
> Some book implementations use zero to mean an unmarked candidate. The teaching code here uses one. With N equal to two, interpreting its surviving one as composite would give zero primes.

> [!watch] Doing the square in the wrong type
> A multiplication is evaluated using its operands' types before assignment. With two int operands, the product of 50,000 and 50,000 exceeds a signed 32-bit int. Use a long long loop variable or widen an operand before multiplying.

> [!watch] Forgetting to handle two in an odd layout
> With a query from two through two, there are no odd primes. The answer must still be one because two is prime. Keep its special case consistent in membership and prefix functions.

### Check yourself

**Why start at the square?** When the sieve reaches 7, crossing off from 49 looks dangerous. Who took care of 14, 21, 28, 35 and 42?

<details class="answer">
<summary>Show the reasoning</summary>

The earlier primes 2, 3 and 5 already reached them. Every multiple 7k with 2 ≤ k < 7 has a prime factor of k smaller than 7. At 49 the smaller factor disappears. That also explains why using the strict loop condition `p * p < n` misses a composite when the inclusive limit n is 49.

</details>

**1. What is the first integer crossed when processing the prime five?**

<details class="answer">
<summary>Think about the square</summary>

Twenty-five. The earlier multiples ten, fifteen and twenty are already covered by smaller primes. Five itself must survive.

</details>

**2. What happens when the outer loop reaches four?**

<details class="answer">
<summary>Check the candidate flag</summary>

If the loop reaches four, it skips the marking pass. Two marked four as composite earlier.

</details>

**3. Why can a sieve stop after the square root of the upper bound?**

<details class="answer">
<summary>Consider the smaller factor</summary>

Every composite has some prime divisor at most its own square root. That square root is at most the square root of the bound. All composites have been marked once those primes have been visited.

</details>

**4. Do the primality flags alone give a range count in constant time?**

<details class="answer">
<summary>Recall the range sum</summary>

No. You would normally have to inspect each position in the interval. A prefix sum of the flags makes a range count a single subtraction.

</details>

**5. How would you store the odd number seventeen in an odd-only array?**

<details class="answer">
<summary>Find its slot</summary>

Seventeen equals twice eight plus one, so it occupies position eight. Reconstruct the number using twice the index plus one.

</details>

**6. Would a full sieve be convenient for one primality test near a trillion?**

<details class="answer">
<summary>Consider both the question and the bound</summary>

A full table would be far too large for ordinary contest memory limits. Trial division through the square root could answer one such question. For many questions in a short interval, consider the segmented sieve.

</details>

### Further reading

The prime-factor and sieve explanations in [[book:GCP:167|Guide to Competitive Programming, PDF pages 167–170]] provide the number-theoretic foundation. [[book:CP4-2:18|Competitive Programming 4, book 2, PDF pages 18–25]] discusses prime generation, practical representations and related factorisation methods. [[book:CPH:207|Competitive Programmer's Handbook, PDF pages 207–211]] connects sieving with prime-factor tables. Continue to the next section for the smallest-prime-factor variant, which records more information than a boolean flag.

