// LNG-12 compiled & assert-tested snippets for all 6 sections.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// [region read-char-grid]
vector<string> readCharGrid(istream& in, int H, int W) {
    vector<string> g(H);
    for (int r = 0; r < H; ++r) {
        in >> g[r];
        assert((int)g[r].size() == W);
    }
    return g;
}
// [endregion]

// [region read-line-grid]
vector<string> readLineGrid(istream& in, int H) {
    vector<string> g(H);
    // Start at the first row. After reading H and W, discard the header tail once.
    for (int r = 0; r < H; ++r) {
        getline(in, g[r]);
        if (!g[r].empty() && g[r].back() == '\r') g[r].pop_back();
    }
    return g;
}
// [endregion]

// [region read-int-grid]
vector<vector<int>> readIntGrid(istream& in, int H, int W) {
    vector<vector<int>> g(H, vector<int>(W));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            in >> g[r][c];
    return g;
}
// [endregion]

// [region find-symbol]
pair<int, int> findCell(const vector<string>& g, char target) {
    int H = (int)g.size(), W = H ? (int)g[0].size() : 0;
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            if (g[r][c] == target) return {r, c};
    return {-1, -1};
}
// [endregion]

// [region row-col-sums]
pair<vector<long long>, vector<long long>> rowAndColSums(const vector<vector<int>>& g) {
    int H = (int)g.size(), W = H ? (int)g[0].size() : 0;
    vector<long long> rowSum(H, 0), colSum(W, 0);
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            rowSum[r] += g[r][c];
            colSum[c] += g[r][c];
        }
    }
    return {rowSum, colSum};
}
// [endregion]

// [region diagonals]
pair<long long, long long> diagSums(const vector<vector<int>>& g) {
    int n = (int)g.size();
    long long mainSum = 0, antiSum = 0;
    for (int i = 0; i < n; ++i) {
        mainSum += g[i][i];
        antiSum += g[i][n - 1 - i];
    }
    return {mainSum, antiSum};
}
// [endregion]

// [region transpose-rot]
vector<string> transposeGrid(const vector<string>& g) {
    int H = (int)g.size(), W = (int)g[0].size();
    vector<string> t(W, string(H, '.'));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            t[c][r] = g[r][c];
    return t;
}

vector<string> rotateCW(const vector<string>& g) {
    int H = (int)g.size(), W = (int)g[0].size();
    vector<string> rot(W, string(H, '.'));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            rot[c][H - 1 - r] = g[r][c];
    return rot;
}
// [endregion]

// [region dir-tables]
constexpr array<int, 4> DR4 = {-1, 0, 1, 0};  // U, R, D, L
constexpr array<int, 4> DC4 = { 0, 1, 0,-1};
constexpr array<int, 8> DR8 = {-1,-1, 0, 1, 1, 1, 0,-1};
constexpr array<int, 8> DC8 = { 0, 1, 1, 1, 0,-1,-1,-1};
constexpr array<int, 8> DRK = {-2,-2,-1,-1, 1, 1, 2, 2};
constexpr array<int, 8> DCK = {-1, 1,-2, 2,-2, 2,-1, 1};
// [endregion]

// [region turns]
int turnRight(int d) { return (d + 1) % 4; }
int turnLeft(int d)  { return (d + 3) % 4; }
int turnBack(int d)  { return (d + 2) % 4; }
// [endregion]

// [region in-bounds]
bool inBounds(int r, int c, int H, int W) {
    return 0 <= r && r < H && 0 <= c && c < W;
}
// [endregion]

// [region pad-grid]
vector<string> padWithWalls(const vector<string>& g, char wall = '#') {
    int H = (int)g.size(), W = (int)g[0].size();
    vector<string> p(H + 2, string(W + 2, wall));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            p[r + 1][c + 1] = g[r][c];
    return p;
}
// [endregion]

// [region wrap-torus]
pair<int, int> stepWrap(int r, int c, int dr, int dc, int H, int W) {
    assert(H > 0 && W > 0);
    int nr = (int)(((long long)r + dr) % H);
    int nc = (int)(((long long)c + dc) % W);
    if (nr < 0) nr += H;
    if (nc < 0) nc += W;
    return {nr, nc};
}
// [endregion]

// [region manhattan]
long long manhattan(int r1, int c1, int r2, int c2) {
    return abs((long long)r1 - r2) + abs((long long)c1 - c2);
}
// [endregion]

// [region pattern-frame]
vector<string> hollowFrame(int H, int W, char border = '#', char inside = '.') {
    vector<string> g(H, string(W, inside));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            if (r == 0 || r == H - 1 || c == 0 || c == W - 1)
                g[r][c] = border;
    return g;
}
// [endregion]

// [region pattern-checker]
vector<string> checker(int H, int W, char a = '#', char b = '.') {
    vector<string> g(H, string(W, b));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            g[r][c] = ((r + c) % 2 == 0) ? a : b;
    return g;
}
// [endregion]

