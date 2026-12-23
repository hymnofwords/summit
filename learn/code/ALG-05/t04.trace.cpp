#include <algorithm>
#include "show.hpp"
// The same steps as berlekamp_massey, printing each term.
int main() {
    Poly s{1, 1, 3, 5, 11, 21, 43, 85};
    Poly now{1}, old{1};
    int length = 0, gap = 1, oldMiss = 1;
    std::printf("| i | s_i | Miss | Order after | Rule after: s_i = ... |\n|---:|---:|---:|---:|---|\n");
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        int miss = s[i];
        for (int j = 1; j <= length; ++j) miss = add(miss, mul(now[j], s[i - j]));
        if (miss == 0) ++gap;
        else {
            Poly saved = now;
            int factor = mul(miss, inverse(oldMiss));
            if (now.size() < old.size() + gap) now.resize(old.size() + gap, 0);
            for (std::size_t j = 0; j < old.size(); ++j) now[j + gap] = sub(now[j + gap], mul(factor, old[j]));
            if (2 * length <= i) { length = i + 1 - length; old = saved; oldMiss = miss; gap = 1; }
            else ++gap;
        }
        std::string rule;
        for (int j = 1; j <= length; ++j) {
            int c = j < static_cast<int>(now.size()) ? sub(0, now[j]) : 0;
            rule += (j > 1 ? " , " : "") + frac(c);
        }
        std::printf("| %d | %d | %s | %d | %s |\n", i, s[i], frac(miss).c_str(), length, rule.empty() ? "(empty)" : ("(" + rule + ")").c_str());
    }
}
