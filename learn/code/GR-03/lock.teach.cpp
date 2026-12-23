// Combination lock, teaching version: breadth-first search over lock settings, with forbidden settings left out.
// Input: w (number of wheels, 1 to 5), the target setting (w digits), f, then f forbidden settings (w digits each).
// The lock starts at 00...0. One move turns one wheel one step up or down; 9 and 0 are neighbours.
// Output: the fewest moves from the start to the target without ever showing a forbidden setting, or -1 if there is no way.
#include <iostream>
#include <string>
#include <vector>
// [region solve]
int fewestMoves(int wheels, int target, const std::vector<int>& forbidden) {
    int total = 1;
    for (int i = 0; i < wheels; ++i) total *= 10;
    std::vector<char> blocked(total, 0);
    for (int f : forbidden) blocked[f] = 1;
    if (blocked[0] || blocked[target]) return -1;             // the start or the goal itself may be forbidden
    std::vector<int> dist(total, -1), queue = {0};
    dist[0] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int s = queue[head];
        if (s == target) return dist[s];
        int place = 1;
        for (int i = 0; i < wheels; ++i, place *= 10) {
            int digit = s / place % 10;
            for (int turn : {1, 9}) {                         // +1 and -1 (as +9) on this wheel, wrapping round
                int t = s + ((digit + turn) % 10 - digit) * place;
                if (!blocked[t] && dist[t] == -1) { dist[t] = dist[s] + 1; queue.push_back(t); }
            }
        }
    }
    return -1;
}
// [endregion]

int main() {
    int w, f;
    std::string target;
    std::cin >> w >> target >> f;
    std::vector<int> forbidden(f);
    for (int& x : forbidden) { std::string s; std::cin >> s; x = std::stoi(s); }
    std::cout << fewestMoves(w, std::stoi(target), forbidden) << "\n";
}
