#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, best = 0;
    cin >> n;
    vector<string> w(n);
    for (auto& s : w) cin >> s;
    for (auto& a : w) {
        int c = 0;
        for (auto& b : w) {
            bool same = a.size() == b.size();
            for (char ch = 'a'; ch <= 'z'; ++ch) same = same && count(a.begin(), a.end(), ch) == count(b.begin(), b.end(), ch);
            c += same;
        }
        best = max(best, c);
    }
    cout << best << "\n";
}
