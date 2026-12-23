// Breadth-first search over boards, from the given one until the goal appears.
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <string>
int main() {
    int R, C;
    std::cin >> R >> C;
    std::string s, goal;
    for (int i = 0; i < R * C; ++i) {
        int x;
        std::cin >> x;
        s += static_cast<char>('0' + x);
    }
    for (int i = 1; i < R * C; ++i) goal += static_cast<char>('0' + i);
    goal += '0';
    std::set<std::string> seen{s};
    std::queue<std::string> q;
    q.push(s);
    while (!q.empty()) {
        std::string v = q.front();
        q.pop();
        if (v == goal) { std::cout << "YES\n"; return 0; }
        int g = static_cast<int>(v.find('0'));
        int r = g / C, c = g % C;
        for (auto [dr, dc] : {std::pair{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
            int a = r + dr, b = c + dc;
            if (a < 0 || a >= R || b < 0 || b >= C) continue;
            std::string w = v;
            std::swap(w[g], w[a * C + b]);
            if (seen.insert(w).second) q.push(w);
        }
    }
    std::cout << "NO\n";
}
