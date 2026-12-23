#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
// One operation: 'R' or 'C', the line number counted from 1, and the letter.
struct Op { char kind; int line; char letter; };

// Returns false if the wall cannot be made. Otherwise ops holds a painting order.
bool solve(const vector<string>& wall, vector<Op>& ops) {
    int rows = static_cast<int>(wall.size()), cols = static_cast<int>(wall[0].size());
    vector<bool> rowGone(rows, false), colGone(cols, false);
    ops.clear();
    bool progress = true;
    while (progress) {
        progress = false;
        for (int pass = 0; pass < 2; ++pass) {              // rows, then columns
            int lines = pass == 0 ? rows : cols;
            int length = pass == 0 ? cols : rows;
            for (int i = 0; i < lines; ++i) {
                if (pass == 0 ? rowGone[i] : colGone[i]) continue;
                char letter = 0;                            // the one letter still visible
                bool uniform = true;
                for (int j = 0; j < length; ++j) {
                    if (pass == 0 ? colGone[j] : rowGone[j]) continue;
                    char here = pass == 0 ? wall[i][j] : wall[j][i];
                    if (here == '.' || (letter != 0 && here != letter)) uniform = false;
                    letter = here;
                }
                if (!uniform || letter == 0) continue;      // nothing to peel here
                ops.push_back({pass == 0 ? 'R' : 'C', i + 1, letter});
                if (pass == 0) rowGone[i] = true; else colGone[i] = true;
                progress = true;
            }
        }
    }
    for (int r = 0; r < rows; ++r)                          // what is left must be bare wall
        for (int c = 0; c < cols; ++c)
            if (!rowGone[r] && !colGone[c] && wall[r][c] != '.') return false;
    reverse(ops.begin(), ops.end());                        // peeled last = painted first
    return true;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int rows, cols;
    cin >> rows >> cols;
    vector<string> wall(rows);
    for (string& row : wall) cin >> row;
    vector<Op> ops;
    if (!solve(wall, ops)) { cout << "NO\n"; return 0; }
    cout << "YES\n" << ops.size() << '\n';
    for (const Op& op : ops) cout << op.kind << ' ' << op.line << ' ' << op.letter << '\n';
}
// [endregion]
#endif
