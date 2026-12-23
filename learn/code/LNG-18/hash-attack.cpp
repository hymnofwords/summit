#include <bits/stdc++.h>
using namespace std;

static long long comparisons = 0;                     // how many times two keys were compared
struct Key {
    unsigned long long v;
    bool operator==(const Key& o) const { ++comparisons; return v == o.v; }
};
struct Plain {                                        // what libstdc++ does for integers: the value itself
    size_t operator()(const Key& k) const noexcept { return (size_t)k.v; }
};
struct Mixed {
    size_t operator()(const Key& k) const noexcept {
        unsigned long long x = k.v + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return (size_t)(x ^ (x >> 31));
    }
};

template <class H> long long cost(const vector<unsigned long long>& keys) {
    comparisons = 0;
    unordered_map<Key, int, H> m;
    for (auto k : keys) m[Key{k}] = 1;
    for (auto k : keys) m.find(Key{k});
    return comparisons;
}

int main() {
    const int N = 20000;
    size_t target;
    {   // ask the library how many buckets it will have after N insertions
        unordered_map<unsigned long long, int> probe;
        for (int i = 0; i < N; ++i) probe[i] = 1;
        target = probe.bucket_count();
    }
    vector<unsigned long long> easy, hostile;
    for (int i = 1; i <= N; ++i) {
        easy.push_back(i);
        hostile.push_back((unsigned long long)i * target);
    }
    cout << "N = " << N << " keys, final bucket count " << target << "\n";
    cout << "comparisons, keys 1..N, plain hash:             " << cost<Plain>(easy) << "\n";
    cout << "comparisons, multiples of the count, plain:     " << cost<Plain>(hostile) << "\n";
    cout << "comparisons, multiples of the count, mixed:     " << cost<Mixed>(hostile) << "\n";
}
