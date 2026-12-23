// Input: q, then q lines "1 x" (add x) or "2" (remove the oldest, print it, or -1). Last line: element moves between stacks.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
struct Queue {
    vector<long long> in, out;
    long long moves = 0;                           // elements carried from in to out
    void add(long long x) { in.push_back(x); }
    long long remove() {
        if (out.empty())
            while (!in.empty()) out.push_back(in.back()), in.pop_back(), ++moves;
        if (out.empty()) return -1;
        long long x = out.back();
        out.pop_back();
        return x;
    }
};
// [endregion]
int main() {
    int q;
    cin >> q;
    Queue line;
    while (q--) {
        int type; long long x;
        cin >> type;
        if (type == 1) cin >> x, line.add(x);
        else cout << line.remove() << "\n";
    }
    cout << line.moves << "\n";
}
