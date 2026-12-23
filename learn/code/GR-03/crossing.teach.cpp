// River crossing, teaching version: breadth-first search over states, where a state says who is on which bank.
// Input: n p, then p pairs a b of items (1..n) that must never be left alone together on a bank without the farmer.
// The farmer and all n items start on the left bank; the boat carries the farmer and at most one item.
// Output: the fewest crossings after which everything is on the right bank, or -1 if it cannot be done.
#include <iostream>
#include <vector>
// [region solve]
// A state is a bit mask: bit i (0-based) says "item i+1 is on the right bank", and bit n says "the farmer is on the right bank".
int fewestCrossings(int n, const std::vector<std::pair<int, int>>& forbidden) {
    int full = (1 << n) - 1, farmerBit = 1 << n;
    auto safe = [&](int state) {
        bool farmerRight = state & farmerBit;
        for (auto [a, b] : forbidden) {
            bool aRight = state >> (a - 1) & 1, bRight = state >> (b - 1) & 1;
            // the pair is alone on a bank when both are on the side the farmer is NOT on
            if (aRight == bRight && aRight != farmerRight) return false;
        }
        return true;
    };
    std::vector<int> dist(1 << (n + 1), -1), queue = {0};
    dist[0] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int s = queue[head];
        if (s == (full | farmerBit)) return dist[s];
        bool farmerRight = s & farmerBit;
        std::vector<int> moves = {s ^ farmerBit};                     // the farmer crosses alone
        for (int i = 0; i < n; ++i)
            if ((s >> i & 1) == (int)farmerRight)                    // item i is on the farmer's bank: it may come along
                moves.push_back(s ^ farmerBit ^ (1 << i));
        for (int t : moves)
            if (dist[t] == -1 && safe(t)) { dist[t] = dist[s] + 1; queue.push_back(t); }
    }
    return -1;
}
// [endregion]

int main() {
    int n, p;
    std::cin >> n >> p;
    std::vector<std::pair<int, int>> forbidden(p);
    for (auto& f : forbidden) std::cin >> f.first >> f.second;
    std::cout << fewestCrossings(n, forbidden) << "\n";
}
