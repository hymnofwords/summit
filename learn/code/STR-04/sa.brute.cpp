#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    vector<pair<string, int>> v;
    for (int i = 0; i < (int)s.size(); ++i) v.push_back({s.substr(i), i});
    sort(v.begin(), v.end());
    for (auto& p : v) cout << p.second << " ";
    cout << "\n";
}
