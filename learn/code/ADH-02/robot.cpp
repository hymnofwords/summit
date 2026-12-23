// The same robot walk written twice for ADH-02.04: copy-paste style, then tidy.
#include <bits/stdc++.h>
using namespace std;

// [region messy]
// Commands: F forward, B back, L turn left, R turn right. Starts at (0, 0) facing north.
pair<int, int> walkMessy(const string& cmd) {
    int x = 0, y = 0;
    char face = 'N';
    for (char c : cmd) {
        if (c == 'L') {
            if (face == 'N') face = 'W';
            else if (face == 'W') face = 'S';
            else if (face == 'S') face = 'E';
            else face = 'N';
        } else if (c == 'R') {
            if (face == 'N') face = 'E';
            else if (face == 'E') face = 'S';
            else if (face == 'S') face = 'W';
            else face = 'N';
        } else if (c == 'F') {
            if (face == 'N') y++;
            else if (face == 'E') x++;
            else if (face == 'S') y--;
            else x--;
        } else if (c == 'B') {
            if (face == 'N') y--;
            else if (face == 'E') x--;
            else if (face == 'S') y++;
            else x++;
        }
    }
    return {x, y};
}
// [endregion]

// [region tidy]
const int DX[4] = {0, 1, 0, -1};    // north, east, south, west: turning right is +1
const int DY[4] = {1, 0, -1, 0};

pair<int, int> walkTidy(const string& cmd) {
    int x = 0, y = 0, dir = 0;
    for (char c : cmd) {
        if (c == 'L') dir = (dir + 3) % 4;
        else if (c == 'R') dir = (dir + 1) % 4;
        else {
            int step = (c == 'F') ? 1 : -1;       // 'B' is a forward step with the sign flipped
            x += step * DX[dir];
            y += step * DY[dir];
        }
    }
    return {x, y};
}
// [endregion]

int main() {
    mt19937 rng(20261222);
    int agree = 0;
    for (int t = 0; t < 5000; ++t) {
        string s;
        int len = rng() % 40;
        for (int i = 0; i < len; ++i) s += "FBLR"[rng() % 4];
        assert(walkMessy(s) == walkTidy(s));
        ++agree;
    }
    cout << "random command strings where both versions agree: " << agree << " of 5000\n\n";
    cout << "| commands | messy ends at | tidy ends at |\n|---|---|---|\n";
    for (string s : {"FFRFF", "FLFRB", "RRFF", "LLLLF", "FRFRFRF", "BBLF"}) {
        auto a = walkMessy(s), b = walkTidy(s);
        cout << "| " << s << " | (" << a.first << ", " << a.second << ") | (" << b.first << ", " << b.second << ") |\n";
    }
}
