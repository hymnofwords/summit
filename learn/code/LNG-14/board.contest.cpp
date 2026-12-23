#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<tuple<int, int, string>> p;
    while (n--) {
        string name;
        int solved, penalty;
        cin >> name >> solved >> penalty;
        p.push_back({-solved, penalty, name});     // minus turns "more first" into "less first"
    }
    sort(p.begin(), p.end());
    for (const auto& [solved, penalty, name] : p) cout << name << "\n";
}
