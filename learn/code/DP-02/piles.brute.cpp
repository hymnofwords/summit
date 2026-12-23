// Brute force: try every pile for every card (a card may go on any pile with a strictly larger top).
#include <bits/stdc++.h>
using namespace std;
int n, best;
vector<int> card, top;
void rec(int i) {
    if ((int)top.size() >= best) return;
    if (i == n) { best = top.size(); return; }
    for (size_t p = 0; p < top.size(); ++p)
        if (top[p] > card[i]) {
            int old = top[p];
            top[p] = card[i];
            rec(i + 1);
            top[p] = old;
        }
    top.push_back(card[i]);
    rec(i + 1);
    top.pop_back();
}
int main() {
    cin >> n;
    card.resize(n);
    for (auto& x : card) cin >> x;
    best = n + 1;
    rec(0);
    cout << best << "\n";
}
