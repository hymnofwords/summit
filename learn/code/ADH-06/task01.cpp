#include <bits/stdc++.h>
using namespace std;
// Peel the largest value from whichever end holds it.
int main() {
    int n;
    cin >> n;
    deque<int> d(n);
    for (int& x : d) cin >> x;
    string moves;
    for (int v = n; v > 1; --v) {
        if (d.back() == v) moves += 'B', d.pop_back();
        else if (d.front() == v) moves += 'F', d.pop_front();
        else { puts("NO"); return 0; }
    }
    ranges::reverse(moves);
    puts("YES");
    puts(moves.c_str());
}
