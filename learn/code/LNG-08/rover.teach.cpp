// LNG-08.03 Example 2 (teaching): 1D greenhouse rover with bounce walls, battery limit, and helpers.
#include <bits/stdc++.h>
using namespace std;

// [region rover]
struct Rover {
    int pos;       // current slot in [0, trackLen]
    int dir;       // +1 right, -1 left
    int fuel;      // remaining battery in [0, maxFuel]
    int maxFuel;
    int trackLen;
};

void stepMove(Rover& r) {
    if (r.fuel == 0) return;           // dead battery: cannot move
    int nextPos = r.pos + r.dir;
    if (nextPos < 0 || nextPos > r.trackLen) {
        r.dir = -r.dir;                // bounce off wall and move 1 step inward
        nextPos = r.pos + r.dir;
    }
    r.pos = nextPos;
    r.fuel--;
}

void applyCommand(Rover& r, char cmd) {
    if (cmd == 'M') {
        stepMove(r);
    } else if (cmd == 'T') {           // turn around without using fuel
        r.dir = -r.dir;
    } else if (cmd == 'C') {           // recharge by 2, capped at maxFuel
        r.fuel = min(r.maxFuel, r.fuel + 2);
    }
    assert(0 <= r.pos && r.pos <= r.trackLen);
    assert(r.dir == 1 || r.dir == -1);
    assert(0 <= r.fuel && r.fuel <= r.maxFuel);
}
// [endregion]

int main() {
    int L, startPos, maxFuel, m;
    cin >> L >> startPos >> maxFuel >> m;
    Rover r{startPos, 1, maxFuel, maxFuel, L};
    for (int i = 0; i < m; i++) {
        char cmd;
        cin >> cmd;
        applyCommand(r, cmd);
    }
    cout << r.pos << " " << (r.dir == 1 ? 'R' : 'L') << " " << r.fuel << "\n";
}
