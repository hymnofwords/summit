// Every wall reachable from the bare one, found by breadth-first search.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int R, C;
    cin >> R >> C;
    string want, row;
    for (int r = 0; r < R; ++r) { cin >> row; want += row; }
    set<string> seen{string(R * C, '.')};
    vector<string> todo(seen.begin(), seen.end());
    while (!todo.empty()) {
        string s = todo.back(); todo.pop_back();
        for (int line = 0; line < R + C; ++line)
            for (char ch : {'A', 'B'}) {
                string t = s;
                for (int j = 0; j < (line < R ? C : R); ++j)
                    t[line < R ? line * C + j : j * C + line - R] = ch;
                if (seen.insert(t).second) todo.push_back(t);
            }
    }
    puts(seen.count(want) ? "YES" : "NO");
}
