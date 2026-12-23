// LNG-08.05 Trace: window-by-window trace on [4, 1, 7, 2, 5, 6] with k = 3.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> a = {4, 1, 7, 2, 5, 6};
    int n = (int)a.size(), k = 3;
    int bestSum = -1;
    cout << "| `start` (0-based) | 0-based `[l, r]` | 1-based `[L, R]` | Values | `sum` | `bestSum` |\n";
    cout << "|---:|---|---|---|---:|---:|\n";
    for (int s = 0; s <= n - k; s++) {
        int sum = 0;
        string vals;
        for (int j = s; j < s + k; j++) {
            sum += a[j];
            vals += (j > s ? " + " : "") + to_string(a[j]);
        }
        string mark;
        if (sum > bestSum) { bestSum = sum; mark = " **new best**"; }
        cout << "| " << s << " | `[" << s << ", " << (s + k - 1) << "]` | `[" << (s + 1) << ", " << (s + k) << "]` | " << vals << " | " << sum << " | " << bestSum << mark << " |\n";
    }
}
