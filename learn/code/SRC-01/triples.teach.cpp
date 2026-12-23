#include <bits/stdc++.h>
using namespace std;

// Count triples of positions i < j < k whose values add up to the target.
int main() {
    int n;
    long long target;
    cin >> n >> target;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    long long count = 0;                                  // up to about 4.5 million for n = 300
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k)
                if (a[i] + a[j] + a[k] == target) ++count;   // the sum can reach 3 * 10^9: 64 bits
    cout << count << "\n";
}
