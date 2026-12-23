// smallestm: n numbers and m. Print the m smallest numbers in increasing order (equal numbers count separately).
#include <bits/stdc++.h>
using namespace std;

// [region solve]
void siftDown(vector<int>& h, int i, int n) {          // h[0..n-1], children of i are 2i + 1 and 2i + 2
    while (true) {
        int c = 2 * i + 1;
        if (c >= n) break;
        if (c + 1 < n && h[c + 1] < h[c]) ++c;         // the smaller child
        if (h[i] <= h[c]) break;
        swap(h[i], h[c]);
        i = c;
    }
}

vector<int> smallestM(vector<int> h, int m) {
    int n = (int)h.size();
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(h, i, n);     // build the min-heap in O(n)
    vector<int> out;
    for (int step = 0; step < m; ++step) {
        out.push_back(h[0]);                           // the smallest left
        h[0] = h[n - 1];                               // move the last element to the root
        --n;
        siftDown(h, 0, n);                             // and let it sink
    }
    return out;
}
// [endregion]

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    vector<int> r = smallestM(a, m);
    for (int i = 0; i < m; ++i) printf("%d%c", r[i], i + 1 == m ? '\n' : ' ');
}
