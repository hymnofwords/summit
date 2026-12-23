#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> seen;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        seen.push_back(x);
        vector<int> t = seen;
        sort(t.rbegin(), t.rend());
        printf("%d\n", (int)t.size() < k ? -1 : t[k - 1]);
    }
}
