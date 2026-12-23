#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> x(n), y(n);
    int distinct = 0, best = 0;
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
        bool seen = false;
        for (int j = 0; j < i; ++j) seen |= x[j] == x[i] && y[j] == y[i];
        distinct += !seen;
        if (x[i] < x[best] || (x[i] == x[best] && y[i] < y[best])) best = i;
    }
    cout << distinct << " " << x[best] << " " << y[best] << "\n";
}
