#include <bits/stdc++.h>
using namespace std;
// Moves every cup for real, one step at a time.
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> row(n);
    for (int i = 0; i < n; ++i) row[i] = i + 1;
    while (q--) {
        char kind;
        long long a, b;
        cin >> kind >> a;
        if (kind == 'S') {
            cin >> b;
            int tmp = row[a - 1];
            row[a - 1] = row[b - 1];
            row[b - 1] = tmp;
        } else {
            long long steps = a % n;
            for (long long s = 0; s < steps; ++s) {
                int first = row[0];
                for (int i = 0; i + 1 < n; ++i) row[i] = row[i + 1];
                row[n - 1] = first;
            }
        }
    }
    for (int i = 0; i < n; ++i) cout << row[i] << (i + 1 < n ? ' ' : '\n');
}
