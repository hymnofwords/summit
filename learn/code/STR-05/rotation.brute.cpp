#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    int best = 0;
    for (int i = 1; i < (int)s.size(); ++i)
        if (s.substr(i) + s.substr(0, i) < s.substr(best) + s.substr(0, best)) best = i;
    cout << best << "\n";
}
