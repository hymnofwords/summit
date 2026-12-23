#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s; cin >> s;
    string r = s;
    reverse(r.begin(), r.end());
    cout << r << ' ' << (s == r ? "YES" : "NO") << '\n';
}
