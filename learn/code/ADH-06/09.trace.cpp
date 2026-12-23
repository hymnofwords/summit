#include <bits/stdc++.h>
using namespace std;
int main() {
    set<pair<int, int>> p{{1, 0}, {3, 2}, {4, 4}, {5, 2}, {7, 0}};
    int s = p.begin()->first + p.rbegin()->first;
    cout << "Points (1,0) (3,2) (4,4) (5,2) (7,0). Leftmost x = " << p.begin()->first << ", rightmost x = " << p.rbegin()->first << ", so twice the axis is " << s << ".\n\n";
    cout << "| Point | Partner it needs | Present? |\n|---|---|---|\n";
    for (auto [x, y] : p) cout << "| (" << x << ", " << y << ") | (" << s - x << ", " << y << ") | " << (p.count({s - x, y}) ? "yes" : "no") << " |\n";
}
