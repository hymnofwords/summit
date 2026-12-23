#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> p(n);
    for (auto& s : p) cin >> s;
    ranges::sort(p, [](auto& a, auto& b) { return a + b > b + a; });
    string r;
    for (auto& s : p) r += s;
    cout << (r[0] == '0' ? "0" : r) << "\n";
}
