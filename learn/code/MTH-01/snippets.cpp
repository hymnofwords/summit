// MTH-01 compiled & assert-tested snippets for all 8 sections.
#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

// [region is-divisor]
bool isDivisor(long long d, long long n) {
    if (d == 0) return n == 0;   // 0 | n only when n is 0
    return n % d == 0;
}
// [endregion]

// [region divisible-by-three-ways]
bool byRemainder(long long n, long long d) { return n % d == 0; }
bool byDivision(long long n, long long d) { return n / d * d == n; }
bool byLoop(long long n, long long d) {
    for (long long k = 0; k * d <= n; ++k)
        if (k * d == n) return true;
    return false;
}
// [endregion]

// [region digit-rules]
bool divisibleBy3(const string& digits) {      // digits of a non-negative number, no sign
    int sum = 0;
    for (char ch : digits) sum += ch - '0';
    return sum % 3 == 0;
}
bool divisibleBy9(const string& digits) {
    int sum = 0;
    for (char ch : digits) sum += ch - '0';
    return sum % 9 == 0;
}
bool divisibleBy4(const string& digits) {      // only the last two digits matter
    size_t n = digits.size();
    int last2 = (n >= 2 ? (digits[n - 2] - '0') * 10 : 0) + (digits[n - 1] - '0');
    return last2 % 4 == 0;
}
// [endregion]

// [region count-multiples]
long long countMultiples(long long n, long long d) {
    return n / d;   // multiples of d among 1..n, for n >= 0 and d >= 1
}
long long countMultiplesInRange(long long lo, long long hi, long long d) {
    return hi / d - (lo - 1) / d;   // for 1 <= lo <= hi
}
// [endregion]

// [region floor-div-mod]
long long floorMod(long long a, long long m) {
    long long r = a % m;             // m > 0
    return r < 0 ? r + m : r;       // only lift a negative remainder
}
long long floorDiv(long long a, long long m) {
    long long q = a / m;
    if (a % m != 0 && ((a < 0) != (m < 0))) --q;   // C++ rounds toward zero; step back
    return q;
}
// [endregion]

// [region mod-sum-trick]
long long addMod(long long a, long long b, long long m) {
    long long x = floorMod(a, m), y = floorMod(b, m);
    return x >= m - y ? x - (m - y) : x + y;  // avoid forming a sum that is too large
}
long long mulMod(long long a, long long b, long long m) {
    return floorMod(a, m) * floorMod(b, m) % m;   // needs m below about 3e9
}
// [endregion]

// [region sub-mod]
long long subMod(long long a, long long b, long long m) {
    return floorMod(floorMod(a, m) - floorMod(b, m), m);
}
// [endregion]

// [region wrap-index]
long long wrapIndex(long long i, long long shift, long long n) {
    return floorMod(i + shift, n);                  // position after moving shift places on a ring of n
}
// [endregion]

// [region parity]
bool isOdd(long long x) { return x % 2 != 0; }    // right for negative x too
bool isEven(long long x) { return x % 2 == 0; }
bool isOddBit(long long x) { return (x & 1) != 0; }
// [endregion]

// [region parity-rules]
// even + even = even, odd + odd = even, even + odd = odd; odd * odd = odd; any * even = even
bool sumIsEven(long long a, long long b) { return isEven(a) == isEven(b); }
bool productIsOdd(long long a, long long b) { return isOdd(a) && isOdd(b); }
// [endregion]

// [region even-pairs]
long long pairsWithEvenSum(const vector<long long>& v) {
    long long evens = 0, odds = 0;
    for (long long x : v) (isOdd(x) ? odds : evens) += 1;
    return evens * (evens - 1) / 2 + odds * (odds - 1) / 2;   // same parity <=> even sum
}
// [endregion]

// [region parity-flip]
long long partner(long long x) { return x ^ 1; }   // 0<->1, 2<->3, 4<->5 ... (x >= 0)
bool sameColour(int r, int c, int r2, int c2) { return (r + c) % 2 == (r2 + c2) % 2; }
// [endregion]

// [region is-prime]
bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long x = 2; x * x <= n; ++x)
        if (n % x == 0) return false;
    return true;
}
// [endregion]

