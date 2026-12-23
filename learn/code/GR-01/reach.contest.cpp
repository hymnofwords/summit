// Reachable numbers, contest version: a queue and a plain array.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    // [region snippet]
    vector<char> seen(N + 1, 0);
    vector<int> queue = {1};
    seen[1] = 1;
    for (size_t head = 0; head < queue.size(); ++head) {
        long long x = queue[head];
        for (long long y : {2 * x, x + 3})
            if (y <= N && !seen[y]) { seen[y] = 1; queue.push_back((int)y); }
    }
    // [endregion]
    printf("%d\n", (int)queue.size());
}
