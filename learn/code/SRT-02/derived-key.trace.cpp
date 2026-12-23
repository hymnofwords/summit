#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Five chores, exactly k = 2 go to Alice. Sorted by a - b, the first two are given to Alice.
int main() {
    vector<ll> a = {8, 3, 9, 4, 6}, b = {5, 7, 9, 10, 2};
    int k = 2, n = 5;
    vector<int> id(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) { return a[i] - b[i] < a[j] - b[j]; });
    ll total = accumulate(b.begin(), b.end(), 0LL);
    cout << "Everything on Bob costs " << total << ".\n\n";
    cout << "| order | chore | a (Alice) | b (Bob) | a - b | given to Alice? | total after |\n|---:|---:|---:|---:|---:|---|---:|\n";
    for (int t = 0; t < n; ++t) {
        int i = id[t];
        bool give = t < k;
        if (give) total += a[i] - b[i];
        cout << "| " << t + 1 << " | " << i + 1 << " | " << a[i] << " | " << b[i] << " | " << a[i] - b[i] << " | " << (give ? "yes" : "no") << " | " << total << " |\n";
    }
}