// [region pattern-diamond]
vector<string> diamond(int k) {
    int n = 2 * k + 1;
    vector<string> g(n, string(n, '.'));
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c)
            if (abs(r - k) + abs(c - k) <= k)
                g[r][c] = '#';
    return g;
}
// [endregion]

// [region pattern-snake]
vector<string> snakeRows(int H, int W) {
    vector<string> g(H, string(W, '.'));
    for (int r = 0; r < H; ++r) {
        if (r % 2 == 0) {
            fill(g[r].begin(), g[r].end(), '#');
        } else if ((r / 2) % 2 == 0) {
            g[r][W - 1] = '#';
        } else {
            g[r][0] = '#';
        }
    }
    return g;
}
// [endregion]

// [region ray-cast]
int countReachableRay(const vector<string>& g, int r, int c, int dr, int dc) {
    int H = (int)g.size(), W = (int)g[0].size();
    int steps = 0;
    int nr = r + dr, nc = c + dc;
    while (inBounds(nr, nc, H, W) && g[nr][nc] != '#') {
        ++steps;
        nr += dr;
        nc += dc;
    }
    return steps;
}
// [endregion]

// [region mirror-bounce]
// Mirror '/' swaps U<->R (0<->1) and D<->L (2<->3): d ^ 1.
// Mirror '\' swaps U<->L (0<->3) and R<->D (1<->2): d ^ 3.
int bounceMirror(int d, char mirror) {
    if (mirror == '/') return d ^ 1;
    if (mirror == '\\') return d ^ 3;
    return d;
}
// [endregion]

int main() {
    istringstream s1(".#..\n..S.\n###.\n");
    auto g1 = readCharGrid(s1, 3, 4);
    assert(g1[1][2] == 'S');
    assert(findCell(g1, 'S') == make_pair(1, 2));
    assert(findCell(g1, 'Z') == make_pair(-1, -1));

    istringstream rows("3 3\r\n   \r\n # \r\n  X\r\n");
    int height, width;
    rows >> height >> width;
    string tail;
    getline(rows, tail);
    assert(readLineGrid(rows, height) == vector<string>({"   ", " # ", "  X"}));
    istringstream blank("\nX\n");
    assert(readLineGrid(blank, 2) == vector<string>({"", "X"}));
    assert(manhattan(0, 0, 2000000000, 2000000000) == 4000000000LL);
    assert(stepWrap(1900000000, 0, 2000000000, -9, 2000000000, 4) == make_pair(1900000000, 3));
    istringstream s2("a b \r\n c d\r\n");
    auto g2 = readLineGrid(s2, 2);
    assert(g2[0] == "a b " && g2[1] == " c d");

    istringstream s3("1 2 3\n4 5 6\n");
    auto gi = readIntGrid(s3, 2, 3);
    auto [rs, cs] = rowAndColSums(gi);
    assert(rs[0] == 6 && rs[1] == 15);
    assert(cs[0] == 5 && cs[1] == 7 && cs[2] == 9);

    auto [md, ad] = diagSums({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}});
    assert(md == 15 && ad == 15);

    auto tr = transposeGrid({"123", "456"});
    assert(tr.size() == 3 && tr[0] == "14" && tr[2] == "36");
    auto cw = rotateCW({"123", "456"});
    assert(cw.size() == 3 && cw[0] == "41" && cw[1] == "52" && cw[2] == "63");

    assert(turnRight(3) == 0 && turnLeft(0) == 3 && turnBack(1) == 3);
    assert(inBounds(0, 0, 1, 1) && !inBounds(0, 1, 1, 1));
    assert(padWithWalls({"ab"})[1] == "#ab#");
    assert(stepWrap(0, 0, -1, 0, 3, 4) == make_pair(2, 0));
    assert(manhattan(1, 2, 4, 6) == 7);

    assert(hollowFrame(3, 4)[1] == "#..#");
    assert(checker(2, 3)[0] == "#.#" && checker(2, 3)[1] == ".#.");
    assert(diamond(1)[1] == "###" && diamond(1)[0] == ".#.");
    assert(snakeRows(5, 4)[1] == "...#" && snakeRows(5, 4)[3] == "#...");

    assert(countReachableRay({"..#.", "...."}, 0, 0, 0, 1) == 1);
    assert(bounceMirror(0, '/') == 1 && bounceMirror(1, '/') == 0);
    assert(bounceMirror(2, '/') == 3 && bounceMirror(3, '/') == 2);
    assert(bounceMirror(0, '\\') == 3 && bounceMirror(3, '\\') == 0);
    assert(bounceMirror(1, '\\') == 2 && bounceMirror(2, '\\') == 1);

    cout << "ALL LNG-12 SNIPPETS OK\n";
    return 0;
}
