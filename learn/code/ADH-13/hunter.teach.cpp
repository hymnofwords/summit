// Knock on one door each night until the guest answers.
#include <bits/stdc++.h>
#include "judge.h"
#include "hunter.hpp"
using namespace std;
// [region solve]
bool findGuest(istream& in, ostream& out, int n) {
    for (int room : nightlyChecks(n)) {
        out << "? " << room << endl;
        string reply;
        in >> reply;
        if (reply == "found") return true;
    }
    return false;
}
// [endregion]

int main() {
    int n, room;
    cin >> n >> room;
    string moves;
    cin >> moves;                                            // one character per night, 'L' or 'R'
    size_t night = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (stoi(line.substr(2)) == room) return {"found"};
        int step = night < moves.size() && moves[night] == 'L' ? -1 : 1;
        ++night;
        if (room + step < 1 || room + step > n) step = -step;    // the guest has to move
        if (n > 1) room += step;
        return {"empty"};
    });
    cout << (findGuest(judge.in, judge.out, n) && !judge.starved ? "caught" : "escaped") << "\n";
}