// [region is-prime-fast]
bool isPrimeFast(long long n) {
    if (n < 2) return false;
    if (n < 4) return true;               // 2 and 3
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (long long x = 5; x * x <= n; x += 6)      // 5, 11, 17 ... and x + 2 = 7, 13, 19 ...
        if (n % x == 0 || n % (x + 2) == 0) return false;
    return true;
}
// [endregion]

// [region count-primes]
int countPrimesUpTo(int n) {                       // calls isPrime for each number: fine up to about 10^6
    int count = 0;
    for (int x = 2; x <= n; ++x)
        if (isPrime(x)) ++count;
    return count;
}
// [endregion]

// [region smallest-factor]
long long smallestFactor(long long n) {          // n >= 2; returns n itself when n is prime
    for (long long x = 2; x * x <= n; ++x)
        if (n % x == 0) return x;
    return n;
}
// [endregion]

// [region factorise]
vector<pair<long long, int>> factorise(long long n) {
    vector<pair<long long, int>> f;               // (prime, exponent)
    for (long long x = 2; x * x <= n; ++x) {
        int e = 0;
        while (n % x == 0) { n /= x; ++e; }
        if (e > 0) f.push_back({x, e});
    }
    if (n > 1) f.push_back({n, 1});
    return f;
}
// [endregion]

// [region divisors-list]
vector<long long> divisorsOf(long long n) {       // sorted, n >= 1
    vector<long long> small, big;
    for (long long i = 1; i * i <= n; ++i) {
        if (n % i != 0) continue;
        small.push_back(i);
        if (i != n / i) big.push_back(n / i);
    }
    reverse(big.begin(), big.end());
    small.insert(small.end(), big.begin(), big.end());
    return small;
}
// [endregion]

// [region divisor-count-sum]
pair<long long, long long> countAndSum(long long n) {   // (number of divisors, sum of divisors)
    long long cnt = 0, sum = 0;
    for (long long i = 1; i * i <= n; ++i) {
        if (n % i != 0) continue;
        cnt += 1; sum += i;
        if (i != n / i) { cnt += 1; sum += n / i; }
    }
    return {cnt, sum};
}
// [endregion]

// [region divisor-formula]
pair<long long, long long> countAndSumByPrimes(long long n) {
    long long cnt = 1, sum = 1;
    for (auto [p, e] : factorise(n)) {
        cnt *= (e + 1);
        long long term = 1, power = 1;            // 1 + p + p^2 + ... + p^e
        for (int k = 0; k < e; ++k) { power *= p; term += power; }
        sum *= term;
    }
    return {cnt, sum};
}
// [endregion]

// [region euclid]
long long myGcd(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}
// [endregion]

// [region euclid-recursive]
long long gcdRec(long long a, long long b) {
    return b == 0 ? a : gcdRec(b, a % b);
}
// [endregion]

// [region std-gcd-lcm]
long long stdGcd(long long a, long long b) { return std::gcd(a, b); }
long long stdLcm(long long a, long long b) { return std::lcm(a, b); }
// [endregion]

// [region reduce-fraction]
pair<long long, long long> reduceFraction(long long num, long long den) {   // den != 0
    long long g = std::gcd(num, den);                   // never negative
    num /= g; den /= g;
    if (den < 0) { num = -num; den = -den; }            // keep the sign on top
    return {num, den};
}
// [endregion]

// [region gcd-of-array]
long long gcdOfAll(const vector<long long>& v) {
    long long g = 0;                               // gcd(0, x) = x, so 0 is the identity
    for (long long x : v) g = std::gcd(g, x);
    return g;
}
// [endregion]

// [region lcm-safe]
// lcm(a, b), or -1 when it would exceed `limit` (a, b >= 1, limit up to 4e18)
long long lcmCapped(long long a, long long b, long long limit) {
    long long g = std::gcd(a, b);
    long long step = a / g;                        // divide first: always exact, never grows
    if (step > limit / b) return -1;               // step * b > limit, tested without overflowing
    return step * b;
}
// [endregion]

// [region lcm-array]
long long lcmOfAllCapped(const vector<long long>& v, long long limit) {   // -1 once the lcm passes limit
    long long l = 1;
    for (long long x : v) {
        l = lcmCapped(l, x, limit);
        if (l < 0) return -1;
    }
    return l;
}
// [endregion]

