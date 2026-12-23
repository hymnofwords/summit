#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    if (!(cin >> n)) return 0;
    vector<long long> d;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0) {
            d.push_back(i);
            if (i * i != n) d.push_back(n / i);
        }
    sort(d.begin(), d.end());
    long long s = accumulate(d.begin(), d.end(), 0LL);
    for (size_t k = 0; k < d.size(); ++k) cout << d[k] << (k + 1 < d.size() ? ' ' : '\n');
    cout << d.size() << " " << s << "\n";
    return 0;
}
