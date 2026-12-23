#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    cin >> n;
    set<pair<int, int>> cells;
    while (n--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        for (int x = a; x < c; ++x)
            for (int y = b; y < d; ++y) cells.insert({x, y});
    }
    cout << cells.size() << "\n";
}
