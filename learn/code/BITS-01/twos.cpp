// BITS-01.02: negative numbers as bit patterns (two's complement).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static unsigned lowMask(int width) { return width >= 32 ? ~0u : (1u << width) - 1; }   // `width` one bits

// [region negate-by-hand]
// Negate a width-bit pattern: invert every bit, add one, keep only the low `width` bits.
unsigned negateBits(unsigned pattern, int width) {
    return (~pattern + 1) & lowMask(width);
}
// [endregion]

// [region read-signed]
// The value of a width-bit pattern when the top bit means "negative":
// patterns from 2^(width-1) upwards stand for (pattern - 2^width).
ll asSigned(unsigned pattern, int width) {
    ll p = pattern & lowMask(width);
    return (p >> (width - 1)) ? p - (1LL << width) : p;
}
// [endregion]

// [region wrap-around]
// Adding in a width-bit register: the carry out of the top bit is lost.
unsigned addBits(unsigned a, unsigned b, int width) {
    return (a + b) & lowMask(width);
}
// [endregion]

// [region shift-or-divide]
// For a negative x, x >> k rounds towards minus infinity, while x / 2^k rounds towards zero.
ll shiftDown(ll x, int k) { return x >> k; }           // arithmetic shift (what g++ does for signed numbers)
ll divideDown(ll x, int k) { return x / (1LL << k); }  // truncates towards zero
// [endregion]

static string bits(unsigned p, int width) {
    string s;
    for (int i = width - 1; i >= 0; --i) s += ((p >> i) & 1) ? '1' : '0';
    return s;
}

int main() {
    cout << "| pattern | as unsigned | as signed (4 bits) |\n|---|---:|---:|\n";
    for (unsigned p = 0; p < 16; ++p) {
        cout << "| " << bits(p, 4) << " | " << p << " | " << asSigned(p, 4) << " |\n";
        assert(asSigned(p, 4) == (p < 8 ? (ll)p : (ll)p - 16));
    }
    cout << "\n";

    cout << "Negating 43 in 8 bits by hand:\n\n| step | bits |\n|---|---|\n";
    unsigned x = 43;
    cout << "| 43 | " << bits(x, 8) << " |\n";
    cout << "| invert every bit | " << bits(~x & 0xFF, 8) << " |\n";
    cout << "| add one | " << bits(negateBits(x, 8), 8) << " |\n";
    assert(negateBits(x, 8) == 0b11010101 && asSigned(negateBits(x, 8), 8) == -43);
    cout << "\nThe pattern 11010101 read as an unsigned number is " << negateBits(x, 8) << " = 256 - 43, and read as a signed number it is " << asSigned(negateBits(x, 8), 8) << ".\n\n";

    cout << "| 8-bit sum | result pattern | signed value |\n|---|---|---:|\n";
    for (auto pr : vector<pair<int, int>>{{100, 27}, {127, 1}, {200, 100}, {255, 1}}) {
        unsigned s = addBits(pr.first, pr.second, 8);
        cout << "| " << pr.first << " + " << pr.second << " | " << bits(s, 8) << " | " << asSigned(s, 8) << " |\n";
    }
    assert(addBits(127, 1, 8) == 128 && asSigned(128, 8) == -128 && addBits(255, 1, 8) == 0);
    cout << "\n| x | x >> 1 | x / 2 |\n|---:|---:|---:|\n";
    for (ll v : {7LL, 6LL, -6LL, -7LL, -1LL}) {
        cout << "| " << v << " | " << shiftDown(v, 1) << " | " << divideDown(v, 1) << " |\n";
        assert(shiftDown(v, 1) == (ll)floor(v / 2.0));
    }
    cout << "\nIn 32 bits, -1 is the pattern " << bits((unsigned)-1, 32) << ", and ~x equals -x - 1: ~29 = " << ~29 << ".\n\n";
    assert(~29 == -30 && (unsigned)-1 == 0xFFFFFFFFu && (unsigned)-43 == 4294967253u);

    mt19937 rng(5);
    for (int t = 0; t < 3000; ++t) {
        int width = 2 + rng() % 30;
        unsigned p = rng() & lowMask(width);
        ll v = asSigned(p, width);
        assert(v >= -(1LL << (width - 1)) && v < (1LL << (width - 1)));
        assert(asSigned(negateBits(p, width), width) == -v || v == -(1LL << (width - 1)));   // the minimum value negates to itself
        unsigned q = rng() & lowMask(width);
        ll expect = ((v + asSigned(q, width)) % (1LL << width) + (1LL << width)) % (1LL << width);
        assert(addBits(p, q, width) == (unsigned)expect);
        if (width == 8) assert(asSigned(p, 8) == (ll)(int8_t)p);
        if (width == 16) assert(asSigned(p, 16) == (ll)(int16_t)p);
        ll z = (ll)(rng() % 2001) - 1000;
        assert(shiftDown(z, 3) == (ll)floor(z / 8.0));
    }
    cout << "Reading, negating and adding patterns matched int8_t, int16_t and plain arithmetic on 3000 random cases.\n";
}
