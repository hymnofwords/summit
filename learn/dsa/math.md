# Math & Number Theory
icon: math
tier: 2
order: 2
needs:
line: Digits, divisors, powers and primes: the small toolbox behind number problems.
---
In these problems the input is often a single number, not a list. That changes what "large" means. A loop up to $n$ is hopeless when $n$ is a billion and you need it often. So you look for a fact about the number that makes the loop unnecessary: how its digits are built, what divides it, or which primes it contains.

| | C++ | Python | Java |
| --- | --- | --- | --- |
| Greatest common divisor | `std::gcd` | `math.gcd` | `BigInteger.gcd` |
| $a^b \bmod m$ | write it yourself | `pow(a, b, m)` | `BigInteger.modPow` |
| All primes up to $n$ | write it yourself | write it yourself | write it yourself |

Each of these is only a few lines long. The real danger is overflow on the way. The final answer may fit into 32 bits, but the product of two numbers near a billion does not. That is why powers are reduced after every multiplication, and why the least common multiple is written as `a / gcd(a, b) * b`, with the division first.

| Task | Simple way | Better tool |
| --- | --- | --- |
| Greatest common divisor | try every divisor, $O(\min(a,b))$ | Euclid, $O(\log \min(a,b))$ |
| $a^b \bmod m$ | $b$ multiplications | repeated squaring, $O(\log b)$ |
| All primes up to $n$ | test each number, $O(n\sqrt{n})$ | sieve, $O(n \log \log n)$ |

Look here when a task is about divisibility, digits, remainders or how often a factor appears. The answer then comes from how numbers are built, not from searching.

You start with carrying and with digits. Then come evenly spaced numbers, Euclid's algorithm and fast powers. The sieve and the prime factors of a factorial close the ladder.

=== increment-digit-array | bronze
A whole number is given as the list of its digits, the leading digit first, without leading zeros. Add 1 and return the digits of the result.
@sig vector<int> plusOne(vector<int>& digits)
@ex digits = [2,0,8] => [2,0,9]
@ex digits = [5,9,9] => [6,0,0] :: Both 9s become 0 and the 5 takes the carry.
@ex digits = [9,9] => [1,0,0]
@lim
- 1 to 100 digits
@lesson
## Idea

Do it as on paper, from the right. A digit below 9 grows by one and you are done. A 9 turns into 0 and passes the 1 on to its left neighbour. Only if all digits were 9 does the number become longer.

```cpp
vector<int> plusOne(vector<int>& digits) {
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        if (digits[i] < 9) { digits[i]++; return digits; }
        digits[i] = 0;
    }
    digits.insert(digits.begin(), 1);              // all digits were 9
    return digits;
}
```

At worst this touches every digit, $O(n)$. Usually it stops after one.

## Why the number comes as a list

A number with 100 digits fits into no ordinary integer type, so the list is the number. Turning it into an `int`, adding 1 and splitting it again works only for short inputs. Adding, subtracting and multiplying big numbers all work with digits and carries like this.

## Try next

Subtract 1 instead. A 0 becomes a 9 and borrows from the left. What must happen when the leading digit becomes 0?

=== palindrome-number | bronze
You get an integer `x`. Return `true` if its digits read the same forwards and backwards. A minus sign counts, so no negative number qualifies. Try to do it without turning the number into a string.
@sig bool readsSameBothWays(int x)
@ex x = 7337 => true
@ex x = -44 => false :: Backwards the minus would stand at the end.
@ex x = 120 => false :: Backwards it is 021.
@lim
- `x` fits in a signed 32-bit integer
@lesson
## Idea

`x % 10` is the last digit and `x / 10` removes it. So you can move digits from the end of `x` to a second number, which builds the reverse. Stop in the middle: then `x` holds the front half and the other number holds the back half, reversed.

```cpp
bool readsSameBothWays(int x) {
    if (x < 0 || (x % 10 == 0 && x != 0)) return false;
    int back = 0;
    while (x > back) {
        back = back * 10 + x % 10;
        x /= 10;
    }
    return x == back || x == back / 10;            // the middle digit does not matter
}
```

It takes about five rounds for the largest numbers.

## Why only half

The reverse of a large number may not fit into 32 bits: 1999999999 backwards is more than nine billion. Half of the digits always fit.

With an odd number of digits, the middle digit ends up in `back`. `back / 10` removes it.

## The first line

- Negative numbers can never qualify.
- A number that ends in 0 would have to start with 0. Only 0 itself does. If you leave this test out, 10 is accepted by mistake: the halves become 0 and 1, and 1 / 10 is 0.

## Try next

Is the number a palindrome in base 2? Which numbers in the code have to change?

