// Rows of different lengths ("jagged" rows), teaching version.
// Input: n students (1 <= n <= 100). Then one line per student: k (0 <= k <= 50), then k marks (0..100).
// Output: for each student, the number of marks and the best mark (or "-" if there are none);
// then the index of the student with the most marks (the first one on a tie).
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    // [region jagged]
    std::vector<std::vector<int>> marks(n);    // n rows, each row starts EMPTY
    for (int s = 0; s < n; s++) {
        int k;
        std::cin >> k;
        for (int j = 0; j < k; j++) {
            int mark;
            std::cin >> mark;
            marks[s].push_back(mark);          // row s grows; other rows are not affected
        }
    }
    // [endregion]
    int busiest = 0;
    for (int s = 0; s < n; s++) {
        int count = static_cast<int>(marks[s].size());   // each row knows its own length
        std::cout << count << ' ';
        if (count == 0) {
            std::cout << "-\n";
        } else {
            int best = marks[s][0];
            for (int j = 1; j < count; j++) {
                if (marks[s][j] > best) best = marks[s][j];
            }
            std::cout << best << '\n';
        }
        if (marks[s].size() > marks[busiest].size()) busiest = s;
    }
    std::cout << busiest << '\n';
    return 0;
}
