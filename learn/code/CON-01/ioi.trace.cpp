// Prints the IOI scoring trace for CON-01.06: a task with four subtasks, five submissions,
// and the task score as the best result in each subtask over all submissions.
#include <cstdio>
#include <string>
#include <vector>

int main() {
    std::vector<int> points = {10, 15, 30, 45};
    struct Sub { std::string idea; std::vector<bool> passed; };
    std::vector<Sub> subs = {
        {"try everything (slow)", {true, false, false, false}},
        {"try everything, smarter order", {true, true, false, false}},
        {"special idea for subtask 3 only", {false, false, true, false}},
        {"first fast idea (has a bug)", {true, true, false, false}},
        {"fast idea, bug fixed; wrong on subtask 3's special shape", {true, true, false, true}},
    };
    std::printf("| Submission | Idea |");
    for (size_t k = 0; k < points.size(); k++) std::printf(" Subtask %zu (%d) |", k + 1, points[k]);
    std::printf(" Points of this submission |\n|---:|---|");
    for (size_t k = 0; k < points.size(); k++) std::printf("---|");
    std::printf("---:|\n");
    std::vector<bool> best(points.size(), false);
    int bestSingle = 0;
    for (size_t i = 0; i < subs.size(); i++) {
        int mine = 0;
        std::printf("| %zu | %s |", i + 1, subs[i].idea.c_str());
        for (size_t k = 0; k < points.size(); k++) {
            std::printf(" %s |", subs[i].passed[k] ? "passed" : "failed");
            if (subs[i].passed[k]) { mine += points[k]; best[k] = true; }
        }
        std::printf(" %d |\n", mine);
        if (mine > bestSingle) bestSingle = mine;
    }
    int total = 0;
    for (size_t k = 0; k < points.size(); k++) if (best[k]) total += points[k];
    std::printf("\nBest single submission: %d points. Best result in each subtask over all submissions: %d points.\n", bestSingle, total);
    return 0;
}
