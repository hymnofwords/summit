#include <bits/stdc++.h>
using namespace std;
int main() {
    int k;
    cin >> k;
    set<int> can = {0};
    while (k--) {
        int p;
        cin >> p;
        vector<int> more;
        for (int s : can) more.push_back(s + p);
        can.insert(more.begin(), more.end());
    }
    for (int s : can) cout << s << " ";
    cout << "\n";
}
