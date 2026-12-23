#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        string s;
        cin >> s;
        // An operation flips two neighbouring coins, so the number of tails always changes by -2, 0 or +2.
        // Its parity is an invariant: with an odd number of tails the all-heads state is out of reach.
        vector<int> tails;
        for (int i = 0; i < (int)s.size(); ++i)
            if (s[i] == 'T') tails.push_back(i);
        if (tails.size() % 2) { cout << -1 << "\n"; continue; }
        long long cost = 0;
        for (size_t i = 0; i < tails.size(); i += 2) cost += tails[i + 1] - tails[i];   // pair neighbours in order
        cout << cost << "\n";
    }
}
