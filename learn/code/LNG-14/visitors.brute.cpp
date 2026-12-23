#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i] >> b[i];
    int best = 0;
    for (int i = 0; i < n; ++i) {          // the maximum is reached when somebody enters
        int here = 0;
        for (int j = 0; j < n; ++j) here += a[j] <= a[i] && a[i] < b[j];
        best = max(best, here);
    }
    cout << best << "\n";
}
