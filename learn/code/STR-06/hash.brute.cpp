#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    int q;
    cin >> s >> q;
    while (q--) {
        int a, la, b, lb;
        cin >> a >> la >> b >> lb;
        int c = s.substr(a, la).compare(s.substr(b, lb));
        cout << (c < 0 ? -1 : c > 0) << "\n";
    }
}
