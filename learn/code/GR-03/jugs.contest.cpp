// Two jugs, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int A, B, T;
    scanf("%d %d %d", &A, &B, &T);
    // [region snippet]
    vector<int> dist((A + 1) * (B + 1), -1), q = {0};
    dist[0] = 0;
    int answer = -1;
    for (size_t head = 0; head < q.size() && answer < 0; ++head) {
        int a = q[head] / (B + 1), b = q[head] % (B + 1), d = dist[q[head]];
        if (a == T || b == T) { answer = d; break; }
        int x = min(a, B - b), y = min(b, A - a);
        int nx[6][2] = {{A, b}, {a, B}, {0, b}, {a, 0}, {a - x, b + x}, {a + y, b - y}};
        for (auto& s : nx) {
            int j = s[0] * (B + 1) + s[1];
            if (dist[j] < 0) dist[j] = d + 1, q.push_back(j);
        }
    }
    // [endregion]
    printf("%d\n", answer);
}