=== missing-arithmetic-term | bronze
In an evenly spaced sequence, each number differs from the one before by the same step. The step can be negative or 0. From such a sequence of integers exactly one number was removed, but neither the first nor the last. You get the rest in its original order as `arr`. Return the removed number.
@sig int lostNumber(vector<int>& arr)
@ex arr = [2,5,11,14] => 8 :: The step is 3.
@ex arr = [20,10,5] => 15 :: The step is -5.
@ex arr = [4,4,4] => 4 :: The step is 0, so every number is 4.
@lim
- `arr` has 3 to 100,000 values between -1,000,000,000 and 1,000,000,000
@lesson
## Idea

You can find the step without finding the gap. The first and the last number are still there. The full sequence had one number more than `arr`, so there were exactly `n` steps between its ends, where `n` is the length of `arr`:

$$\text{step} = \frac{\text{last} - \text{first}}{n}$$

Then look for the place where the next number is not one step further.

```cpp
int lostNumber(vector<int>& arr) {
    int n = arr.size();
    int step = ((long long)arr[n - 1] - arr[0]) / n;
    for (int i = 0; i + 1 < n; i++)
        if (arr[i + 1] != arr[i] + step) return arr[i] + step;
    return arr[0];                                 // step 0: all numbers are equal
}
```

Time $O(n)$.

## Mistakes to avoid

- Do not take the first difference as the step. The gap may be right there.
- With step 0 the loop finds nothing, and any number is the answer.
- The difference of the ends can be two billion. Subtract in `long long`.

## It also works in $O(\log n)$

Before the gap, the number at position `i` is `first + i * step`. Behind it, it is not. That is a question whose answer changes only once, so binary search finds the gap.

## Try next

What if the first or the last number may be missing as well? Can the answer still be unique?

=== minimum-cuts-for-equal-shares | bronze
You have `n` equal bars of length 1 and want to share them fairly among `m` people. Everyone gets the same total length, possibly in several pieces and from different bars. One cut divides one piece into two at any place. Return the smallest number of cuts.
@sig int fewestCuts(int n, int m)
@ex n = 3, m = 6 => 3 :: Cut each bar in half.
@ex n = 4, m = 6 => 4 :: Everyone gets 2/3 of a bar.
@ex n = 6, m = 3 => 0 :: Two whole bars each.
@lim
- `n` and `m` are between 1 and 1,000
@lesson
## Idea

Lay all bars in one line of length `n`. Between two bars there is already a joint, at 1, 2, 3 and so on. Divide the line into `m` equal parts. That needs `m - 1` borders. A border that falls on a joint costs nothing, every other one costs a cut.

How many parts end exactly on a joint, counting the end of the line? The answer is $\gcd(n, m)$, the greatest common divisor. So the result is $(m - 1) - (\gcd - 1)$:

$$\text{cuts} = m - \gcd(n, m)$$

```cpp
int fewestCuts(int n, int m) {
    int a = n, b = m;
    while (b) { int rest = a % b; a = b; b = rest; }   // Euclid: a becomes the gcd
    return m - a;
}
```

## Why the gcd?

The border number `k` lies at `k * n / m`. This is a whole number exactly when `k` is a multiple of `m / gcd(n, m)`. Among the numbers 1 to `m` there are `gcd(n, m)` such multiples.

Whenever two regular patterns run next to each other and you ask how often they meet, a gcd is close.

## Why Euclid's algorithm works

Whatever divides both `a` and `b` also divides the remainder of `a / b`, and the other way round. So the pair `(a, b)` and the pair `(b, a % b)` have the same greatest common divisor. The numbers get small very quickly: after two steps the larger one has at least halved, so it takes $O(\log \min(n, m))$ steps.

## Try next

The bars now have different lengths. Which part of the argument is still fine, and which one is not?

=== modular-exponentiation | bronze | core
You get a list `queries` of pairs `[a, b]`. For each pair compute $a^b$ and return its remainder when divided by 1,000,000,007. Here $0^0$ counts as 1.
@sig vector<int> bigPowers(vector<vector<int>>& queries)
@ex queries = [[2,10],[7,0],[10,9]] => [1024,1,1000000000]
@ex queries = [[2,30],[0,0]] => [73741817,1] :: 2^30 is 1,073,741,824. Subtract the modulus once.
@lim
- 1 to 200,000 queries
- `a` and `b` are between 0 and 1,000,000,000
@lesson
## Idea

A billion multiplications per query is out of reach. But squaring makes large steps: from $a$ you get $a^2$, $a^4$, $a^8$ and so on, doubling the exponent each time. Every exponent is a sum of such powers of two, and its binary digits tell you which ones. For example $a^{13} = a^8 \cdot a^4 \cdot a^1$, because 13 is 1101 in binary.

```cpp
vector<int> bigPowers(vector<vector<int>>& queries) {
    const long long MOD = 1'000'000'007;
    vector<int> answers;
    for (auto& q : queries) {
        long long base = q[0] % MOD, result = 1;
        for (int b = q[1]; b > 0; b >>= 1) {
            if (b & 1) result = result * base % MOD;
            base = base * base % MOD;
        }
        answers.push_back(result);
    }
    return answers;
}
```

At most 30 rounds per query, $O(\log b)$.

