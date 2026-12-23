#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Count the swaps made by building a heap in two ways: n sift-ups (n pushes), and one pass of sift-downs.
int main() {
    mt19937 rng(2027);
    printf("| n | pushing one by one (swaps) | building bottom-up (swaps) | ratio |\n|---:|---:|---:|---:|\n");
    for (int n : {1000, 10000, 100000, 1000000}) {
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 1000000000);
        vector<int> h = {0};
        ll up = 0;
        for (int x : a) {
            h.push_back(x);
            int i = (int)h.size() - 1;
            while (i > 1 && h[i] < h[i / 2]) { swap(h[i], h[i / 2]); i /= 2; ++up; }
        }
        vector<int> g = {0};
        g.insert(g.end(), a.begin(), a.end());
        ll down = 0;
        for (int i = n / 2; i >= 1; --i) {
            int j = i;
            while (2 * j <= n) {
                int c = 2 * j;
                if (c + 1 <= n && g[c + 1] < g[c]) ++c;
                if (g[j] <= g[c]) break;
                swap(g[j], g[c]);
                j = c;
                ++down;
            }
        }
        printf("| %d | %lld | %lld | %.2f |\n", n, up, down, (double)up / down);
    }
}
