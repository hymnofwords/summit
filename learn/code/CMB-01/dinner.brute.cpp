// Brute force for "The round dinner": lists all n! seatings in a row of seats around the table,
// turns each into a canonical form (the smallest of its rotations, and of its mirror images if m = 1),
// and counts the different canonical forms in which guests 1 and 2 are not neighbours.
#include <algorithm>
#include <iostream>
#include <set>
#include <vector>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<int> seat(n);
        for (int i = 0; i < n; i++) seat[i] = i;
        std::set<std::vector<int>> classes;
        do {
            bool neighbours = false;
            for (int i = 0; i < n; i++) {
                int x = seat[i], y = seat[(i + 1) % n];
                if ((x == 1 && y == 2) || (x == 2 && y == 1)) neighbours = true;
            }
            if (neighbours) continue;
            std::vector<int> best = seat;
            for (int flip = 0; flip <= m; flip++) {
                std::vector<int> s = seat;
                if (flip) std::reverse(s.begin(), s.end());
                for (int r = 0; r < n; r++) {
                    std::rotate(s.begin(), s.begin() + 1, s.end());
                    best = std::min(best, s);
                }
            }
            classes.insert(best);
        } while (std::next_permutation(seat.begin(), seat.end()));
        std::cout << classes.size() << '\n';
    }
    return 0;
}
