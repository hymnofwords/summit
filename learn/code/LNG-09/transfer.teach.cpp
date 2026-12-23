#include <iostream>
#include <vector>
using namespace std;

// [region transfer]
// Pass by reference (long long&) modifies caller balances directly.
bool tryTransfer(long long& from, long long& to, long long amt) {
    if (amt < 0 || amt > from) return false;
    from -= amt;
    to += amt;
    return true;
}

// Pass by const reference avoids copying the vector AND blocks accidental edits.
long long totalBalance(const vector<long long>& bal) {
    long long sum = 0;
    for (long long x : bal) sum += x;
    return sum;
}
// [endregion]

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> bal(n);
    for (int i = 0; i < n; i++) cin >> bal[i];
    int ok = 0;
    for (int i = 0; i < q; i++) {
        int u, v;
        long long amt;
        cin >> u >> v >> amt;
        if (u != v && tryTransfer(bal[u], bal[v], amt)) ok++;
    }
    cout << ok << ' ' << totalBalance(bal) << '\n';
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << bal[i];
    cout << '\n';
}
