#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    set<ll> s{0};
    while (n--) {
        ll x;
        cin >> x;
        set<ll> more = s;
        for (ll v : s) more.insert(v ^ x);
        s = more;
    }
    cout << s.size() << " " << *s.rbegin() << "\n";
}
