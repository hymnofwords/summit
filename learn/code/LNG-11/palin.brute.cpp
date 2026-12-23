#include <iostream>
#include <string>
using namespace std;

int main() {
    string s; cin >> s;
    string r;
    for (int i = (int)s.size() - 1; i >= 0; i--) r.push_back(s[i]);
    cout << r << ' ' << (s == r ? "YES" : "NO") << '\n';
}
