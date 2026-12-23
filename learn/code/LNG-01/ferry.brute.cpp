// Tries every number of cars k and keeps the largest k whose first k cars fit together.
#include <iostream>
#include <vector>

int main() {
    int n, room;
    std::cin >> n >> room;
    std::vector<int> car(n);
    for (int& c : car) std::cin >> c;
    int best = 0;
    for (int k = 0; k <= n; k++) {
        long long used = 0;
        for (int i = 0; i < k; i++) used += car[i];
        if (used <= room) best = k;
    }
    std::cout << best << "\n";
}
