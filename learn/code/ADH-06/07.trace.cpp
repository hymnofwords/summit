#include <bits/stdc++.h>
using namespace std;
#define NO_MAIN
#include "07.teach.cpp"
int main() {
    vector<pair<int, int>> card{{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}};
    vector<int> up;
    solve(card, up);
    cout << "Cards: A = 1|2, B = 2|3, C = 3|1, D = 3|4, E = 4|5.\n\n| Card | Numbers | Shown | Why |\n|---|---|---|---|\n";
    const char* why[] = {"ring card", "ring card", "ring card", "number 4 had only this card left", "number 5 is on no other card"};
    for (int i = 0; i < 5; ++i)
        cout << "| " << char('A' + i) << " | " << card[i].first + 1 << " and " << card[i].second + 1 << " | " << up[i] + 1 << " | " << why[i] << " |\n";
}
