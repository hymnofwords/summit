#include <bits/stdc++.h>
using namespace std;
int main() {
    int N; scanf("%d", &N);
    vector<char> ok(N + 1, 0); ok[1] = 1;
    for (bool changed = true; changed;) {
        changed = false;
        for (int x = 1; x <= N; ++x) if (ok[x]) {
            if (2 * x <= N && !ok[2 * x]) { ok[2 * x] = 1; changed = true; }
            if (x + 3 <= N && !ok[x + 3]) { ok[x + 3] = 1; changed = true; }
        }
    }
    printf("%d\n", (int)count(ok.begin(), ok.end(), 1));
}
