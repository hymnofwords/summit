#include <iostream>
#include <set>

int main() {
    int contests, rows;
    std::cin >> contests >> rows;
    std::set<int> busy;
    for (int i = 0; i < contests; ++i) {
        int day;
        std::cin >> day;
        busy.insert(day);
    }
    for (int i = 0; i < rows; ++i) {
        int day;
        char outcome;
        std::cin >> day >> outcome;
        if (outcome != 'H' && outcome != 'E') {
            std::cout << "-\n";
            continue;
        }
        bool first = true;
        for (int gap : {3, 10}) {
            int back = day + gap;
            while (busy.count(back)) ++back;
            std::cout << (first ? "" : " ") << back;
            first = false;
        }
        std::cout << '\n';
    }
}
