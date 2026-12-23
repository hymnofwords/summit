#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    cin >> q;
    deque<long long> line;
    long long fresh = 0, moves = 0, x;             // fresh: newest elements not yet carried over
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { cin >> x; line.push_back(x); ++fresh; continue; }
        if ((long long)line.size() == fresh) moves += fresh, fresh = 0;
        if (line.empty()) cout << -1 << "\n";
        else cout << line.front() << "\n", line.pop_front();
    }
    cout << moves << "\n";
}
