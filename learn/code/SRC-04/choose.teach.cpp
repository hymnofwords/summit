// choose: n, k, m. Among the k-element subsets of {1..n}, count those whose sum is divisible by m.
// Print the count, then the first such subset in dictionary order (numbers in increasing order), or -1 if there is none.
#include <bits/stdc++.h>
using namespace std;
int n, k, m;
long long answer = 0;
vector<int> chosen, firstFound;
void go(int next, int sum) {
    if ((int)chosen.size() == k) {
        if (sum % m == 0) { if (answer == 0) firstFound = chosen; ++answer; }
        return;
    }
    int need = k - (int)chosen.size();
    for (int v = next; v <= n - need + 1; ++v) {
        chosen.push_back(v);
        go(v + 1, sum + v);
        chosen.pop_back();
    }
}
int main() {
    scanf("%d %d %d", &n, &k, &m);
    go(1, 0);
    printf("%lld\n", answer);
    if (answer == 0) { puts("-1"); return 0; }
    for (int i = 0; i < k; ++i) printf("%d%c", firstFound[i], i + 1 < k ? ' ' : '\n');
}
