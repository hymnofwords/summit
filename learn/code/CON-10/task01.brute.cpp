#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    int contests, rows;
    std::cin >> contests >> rows;
    std::vector<int> busy(contests);
    for (int& d : busy) std::cin >> d;
    std::vector<int> open;                       // every day that is not a contest day
    for (int d = 1; d <= 3000; ++d)
        if (std::find(busy.begin(), busy.end(), d) == busy.end()) open.push_back(d);
    while (rows--) {
        int day;
        char outcome;
        std::cin >> day >> outcome;
        if (outcome == 'A' || outcome == 'S') std::cout << "-\n";
        else std::cout << *std::lower_bound(open.begin(), open.end(), day + 3) << ' '
                       << *std::lower_bound(open.begin(), open.end(), day + 10) << '\n';
    }
}
