#include <algorithm>
#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> faces(n), show(n, 1);
    for (int& f : faces) std::cin >> f;
    double high = 0, low = 0, outcomes = 0;
    while (true) {
        high += *std::max_element(show.begin(), show.end());
        low += *std::min_element(show.begin(), show.end());
        ++outcomes;
        int i = 0;
        while (i < n && show[i] == faces[i]) show[i++] = 1;
        if (i == n) break;
        ++show[i];
    }
    std::printf("%.9f %.9f\n", high / outcomes, low / outcomes);
}
