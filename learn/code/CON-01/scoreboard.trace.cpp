// Prints the scoring traces for CON-01.06.
//   icpc     one team's log under ICPC rules, try by try
//   atcoder  the same log under AtCoder Beginner Contest rules (points, 5-minute penalty)
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Try { int minute; char problem; std::string verdict; };

int main() {
    std::string part;
    std::cin >> part;
    std::vector<Try> log = {{8, 'A', "WA"}, {14, 'A', "AC"}, {35, 'B', "TLE"}, {41, 'B', "CE"}, {52, 'B', "AC"},
                            {70, 'C', "WA"}, {95, 'B', "WA"}, {118, 'C', "WA"}};
    int rejected[3] = {0, 0, 0}, solvedAt[3] = {-1, -1, -1};
    if (part == "icpc") {
        std::printf("| Minute | Problem | Verdict | What it does to the score |\n|---:|---|---|---|\n");
        int solved = 0, penalty = 0;
        for (auto& t : log) {
            int p = t.problem - 'A';
            std::string effect;
            if (solvedAt[p] != -1) effect = "nothing: " + std::string(1, t.problem) + " is already solved";
            else if (t.verdict == "AC") {
                solvedAt[p] = t.minute;
                int add = t.minute + 20 * rejected[p];
                solved++;
                penalty += add;
                effect = "solved; penalty + " + std::to_string(t.minute) + " + 20 × " + std::to_string(rejected[p]) + " = " + std::to_string(add);
            } else if (t.verdict == "CE") effect = "nothing: compile errors are not counted";
            else { rejected[p]++; effect = "rejected try number " + std::to_string(rejected[p]) + " on " + std::string(1, t.problem) + " (costs 20 only if " + std::string(1, t.problem) + " is solved later)"; }
            std::printf("| %d | %c | %s | %s |\n", t.minute, t.problem, t.verdict.c_str(), effect.c_str());
        }
        std::printf("\nFinal: %d solved, penalty %d minutes. The two wrong tries on C cost nothing, because C was never solved.\n", solved, penalty);
    } else if (part == "atcoder") {
        int points[3] = {100, 200, 300};
        int score = 0, wrong = 0, last = 0;
        std::printf("| Problem | Points | Solved at | Wrong tries before the AC |\n|---|---:|---:|---:|\n");
        for (auto& t : log) {
            int p = t.problem - 'A';
            if (solvedAt[p] != -1) continue;
            if (t.verdict == "AC") solvedAt[p] = t.minute;
            else if (t.verdict != "CE") rejected[p]++;
        }
        for (int p = 0; p < 3; p++) {
            if (solvedAt[p] == -1) { std::printf("| %c | %d | not solved | (%d, not counted) |\n", 'A' + p, points[p], rejected[p]); continue; }
            score += points[p];
            wrong += rejected[p];
            last = std::max(last, solvedAt[p]);
            std::printf("| %c | %d | %d | %d |\n", 'A' + p, points[p], solvedAt[p], rejected[p]);
        }
        std::printf("\nScore %d. Time = last AC (%d) + 5 × %d wrong tries = %d minutes.\n", score, last, wrong, last + 5 * wrong);
    }
    return 0;
}
