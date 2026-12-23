#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// arrange the numbers so that their concatenation is largest
string largestConcatenation(vector<string> a) {
    sort(a.begin(), a.end(), [](const string& x, const string& y) { return x + y > y + x; });
    string out;
    for (auto& s : a) out += s;
    return out;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<string> a(n);
    for (auto& s : a) cin >> s;
    cout << largestConcatenation(a) << "\n";
}
