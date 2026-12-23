#include <bits/stdc++.h>
using namespace std;
// The same sudoku solved with the empty cells taken in reading order, and with the most constrained cell first. Calls are counted.
int g[81], rowU[9], colU[9], boxU[9];
long long calls;
bool solveOrder(int cell) {                                // reading order
    ++calls;
    while (cell < 81 && g[cell]) ++cell;
    if (cell == 81) return true;
    int r = cell / 9, c = cell % 9, b = r / 3 * 3 + c / 3;
    for (int d = 1; d <= 9; ++d) {
        int bit = 1 << d;
        if ((rowU[r] | colU[c] | boxU[b]) & bit) continue;
        g[cell] = d; rowU[r] |= bit; colU[c] |= bit; boxU[b] |= bit;
        if (solveOrder(cell + 1)) return true;
        g[cell] = 0; rowU[r] ^= bit; colU[c] ^= bit; boxU[b] ^= bit;
    }
    return false;
}
bool solveMrv() {                                          // fewest candidates first
    ++calls;
    int cell = -1, freeMask = 0, bestCnt = 10;
    for (int i = 0; i < 81; ++i) {
        if (g[i]) continue;
        int f = ~(rowU[i / 9] | colU[i % 9] | boxU[i / 27 * 3 + i % 9 / 3]) & 0x3FE, c = __builtin_popcount(f);
        if (c < bestCnt) { bestCnt = c; cell = i; freeMask = f; }
    }
    if (cell < 0) return true;
    int r = cell / 9, c = cell % 9, b = r / 3 * 3 + c / 3;
    for (; freeMask; freeMask &= freeMask - 1) {
        int d = __builtin_ctz(freeMask), bit = 1 << d;
        g[cell] = d; rowU[r] |= bit; colU[c] |= bit; boxU[b] |= bit;
        if (solveMrv()) return true;
        g[cell] = 0; rowU[r] ^= bit; colU[c] ^= bit; boxU[b] ^= bit;
    }
    return false;
}
void load(const char* rows[9]) {
    memset(g, 0, sizeof g); memset(rowU, 0, sizeof rowU); memset(colU, 0, sizeof colU); memset(boxU, 0, sizeof boxU);
    for (int r = 0; r < 9; ++r) for (int c = 0; c < 9; ++c) if (rows[r][c] != '.') { int d = rows[r][c] - '0', bit = 1 << d; g[r * 9 + c] = d; rowU[r] |= bit; colU[c] |= bit; boxU[r / 3 * 3 + c / 3] |= bit; }
}
int randomGrid(mt19937_64& rng, int blanks, const char* rows[9], string store[9]) {
    vector<int> digits(9); iota(digits.begin(), digits.end(), 1); shuffle(digits.begin(), digits.end(), rng);
    vector<int> rr, cc;
    vector<int> bands = {0, 1, 2}, stacks = {0, 1, 2};
    shuffle(bands.begin(), bands.end(), rng); shuffle(stacks.begin(), stacks.end(), rng);
    for (int b : bands) { vector<int> in = {0, 1, 2}; shuffle(in.begin(), in.end(), rng); for (int x : in) rr.push_back(b * 3 + x); }
    for (int s : stacks) { vector<int> in = {0, 1, 2}; shuffle(in.begin(), in.end(), rng); for (int x : in) cc.push_back(s * 3 + x); }
    string full[9];
    for (int r = 0; r < 9; ++r) for (int c = 0; c < 9; ++c) full[r] += char('0' + digits[(3 * (rr[r] % 3) + rr[r] / 3 + cc[c]) % 9]);
    vector<int> cells(81); iota(cells.begin(), cells.end(), 0); shuffle(cells.begin(), cells.end(), rng);
    for (int i = 0; i < blanks; ++i) full[cells[i] / 9][cells[i] % 9] = '.';
    for (int r = 0; r < 9; ++r) { store[r] = full[r]; rows[r] = store[r].c_str(); }
    return blanks;
}
int main() {
    struct P { const char* name; const char* rows[9]; } puzzles[] = {
        {"easy (Wikipedia example)", {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1", "7...2...6", ".6....28.", "...419..5", "....8..79"}},
        {"very hard (published for its difficulty)", {"8........", "..36.....", ".7..9.2..", ".5...7...", "....457..", "...1...3.", "..1....68", "..85...1.", ".9....4.."}},
    };
    printf("| puzzle | empty cells | calls, reading order | calls, most constrained first |\n|---|---:|---:|---:|\n");
    for (auto& p : puzzles) {
        int empty = 0; for (int r = 0; r < 9; ++r) for (int c = 0; c < 9; ++c) empty += p.rows[r][c] == '.';
        load(p.rows); calls = 0; solveOrder(0); long long a = calls;
        load(p.rows); calls = 0; solveMrv(); long long b = calls;
        printf("| %s | %d | %lld | %lld |\n", p.name, empty, a, b);
    }
    mt19937_64 rng(31);
    long long sumA = 0, sumB = 0, worstA = 0, worstB = 0;
    const int N = 200;
    for (int i = 0; i < N; ++i) {
        const char* rows[9]; string store[9];
        randomGrid(rng, 56, rows, store);
        load(rows); calls = 0; solveOrder(0); sumA += calls; worstA = max(worstA, calls);
        load(rows); calls = 0; solveMrv(); sumB += calls; worstB = max(worstB, calls);
    }
    printf("| 200 random puzzles, average | 56 | %lld | %lld |\n", sumA / N, sumB / N);
    printf("| 200 random puzzles, worst one | 56 | %lld | %lld |\n", worstA, worstB);
}
