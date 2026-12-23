#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| increment | counter after | flips this time | flips so far | 2 x increments |\n|---:|---|---:|---:|---:|\n";
    vector<int> bit(5, 0);
    long long total = 0;
    for (int step = 1; step <= 16; ++step) {
        int i = 0, flips = 0;
        while (bit[i] == 1) { bit[i] = 0; ++flips; ++i; }
        bit[i] = 1; ++flips;
        total += flips;
        string word;
        for (int k = 4; k >= 0; --k) word += char('0' + bit[k]);
        cout << "| " << step << " | " << word << " | " << flips << " | " << total << " | " << 2 * step << " |\n";
    }
}
