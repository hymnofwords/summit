#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> p(n), at(n), next(n);
    for (int& x : p) cin >> x, --x;
    iota(at.begin(), at.end(), 0);
    long long steps = 0;
    while (true) {
        for (int i = 0; i < n; ++i) next[i] = p[at[i]];
        at = next;
        ++steps;
        if (is_sorted(at.begin(), at.end())) break;
    }
    cout << steps % 1000000007 << "\n";
}
