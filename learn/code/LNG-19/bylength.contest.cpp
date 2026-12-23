#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    vector<string> w(n);
    for (auto& s : w) { char b[64]; scanf("%63s", b); s = b; }
    stable_sort(w.begin(), w.end(), [](const string& a, const string& b) { return a.size() < b.size(); });
    for (auto& s : w) puts(s.c_str());
    // [endregion]
}
