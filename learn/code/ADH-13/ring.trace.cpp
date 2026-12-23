// Coins in a ring; a turn takes one coin or two adjacent coins; taking the last coin wins. Who wins?
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| coins in the ring | winner with best play |\n|---|---|\n";
    for (int n = 1; n <= 14; ++n) {
        vector<char> win(1 << n, 0);
        for (int s = 1; s < (1 << n); ++s)
            for (int i = 0; i < n && !win[s]; ++i) {
                if (s >> i & 1 && !win[s ^ (1 << i)]) win[s] = 1;
                const int j = (i + 1) % n;
                if (n > 1 && s >> i & 1 && s >> j & 1 && !win[s & ~(1 << i) & ~(1 << j)]) win[s] = 1;
            }
        cout << "| " << n << " | " << (win[(1 << n) - 1] ? "first player" : "second player") << " |\n";
    }
}