## Why you may reduce at every step

For adding and multiplying it makes no difference whether you take the remainder at the end or in between. So take it always, and the numbers stay small. Two numbers below $10^9 + 7$ have a product that fits into 64 bits, but not into 32.

After subtracting, the result can be negative, so add the modulus back. Division does **not** work like this. You need the modular inverse there, which for a prime modulus $p$ is $a^{p-2}$, another power.

## Good to know

- $10^9 + 7$ is popular because it is prime and small enough for 64-bit products.
- `result` starts with 1, so $b = 0$ gives 1 even for $a = 0$.

## Try next

The same loop also raises matrices to a power. What replaces the 1 at the start?

=== count-distinct-primes-in-ranges | silver
You get a list `ranges`. Each range `[l, r]` covers all whole numbers from `l` to `r`. Return how many prime numbers are covered by at least one range. A prime that lies in several ranges counts once.
@sig int coveredPrimes(vector<vector<int>>& ranges)
@ex ranges = [[4,12],[10,13]] => 4 :: 5, 7, 11 and 13.
@ex ranges = [[1,3],[2,2]] => 2 :: 2 and 3.
@ex ranges = [[8,10]] => 0
@lim
- 1 to 10,000 ranges with 1 ≤ `l` ≤ `r` ≤ 1,000,000
@lesson
## Idea

Two questions have to be answered for each number up to a million: is it prime, and is it covered? Prepare both, then count the numbers where both are true.

```cpp
int coveredPrimes(vector<vector<int>>& ranges) {
    const int N = 1'000'000;
    vector<char> composite(N + 1, 0);
    for (int p = 2; p * p <= N; p++)
        if (!composite[p])
            for (int x = p * p; x <= N; x += p) composite[x] = 1;
    vector<int> diff(N + 2, 0);
    for (auto& r : ranges) { diff[r[0]]++; diff[r[1] + 1]--; }
    int covered = 0, count = 0;
    for (int x = 1; x <= N; x++) {
        covered += diff[x];
        if (x >= 2 && covered > 0 && !composite[x]) count++;
    }
    return count;
}
```

## The sieve of Eratosthenes

Do not test numbers one by one. Take each prime and cross out its multiples. What is never crossed out is prime. You can start at $p \cdot p$, because smaller multiples have a smaller prime factor and are already gone. For the same reason you can stop at $\sqrt{N}$. The total work is $O(N \log \log N)$, almost linear.

## Covered or not

This is the difference array from [[range-cyclic-letter-shifts]]: `+1` where a range begins, `-1` behind its end. A number is covered when the running total is above 0. Overlaps need no extra care, because you only ask whether the total is positive.

## Mistakes to avoid

- 1 is not a prime, and the sieve never crosses it out. Handle it yourself.
- With larger limits `p * p` can overflow an `int`.

## Try next

Store the smallest prime factor of each number instead of yes or no. What else can you now do quickly?

=== factorial-trailing-zeros | silver
The factorial `n!` is the product 1 · 2 · 3 · … · `n`. Return how many zeros stand at the end of `n!`.
@sig int zerosOfFactorial(int n)
@ex n = 10 => 2 :: 10! = 3628800.
@ex n = 4 => 0 :: 4! = 24.
@ex n = 25 => 6 :: 25 contains the factor 5 twice.
@lim
- `n` is between 1 and 1,000,000,000
@lesson
## Idea

You cannot compute the factorial: it can have billions of digits. Look at its factors instead. Each zero at the end comes from a factor 10, which is 2 times 5. Factors of 2 are plentiful, since every second number has one. So the number of zeros is the number of factors 5.

Every fifth number has one. Every 25th number has a second one, every 125th a third one, and so on:

$$\left\lfloor \frac{n}{5} \right\rfloor + \left\lfloor \frac{n}{25} \right\rfloor + \left\lfloor \frac{n}{125} \right\rfloor + \dots$$

```cpp
int zerosOfFactorial(int n) {
    int zeros = 0;
    while (n) { n /= 5; zeros += n; }
    return zeros;
}
```

That takes 13 rounds at most, $O(\log n)$. Dividing `n` again and again gives the same terms as dividing by larger and larger powers of 5, and nothing can overflow.

## Mistakes to avoid

Do not stop at `n / 5`. 25 brings two factors of 5, and 125 brings three.

This way of counting is called Legendre's formula. It works for every prime, not only for 5.

## Looking back at this topic

| Problem | Tool |
| --- | --- |
| [[increment-digit-array]] | digits and carries |
| [[palindrome-number]] | taking a number apart with `% 10` |
| [[missing-arithmetic-term]] | what the ends of a sequence tell |
| [[minimum-cuts-for-equal-shares]] | gcd and Euclid |
| [[modular-exponentiation]] | repeated squaring |
| [[count-distinct-primes-in-ranges]] | sieve |
| this one | prime factors of a factorial |

## Try next

Which numbers of zeros never occur? Look at what happens between 24! and 25!.
