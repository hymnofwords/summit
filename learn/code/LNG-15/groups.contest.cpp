#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, best = 0;
    cin >> n;
    map<string, int> cnt;
    for (string w; cin >> w;) { ranges::sort(w); best = max(best, ++cnt[w]); }
    cout << best << "\n";
}
