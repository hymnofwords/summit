#include <bits/stdc++.h>
using namespace std;
int main() {
    int k, m;
    cin >> k >> m;
    // [region snippet]
    long long below = 0;
    for (int v = 1; v <= m; ++v) {
        long long upTo = 1;
        for (int i = 0; i < k; ++i) upTo *= v;
        cout << upTo - below << " ";
        below = upTo;
    }
    // [endregion]
    cout << "\n";
}
