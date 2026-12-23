#include <iostream>
#include "main.hpp"

int main() {
    Input in = read_input();
    int n = in.g.size();
    long long sets = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
        bool fine = true;
        for (int u = 0; u < n; ++u)
            if (mask >> u & 1)
                for (int v : in.g.next[u]) fine = fine && !(mask >> v & 1);
        sets += fine;
    }
    std::cout << sets % 1000000007 << '\n';
}
