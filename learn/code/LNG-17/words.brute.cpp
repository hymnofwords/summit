#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> w(n);
    for (auto& x : w) cin >> x;
    sort(w.begin(), w.end());
    string best;
    int most = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && w[j] == w[i]) ++j;
        if (j - i > most) { most = j - i; best = w[i]; }
        i = j;
    }
    cout << best << " " << most << "\n";
}
