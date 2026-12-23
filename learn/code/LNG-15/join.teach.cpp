#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> p(n);
    for (string& s : p) cin >> s;
    sort(p.begin(), p.end(), [](const string& a, const string& b) { return a + b > b + a; });
    if (p[0] == "0") { cout << "0\n"; return 0; }
    for (const string& s : p) cout << s;
    cout << "\n";
}
