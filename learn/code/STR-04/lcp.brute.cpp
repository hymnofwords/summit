#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    vector<string> v;
    for (int i = 0; i < (int)s.size(); ++i) v.push_back(s.substr(i));
    sort(v.begin(), v.end());
    for (int i = 0; i + 1 < (int)v.size(); ++i) {
        int h = 0;
        while (h < (int)v[i].size() && h < (int)v[i + 1].size() && v[i][h] == v[i + 1][h]) ++h;
        cout << h << " ";
    }
    cout << "\n";
}
