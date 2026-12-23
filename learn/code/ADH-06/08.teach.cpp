#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
struct Bead { long long x; char dir; int label; };      // dir is 'L' or 'R'

// Prints the time the last bead falls, then its label (two labels if two fall together).
int main() {
    long long length;
    int n;
    cin >> length >> n;
    vector<Bead> beads(n);
    for (int i = 0; i < n; ++i) {
        cin >> beads[i].x >> beads[i].dir;
        beads[i].label = i + 1;
    }
    // Beads never pass each other, so their order along the wire is fixed for ever.
    sort(beads.begin(), beads.end(), [](const Bead& a, const Bead& b) { return a.x < b.x; });
    int goLeft = 0;                 // how many ghosts walk left
    long long lastLeft = -1;        // when the last ghost leaves the left end
    long long lastRight = -1;       // and the right end
    for (const Bead& b : beads) {
        if (b.dir == 'L') { ++goLeft; lastLeft = max(lastLeft, b.x); }
        else lastRight = max(lastRight, length - b.x);
    }
    long long finish = max(lastLeft, lastRight);
    vector<int> who;
    // Exactly goLeft beads leave on the left: the first goLeft in wire order.
    if (lastLeft == finish) who.push_back(beads[goLeft - 1].label);
    if (lastRight == finish) who.push_back(beads[goLeft].label);
    sort(who.begin(), who.end());
    cout << finish;
    for (int label : who) cout << ' ' << label;
    cout << '\n';
}
// [endregion]
