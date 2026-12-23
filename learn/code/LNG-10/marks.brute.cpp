// Reference for marks.teach: stores everything in one flat list plus start positions.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n; cin >> n;
    vector<int> flat, start(n + 1, 0);
    for (int s = 0; s < n; s++) { int k; cin >> k; for (int j = 0; j < k; j++) { int x; cin >> x; flat.push_back(x); } start[s + 1] = (int)flat.size(); }
    int busiest = 0;
    for (int s = 0; s < n; s++) {
        int k = start[s + 1] - start[s];
        if (k == 0) cout << "0 -\n"; else cout << k << " " << *max_element(flat.begin() + start[s], flat.begin() + start[s + 1]) << "\n";
        if (k > start[busiest + 1] - start[busiest]) busiest = s;
    }
    cout << busiest << "\n";
}
