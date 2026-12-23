// BITS-01.01: numbers written in base 2.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region to-binary]
// The binary digits of x, most significant bit first, padded with zeros to the given width.
string toBinary(ull x, int width) {
    string s(width, '0');
    for (int i = 0; i < width; ++i)
        if ((x >> i) & 1) s[width - 1 - i] = '1';        // bit i sits i places from the right
    return s;
}
// [endregion]

// [region from-binary]
// The number written by a string of 0s and 1s (most significant digit first).
ull fromBinary(const string& s) {
    ull value = 0;
    for (char c : s) value = value * 2 + (c - '0');      // shift everything left, then add the new digit
    return value;
}
// [endregion]

// [region bit-length]
// How many binary digits x needs (0 needs none). Equivalent to floor(log2(x)) + 1 for x >= 1.
int bitLength(ull x) {
    int len = 0;
    while (x) { ++len; x >>= 1; }
    return len;
}
// [endregion]

// [region powers-of-two]
bool isPowerOfTwo(ull x) { return x != 0 && (x & (x - 1)) == 0; }   // exactly one bit is set

// Smallest power of two that is at least x (x >= 1).
ull nextPowerOfTwo(ull x) {
    ull p = 1;
    while (p < x) p <<= 1;
    return p;
}
// [endregion]

int main() {
    cout << "| decimal | binary (8 bits) | place values added |\n|---:|---|---|\n";
    for (ull v : {0ULL, 1ULL, 2ULL, 5ULL, 10ULL, 43ULL, 100ULL, 255ULL}) {
        string b = toBinary(v, 8), parts;
        for (int i = 7; i >= 0; --i)
            if (b[7 - i] == '1') parts += (parts.empty() ? "" : " + ") + to_string(1 << i);
        cout << "| " << v << " | " << b << " | " << (parts.empty() ? "nothing" : parts) << " |\n";
        assert(fromBinary(b) == v);
    }
    cout << "\n";

    ull n = 43;
    cout << "Writing 43 by dividing by 2 and keeping the remainders:\n\n| step | number | remainder (next bit from the right) |\n|---:|---:|---:|\n";
    {
        ull x = n;
        int step = 1;
        string bits;
        while (x) {
            cout << "| " << step++ << " | " << x << " | " << x % 2 << " |\n";
            bits += char('0' + x % 2);
            x /= 2;
        }
        reverse(bits.begin(), bits.end());
        cout << "\nRead the remainders from the last to the first: " << bits << ".\n\n";
        assert(bits == "101011" && fromBinary(bits) == 43 && toBinary(43, 6) == bits);
    }

    cout << "| n | binary | bitLength | floor(log2 n) + 1 |\n|---:|---|---:|---:|\n";
    for (ull v : {1ULL, 2ULL, 3ULL, 4ULL, 7ULL, 8ULL, 1000ULL, 1000000ULL, 1000000000ULL}) {
        int viaLog = (int)floor(log2((double)v)) + 1;
        string b = toBinary(v, bitLength(v));
        cout << "| " << v << " | " << (b.size() > 20 ? b.substr(0, 8) + "..." : b) << " | " << bitLength(v) << " | " << viaLog << " |\n";
        assert(bitLength(v) == viaLog && (int)b.size() == bitLength(v));
    }
    cout << "\n";

    cout << "| x | power of two? | next power of two |\n|---:|:---:|---:|\n";
    for (ull v : {1ULL, 6ULL, 8ULL, 9ULL, 64ULL, 100ULL}) {
        cout << "| " << v << " | " << (isPowerOfTwo(v) ? "yes" : "no") << " | " << nextPowerOfTwo(v) << " |\n";
        assert(isPowerOfTwo(nextPowerOfTwo(v)) && nextPowerOfTwo(v) >= v && nextPowerOfTwo(v) / 2 < v);
    }
    assert(isPowerOfTwo(1) && !isPowerOfTwo(0) && !isPowerOfTwo(12));
    cout << "\nThe largest int is " << numeric_limits<int>::max() << " = 2^31 - 1, the largest unsigned int is " << numeric_limits<unsigned>::max() << " = 2^32 - 1, and the largest long long is " << numeric_limits<long long>::max() << " = 2^63 - 1.\n\n";
    assert(numeric_limits<int>::max() == (1LL << 31) - 1 && numeric_limits<unsigned>::max() == (1ULL << 32) - 1);

    mt19937_64 rng(7);
    for (int t = 0; t < 3000; ++t) {
        ull v = rng() >> (rng() % 64);
        int width = min(64, max(bitLength(v), 1) + (int)(rng() % 5));
        string b = toBinary(v, width);
        assert(fromBinary(b) == v && (int)b.size() == width);
        assert(bitset<64>(v).to_string().substr(64 - width) == b);
        assert(bitLength(v) == (v == 0 ? 0 : 64 - __builtin_clzll(v)));
    }
    cout << "Conversions, lengths and powers matched std::bitset and the builtins on 3000 random numbers.\n";
}
