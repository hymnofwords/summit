// LNG-08.03 Trace: tick-by-tick rover state table on L=3, start=2, maxFuel=3, commands M M M M C M T.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int L = 3, pos = 2, dir = 1, fuel = 3, maxFuel = 3;
    string cmds = "MMMMCMT";
    cout << "| Step | Cmd | `pos` | `dir` | `fuel` | What happened |\n|---:|---|---:|---|---:|---|\n";
    cout << "| 0 | start | " << pos << " | R | " << fuel << " | initial state |\n";
    for (int i = 0; i < (int)cmds.size(); i++) {
        char cmd = cmds[i];
        string note;
        if (cmd == 'M') {
            if (fuel == 0) {
                note = "no fuel: stayed put";
            } else if (pos + dir < 0 || pos + dir > L) {
                dir = -dir;
                pos += dir;
                fuel--;
                note = "wall bounce, then moved";
            } else {
                pos += dir;
                fuel--;
                note = "moved 1 step";
            }
        } else if (cmd == 'T') {
            dir = -dir;
            note = "turned around (0 fuel)";
        } else if (cmd == 'C') {
            int before = fuel;
            fuel = min(maxFuel, fuel + 2);
            note = "recharged +" + to_string(fuel - before);
        }
        cout << "| " << (i + 1) << " | `" << cmd << "` | " << pos << " | " << (dir == 1 ? 'R' : 'L') << " | " << fuel << " | " << note << " |\n";
    }
}
