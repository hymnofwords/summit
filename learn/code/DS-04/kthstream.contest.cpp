#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    // [region snippet]
    priority_queue<int, vector<int>, greater<int>> pq;     // min-heap of the k largest so far
    while (n--) {
        int x;
        scanf("%d", &x);
        pq.push(x);
        if ((int)pq.size() > k) pq.pop();
        printf("%d\n", (int)pq.size() < k ? -1 : pq.top());
    }
    // [endregion]
}
