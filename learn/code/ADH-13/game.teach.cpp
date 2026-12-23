// Stones in several heaps; a turn removes any positive number from one heap; taking the last stone wins.
// The program chooses who starts, then must win against whatever the judge plays.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<long long> heap(n);
    long long balance = 0, total = 0;
    for (auto& h : heap) { in >> h; balance ^= h; total += h; }
    bool myTurn = balance != 0;
    out << (myTurn ? "First" : "Second") << endl;            // move only when I can restore XOR 0
    while (total > 0) {
        int i;
        long long taken;
        if (myTurn) {
            i = 0;
            while ((heap[i] ^ balance) >= heap[i]) ++i;      // a heap holding the top bit of the XOR
            taken = heap[i] - (heap[i] ^ balance);
            out << i + 1 << " " << taken << endl;
        } else {
            in >> i >> taken;                                // the judge's move
            --i;
        }
        balance ^= heap[i] ^ (heap[i] - taken);
        heap[i] -= taken;
        total -= taken;
        myTurn = !myTurn;
    }
}
// [endregion]

int main() {
    int n;
    unsigned seed;
    cin >> n >> seed;
    vector<long long> heap(n);
    for (auto& h : heap) cin >> h;
    mt19937 rng(seed);
    string start = to_string(n);
    for (long long h : heap) start += " " + to_string(h);
    bool chosen = false, legal = true, iTookLast = false;
    auto empty = [&] { return count(heap.begin(), heap.end(), 0LL) == n; };
    auto reply = [&]() -> vector<string> {                   // a random legal move by the judge
        if (empty()) return {};
        int i;
        do i = static_cast<int>(rng() % n); while (heap[i] == 0);
        const long long t = 1 + static_cast<long long>(rng() % heap[i]);
        heap[i] -= t;
        iTookLast = false;
        return {to_string(i + 1) + " " + to_string(t)};
    };
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (!chosen) {
            chosen = true;
            return line == "Second" ? reply() : vector<string>{};
        }
        int i;
        long long t;
        sscanf(line.c_str(), "%d %lld", &i, &t);
        if (i < 1 || i > n || t < 1 || t > heap[i - 1]) { legal = false; return {}; }
        heap[i - 1] -= t;
        iTookLast = true;
        return reply();
    });
    judge.send(start);
    const bool allEmptyAtStart = empty();
    solve(judge.in, judge.out);
    cout << (legal && !judge.starved && empty() && (iTookLast || allEmptyAtStart) ? "win" : "loss") << "\n";
}
