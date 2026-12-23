#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    multiset<long long> m;
    for (long long x; n--;) { cin >> x; m.insert(x); }
    auto it = m.begin();
    cout << *it << " ";
    advance(it, (m.size() - 1) / 2);
    cout << *it << "\n";
}
