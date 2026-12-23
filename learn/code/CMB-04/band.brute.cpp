#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, d;
    cin >> n >> d;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    long long count = 0;
    do {
        bool ok = true;
        for (int i = 0; i < n; ++i) ok &= abs(p[i] - (i + 1)) <= d;
        count += ok;
    } while (next_permutation(p.begin(), p.end()));
    cout << count << "\n";
}
