#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    long long x;
    cin >> n >> x;
    vector<long long> w(n);
    for (auto& v : w) cin >> v;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    int best = n;
    do {                                           // greedy packing of every order contains an optimal one
        int rides = 0; long long load = x + 1;
        for (int i : p)
            if (load + w[i] <= x) load += w[i];
            else ++rides, load = w[i];
        best = min(best, rides);
    } while (next_permutation(p.begin(), p.end()));
    cout << best << "\n";
}
