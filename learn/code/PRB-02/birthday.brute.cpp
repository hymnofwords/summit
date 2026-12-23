#include <cstdio>
#include <iostream>
#include <vector>
int main() {
    int people, days;
    std::cin >> people >> days;
    std::vector<int> day(people, 0);
    double outcomes = 0, sum = 0, squares = 0;
    while (true) {
        int matches = 0;
        for (int i = 0; i < people; ++i)
            for (int j = i + 1; j < people; ++j) matches += day[i] == day[j];
        ++outcomes;
        sum += matches;
        squares += static_cast<double>(matches) * matches;
        int i = 0;
        while (i < people && day[i] == days - 1) day[i++] = 0;
        if (i == people) break;
        ++day[i];
    }
    double mean = sum / outcomes;
    std::printf("%.9f %.9f\n", mean, squares / outcomes - mean * mean);
}
