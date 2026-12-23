// ranking: n teams, each with a name, a score and a penalty. Print them best first: higher score, then lower penalty, then name in alphabetical order.
// Each line shows the rank, which is 1 + the number of teams strictly better on (score, penalty), so teams that tie on both share a rank.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Team {
    string name;
    int score, penalty;
};

// "a comes before b": the three keys in order of importance. This is a strict weak order: it is false when a and b are equal.
bool before(const Team& a, const Team& b) {
    if (a.score != b.score) return a.score > b.score;          // higher score first
    if (a.penalty != b.penalty) return a.penalty < b.penalty;  // then lower penalty
    return a.name < b.name;                                    // then alphabetical
}

vector<int> ranksOf(const vector<Team>& sorted) {
    vector<int> rank(sorted.size());
    for (size_t i = 0; i < sorted.size(); ++i) {
        bool tied = i > 0 && sorted[i].score == sorted[i - 1].score && sorted[i].penalty == sorted[i - 1].penalty;
        rank[i] = tied ? rank[i - 1] : (int)i + 1;             // a tie repeats the rank, the next different team gets its place number
    }
    return rank;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<Team> t(n);
    for (auto& x : t) cin >> x.name >> x.score >> x.penalty;
    sort(t.begin(), t.end(), before);
    vector<int> rank = ranksOf(t);
    for (int i = 0; i < n; ++i) cout << rank[i] << ' ' << t[i].name << ' ' << t[i].score << ' ' << t[i].penalty << '\n';
}
