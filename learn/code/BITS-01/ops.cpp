// BITS-01.03: the six bit operators and what they are used for.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region masks]
// Single-bit and low-bits masks. Use unsigned 64-bit types so that shifts up to 63 are safe.
ull bitMask(int i) { return 1ULL << i; }                       // only bit i is one
ull lowBits(int k) { return k >= 64 ? ~0ULL : (1ULL << k) - 1; }   // the k lowest bits are one

bool isEven(ull x) { return (x & 1) == 0; }                    // parentheses matter: == binds tighter than &
ull modPow2(ull x, int k) { return x & lowBits(k); }           // x mod 2^k
ull divPow2(ull x, int k) { return x >> k; }                   // floor(x / 2^k)
ull mulPow2(ull x, int k) { return x << k; }                   // x * 2^k, if nothing falls off the top
// [endregion]

// [region pack-fields]
// Three small numbers in one 32-bit word: year (12 bits), month (4 bits), day (5 bits).
unsigned packDate(unsigned year, unsigned month, unsigned day) {
    return (year << 9) | (month << 5) | day;
}
struct Date { unsigned year, month, day; };
Date unpackDate(unsigned packed) {
    return { packed >> 9, (packed >> 5) & 0xF, packed & 0x1F };    // shift the field down, then mask its width
}
// [endregion]

// [region rotate-halves]
// Swap the two 16-bit halves of a 32-bit word: the high half moves down, the low half moves up.
unsigned swapHalves(unsigned x) { return (x << 16) | (x >> 16); }
// [endregion]

static string bits(ull x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    cout << "| a | b | a & b | a \\| b | a ^ b |\n|:-:|:-:|:-:|:-:|:-:|\n";
    for (int a = 0; a < 2; ++a)
        for (int b = 0; b < 2; ++b) cout << "| " << a << " | " << b << " | " << (a & b) << " | " << (a | b) << " | " << (a ^ b) << " |\n";
    cout << "\n";

    ull x = 45, y = 27;
    cout << "| expression | bits | value |\n|---|---|---:|\n";
    cout << "| x = 45 | " << bits(x, 6) << " | " << x << " |\n| y = 27 | " << bits(y, 6) << " | " << y << " |\n";
    cout << "| x & y | " << bits(x & y, 6) << " | " << (x & y) << " |\n| x \\| y | " << bits(x | y, 6) << " | " << (x | y) << " |\n| x ^ y | " << bits(x ^ y, 6) << " | " << (x ^ y) << " |\n";
    cout << "| x << 2 | " << bits(x << 2, 8) << " | " << (x << 2) << " |\n| x >> 2 | " << bits(x >> 2, 6) << " | " << (x >> 2) << " |\n| ~x (low 6 bits) | " << bits(~x, 6) << " | " << (~x & 63) << " |\n\n";
    assert((x & y) == 9 && (x | y) == 63 && (x ^ y) == 54 && (x << 2) == 180 && (x >> 2) == 11 && ((~x) & 63) == 18);
    assert((x ^ y) == (x | y) - (x & y) && (x + y) == (x | y) + (x & y));

    cout << "| x | x & 1 | even? | x mod 8 | x & 7 | x >> 3 | x / 8 |\n|---:|---:|:-:|---:|---:|---:|---:|\n";
    for (ull v : {0ULL, 13ULL, 44ULL, 45ULL, 1000ULL}) {
        cout << "| " << v << " | " << (v & 1) << " | " << (isEven(v) ? "yes" : "no") << " | " << v % 8 << " | " << modPow2(v, 3) << " | " << divPow2(v, 3) << " | " << v / 8 << " |\n";
        assert(modPow2(v, 3) == v % 8 && divPow2(v, 3) == v / 8 && isEven(v) == (v % 2 == 0));
    }
    cout << "\n";
    assert(bitMask(63) == (1ULL << 63) && lowBits(64) == ~0ULL && lowBits(0) == 0 && lowBits(5) == 31 && mulPow2(5, 3) == 40);

    unsigned packed = packDate(2026, 12, 20);
    Date d = unpackDate(packed);
    cout << "The date 2026-12-20 packs into " << packed << " = " << bits(packed, 21) << " (year 12 bits, month 4 bits, day 5 bits). Unpacked: " << d.year << "-" << d.month << "-" << d.day << ".\n\n";
    assert(d.year == 2026 && d.month == 12 && d.day == 20);
    assert(packDate(2026, 12, 20) < packDate(2027, 1, 1) && packDate(2026, 3, 31) < packDate(2026, 4, 1));   // packed order = date order

    unsigned w = 0x12345678;
    cout << "Swapping the 16-bit halves of 0x12345678 gives 0x" << hex << swapHalves(w) << dec << ".\n\n";
    assert(swapHalves(w) == 0x56781234u && swapHalves(swapHalves(w)) == w);

    mt19937_64 rng(11);
    for (int t = 0; t < 3000; ++t) {
        ull v = rng(), u = rng();
        int k = rng() % 64;
        assert(modPow2(v, k) == (k == 0 ? 0 : v % (1ULL << k)) && divPow2(v, k) == v / (1ULL << k));
        assert((v ^ u) == ((v | u) & ~(v & u)) && (v + u) == (v ^ u) + 2 * (v & u));
        assert(~(v & u) == (~v | ~u) && ~(v | u) == (~v & ~u));                        // De Morgan's laws
        unsigned yy = 1 + rng() % 4095, mm = 1 + rng() % 12, dd = 1 + rng() % 31;
        Date e = unpackDate(packDate(yy, mm, dd));
        assert(e.year == yy && e.month == mm && e.day == dd);
    }
    cout << "Identities, masks and the packed dates matched plain arithmetic on 3000 random cases.\n";
}
