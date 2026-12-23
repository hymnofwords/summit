#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    string s;
    cin >> n >> s;
    cout << count(s.begin(), s.end(), '1');
    for (int i = 0; i < n; ++i) if (s[i] == '1') cout << " " << i + 1;
    cout << "\n";
}
