// BITS-01.05: what xor can do that the other operators cannot.
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

// [region one-unpaired]
// Every value appears twice except one. Pairs cancel (x ^ x = 0), and 0 changes nothing, so the xor of all is the odd one out.
ull oneUnpaired(const vector<ull>& a) {
    ull x = 0;
    for (ull v : a) x ^= v;
    return x;
}
// [endregion]

// [region two-unpaired]
// Two different values appear once, all the others twice. The xor of everything is u ^ v, which is not zero,
// so some bit differs between u and v. Split the numbers by that bit and solve each half as above.
pair<ull, ull> twoUnpaired(const vector<ull>& a) {
    ull all = 0;
    for (ull v : a) all ^= v;
    ull bit = all & (0 - all);                    // the lowest bit where u and v differ
    ull u = 0, v = 0;
    for (ull w : a) {
        if (w & bit) u ^= w;
        else v ^= w;
    }
    return {min(u, v), max(u, v)};
}
// [endregion]

// [region add-without-plus]
// xor is addition without carries; (a & b) << 1 holds the carries. Repeat until nothing is left to carry.
ull addWithBits(ull a, ull b) {
    while (b) {
        ull carry = (a & b) << 1;
        a ^= b;
        b = carry;
    }
    return a;
}
// [endregion]

// [region xor-up-to]
// x_0 ^ x_1 ^ ... ^ x_n of the numbers 0 .. n, in O(1): the answer repeats with period 4.
ull xorUpTo(ull n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}
// [endregion]

// [region swap-xor]
// Swap two different variables without a temporary. Calling it with the same variable twice sets it to zero.
void swapXor(ull& a, ull& b) {
    a ^= b;
    b ^= a;
    a ^= b;
}
// [endregion]

static string bits(ull x, int w) { string s; for (int i = w - 1; i >= 0; --i) s += ((x >> i) & 1) ? '1' : '0'; return s; }

int main() {
    vector<ull> a = {7, 3, 9, 3, 7, 12, 9};
    cout << "| step | value | running xor | binary |\n|---:|---:|---:|---|\n";
    ull run = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        run ^= a[i];
        cout << "| " << i + 1 << " | " << a[i] << " | " << run << " | " << bits(run, 4) << " |\n";
    }
    cout << "\nThe value that has no partner is " << oneUnpaired(a) << ".\n\n";
    assert(oneUnpaired(a) == 12 && run == 12);

    vector<ull> b = {5, 8, 5, 2, 8, 11, 2, 6};
    ull all = 0;
    for (ull v : b) all ^= v;
    ull low = all & (0 - all);
    cout << "All eight values xor to " << all << " = " << bits(all, 4) << ". Its lowest one bit is " << low << ", so split by bit 0:\n\n| group | members | xor |\n|---|---|---:|\n";
    {
        vector<ull> g1, g2;
        ull x1 = 0, x2 = 0;
        for (ull w : b) { if (w & low) { g1.push_back(w); x1 ^= w; } else { g2.push_back(w); x2 ^= w; } }
        auto list = [](const vector<ull>& g) { string s; for (ull w : g) s += to_string(w) + " "; return s; };
        cout << "| bit 0 is one | " << list(g1) << "| " << x1 << " |\n| bit 0 is zero | " << list(g2) << "| " << x2 << " |\n\n";
    }
    auto pr = twoUnpaired(b);
    assert(pr.first == 6 && pr.second == 11);
    cout << "The two unpaired values are " << pr.first << " and " << pr.second << ".\n\n";

    cout << "| a | b | a ^ b (sum without carries) | (a & b) << 1 (carries) | a + b |\n|---:|---:|---:|---:|---:|\n";
    for (auto p : vector<pair<ull, ull>>{{5, 3}, {12, 7}, {45, 27}}) {
        cout << "| " << p.first << " | " << p.second << " | " << (p.first ^ p.second) << " | " << ((p.first & p.second) << 1) << " | " << addWithBits(p.first, p.second) << " |\n";
        assert(addWithBits(p.first, p.second) == p.first + p.second);
    }
    cout << "\n| n | 0 ^ 1 ^ ... ^ n | n mod 4 |\n|---:|---:|---:|\n";
    {
        ull acc = 0;
        for (ull n = 0; n <= 9; ++n) {
            acc ^= n;
            cout << "| " << n << " | " << acc << " | " << n % 4 << " |\n";
            assert(acc == xorUpTo(n));
        }
    }
    ull p = 25, q = 6;
    swapXor(p, q);
    cout << "\nAfter swapXor(25, 6) the values are " << p << " and " << q << ". Calling swapXor(x, x) turns x into ";
    ull z = 99;
    swapXor(z, z);
    cout << z << ".\n\n";
    assert(p == 6 && q == 25 && z == 0);

    mt19937_64 rng(17);
    for (int t = 0; t < 3000; ++t) {
        int pairs = rng() % 6;
        set<ull> used;
        vector<ull> arr;
        while ((int)used.size() < pairs + 2) used.insert(rng() % 1000);
        vector<ull> vals(used.begin(), used.end());
        for (int i = 0; i < pairs; ++i) { arr.push_back(vals[i]); arr.push_back(vals[i]); }
        shuffle(arr.begin(), arr.end(), rng);
        vector<ull> one = arr; one.push_back(vals[pairs]);
        shuffle(one.begin(), one.end(), rng);
        assert(oneUnpaired(one) == vals[pairs]);
        vector<ull> two = arr; two.push_back(vals[pairs]); two.push_back(vals[pairs + 1]);
        shuffle(two.begin(), two.end(), rng);
        auto r = twoUnpaired(two);
        assert(r.first == min(vals[pairs], vals[pairs + 1]) && r.second == max(vals[pairs], vals[pairs + 1]));
        ull m1 = rng() >> 2, m2 = rng() >> 2;
        assert(addWithBits(m1, m2) == m1 + m2);
        ull n = rng() % 100000, acc = 0;
        for (ull i = 0; i <= n; i += 1) acc ^= i;
        assert(acc == xorUpTo(n));
    }
    cout << "The three xor tricks matched direct computation on 3000 random cases.\n";
}
