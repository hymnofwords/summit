#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> words(n);
    for (string& w : words) { cin >> w; sort(w.begin(), w.end()); }
    sort(words.begin(), words.end());
    int best = 0, run = 0;
    for (int i = 0; i < n; ++i) {
        run = (i > 0 && words[i] == words[i - 1]) ? run + 1 : 1;
        best = max(best, run);
    }
    cout << best << "\n";
}
