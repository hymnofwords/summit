#include <bits/stdc++.h>
using namespace std;

struct Player {
    string name;
    int solved, penalty;
    bool operator<(const Player& other) const {
        if (solved != other.solved) return solved > other.solved;
        if (penalty != other.penalty) return penalty < other.penalty;
        return name < other.name;
    }
};

int main() {
    int n;
    cin >> n;
    vector<Player> p(n);
    for (auto& x : p) cin >> x.name >> x.solved >> x.penalty;
    sort(p.begin(), p.end());
    for (const auto& x : p) cout << x.name << "\n";
}
