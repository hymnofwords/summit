## The 60-second version

Suppose a judge asks for the last digit of a huge count. You can keep just the last digit after each addition or multiplication. **The same rule works with any positive modulus.** Subtraction works too, after normalising negative remainders. For division, first check whether the divisor has an inverse. Modulo a prime p, every divisor that is nonzero modulo p has one.

- A judge asks for "the answer modulo `10⁹ + 7`" because the true count may have millions of digits. The remainder is a faithful summary that fits in a `long long` ([[NT-03.01]]).
- `10⁹ + 7` and `998244353` are primes below `2³⁰`. A sum of two residues fits in `int`; a product fits in `long long`; every non-zero residue has an inverse ([[NT-03.01]]).
- Add: `s = a + b; if (s >= m) s -= m;`. No `%` is needed for residues already in range ([[NT-03.02]]).
- Subtract: `d = a - b; if (d < 0) d += m;`. C++ keeps the sign in `%`, so a negative remainder must be repaired ([[NT-03.02]], [[NT-03.03]]).
- Multiply: `a * b % m`, reducing after every product. Widen before multiplying: one factor must be `long long` ([[NT-03.03]]).
- For a modulus above about `3 · 10⁹` use `(unsigned __int128)a * b % m`, or multiply by doubling ([[NT-03.03]]).
- Fast power squares the base once per bit of the exponent and multiplies it in on set bits: about 84 multiplications for an exponent of `10¹⁸` ([[NT-03.04]]).
- Geometric sums need no division: `S(2k) = S(k)(1 + x^k)` and `S(k+1) = S(k) + x^k` ([[NT-03.04]]).
- For a prime `p` the inverse of `a` is `a^(p-2)` (Fermat), and all inverses `1..n` come from `inv[i] = -(p / i) · inv[p mod i]` ([[NT-03.05]]).
- Division is multiplication by the inverse. For many divisors use batch inversion: one power, then a backward sweep ([[NT-03.06]]).
- A `Mint` struct keeps `0 <= v < MOD` in every operator, so formulas read like the maths ([[NT-03.07]]).

## Use this when

**The statement says "print the answer modulo ..."**, or the counts grow far beyond `10¹⁸`. Reduce after every `+` and `*` ([[NT-03.01]]).

**A position wraps round**, such as a dial, a circular array or a clock, or the problem asks for sums of prefix remainders ([[NT-03.02]]).

**A product of two residues is close to the limit of the type**, or the modulus is a trillion or more ([[NT-03.03]]).

**An exponent is huge**, or a count is a product of the same number of choices many times ([[NT-03.04]]).

**A formula has a division** and the modulus is a prime: a probability, an average, `n(n+1)/2` for huge `n` ([[NT-03.05]], [[NT-03.06]]).

**The same few operations are written a hundred times**, and you want fewer chances of forgetting a `%` ([[NT-03.07]]).

