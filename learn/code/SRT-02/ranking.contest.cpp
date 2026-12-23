#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    // [region snippet]
    vector<tuple<int, int, string>> t(n);                      // (-score, penalty, name) sorts best first with the right tie-breaks
    for (auto& [ns, p, name] : t) {
        int s;
        cin >> name >> s >> p;
        ns = -s;
    }
    sort(t.begin(), t.end());
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        auto& [ns, p, name] = t[i];
        if (i == 0 || ns != get<0>(t[i - 1]) || p != get<1>(t[i - 1])) rank = i + 1;
        cout << rank << ' ' << name << ' ' << -ns << ' ' << p << '\n';
    }
    // [endregion]
}
