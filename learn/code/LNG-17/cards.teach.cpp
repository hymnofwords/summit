#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    deque<int> d;
    for (int i = 1; i <= n; ++i) d.push_back(i);
    vector<int> thrown;
    while (d.size() > 1) {
        thrown.push_back(d.front());                // throw the top card away
        d.pop_front();
        d.push_back(d.front());                     // the next card goes to the bottom
        d.pop_front();
    }
    for (int x : thrown) cout << x << " ";
    cout << d.front() << "\n";
}
