#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while (cin >> s) {
        string st;
        bool ok = true;
        for (char c : s) {
            if (c == '(' || c == '[' || c == '{') st += c;
            else if (st.empty()) { ok = false; break; }
            else {
                char o = st.back();
                st.pop_back();
                ok &= (c == ')' && o == '(') || (c == ']' && o == '[') || (c == '}' && o == '{');
            }
        }
        cout << (ok && st.empty() ? "yes" : "no") << "\n";
    }
}
