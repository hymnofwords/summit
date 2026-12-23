#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    cin >> q;
    // [region snippet]
    stack<long long> in, out;
    long long moves = 0, x;
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { cin >> x; in.push(x); continue; }
        if (out.empty()) for (; !in.empty(); in.pop(), ++moves) out.push(in.top());
        if (out.empty()) cout << -1 << "\n";
        else cout << out.top() << "\n", out.pop();
    }
    // [endregion]
    cout << moves << "\n";
}
