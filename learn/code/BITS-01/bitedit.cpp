// BITS-01.04: reading and changing single bits and groups of bits.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static ull bitMask(int i) { return 1ULL << i; }
static ull lowBits(int k) { return k >= 64 ? ~0ULL : (1ULL << k) - 1; }

// [region four-edits]
bool testBit(ull x, int i)   { return (x >> i) & 1; }             // is bit i one?
ull  setBit(ull x, int i)    { return x | bitMask(i); }           // force bit i to one
ull  clearBit(ull x, int i)  { return x & ~bitMask(i); }          // force bit i to zero
ull  toggleBit(ull x, int i) { return x ^ bitMask(i); }           // flip bit i
ull  assignBit(ull x, int i, bool v) { return (x & ~bitMask(i)) | ((ull)v << i); }   // set bit i to v
// [endregion]

// [region fields]
// A field is `len` bits starting at bit `lo`.
ull getField(ull x, int lo, int len) { return (x >> lo) & lowBits(len); }
ull setField(ull x, int lo, int len, ull value) {
    ull hole = lowBits(len) << lo;                                  // ones exactly where the field lives
    return (x & ~hole) | ((value << lo) & hole);                    // clear the field, then drop the new value in
}
ull setRange(ull x, int l, int r) { return x | (lowBits(r) & ~lowBits(l)); }   // set bits l .. r-1
// [endregion]

// [region swap-and-list]
// Swap bits i and j: only if they differ, flip both.
ull swapBits(ull x, int i, int j) {
    if (testBit(x, i) != testBit(x, j)) x ^= bitMask(i) | bitMask(j);
    return x;
}
vector<int> listBits(ull x) {                                       // positions of the one bits, lowest first
    vector<int> out;
    for (int i = 0; i < 64; ++i)
        if (testBit(x, i)) out.push_back(i);
    return out;
}
// [endregion]

// [region bit-array]
// A long row of yes-or-no flags in 64-bit words: flag i lives in word i / 64, at bit i % 64.
struct BitArray {
    vector<ull> words;
    explicit BitArray(size_t n) : words((n + 63) / 64, 0) {}
    bool test(size_t i) const { return (words[i >> 6] >> (i & 63)) & 1; }
    void set(size_t i)        { words[i >> 6] |= 1ULL << (i & 63); }
    void clear(size_t i)      { words[i >> 6] &= ~(1ULL << (i & 63)); }
    void flip(size_t i)       { words[i >> 6] ^= 1ULL << (i & 63); }
};
// [endregion]

static string bits(ull x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    ull x = 0b01101001;
    cout << "Starting from x = " << bits(x, 8) << " (" << x << "):\n\n| operation | mask used | result | value |\n|---|---|---|---:|\n";
    auto row = [&](const string& op, ull mask, ull res) { cout << "| " << op << " | " << bits(mask, 8) << " | " << bits(res, 8) << " | " << res << " |\n"; };
    row("test bit 3", bitMask(3), testBit(x, 3));
    row("set bit 2", bitMask(2), setBit(x, 2));
    row("clear bit 0", ~bitMask(0) & 0xFF, clearBit(x, 0));
    row("toggle bit 7", bitMask(7), toggleBit(x, 7));
    row("assign bit 6 = 0", bitMask(6), assignBit(x, 6, false));
    cout << "\n";
    assert(testBit(x, 3) && !testBit(x, 2) && setBit(x, 2) == 0b01101101 && clearBit(x, 0) == 0b01101000);
    assert(toggleBit(x, 7) == 0b11101001 && assignBit(x, 6, false) == 0b00101001 && assignBit(x, 1, true) == 0b01101011);

    cout << "| field | bits | value |\n|---|---|---:|\n";
    cout << "| 3 bits from bit 2 | " << bits(getField(x, 2, 3), 3) << " | " << getField(x, 2, 3) << " |\n";
    ull y = setField(x, 2, 3, 0b110);
    cout << "| after writing 110 there | " << bits(y, 8) << " | " << y << " |\n";
    cout << "| bits 1 to 4 set (setRange) | " << bits(setRange(0, 1, 5), 8) << " | " << setRange(0, 1, 5) << " |\n\n";
    assert(getField(x, 2, 3) == 0b010 && y == 0b01111001 && setRange(0, 1, 5) == 0b00011110 && setRange(0, 3, 3) == 0);
    assert(getField(~0ULL, 0, 64) == ~0ULL && setField(0, 60, 4, 0xF) == (0xFULL << 60));

    cout << "Swapping bits 0 and 3 of " << bits(x, 8) << " gives " << bits(swapBits(x, 0, 3), 8) << " (both were 1, nothing changes); swapping 0 and 1 gives " << bits(swapBits(x, 0, 1), 8) << ".\n\n";
    assert(swapBits(x, 0, 3) == x && swapBits(x, 0, 1) == 0b01101010);
    cout << "The one bits of " << x << " are at positions:";
    for (int p : listBits(x)) cout << " " << p;
    cout << ".\n\n";
    assert((listBits(x) == vector<int>{0, 3, 5, 6}));

    BitArray flags(1000);
    for (size_t i : {0, 63, 64, 999}) flags.set(i);
    flags.flip(500); flags.clear(63);
    cout << "A BitArray of 1000 flags uses " << flags.words.size() << " words (" << flags.words.size() * 8 << " bytes). Flags 0, 64, 500, 999 are set: " << flags.test(0) << flags.test(64) << flags.test(500) << flags.test(999) << "; flag 63 is " << flags.test(63) << ".\n\n";
    assert(flags.words.size() == 16 && flags.test(0) && !flags.test(63) && flags.test(64) && flags.test(500) && flags.test(999) && !flags.test(998));

    mt19937_64 rng(13);
    for (int t = 0; t < 3000; ++t) {
        ull v = rng();
        int i = rng() % 64, j = rng() % 64, lo = rng() % 60, len = 1 + rng() % (64 - lo);
        bitset<64> b(v);
        assert(testBit(v, i) == b[i]);
        b[i] = true; assert(setBit(v, i) == b.to_ullong());
        b = bitset<64>(v); b[i] = false; assert(clearBit(v, i) == b.to_ullong());
        b = bitset<64>(v); b.flip(i); assert(toggleBit(v, i) == b.to_ullong());
        b = bitset<64>(v); bool a = b[i], c = b[j]; b[i] = c; b[j] = a; assert(swapBits(v, i, j) == b.to_ullong());
        ull f = rng() & lowBits(len);
        ull w2 = setField(v, lo, len, f);
        assert(getField(w2, lo, len) == f);
        ull outside = ~(lowBits(len) << lo);
        assert((w2 & outside) == (v & outside));
    }
    BitArray big(5000);
    vector<bool> ref(5000, false);
    for (int t = 0; t < 20000; ++t) {
        size_t i = rng() % 5000;
        int op = rng() % 3;
        if (op == 0) { big.set(i); ref[i] = true; }
        else if (op == 1) { big.clear(i); ref[i] = false; }
        else { big.flip(i); ref[i] = !ref[i]; }
        assert(big.test(i) == ref[i]);
    }
    for (size_t i = 0; i < 5000; ++i) assert(big.test(i) == ref[i]);
    cout << "Edits, fields, swaps and the BitArray matched std::bitset and a vector of bools on thousands of random operations.\n";
}
