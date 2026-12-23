#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), buf(n);
    for (auto& x : a) cin >> x;
    // [region snippet]
    long long inv = 0;
    for (int w = 1; w < n; w *= 2)                  // bottom-up: merge blocks of width w
        for (int l = 0; l + w < n; l += 2 * w) {
            int m = l + w, r = min(n, l + 2 * w), i = l, j = m, k = l;
            while (i < m && j < r) {
                if (a[j] < a[i]) inv += m - i, buf[k++] = a[j++];
                else buf[k++] = a[i++];
            }
            while (i < m) buf[k++] = a[i++];
            while (j < r) buf[k++] = a[j++];
            copy(buf.begin() + l, buf.begin() + r, a.begin() + l);
        }
    // [endregion]
    cout << inv << "\n";
}
