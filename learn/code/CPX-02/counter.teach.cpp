// Input: n. Output: bit flips made by n increments from zero, and the ones left in the counter.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
pair<long long, int> increments(long long n) {
    vector<int> bit(62, 0);                        // bit[0] is the lowest
    long long flips = 0;
    for (long long step = 0; step < n; ++step) {
        int i = 0;
        while (bit[i] == 1) bit[i] = 0, ++i, ++flips;   // carry: turn trailing ones into zeros
        bit[i] = 1, ++flips;                            // exactly one 0 becomes 1
    }
    return {flips, (int)count(bit.begin(), bit.end(), 1)};
}
// [endregion]
int main() {
    long long n;
    cin >> n;
    auto [flips, ones] = increments(n);
    cout << flips << " " << ones << "\n";
}
