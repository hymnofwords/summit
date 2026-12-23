#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while (cin >> s) {
        stack<char> st;
        bool ok = true;
        for (char c : s) {
            if (c == '(' || c == '[' || c == '{') { st.push(c); continue; }
            if (st.empty()) { ok = false; break; }
            char o = st.top();
            st.pop();
            if ((c == ')' && o != '(') || (c == ']' && o != '[') || (c == '}' && o != '{')) { ok = false; break; }
        }
        cout << (ok && st.empty() ? "yes" : "no") << "\n";
    }
}
