#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    string s;
    cin >> s;
    for (int k = 0;; ++k) {
        string front(s.rbegin(), s.rbegin() + k), t = front + s;
        if (t == string(t.rbegin(), t.rend())) { cout << t << "\n"; break; }
    }
}
