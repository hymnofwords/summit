#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<std::string> b(n);
    for (auto& r : b) std::cin >> r;
    int best = -1, most = -1;
    for (int k = 0; k < n; ++k) {  // only players who reach all others in two steps
        bool king = true;
        for (int v = 0; v < n; ++v) {
            bool reach = v == k || b[k][v] == '1';
            for (int w = 0; w < n; ++w) reach = reach || (b[k][w] == '1' && b[w][v] == '1');
            king = king && reach;
        }
        int wins = static_cast<int>(std::count(b[k].begin(), b[k].end(), '1'));
        if (king && wins > most) most = wins, best = k;
    }
    // the claim: the overall record holder is a king, so both searches give the same player
    std::cout << best + 1 << '\n';
}
