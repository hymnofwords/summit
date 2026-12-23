// Slide game, teaching version: a token stands on a square of a strip of N squares. Two players take turns; a move slides the token
// 1 to k squares to the right, onto a square that is not a pit ('#'). A player who cannot move loses.
// Input: N and k, then a line of N characters '.' or '#'. Output: how many non-pit squares are winning for the player to move.
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// [region solve]
// wins[i] = true when the player to move from square i can force a win.
// A square wins when some move leads to a losing square. losingInWindow counts the losing squares among the next k squares.
int countWinning(const string& strip, int k) {
    int n = strip.size();
    vector<char> wins(n, 0), losing(n + 1, 0);              // losing[i] = 1 for a non-pit square where the mover loses
    vector<int> losingFrom(n + 2, 0);                       // losingFrom[i] = number of losing squares among i..n-1
    int total = 0;
    for (int i = n - 1; i >= 0; --i) {
        if (strip[i] == '#') { losingFrom[i] = losingFrom[i + 1]; continue; }
        int last = min(n - 1, i + k);
        int losingAhead = losingFrom[i + 1] - losingFrom[last + 1];     // losing non-pit squares among i+1..last
        wins[i] = losingAhead > 0;
        losing[i] = !wins[i];
        losingFrom[i] = losingFrom[i + 1] + losing[i];
        total += wins[i];
    }
    return total;
}
// [endregion]

int main() {
    int n, k;
    string strip;
    cin >> n >> k >> strip;
    cout << countWinning(strip, k) << "\n";
}
