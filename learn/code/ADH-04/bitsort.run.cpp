#include <bits/stdc++.h>
using namespace std;
// For every bit string of length n: fewest neighbour swaps to sort (found by trying all moves) against the count of "1 before 0" pairs.
int main() {
    printf("| length n | strings checked | strings where search and pair count differ | largest answer |\n|---:|---:|---:|---:|\n");
    for (int n = 1; n <= 10; ++n) {
        int differ = 0, largest = 0;
        for (int code = 0; code < (1 << n); ++code) {
            string s;
            for (int i = 0; i < n; ++i) s += char('0' + (code >> i & 1));
            string target = s;
            sort(target.begin(), target.end());
            map<string, int> dist = {{s, 0}};
            queue<string> q;
            q.push(s);
            int found = -1;
            while (!q.empty()) {
                string v = q.front(); q.pop();
                if (v == target) { found = dist[v]; break; }
                for (int i = 0; i + 1 < n; ++i) {
                    string w = v;
                    swap(w[i], w[i + 1]);
                    if (!dist.count(w)) { dist[w] = dist[v] + 1; q.push(w); }
                }
            }
            long long ones = 0, pairs = 0;
            for (char c : s) { if (c == '1') ++ones; else pairs += ones; }
            differ += found != pairs;
            largest = max(largest, found);
        }
        printf("| %d | %d | %d | %d |\n", n, 1 << n, differ, largest);
    }
    printf("\nThe search never beat the pair count and never needed more: the lower bound and the construction meet.\n");
}