// [region lcm-builtin]
bool lcmOverflows(long long a, long long b, long long& out) {
    long long g = std::gcd(a, b);
    return __builtin_mul_overflow(a / g, b, &out);  // true when the product does not fit
}
// [endregion]

// [region lcm-128]
long long lcmViaWide(long long a, long long b, long long limit) {
    __int128 big = (__int128)(a / std::gcd(a, b)) * b;
    return big > limit ? -1 : (long long)big;
}
// [endregion]

// [region sum-formulas]
long long sumTo(long long n) { return n * (n + 1) / 2; }                      // 1 + 2 + ... + n
long long sumRange(long long a, long long b) { return (a + b) * (b - a + 1) / 2; }
long long sumSquares(long long n) { return n * (n + 1) * (2 * n + 1) / 6; }
long long sumOdd(long long k) { return k * k; }                                // first k odd numbers
long long sumPow2(int k) { return (1LL << k) - 1; }                            // 1 + 2 + ... + 2^(k-1)
// [endregion]

// [region sum-safe]
long long sumToSafe(long long n) {                 // halve the even factor first: no overflow until the answer is huge
    return n % 2 == 0 ? n / 2 * (n + 1) : n * ((n + 1) / 2);
}
__int128 sumSquaresWide(long long n) {             // n up to about 10^12 fits in __int128
    return (__int128)n * (n + 1) * (2 * n + 1) / 6;
}
long long sumCubes(long long n) {
    long long t = sumToSafe(n);
    return t * t;                                   // 1^3 + ... + n^3 = (n(n+1)/2)^2
}
// [endregion]

// [region sum-multiples]
long long sumOfMultiples(long long n, long long d) {   // d + 2d + ... up to n
    long long k = n / d;
    return d * (k * (k + 1) / 2);
}
// [endregion]

// [region sum-arith-geo]
long long arithSum(long long first, long long diff, long long count) {
    return count * (2 * first + (count - 1) * diff) / 2;
}
long long geoSum(long long first, long long ratio, int count) {   // ratio >= 2
    long long power = 1;
    for (int i = 0; i < count; ++i) power *= ratio;
    return first * (power - 1) / (ratio - 1);
}
// [endregion]

// [region harmonic-count]
long long totalDivisorCount(int n) {          // sum over 1..n of the number of divisors
    long long total = 0;
    for (int d = 1; d <= n; ++d) total += n / d;   // d divides exactly n / d numbers
    return total;
}
// [endregion]

