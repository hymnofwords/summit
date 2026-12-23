// BITS-01.08: the parity of a word, and what it is good for.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region parity-loop]
// 1 if the number of one bits is odd, 0 if it is even: xor all the bits together.
int parityLoop(ull x) {
    int p = 0;
    for (int i = 0; i < 64; ++i) p ^= (x >> i) & 1;
    return p;
}
// [endregion]

// [region parity-fold]
// Fold the word in half again and again: xor the upper half onto the lower half. After six folds bit 0 is the answer.
int parityFold(ull x) {
    x ^= x >> 32;
    x ^= x >> 16;
    x ^= x >> 8;
    x ^= x >> 4;
    x ^= x >> 2;
    x ^= x >> 1;
    return (int)(x & 1);
}
// [endregion]

// [region parity-table]
// Precompute the parity of every 16-bit value, then look up the four pieces of a 64-bit word.
struct ParityTable {
    vector<unsigned char> t;
    ParityTable() : t(1 << 16, 0) {
        for (int i = 1; i < (1 << 16); ++i) t[i] = t[i >> 1] ^ (i & 1);       // parity(i) = parity(i without its last bit) ^ last bit
    }
    int operator()(ull x) const { return t[x & 0xFFFF] ^ t[(x >> 16) & 0xFFFF] ^ t[(x >> 32) & 0xFFFF] ^ t[x >> 48]; }
};
// [endregion]

// [region parity-check]
// Even parity for an 8-bit message: append one bit so that the 9-bit word has an even number of ones.
unsigned withParity(unsigned byte) { return (byte << 1) | (unsigned)parityFold(byte); }
bool looksIntact(unsigned word9) { return parityFold(word9) == 0; }     // an odd number of flipped bits makes this false
// [endregion]

// [region locate-flip]
// 16 data bits as a 4 x 4 grid (bit 4 * r + c). Send the 4 row parities and 4 column parities with it.
// If exactly one data bit flips, the row and column whose parity changed give its position.
struct Parities { unsigned rows, cols; };
Parities gridParities(unsigned grid) {
    Parities p{0, 0};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) {
            unsigned b = (grid >> (4 * r + c)) & 1;
            p.rows ^= b << r;
            p.cols ^= b << c;
        }
    return p;
}
int locateFlip(unsigned received, Parities sent) {         // position 0..15, or -1 if nothing changed
    Parities now = gridParities(received);
    unsigned r = now.rows ^ sent.rows, c = now.cols ^ sent.cols;
    if (r == 0 && c == 0) return -1;
    return 4 * __builtin_ctz(r) + __builtin_ctz(c);
}
// [endregion]

static string bits(ull x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    ull v = 0b10110100;
    cout << "Folding the 8-bit value " << bits(v, 8) << " (it has " << __builtin_popcountll(v) << " ones):\n\n| step | value | after x ^= x >> shift |\n|---|---|---|\n";
    ull x = v;
    for (int sh : {4, 2, 1}) {
        ull before = x;
        x ^= x >> sh;
        cout << "| shift " << sh << " | " << bits(before, 8) << " | " << bits(x, 8) << " |\n";
    }
    cout << "\nBit 0 of the last row is " << (x & 1) << ", so the parity is " << (x & 1) << " (even number of ones).\n\n";
    assert((x & 1) == 0 && parityLoop(v) == 0 && parityFold(v) == 0);

    ParityTable table;
    cout << "| x | ones | loop | fold | table | builtin |\n|---:|---:|---:|---:|---:|---:|\n";
    for (ull y : {0ULL, 1ULL, 7ULL, 255ULL, 0xF0F0F0F0F0F0F0F0ULL, 0x8000000000000001ULL, ~0ULL, 0xDEADBEEFULL}) {
        cout << "| " << y << " | " << __builtin_popcountll(y) << " | " << parityLoop(y) << " | " << parityFold(y) << " | " << table(y) << " | " << __builtin_parityll(y) << " |\n";
        assert(parityLoop(y) == __builtin_parityll(y) && parityFold(y) == __builtin_parityll(y) && table(y) == __builtin_parityll(y));
    }
    cout << "\n";

    unsigned msg = 0b01101011;
    unsigned sent = withParity(msg);
    unsigned corrupted = sent ^ (1u << 4);
    cout << "Message " << bits(msg, 8) << " is sent as " << bits(sent, 9) << " (intact: " << looksIntact(sent) << "). After one flipped bit, " << bits(corrupted, 9) << " (intact: " << looksIntact(corrupted) << "). Two flipped bits: " << bits(sent ^ 0b100010, 9) << " (intact: " << looksIntact(sent ^ 0b100010) << ").\n\n";
    assert(looksIntact(sent) && !looksIntact(corrupted) && looksIntact(sent ^ 0b100010));

    unsigned grid = 0b1011010011100101;
    Parities sentP = gridParities(grid);
    int pos = 9;
    unsigned bad = grid ^ (1u << pos);
    cout << "A 4 x 4 grid with row parities " << bits(sentP.rows, 4) << " and column parities " << bits(sentP.cols, 4) << ". Bit " << pos << " flips in transit; the receiver finds position " << locateFlip(bad, sentP) << " (row " << locateFlip(bad, sentP) / 4 << ", column " << locateFlip(bad, sentP) % 4 << ").\n\n";
    assert(locateFlip(bad, sentP) == pos && locateFlip(grid, sentP) == -1);

    mt19937_64 rng(29);
    for (int t = 0; t < 3000; ++t) {
        ull y = rng() >> (rng() % 64);
        assert(parityLoop(y) == __builtin_parityll(y) && parityFold(y) == __builtin_parityll(y) && table(y) == __builtin_parityll(y));
        ull z = rng();
        assert(parityFold(y ^ z) == (parityFold(y) ^ parityFold(z)));         // parity of an xor is the xor of the parities
        unsigned m = rng() & 0xFF, s = withParity(m);
        assert(looksIntact(s));
        int i = rng() % 9;
        assert(!looksIntact(s ^ (1u << i)));
        unsigned g = rng() & 0xFFFF;
        Parities pp = gridParities(g);
        int q = rng() % 16;
        assert(locateFlip(g ^ (1u << q), pp) == q);
    }
    cout << "Loop, fold and table agree with the builtin, and the checks found every single flipped bit in 3000 random cases.\n";
}
