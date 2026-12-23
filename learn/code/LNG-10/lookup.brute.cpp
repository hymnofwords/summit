// Reference for lookup.*: stores the values in a map from index to value, so there is no indexing at all.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    map<long long, int> m;
    for (int i = 0; i < n; i++) cin >> m[i];
    int q; cin >> q;
    while (q--) {
        long long i; cin >> i;
        auto it = m.find(i);
        if (it == m.end()) cout << "index " << i << " is outside 0.." << n - 1 << "\n"; else cout << it->second << "\n";
    }
}
