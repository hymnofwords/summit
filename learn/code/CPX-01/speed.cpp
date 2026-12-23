#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }
static volatile long long sink;

int main() {
    mt19937 rng(9);
    cout << left << setw(46) << "operation" << right << setw(22) << "million per second" << "\n";
    auto row = [](const char* name, double count, double seconds) {
        cout << left << setw(46) << name << right << setw(22) << fixed << setprecision(0) << count / seconds / 1e6 << "\n";
    };
    {   // 1. a dependent chain of additions and xors
        const long long N = 400000000;
        auto t = Clock::now();
        unsigned long long x = 1;
        for (long long i = 0; i < N; ++i) x += (x >> 3) ^ (unsigned long long)i;
        sink = (long long)x;
        row("add / xor in a loop", (double)N, since(t));
    }
    {   // 2. reading an array front to back
        const int N = 20000000;
        vector<int> a(N);
        for (int& v : a) v = (int)(rng() & 255);
        auto t = Clock::now();
        long long total = 0;
        for (int pass = 0; pass < 10; ++pass) for (int i = 0; i < N; ++i) total += a[i] ^ pass;
        sink = total;
        row("array read, front to back", 10.0 * N, since(t));
    }
    {   // 3. following random links in a 64 MiB array (every step is a cache miss)
        const int N = 1 << 24;
        vector<int> next(N);
        iota(next.begin(), next.end(), 0);
        shuffle(next.begin(), next.end(), rng);
        const long long HOPS = 20000000;
        auto t = Clock::now();
        int at = 0;
        for (long long i = 0; i < HOPS; ++i) at = next[at];
        sink = at;
        row("array read, random place (64 MiB)", (double)HOPS, since(t));
    }
    {   // 4. 64-bit remainder with a modulus that is only known at run time
        const long long N = 100000000;
        long long m = 1000000007LL + (long long)(rng() & 1);
        auto t = Clock::now();
        long long x = 123456789;
        for (long long i = 0; i < N; ++i) x = (x * 31 + i) % m;
        sink = x;
        row("x * 31 + i, then % m (run-time m)", (double)N, since(t));
    }
    {   // 5. push_back into a vector that starts empty
        const int N = 20000000;
        auto t = Clock::now();
        vector<int> v;
        for (int i = 0; i < N; ++i) v.push_back(i);
        sink = v.back();
        row("vector push_back", (double)N, since(t));
    }
    {   // 6. sorting: count element comparisons as n log2 n
        const int N = 2000000;
        vector<int> a(N);
        for (int& v : a) v = (int)rng();
        auto t = Clock::now();
        sort(a.begin(), a.end());
        sink = a[N / 2];
        row("sort, counted as n log2 n steps", (double)N * log2((double)N), since(t));
    }
    {   // 7. unordered_set insert
        const int N = 1000000;
        auto t = Clock::now();
        unordered_set<int> s;
        for (int i = 0; i < N; ++i) s.insert((int)rng());
        sink = (long long)s.size();
        row("unordered_set insert", (double)N, since(t));
    }
    {   // 8. set insert
        const int N = 1000000;
        auto t = Clock::now();
        set<int> s;
        for (int i = 0; i < N; ++i) s.insert((int)rng());
        sink = (long long)s.size();
        row("set insert", (double)N, since(t));
    }
    {   // 9. map<string, int> insert of short strings
        const int N = 300000;
        vector<string> keys(N);
        for (auto& k : keys) { k = to_string(rng()); }
        auto t = Clock::now();
        map<string, int> m;
        for (auto& k : keys) ++m[k];
        sink = (long long)m.size();
        row("map<string, int> update", (double)N, since(t));
    }
}
