#pragma once
#include <vector>

// A timetable for n = 2^k players: n - 1 days, everyone plays once a day,
// every pair meets exactly once. partner[d][p] is p's opponent on day d.
// [region build]
std::vector<std::vector<int>> timetable(int n) {
    std::vector<std::vector<int>> days;          // one player: no days at all
    for (int half = 1; half < n; half *= 2) {
        std::vector<std::vector<int>> next;
        for (const auto& day : days) {           // both halves play their own timetable
            std::vector<int> wide(2 * half);
            for (int p = 0; p < half; ++p) {
                wide[p] = day[p];
                wide[p + half] = day[p] + half;
            }
            next.push_back(wide);
        }
        for (int shift = 0; shift < half; ++shift) {   // then the halves play each other
            std::vector<int> wide(2 * half);
            for (int p = 0; p < half; ++p) {
                int q = half + (p + shift) % half;
                wide[p] = q;
                wide[q] = p;
            }
            next.push_back(wide);
        }
        days = next;
    }
    return days;
}
// [endregion]

// [region xor]
// The same promise with one line of arithmetic: on day d (1 <= d < n), p meets p XOR d.
std::vector<std::vector<int>> timetable_xor(int n) {
    std::vector<std::vector<int>> days;
    for (int d = 1; d < n; ++d) {
        std::vector<int> day(n);
        for (int p = 0; p < n; ++p) day[p] = p ^ d;
        days.push_back(day);
    }
    return days;
}
// [endregion]
