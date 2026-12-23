#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    cin >> s;
    int n = s.size();
    string t = s;
    int changes = 0;
    for (int i = 0; i < n / 2; ++i) {
        int j = n - 1 - i;
        changes += s[i] != s[j];
        t[i] = t[j] = min(s[i], s[j]);
    }
    printf("%d\n%s\n", changes, t.c_str());
}
