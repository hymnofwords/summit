#pragma once
#include <queue>
#include <vector>

#ifndef ON_ROUND
#define ON_ROUND(in, from, end) ((void)0)
#endif

// [region core]
// Largest set of the items 0..n-1 that both tests accept.
// ok1(in) and ok2(in) answer "is the marked set independent?" for two matroids.
// If reached is given, it receives the items the last search could get to.
template <class Test1, class Test2>
std::vector<char> intersect(int n, Test1 ok1, Test2 ok2, std::vector<char>* reached = nullptr) {
    std::vector<char> in(n, 0);                   // the current set S
    // Does the test still pass after adding x and, if drop >= 0, removing drop?
    auto fits = [&](auto& ok, int x, int drop) {
        if (drop >= 0) in[drop] = 0;
        in[x] = 1;
        bool answer = ok(in);
        in[x] = 0;                                // put everything back
        if (drop >= 0) in[drop] = 1;
        return answer;
    };
    while (true) {
        std::vector<int> from(n, -2);             // -2 unseen, -1 start of a path
        std::queue<int> todo;
        for (int x = 0; x < n; ++x)
            if (!in[x] && fits(ok1, x, -1)) from[x] = -1, todo.push(x);
        int end = -1;
        while (!todo.empty() && end < 0) {
            int u = todo.front();
            todo.pop();
            if (!in[u]) {                         // u wants to join: what does rule 2 say?
                if (fits(ok2, u, -1)) { end = u; continue; }
                for (int y = 0; y < n; ++y)
                    if (in[y] && from[y] == -2 && fits(ok2, u, y)) from[y] = u, todo.push(y);
            } else {                              // u must leave: who can replace it under rule 1?
                for (int x = 0; x < n; ++x)
                    if (!in[x] && from[x] == -2 && fits(ok1, x, u)) from[x] = u, todo.push(x);
            }
        }
        ON_ROUND(in, from, end);
        if (end < 0) {
            if (reached) {
                reached->assign(n, 0);
                for (int v = 0; v < n; ++v) (*reached)[v] = from[v] != -2;
            }
            return in;
        }
        for (int v = end; v >= 0; v = from[v]) in[v] ^= 1;   // flip the whole path
    }
}
// [endregion]
