// Real bouncing, in half steps (all positions doubled), one tick at a time.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int len, n;
    cin >> len >> n;
    vector<int> x(n), v(n);
    vector<bool> gone(n);
    for (int i = 0; i < n; ++i) {
        char d;
        cin >> x[i] >> d;
        x[i] *= 2;
        v[i] = d == 'L' ? -1 : 1;
    }
    int left = n;
    for (int tick = 0;; ++tick) {
        vector<int> fell;
        for (int i = 0; i < n; ++i)
            if (!gone[i] && ((x[i] == 0 && v[i] < 0) || (x[i] == 2 * len && v[i] > 0)))
                gone[i] = true, fell.push_back(i + 1), --left;
        if (left == 0) {
            cout << tick / 2;
            for (int f : fell) cout << ' ' << f;
            cout << '\n';
            return 0;
        }
        for (int i = 0; i < n; ++i)                       // two on one spot turn round
            for (int j = i + 1; j < n; ++j)
                if (!gone[i] && !gone[j] && x[i] == x[j]) swap(v[i], v[j]);
        for (int i = 0; i < n; ++i)
            if (!gone[i]) x[i] += v[i];
    }
}
