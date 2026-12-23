#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 25;
    bool tall = rng() % 2;   // clearances 150..300 cm, or tiny values 1..5 with many ties
    auto height = [&]() -> long long { return tall ? 150 + (long long)(rng() % 151) : 1 + (long long)(rng() % 5); };
    vector<long long> h(n);
    for (auto& v : h) v = height();
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << h[i] << (i + 1 < n ? ' ' : '\n');
    int q = 1 + rng() % 40;
    cout << q << "\n";
    // "leave" may only name a taken spot, so the generator replays the parking rule to know which spots are taken.
    vector<bool> taken(n, false);
    for (int t = 0; t < q; t++) {
        vector<int> busy;
        for (int i = 0; i < n; i++) if (taken[i]) busy.push_back(i);
        if (!busy.empty() && rng() % 3 == 0) {
            int i = busy[rng() % busy.size()];
            taken[i] = false;
            cout << "leave " << i << "\n";
        } else {
            long long x = height();
            int p = rng() % n;
            for (int i = p; i < n; i++) if (!taken[i] && h[i] >= x) { taken[i] = true; break; }
            cout << "arrive " << x << ' ' << p << "\n";
        }
    }
}
