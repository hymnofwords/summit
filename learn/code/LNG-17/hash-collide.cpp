#include <bits/stdc++.h>
using namespace std;

struct SplitMix {
    size_t operator()(unsigned long long x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(x ^ (x >> 31));
    }
};

template <class M> size_t longest(const M& m) {
    size_t best = 0;
    for (size_t b = 0; b < m.bucket_count(); ++b) best = max(best, m.bucket_size(b));
    return best;
}

int main() {
    unordered_map<long long, int> probe;
    probe.reserve(100000);
    size_t buckets = probe.bucket_count();      // the library picked a prime
    unordered_map<long long, int> plain;
    unordered_map<long long, int, SplitMix> mixed;
    plain.reserve(100000);
    mixed.reserve(100000);
    for (long long k = 1; k <= 50000; ++k) {    // multiples of the bucket count: all equal modulo it
        plain[k * (long long)buckets] = 1;
        mixed[k * (long long)buckets] = 1;
    }
    cout << "buckets: " << buckets << "\n";
    cout << "keys: " << plain.size() << "\n";
    cout << "longest chain, library hash: " << longest(plain) << "\n";
    cout << "longest chain, mixed hash:   " << longest(mixed) << "\n";
}
