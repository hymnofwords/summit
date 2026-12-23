#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> original(n), claimed(n);
    for (auto& x : original) cin >> x;
    for (auto& x : claimed) cin >> x;
    auto bad = is_sorted_until(claimed.begin(), claimed.end());
    if (bad != claimed.end()) {
        cout << "NOT SORTED " << (bad - claimed.begin()) + 1 << "\n";
        return 0;
    }
    multiset<long long> a(original.begin(), original.end()), b(claimed.begin(), claimed.end());
    cout << (a == b ? "OK" : "DIFFERENT NUMBERS") << "\n";
}
