// Input: n s. Output: chance that n dice sum to at least s, given at least one six.
#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
// [region solve]
string sumGivenSix(int n, int s) {
    // ways[seen][sum]: sequences so far with this sum, with or without a six
    vector<vector<long long>> ways(2, vector<long long>(6 * n + 1, 0));
    ways[0][0] = 1;
    for (int die = 0; die < n; ++die) {
        vector<vector<long long>> next(2, vector<long long>(6 * n + 1, 0));
        for (int seen = 0; seen < 2; ++seen)
            for (int sum = 0; sum <= 6 * die; ++sum)
                for (int face = 1; face <= 6; ++face) next[seen || face == 6][sum + face] += ways[seen][sum];
        ways = next;
    }
    long long given = 0, both = 0;
    for (int sum = 0; sum <= 6 * n; ++sum) {
        given += ways[1][sum];                         // the condition
        if (sum >= s) both += ways[1][sum];            // condition AND event
    }
    return fraction(both, given);
}
// [endregion]
int main() {
    int n, s;
    cin >> n >> s;
    cout << sumGivenSix(n, s) << "\n";
}
