#include <bits/stdc++.h>
using namespace std;

// Doubly linked list whose "pointers" are carriage numbers. 0 stands before the front.
// I x y : put new carriage x directly behind y (y = 0: at the front).  D x : uncouple x.
int main() {
    int q;
    cin >> q;
    vector<int> nxt(1001, 0), prv(1001, 0);
    while (q--) {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'I') {
            int y;
            cin >> y;
            int z = nxt[y];
            nxt[y] = x; prv[x] = y;
            nxt[x] = z; prv[z] = x;
        } else {
            nxt[prv[x]] = nxt[x];
            prv[nxt[x]] = prv[x];
        }
    }
    if (nxt[0] == 0) cout << "EMPTY";
    for (int x = nxt[0]; x != 0; x = nxt[x]) cout << x << (nxt[x] ? " " : "");
    cout << "\n";
}
