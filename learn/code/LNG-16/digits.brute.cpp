#include <bits/stdc++.h>
using namespace std;

int main() {
    string t;
    while (cin >> t) {
        int s = 0;
        for (char c : t) s += c - '0';
        cout << s << "\n";
    }
}
