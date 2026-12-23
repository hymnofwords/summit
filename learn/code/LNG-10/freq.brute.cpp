// Reference for freq.*: sorts, then answers each question by direct comparison (O(n^2) where natural).
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> a(n); for (auto& x : a) cin >> x;
    sort(a.begin(), a.end());
    int distinct = 0; for (int i = 0; i < n; i++) if (i == 0 || a[i] != a[i - 1]) distinct++;
    int mode = a[0], best = 0;
    for (int i = 0; i < n; i++) { int c = 0; for (int j = 0; j < n; j++) c += a[j] == a[i]; if (c > best || (c == best && a[i] < mode)) { best = c; mode = a[i]; } }
    int mex = 0; while (find(a.begin(), a.end(), mex) != a.end()) mex++;
    long long pairs = 0; for (int i = 0; i + 1 < n; ) { if (a[i] == a[i + 1]) { pairs++; i += 2; } else i++; }
    cout << distinct << "\n" << mode << " " << best << "\n" << mex << "\n" << pairs << "\n";
    for (int i = 0; i < n; i++) cout << a[i] << (i + 1 < n ? " " : "\n");
}
