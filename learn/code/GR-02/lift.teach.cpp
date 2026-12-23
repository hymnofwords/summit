// Elevator presses, teaching version: breadth-first search on an implicit graph of floors.
// Input: L a b u d. A building has floors 1..L. The elevator is on floor a; one button goes up u floors, the other goes down d floors,
// and a press that would leave the building does nothing.
// Output: the fewest presses to reach floor b, or -1.
#include <iostream>
#include <vector>
// [region solve]
int fewestPresses(int floors, int from, int to, int up, int down) {
    std::vector<int> dist(floors + 1, -1);
    std::vector<int> queue = {from};
    dist[from] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int x = queue[head];
        if (x == to) return dist[x];
        int next[2] = {x + up, x - down};         // the neighbours are computed, never stored
        for (int y : next)
            if (y >= 1 && y <= floors && dist[y] == -1) {
                dist[y] = dist[x] + 1;
                queue.push_back(y);
            }
    }
    return -1;
}
// [endregion]

int main() {
    int L, a, b, u, d;
    std::cin >> L >> a >> b >> u >> d;
    std::cout << fewestPresses(L, a, b, u, d) << "\n";
}
