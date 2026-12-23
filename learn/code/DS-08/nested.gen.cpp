#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = 1 + rng() % 25;
    bool big = rng() % 2;
    set<long long> pts;
    while ((int)pts.size() < 2 * n) pts.insert(big ? (long long)(rng() % 2000000001ULL) - 1000000000LL : (long long)(rng() % (3 * n + 1)));
    vector<long long> p(pts.begin(), pts.end());
    shuffle(p.begin(), p.end(), rng);
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << min(p[2 * i], p[2 * i + 1]) << ' ' << max(p[2 * i], p[2 * i + 1]) << "\n";
}
