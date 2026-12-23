#include <bits/stdc++.h>
using namespace std;
int main() {
    const vector<int> p = {4, 2, 6, 1, 5, 3};
    const int n = 6;
    cout << "| question | replies |\n|---|---|\n";
    int end = 0;
    cout << "| position 1 against 2..6 | ";
    for (int i = 1; i < n; ++i) {
        cout << abs(p[0] - p[i]) << " ";
        if (abs(p[0] - p[i]) > abs(p[0] - p[end])) end = i;
    }
    cout << "|\n| farthest position | " << end + 1 << " |\n| position " << end + 1 << " against all | ";
    for (int i = 0; i < n; ++i) cout << abs(p[end] - p[i]) << " ";
    cout << "|\n| 1 + distance from the end | ";
    for (int i = 0; i < n; ++i) cout << 1 + abs(p[end] - p[i]) << " ";
    cout << "|\n\nHidden permutation:";
    for (int v : p) cout << " " << v;
    cout << ".\n\n";
    // How many permutations fit the replies from position 1 alone?
    vector<int> q = {1, 2, 3, 4, 5, 6};
    int fit = 0;
    do {
        bool ok = true;
        for (int i = 1; i < n; ++i) ok = ok && abs(q[0] - q[i]) == abs(p[0] - p[i]);
        fit += ok;
    } while (next_permutation(q.begin(), q.end()));
    cout << "Permutations that fit the five replies from position 1: " << fit << ".\n";
}
