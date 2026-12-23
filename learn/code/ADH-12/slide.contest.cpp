#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// sliding tiles on an n x m tray, 0 is the hole: can the board reach 1, 2, ..., then the hole?
bool solvable(int n, int m, vector<int> board) {
    int size = n * m, hole = 0;
    for (int i = 0; i < size; ++i)
        if (board[i] == 0) hole = i, board[i] = size;           // treat the hole as the largest tile
    int distance = (n - 1 - hole / m) + (m - 1 - hole % m);     // moves the hole still has to make
    int swaps = 0;
    for (int i = 0; i < size; ++i)
        while (board[i] != i + 1) swap(board[i], board[board[i] - 1]), ++swaps;
    return swaps % 2 == distance % 2;                           // every move flips both parities
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> b(n * m);
    for (int& x : b) cin >> x;
    cout << (solvable(n, m, b) ? "YES" : "NO") << "\n";
}
