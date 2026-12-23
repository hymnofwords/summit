// LNG-03.05 A line that ends in \r\n keeps the \r after getline.
#include <bits/stdc++.h>
using namespace std;

int main() {
    istringstream in("YES\r\nNO\r\n");
    // [region carriage]
    string s;
    while (getline(in, s)) {
        cout << s.size() << (s == "YES" ? " equal to YES" : " not equal to YES");
        if (!s.empty() && s.back() == '\r') s.pop_back();      // drop the extra character
        cout << ", then " << s.size() << (s == "YES" ? " equal to YES" : " not equal to YES") << "\n";
    }
    // [endregion]
}
