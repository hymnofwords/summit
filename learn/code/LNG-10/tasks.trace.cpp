// Prints the trace table for LNG-10.03: one walk over 8 days with goal 10000.
#include <iostream>
int main() {
    long long steps[8] = {6200, 11400, 9800, 12100, 12100, 4300, 10500, 13000};
    long long goal = 10000, total = 0, best = steps[0];
    int bestDay = 0, goalDays = 0, firstGoalDay = -1, run = 0, longest = 0;
    std::cout << "| i | steps[i] | total after | best (day) after | goal days after | first goal day | current run | longest run |\n";
    std::cout << "|---:|---:|---:|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i < 8; i++) {
        total += steps[i];
        if (steps[i] > best) { best = steps[i]; bestDay = i; }
        if (steps[i] >= goal) { goalDays++; if (firstGoalDay == -1) firstGoalDay = i; run++; } else run = 0;
        if (run > longest) longest = run;
        std::cout << "| " << i << " | " << steps[i] << " | " << total << " | " << best << " (" << bestDay << ") | " << goalDays
                  << " | " << firstGoalDay << " | " << run << " | " << longest << " |\n";
    }
}
