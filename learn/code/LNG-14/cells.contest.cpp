#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    set<pair<int, int>> s;
    while (n--) { int x, y; cin >> x >> y; s.emplace(x, y); }
    cout << s.size() << " " << s.begin()->first << " " << s.begin()->second << "\n";
}
