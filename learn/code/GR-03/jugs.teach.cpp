// Two jugs, teaching version: breadth-first search over states (litres in the first jug, litres in the second).
// Input: A B T. Two jugs hold at most A and B litres and start empty; there is a tap and a drain.
// One operation: fill a jug to the top, empty a jug, or pour one jug into the other until the first is empty or the second is full.
// Output: the fewest operations after which one of the jugs holds exactly T litres, or -1 if that never happens.
#include <iostream>
#include <vector>
// [region solve]
int fewestOperations(int A, int B, int T) {
    // a state is (a, b) with 0 <= a <= A and 0 <= b <= B; it gets the index a * (B + 1) + b
    std::vector<int> dist((A + 1) * (B + 1), -1), queue;
    auto id = [&](int a, int b) { return a * (B + 1) + b; };
    dist[id(0, 0)] = 0;
    queue.push_back(id(0, 0));
    for (size_t head = 0; head < queue.size(); ++head) {
        int a = queue[head] / (B + 1), b = queue[head] % (B + 1), here = dist[queue[head]];
        if (a == T || b == T) return here;                       // the first time we pop such a state is the shortest way
        int pourAB = std::min(a, B - b), pourBA = std::min(b, A - a);
        int next[6][2] = {{A, b}, {a, B}, {0, b}, {a, 0}, {a - pourAB, b + pourAB}, {a + pourBA, b - pourBA}};
        for (auto& s : next) {
            int j = id(s[0], s[1]);
            if (dist[j] == -1) { dist[j] = here + 1; queue.push_back(j); }
        }
    }
    return -1;
}
// [endregion]

int main() {
    int A, B, T;
    std::cin >> A >> B >> T;
    std::cout << fewestOperations(A, B, T) << "\n";
}
