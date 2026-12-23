// LNG-04.07 Check: multiplication on paper, digit by digit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b; cin >> a >> b;
    bool neg = false;
    for (string* s : {&a, &b}) if ((*s)[0] == '-') { neg = !neg; s->erase(0, 1); }
    int n = a.size(), m = b.size();
    vector<int> d(n + m, 0);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) d[i + j] += (a[n - 1 - i] - '0') * (b[m - 1 - j] - '0');
    for (int i = 0; i + 1 < n + m; i++) { d[i + 1] += d[i] / 10; d[i] %= 10; }
    while (d.size() > 1 && d.back() == 0) d.pop_back();
    if (neg && !(d.size() == 1 && d[0] == 0)) cout << '-';
    for (int i = (int)d.size() - 1; i >= 0; i--) cout << d[i];
    cout << "\n";
}
