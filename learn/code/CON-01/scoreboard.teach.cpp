// CON-01.06 An ICPC-style scoreboard computed from a submission log.
// Input: T P S, then T team names, then S lines "minute team problem verdict"
//   (team = name, problem = letter A, B, ..., verdict = AC, WA, TLE, RE, MLE or CE), in time order.
// Rules: a problem counts as solved at its first AC. Its penalty is the AC minute plus 20 minutes
// for every rejected try before that AC (CE does not count, as in many contests). Tries after the
// first AC are ignored, and tries on problems never solved cost nothing.
// Ranking: more problems solved first; then less penalty time; then the earlier last AC.
// Teams equal in all three share a rank; they are listed by name.
// Output: one line per team: rank name solved penalty.
// [region scoreboard]
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Team {
    std::string name;
    std::vector<int> rejected;     // rejected tries so far, per problem
    std::vector<int> solvedAt;     // minute of the first AC, or -1 if not solved
    int solved = 0, penalty = 0, lastAC = 0;
};

int main() {
    int teamCount, problemCount, submissions;
    std::cin >> teamCount >> problemCount >> submissions;
    std::vector<Team> teams(teamCount);
    std::map<std::string, int> indexOf;                 // team name -> position in "teams"
    for (int i = 0; i < teamCount; i++) {
        std::cin >> teams[i].name;
        teams[i].rejected.assign(problemCount, 0);
        teams[i].solvedAt.assign(problemCount, -1);
        indexOf[teams[i].name] = i;
    }
    for (int s = 0; s < submissions; s++) {
        int minute;
        std::string name, problem, verdict;
        std::cin >> minute >> name >> problem >> verdict;
        Team& t = teams[indexOf[name]];
        int p = problem[0] - 'A';
        if (t.solvedAt[p] != -1) continue;              // already solved: later tries change nothing
        if (verdict == "AC") {
            t.solvedAt[p] = minute;
            t.solved++;
            t.penalty += minute + 20 * t.rejected[p];   // 20 minutes for each earlier rejected try
            t.lastAC = std::max(t.lastAC, minute);
        } else if (verdict != "CE") {
            t.rejected[p]++;                            // counts only if the problem is solved later
        }
    }
    auto better = [](const Team& a, const Team& b) {   // true if a ranks strictly above b
        if (a.solved != b.solved) return a.solved > b.solved;
        if (a.penalty != b.penalty) return a.penalty < b.penalty;
        return a.lastAC < b.lastAC;
    };
    std::sort(teams.begin(), teams.end(), [&](const Team& a, const Team& b) {
        if (better(a, b) || better(b, a)) return better(a, b);
        return a.name < b.name;                         // a full tie: list by name
    });
    int rank = 1;
    for (int i = 0; i < teamCount; i++) {
        if (i > 0 && better(teams[i - 1], teams[i])) rank = i + 1;   // a new rank only after a real difference
        std::cout << rank << " " << teams[i].name << " " << teams[i].solved << " " << teams[i].penalty << "\n";
    }
    return 0;
}
// [endregion]
