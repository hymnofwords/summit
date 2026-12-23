// Check with digits in a string, so no type can be too small.
#include <bits/stdc++.h>
using namespace std;
string twice(const string& s) {
    string out; int carry = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) { int d = (s[i] - '0') * 2 + carry; out += char('0' + d % 10); carry = d / 10; }
    if (carry) out += char('0' + carry);
    reverse(out.begin(), out.end());
    return out;
}
bool less_(const string& a, const string& b) { return a.size() != b.size() ? a.size() < b.size() : a < b; }
int main() {
    string a, p; cin >> a >> p;
    int days = 0;
    while (less_(a, p)) { a = twice(a); days++; }
    cout << days << "\n";
}
