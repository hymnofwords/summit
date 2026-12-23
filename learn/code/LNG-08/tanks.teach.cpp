// LNG-08.04 Example 1 (teaching): simultaneous water-tank transfer using a next[] snapshot.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region tanks]
    int n, rounds;
    cin >> n >> rounds;
    vector<long long> cur(n);
    for (int i = 0; i < n; i++) cin >> cur[i];
    for (int r = 0; r < rounds; r++) {
        vector<long long> nxt = cur;       // copy old snapshot for this round
        for (int i = 0; i + 1 < n; i++) {
            long long send = cur[i] / 2;   // read strictly from OLD cur[]
            nxt[i] -= send;                // write strictly into NEW nxt[]
            nxt[i + 1] += send;
        }
        cur = nxt;                         // commit whole round at once
    }
    for (int i = 0; i < n; i++) {
        if (i) cout << " ";
        cout << cur[i];
    }
    cout << "\n";
    // [endregion]
}
