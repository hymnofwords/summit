#include <iostream>
#include <vector>
using namespace std;

// [region transfer]
void doTransfer(long long& from, long long& to, long long amt, int& ok) {
    if (amt >= 0 && amt <= from) {
        from -= amt;
        to += amt;
        ok++;
    }
}
// [endregion]

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> bal(n);
    for (long long& x : bal) cin >> x;
    int ok = 0;
    while (q--) {
        int u, v;
        long long amt;
        cin >> u >> v >> amt;
        if (u != v) doTransfer(bal[u], bal[v], amt, ok);
    }
    long long sum = 0;
    for (long long x : bal) sum += x;
    cout << ok << ' ' << sum << '\n';
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << bal[i];
    cout << '\n';
}
