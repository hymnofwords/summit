#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// numbers 1..n; replace two by their absolute difference until one is left, as small as possible
vector<pair<int, int>> reduceBoard(int n) {
    vector<pair<int, int>> ops;
    vector<int> board;
    for (int x = n; x >= 2; x -= 2) ops.push_back({x, x - 1}), board.push_back(1);   // neighbours give 1
    if (n % 2) board.push_back(1);                                                   // the number 1
    int zeros = 0;
    while (board.size() >= 2) {                        // two ones give 0
        ops.push_back({1, 1});
        board.pop_back(), board.pop_back();
        ++zeros;
    }
    int rest = board.size();                           // at most one 1 is left
    for (int i = 0; i < zeros; ++i)
        if (i + 1 < zeros + rest) ops.push_back({rest && i + 1 == zeros ? 1 : 0, 0});
    return ops;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    multiset<int> board;
    for (int i = 1; i <= n; ++i) board.insert(i);
    for (auto [a, b] : reduceBoard(n)) {
        auto i = board.find(a);
        if (i == board.end()) { cout << -1 << "\n"; return 0; }
        board.erase(i);
        auto j = board.find(b);
        if (j == board.end()) { cout << -1 << "\n"; return 0; }
        board.erase(j);
        board.insert(abs(a - b));
    }
    cout << (board.size() == 1 ? *board.begin() : -1) << "\n";
}
