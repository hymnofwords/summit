#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<pair<int, int>> items = {{7, 1}, {3, 2}, {9, 0}, {3, 1}};      // (cost, node)
    priority_queue<pair<int, int>> big;                                   // default: largest pair first
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> small;
    for (auto p : items) { big.push(p); small.push(p); }
    cout << "| pop number | default heap | greater<> heap |\n|---:|---|---|\n";
    for (int i = 1; !big.empty(); ++i) {
        auto a = big.top(); big.pop();
        auto b = small.top(); small.pop();
        cout << "| " << i << " | (" << a.first << ", " << a.second << ") | (" << b.first << ", " << b.second << ") |\n";
    }
}
