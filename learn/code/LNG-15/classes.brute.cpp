#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> s(n);
    vector<int> g(n), p(n);
    for (int i = 0; i < n; ++i) cin >> s[i] >> g[i] >> p[i];
    for (int grade = 0; grade <= 9; ++grade)
        for (int pts = 9; pts >= 0; --pts)
            for (int i = 0; i < n; ++i)
                if (g[i] == grade && p[i] == pts) cout << s[i] << "\n";
}
