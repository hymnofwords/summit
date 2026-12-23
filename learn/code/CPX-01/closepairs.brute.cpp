#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, d; cin >> n >> d;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long count = 0;
    for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) if (llabs(a[i] - a[j]) <= d) ++count;
    cout << count << "\n";
}
