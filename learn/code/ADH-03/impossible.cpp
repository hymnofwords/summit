// ADH-03.04: show that something cannot be done, by parity, by counting and by colouring.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region flip-strip]
// A strip of 0/1 cells. One move flips two neighbouring cells. How few moves make every cell 0? -1 if it cannot be done.
// Each move changes the number of ones by -2, 0 or +2, so an odd number of ones can never reach 0.
// Otherwise every place between cell i and cell i+1 where the prefix has an odd number of ones must be crossed by a move.
int flipMoves(const string& s) {
    int ones = count(s.begin(), s.end(), '1');
    if (ones % 2 == 1) return -1;
    int moves = 0, parity = 0;
    for (size_t i = 0; i + 1 < s.size(); ++i) {
        parity ^= (s[i] == '1');
        moves += parity;                       // the boundary after cell i is crossed an odd number of times
    }
    return moves;
}
// [endregion]

// [region bfs-check]
// Ground truth for small strips: breadth-first search over all 2^n states.
int flipMovesBySearch(const string& s) {
    int n = s.size();
    int start = 0;
    for (int i = 0; i < n; ++i) start |= (s[i] == '1') << i;
    vector<int> dist(1 << n, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        if (x == 0) return dist[x];
        for (int i = 0; i + 1 < n; ++i) {
            int y = x ^ (3 << i);
            if (dist[y] < 0) { dist[y] = dist[x] + 1; q.push(y); }
        }
    }
    return -1;
}
// [endregion]

// [region count-test]
// An n by m grid with exactly a marks in every row and exactly b marks in every column.
// Counting the marks two ways gives n*a = m*b, and a mark per row cannot exceed the row length, so a <= m and b <= n.
bool marksPossible(int n, int m, int a, int b) {
    return (ll)n * a == (ll)m * b && a <= m && b <= n;
}
// [endregion]

// [region colour-balance]
// A board is a list of rows with '.' for a cell and '#' for a hole. Colour cell (r, c) by the parity of r + c.
// Every domino covers one cell of each colour, so a board with different numbers of the two colours cannot be tiled.
pair<int, int> colourCounts(const vector<string>& board) {
    int even = 0, odd = 0;
    for (size_t r = 0; r < board.size(); ++r)
        for (size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] == '.') ((r + c) % 2 == 0 ? even : odd)++;
    return {even, odd};
}
bool tileWithDominoes(vector<string>& board, int pos = 0) {          // exhaustive search, small boards only
    int R = board.size(), C = board[0].size();
    while (pos < R * C && board[pos / C][pos % C] != '.') ++pos;
    if (pos == R * C) return true;
    int r = pos / C, c = pos % C;
    if (c + 1 < C && board[r][c + 1] == '.') {
        board[r][c] = board[r][c + 1] = '#';
        bool ok = tileWithDominoes(board, pos + 1);
        board[r][c] = board[r][c + 1] = '.';
        if (ok) return true;
    }
    if (r + 1 < R && board[r + 1][c] == '.') {
        board[r][c] = board[r + 1][c] = '#';
        bool ok = tileWithDominoes(board, pos + 1);
        board[r][c] = board[r + 1][c] = '.';
        if (ok) return true;
    }
    return false;
}
// [endregion]

static bool gridExists(int n, int m, int a, int b) {       // brute force over every 0/1 grid, n * m <= 16
    for (int bitsAll = 0; bitsAll < (1 << (n * m)); ++bitsAll) {
        vector<int> row(n, 0), col(m, 0);
        for (int i = 0; i < n * m; ++i)
            if ((bitsAll >> i) & 1) { ++row[i / m]; ++col[i % m]; }
        if (all_of(row.begin(), row.end(), [&](int x) { return x == a; }) && all_of(col.begin(), col.end(), [&](int x) { return x == b; })) return true;
    }
    return false;
}

int main() {
    cout << "| strip | ones | fewest moves |\n|---|---:|---:|\n";
    for (string s : {"0110", "1001", "10101", "0101001", "0101101", "111111", "100000001"}) {
        int m = flipMoves(s);
        cout << "| " << s << " | " << count(s.begin(), s.end(), '1') << " | " << (m < 0 ? string("impossible") : to_string(m)) << " |\n";
        assert(m == flipMovesBySearch(s));
    }
    assert(flipMoves("0110") == 1 && flipMoves("1001") == 3 && flipMoves("10101") == -1 && flipMoves("0101001") == -1 && flipMoves("0101101") == 4 && flipMoves("111111") == 3 && flipMoves("100000001") == 8);
    cout << "\n";

    vector<string> board(8, string(8, '.'));
    board[0][0] = board[7][7] = '#';
    auto cc = colourCounts(board);
    cout << "8 by 8 board with two opposite corners removed: " << cc.first << " cells of one colour and " << cc.second << " of the other, so no domino tiling exists.\n\n";
    assert(cc.first == 30 && cc.second == 32);
    vector<string> islands = {"...##."};
    auto ic = colourCounts(islands);
    vector<string> work = islands;
    cout << "The strip \"...##.\" has " << ic.first << " and " << ic.second << " cells of the two colours, yet tiling it is " << (tileWithDominoes(work) ? "possible" : "impossible") << ": balanced colours are necessary but not enough.\n\n";
    assert(ic.first == 2 && ic.second == 2 && !tileWithDominoes(work));

    cout << "| n | m | a | b | n*a = m*b | can exist |\n|---:|---:|---:|---:|:-:|:-:|\n";
    for (auto t : vector<array<int, 4>>{{4, 6, 3, 2}, {3, 5, 2, 1}, {2, 4, 2, 1}, {3, 3, 3, 3}, {3, 3, 4, 4}}) {
        cout << "| " << t[0] << " | " << t[1] << " | " << t[2] << " | " << t[3] << " | " << ((ll)t[0] * t[2] == (ll)t[1] * t[3] ? "yes" : "no") << " | " << (marksPossible(t[0], t[1], t[2], t[3]) ? "yes" : "no") << " |\n";
    }
    cout << "\n";

    mt19937 rng(37);
    for (int t = 0; t < 2000; ++t) {
        int n = 1 + rng() % 11;
        string s(n, '0');
        for (char& ch : s) ch = (rng() % 2) ? '1' : '0';
        assert(flipMoves(s) == flipMovesBySearch(s));
    }
    for (int n = 1; n <= 4; ++n)
        for (int m = 1; m <= 4; ++m) {
            if (n * m > 16) continue;
            for (int a = 0; a <= m; ++a)
                for (int b = 0; b <= n; ++b) assert(marksPossible(n, m, a, b) == gridExists(n, m, a, b));
        }
    for (int t = 0; t < 400; ++t) {
        int R = 1 + rng() % 4, C = 1 + rng() % 4;
        vector<string> b(R, string(C, '.'));
        for (auto& row : b)
            for (char& ch : row) if (rng() % 4 == 0) ch = '#';
        auto cnt = colourCounts(b);
        vector<string> copy = b;
        if (cnt.first != cnt.second) assert(!tileWithDominoes(copy));
    }
    cout << "The flip formula matched a full search on 2000 random strips, the counting test matched brute force on every grid up to 16 cells, and unbalanced boards were never tileable.\n";
}
