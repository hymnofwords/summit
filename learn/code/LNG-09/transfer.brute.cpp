#include <iostream>
#include <vector>
using namespace std;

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
        if (u != v && amt >= 0 && amt <= bal[u]) {
            bal[u] -= amt;
            bal[v] += amt;
            ok++;
        }
    }
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += bal[i];
    cout << ok << ' ' << sum << '\n';
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << bal[i];
    cout << '\n';
}
