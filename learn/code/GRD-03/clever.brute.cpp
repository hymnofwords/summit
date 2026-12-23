#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    vector<string> a(n);
    for (auto& s : a) cin >> s;
    sort(a.begin(), a.end());
    string best;
    do {
        string t;
        for (auto& s : a) t += s;
        best = max(best, t);
    } while (next_permutation(a.begin(), a.end()));
    cout << best << "\n";
}
