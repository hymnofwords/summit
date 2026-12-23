// LNG-08.01 Trace: step-by-step trace of closest.teach.cpp on [40, 15, 29, 10].
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> t = {40, 15, 29, 10};
    int n = (int)t.size();
    int best = INT_MAX;
    cout << "| Pair `(i, j)` | `t[i]` | `t[j]` | `gap = abs(t[i] - t[j])` | `best` after |\n";
    cout << "|---|---:|---:|---:|---:|\n";
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int gap = abs(t[i] - t[j]);
            string mark = "";
            if (gap < best) { best = gap; mark = " **new best**"; }
            cout << "| `(" << i << ", " << j << ")` | " << t[i] << " | " << t[j] << " | " << gap << " | " << best << mark << " |\n";
        }
    }
}