**Not this article:**
- Modulus that is not prime and needs a true inverse: extended Euclid in [[NT-04]].
- Euler's phi, the Chinese remainder theorem and multiplicative functions: [[NT-04]].
- Counting formulas built on factorial tables: [[CMB-01]].
- Divisors, sieves and gcd: [[NT-02]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Is the true answer printed, or its remainder?** Print `x mod m` in `0..m-1`, never a negative number ([[NT-03.01]]).
2. **Is every input number reduced the moment it is read?** A raw `10¹⁸` times anything overflows ([[NT-03.02]]).
3. **Did subtraction go negative?** For two residues in `[0, m)`, adding `m` once to a negative difference restores the range ([[NT-03.03]]).
4. **Is each product widened before it is multiplied?** `a * b * c % m` is a bug; `a * b % m * c % m` is not ([[NT-03.03]]).
5. **What happens at exponent zero?** Initialise the result to `1 % m` for positive m. Choose a type wide enough to read the exponent ([[NT-03.04]]).
6. **Is the modulus a prime, and is no denominator a multiple of it?** If not, Fermat does not apply ([[NT-03.05]]).
7. **Is the divisor invertible?** Its gcd with the modulus must be 1 to divide by multiplying by its inverse. Ordinary integer division of residues can lose information ([[NT-03.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Any integer into `0..m-1` | `(x % m + m) % m` |
| Add two residues | `s = a + b; if (s >= m) s -= m;` |
| Subtract two residues | `d = a - b; if (d < 0) d += m;` |
| Multiply, modulus about `10⁹` | `a * b % m` with `long long` |
| Multiply, modulus up to `10¹⁸` | `(unsigned long long)((unsigned __int128)a * b % m)` |
| Power `x^e mod m` | `r = 1 % m; for (; e; e >>= 1, x = x * x % m) if (e & 1) r = r * x % m;` |
| Inverse modulo a prime | `power(a, p - 2)` |
| All inverses up to `n` | `inv[i] = (p - (p / i) * inv[p % i] % p) % p` |
| Divide `a / b` | `a * inverse(b) % p` |
| Inverse of 2 and of 6 (`10⁹ + 7`) | `500000004` and `166666668` |
| Polynomial value | Horner: `v = (v * x + c[i]) % m` from the top coefficient |
| Geometric sum, any modulus | double: `sum = sum * (1 + power)`, `power *= power`; add a term on set bits |

**Numbers to remember.** The largest product of two residues modulo `10⁹ + 7` is about `1.0 · 10¹⁸`, below `9.2 · 10¹⁸`. The largest sum is 2,000,000,012, below the signed 32-bit limit of 2,147,483,647. An exponent of `10¹⁸` takes 84 multiplications, against `10¹⁸` for the plain loop. One Fermat inverse takes about 45 multiplications; the linear table takes 2 per number, so inverses of `1..10⁶` cost 2 million steps against 45 million. The number `1,000,000!` has 5,565,709 digits.

**The three most common bugs.** A negative remainder left unrepaired. A product multiplied in `int`, or three factors before the first `%`. An inverse of a denominator that is 0 modulo the prime, or of a number modulo a composite.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise subtraction and multiplication of reduced numbers (01), reading and combining residues in prefix form (02), fast power with an inverse (03) and the geometric sum for a modulus that is not prime (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/NT-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Spread of the stalls

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` integers `a_i` (`-10^18 ≤ a_i ≤ 10^18`), the positions of stalls along a road. The **spread** of the market is the sum of `(a_i - a_j)²` over all pairs `i < j`. Print the spread modulo `1 000 000 007`, as a number from `0` to `1 000 000 006`.

**Sample input**

```input
3
1 2 4
```

**Sample output**

```output
14
```

<details class="spoiler">
<summary>Hint for 01</summary>

Expand the square: `Σ (a_i - a_j)²` over pairs equals `n · Σ a_i² - (Σ a_i)²`. Check it on the sample: `3 · 21 - 49 = 14`. Reduce each `a_i` into `0..MOD-1` the moment you read it (negative numbers need the extra `+ MOD`), keep the two sums reduced, and subtract with a final `+ MOD` so that the result is never negative. Every product must be taken between residues.

</details>



#### 02 · Substring fingerprints

Read `n`, `q` and a base `B`, then a string `s` of `n` lowercase letters, then `q` queries `l r`. Give each letter a value: `a` is 1, `b` is 2, up to `z` is 26. The **fingerprint** of `s[l..r]` is `v_l · B^(r-l) + v_{l+1} · B^(r-l-1) + ... + v_r`, modulo `1 000 000 007`. Print the fingerprint of each query. Limits: `1 ≤ n, q ≤ 2·10^5`, `2 ≤ B < 1 000 000 007`.

**Sample input**

```input
5 3 131
abcab
1 5
2 3
4 5
```

**Sample output**

```output
299047719
265
133
```

<details class="spoiler">
<summary>Hint for 02</summary>

Build the prefix fingerprints `H[0] = 0` and `H[i] = H[i-1] · B + v_i`, and the powers `P[i] = B^i`, all modulo `MOD`. The fingerprint of `s[l..r]` is `H[r]` minus `H[l-1] · B^(r-l+1)`: the prefix `H[l-1]` has been shifted left by `r - l + 1` places inside `H[r]`, so remove it. The subtraction can go negative, so add `MOD` before the last `%`. Check on the sample: `H` of `abcab` with `B = 131` and the query `2 3` gives `2 · 131 + 3 = 265`.

</details>



#### 03 · Best of many dice

Read `m` and `k` (`1 ≤ m ≤ 10^6`, `1 ≤ k ≤ 10^18`). A fair die has `m` faces numbered `1` to `m`. You roll it `k` times and keep the **highest** number shown. Print the expected value of that highest number as a fraction reduced modulo `1 000 000 007`: if the expected value is `a/b` in lowest terms, print `a · b⁻¹ mod p`.

**Sample input**

```input
2 2
```

**Sample output**

```output
750000007
```

<details class="spoiler">
<summary>Hint for 03</summary>

The probability that the highest number is at most `v` is `(v/m)^k`. Then the expected highest number is `Σ_{v=1}^{m} P(max ≥ v) = m - Σ_{v=1}^{m-1} (v/m)^k`. Compute `1/m` once as `m^(p-2)`, then for each `v` find `(v · (1/m))^k` by fast power, with `k` read as an unsigned 64-bit integer. The final `m - sum` can be negative as a residue, so repair it. For `m = 2`, `k = 2` the expected value is `7/4`, which is `750000007`.

</details>



#### 04 · Flip-flop savings

Read `q` and then `q` queries `x n m`. A saver puts `1` coin into a jar on day 1, takes out `x` coins on day 2, puts in `x²` on day 3, takes out `x³` on day 4, and so on, alternating, for `n` days. The jar must always be reported modulo `m`. Print `1 - x + x² - ... ± x^(n-1)` modulo `m`, as a number from `0` to `m - 1`. The modulus `m` is **not** necessarily prime. Limits: `1 ≤ q ≤ 10^5`, `0 ≤ x ≤ 10^18`, `1 ≤ n ≤ 10^18`, `1 ≤ m ≤ 10^9`.

**Sample input**

```input
3
2 5 1000
3 4 1000000000
1 10 7
```

**Sample output**

```output
11
999999980
0
```

<details class="spoiler">
<summary>Hint for 04</summary>

The terms form a geometric series with ratio `r = -x`. Reduce the ratio: `r = (m - x mod m) mod m`. A formula with a division by `r - 1 = -(x + 1)` is unsafe because `m` need not be prime, so use the doubling rule instead. Keep two numbers for the current length `k`, `sum = 1 + r + ... + r^(k-1)` and `power = r^k`. For each bit of `n` from the top: `sum = sum · (1 + power)`, `power = power²`, and if the bit is 1 then `sum = sum + power` and `power = power · r`. Start from `sum = 0` and `power = 1 mod m`. Every product is below `10¹⁸`.

</details>


