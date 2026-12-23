#include <cstdlib>
#include <iostream>
#include <string>
#include "path.hpp"

// [region ask]
// The real conversation: one question per line, flush, read the reply, stop on -1.
bool askJudge(int a, int b) {
    std::cout << "? " << a + 1 << ' ' << b + 1 << std::endl;   // endl flushes
    int reply = -1;
    if (!(std::cin >> reply) || reply == -1) std::exit(0);     // the judge gave up on us
    return reply == 1;                                         // 1 means a beats b
}

int main() {
    int n = 0;
    if (!(std::cin >> n)) return 0;
    auto line = lineUp(n, askJudge);
    std::cout << '!';
    for (int v : line) std::cout << ' ' << v + 1;
    std::cout << std::endl;
}
// [endregion]