int main() {
    // divisibility
    assert(isDivisor(3, 12) && !isDivisor(5, 12) && isDivisor(7, 0) && !isDivisor(0, 5) && isDivisor(0, 0));
    assert(byRemainder(-12, 4) && byDivision(-12, 4) && !byRemainder(13, 4));
    for (long long n = 0; n <= 60; ++n)
        for (long long d = 1; d <= 12; ++d)
            assert(byRemainder(n, d) == byDivision(n, d) && byDivision(n, d) == byLoop(n, d));
    assert(divisibleBy3("98765") == false && divisibleBy3("123") && divisibleBy9("123456789123456789") && !divisibleBy9("98765"));
    assert(divisibleBy4("14") == false && divisibleBy4("116") && divisibleBy4("4") && !divisibleBy4("6"));
    for (int n = 0; n <= 999; ++n) {
        string s = to_string(n);
        assert(divisibleBy3(s) == (n % 3 == 0) && divisibleBy9(s) == (n % 9 == 0) && divisibleBy4(s) == (n % 4 == 0));
    }
    assert(countMultiples(100, 7) == 14 && countMultiplesInRange(10, 30, 5) == 5);

    // floor division and modulo
    assert(-7 / 2 == -3 && -7 % 2 == -1);                   // what C++ does
    assert(floorDiv(-7, 2) == -4 && floorMod(-7, 2) == 1);   // what we usually want
    assert(floorMod(-1, 5) == 4 && floorMod(0, 5) == 0 && floorMod(-10, 5) == 0 && floorMod(12, 5) == 2);
    for (long long a = -60; a <= 60; ++a)
        for (long long m = 1; m <= 9; ++m) {
            assert(0 <= floorMod(a, m) && floorMod(a, m) < m);
            assert(floorDiv(a, m) * m + floorMod(a, m) == a);
        }
    assert(addMod(-3, -4, 5) == 3 && mulMod(-3, 4, 5) == 3);

    assert(subMod(5, 1000000000LL, 1000000007LL) == 12 && subMod(3, 3, 7) == 0 && subMod(0, 1, 7) == 6);
    assert(wrapIndex(0, -1, 5) == 4 && wrapIndex(3, 100, 7) == 5 && wrapIndex(3, -100, 7) == 1);
    assert((-7 >> 1) == -4 && (-7 >> 1) == floorDiv(-7, 2) && (-1 >> 5) == -1);
    assert(floorMod(1, LLONG_MAX) == 1 && floorMod(LLONG_MIN, LLONG_MAX) == LLONG_MAX - 1);
    assert(addMod(LLONG_MAX - 1, LLONG_MAX - 1, LLONG_MAX) == LLONG_MAX - 2);
    assert(subMod(LLONG_MAX - 1, LLONG_MIN, LLONG_MAX) == 0);
    assert(floorMod(INT_MIN, 7) == floorMod((long long)INT_MIN, 7));

    // parity
    assert(isOdd(-3) && !isEven(-3) && isEven(-4) && isOddBit(-3) && !isOddBit(-4));
    assert(-3 % 2 == -1 && -3 % 2 != 1);
    assert(sumIsEven(3, 5) && !sumIsEven(3, 4) && productIsOdd(3, 5) && !productIsOdd(3, 4));

    assert(pairsWithEvenSum({3, 8, 5, 2, 7}) == 4 && pairsWithEvenSum({}) == 0 && pairsWithEvenSum({-3, 3}) == 1);
    for (int mask = 0; mask < 256; ++mask) {
        vector<long long> v;
        for (int i = 0; i < 8; ++i) v.push_back((mask >> i & 1) ? -(i * 2 + 1) : i * 3);
        long long brute = 0;
        for (size_t i = 0; i < v.size(); ++i)
            for (size_t j = i + 1; j < v.size(); ++j)
                if ((v[i] + v[j]) % 2 == 0) ++brute;
        assert(pairsWithEvenSum(v) == brute);
    }
    assert(partner(4) == 5 && partner(5) == 4 && partner(0) == 1 && sameColour(0, 0, 1, 1) && !sameColour(0, 0, 0, 1));

    // primes
    assert(!isPrime(0) && !isPrime(1) && isPrime(2) && isPrime(3) && !isPrime(4) && isPrime(97) && !isPrime(91));
    assert(isPrime(1000000007LL) && !isPrime(1000000007LL * 3));
    for (long long n = 0; n <= 3000; ++n) {
        assert(isPrime(n) == isPrimeFast(n));
        if (n >= 2) assert(smallestFactor(n) >= 2 && n % smallestFactor(n) == 0);
    }
    assert(isPrime(999999937LL) && isPrime(2147483647LL) && !isPrime(2147483647LL * 1LL + 2));
    assert(countPrimesUpTo(10) == 4 && countPrimesUpTo(10000) == 1229 && countPrimesUpTo(100000) == 9592);
    {
        auto f = factorise(84);
        assert(f.size() == 3 && f[0] == make_pair(2LL, 2) && f[1] == make_pair(3LL, 1) && f[2] == make_pair(7LL, 1));
        auto g = factorise(97);
        assert(g.size() == 1 && g[0] == make_pair(97LL, 1));
        assert(factorise(1).empty());
    }

    // divisors
    assert((divisorsOf(36) == vector<long long>{1, 2, 3, 4, 6, 9, 12, 18, 36}));
    assert((divisorsOf(1) == vector<long long>{1}));
    assert((divisorsOf(13) == vector<long long>{1, 13}));
    assert(countAndSum(84) == make_pair(12LL, 224LL));
    assert(countAndSum(1) == make_pair(1LL, 1LL));
    for (long long n = 1; n <= 2000; ++n) {
        assert(countAndSum(n) == countAndSumByPrimes(n));
        auto d = divisorsOf(n);
        assert((long long)d.size() == countAndSum(n).first);
        assert(is_sorted(d.begin(), d.end()));
    }
    assert(countAndSum(1000000000000LL).first == 169);
    assert(totalDivisorCount(10) == 27);

    // gcd and lcm
    assert(myGcd(24, 36) == 12 && myGcd(0, 5) == 5 && myGcd(5, 0) == 5 && myGcd(0, 0) == 0);
    assert(myGcd(252, 105) == 21 && gcdRec(252, 105) == 21);
    for (long long a = 0; a <= 80; ++a)
        for (long long b = 0; b <= 80; ++b)
            assert(myGcd(a, b) == std::gcd(a, b) && gcdRec(a, b) == std::gcd(a, b));
    assert(stdGcd(-12, 18) == 6 && stdLcm(4, 6) == 12 && stdLcm(0, 5) == 0);
    assert(stdLcm(-4, 6) == 12 && stdGcd(0, -9) == 9 && stdGcd(7, 7) == 7 && stdGcd(1000000000000000000LL, 6) == 2);
    assert(reduceFraction(6, -8) == make_pair(-3LL, 4LL) && reduceFraction(0, 5) == make_pair(0LL, 1LL) && reduceFraction(-4, -6) == make_pair(2LL, 3LL));
    assert(std::gcd(1071, 462) == 21 && std::gcd(48, 36) == 12 && std::lcm(12, 18) == 36);
    for (long long k = 1; k < 200; ++k) assert(std::gcd(k, k + 1) == 1);
    assert((gcdOfAll({12, 18, 30}) == 6) && gcdOfAll({}) == 0 && gcdOfAll({7}) == 7);
    {
        constexpr long long LIM = 1000000000000000000LL;
        assert(lcmCapped(4, 6, LIM) == 12);
        assert(lcmCapped(1000000000LL, 999999999LL, LIM) == 999999999000000000LL);
        assert(lcmCapped(1000000000LL, 1000000001LL, LIM) == -1);
        assert(lcmCapped(LIM, LIM, LIM) == LIM);
        long long out = 0;
        assert(!lcmOverflows(4, 6, out) && out == 12);
        assert(lcmOverflows(LLONG_MAX, LLONG_MAX - 1, out));
        assert(lcmViaWide(1000000000LL, 1000000001LL, LIM) == -1 && lcmViaWide(4, 6, LIM) == 12);
        for (long long a = 1; a <= 60; ++a)
            for (long long b = 1; b <= 60; ++b)
                assert(lcmCapped(a, b, LIM) == std::lcm(a, b) && lcmViaWide(a, b, LIM) == std::lcm(a, b));
    }

    {
        constexpr long long LIM = 1000000000000000000LL;
        assert(lcmOfAllCapped({4, 6, 10}, LIM) == 60 && lcmOfAllCapped({}, LIM) == 1);
        vector<long long> v;
        for (long long i = 1; i <= 40; ++i) v.push_back(i);
        assert(lcmOfAllCapped(v, LIM) == 5342931457063200LL);
        v.push_back(1000000007LL);
        v.push_back(998244353LL);
        assert(lcmOfAllCapped(v, LIM) == -1);
    }

    // sums
    assert(sumTo(100) == 5050 && sumTo(0) == 0 && sumRange(5, 9) == 35 && sumSquares(10) == 385);
    assert(sumOdd(5) == 25 && sumPow2(10) == 1023 && sumPow2(1) == 1);
    for (long long n = 0; n <= 300; ++n) {
        long long s = 0, q = 0;
        for (long long i = 1; i <= n; ++i) { s += i; q += i * i; }
        assert(sumTo(n) == s && sumSquares(n) == q);
    }
    assert(sumTo(1000000000LL) == 500000000500000000LL);
    assert(sumToSafe(3000000000LL) == (long long)((__int128)3000000000LL * 3000000001LL / 2));
    assert(sumToSafe(7) == 28 && sumToSafe(8) == 36 && sumToSafe(0) == 0);
    {
        __int128 acc = 0, accCube = 0;
        for (long long i = 1; i <= 2000000; ++i) acc += (__int128)i * i;
        assert(sumSquaresWide(2000000) == acc);
        for (long long i = 1; i <= 300; ++i) accCube += (__int128)i * i * i;
        assert(sumCubes(300) == (long long)accCube && sumCubes(3) == 36);
    }
    assert(sumOfMultiples(999, 3) + sumOfMultiples(999, 5) - sumOfMultiples(999, 15) == 233168);
    assert(sumOfMultiples(100, 7) == 7 * (14 * 15 / 2));
    assert(arithSum(3, 4, 4) == 36 && geoSum(3, 2, 4) == 45);
    cout << "snippets ok\n";
    return 0;
}
