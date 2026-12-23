#include <bits/stdc++.h>
using namespace std;
// Six teams sorted with the comparator: higher score, lower penalty, name. Ranks repeat for ties on (score, penalty).
struct Team { string name; int score, penalty; };
bool before(const Team& a, const Team& b) {
    if (a.score != b.score) return a.score > b.score;
    if (a.penalty != b.penalty) return a.penalty < b.penalty;
    return a.name < b.name;
}
int main() {
    vector<Team> t = {{"mia", 4, 120}, {"zed", 5, 200}, {"ana", 4, 120}, {"bo", 4, 90}, {"kim", 5, 200}, {"ola", 2, 10}};
    sort(t.begin(), t.end(), before);
    cout << "| place | name | score | penalty | rank | why this place |\n|---:|---|---:|---:|---:|---|\n";
    int rank = 0;
    for (int i = 0; i < (int)t.size(); ++i) {
        bool tied = i > 0 && t[i].score == t[i - 1].score && t[i].penalty == t[i - 1].penalty;
        if (!tied) rank = i + 1;
        string why = i == 0 ? "highest score" : tied ? "ties on score and penalty, name breaks it" : t[i].score == t[i - 1].score ? "same score, larger penalty" : "lower score";
        cout << "| " << i + 1 << " | " << t[i].name << " | " << t[i].score << " | " << t[i].penalty << " | " << rank << " | " << why << " |\n";
    }
}
