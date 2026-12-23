#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<string> parts(n);
    for (auto& p : parts) cin >> p;
    sort(parts.begin(), parts.end());
    string best;
    bool first = true;
    do {
        string t;
        for (auto& p : parts) t += p;
        if (first || t < best) { best = t; first = false; }
    } while (next_permutation(parts.begin(), parts.end()));
    puts(best.c_str());
}
