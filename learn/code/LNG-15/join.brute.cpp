#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> p(n);
    for (auto& s : p) cin >> s;
    sort(p.begin(), p.end());
    string best;
    do {
        string r;
        for (auto& s : p) r += s;
        best = max(best, r);            // all joins have the same length
    } while (next_permutation(p.begin(), p.end()));
    size_t k = best.find_first_not_of('0');
    cout << (k == string::npos ? "0" : best.substr(k)) << "\n";
}
