// A few unit checks without any framework: failures are listed, and the exit code says whether all passed.
#include <bits/stdc++.h>
using namespace std;

// [region check-macro]
int checksRun = 0, checksFailed = 0;

#define CHECK_EQ(got, want)                                                         \
    do {                                                                            \
        ++checksRun;                                                                \
        auto g_ = (got);                                                            \
        auto w_ = (want);                                                           \
        if (!(g_ == w_)) {                                                          \
            ++checksFailed;                                                         \
            cerr << "FAIL line " << __LINE__ << ": " #got " gave " << g_ << ", wanted " << w_ << "\n"; \
        }                                                                           \
    } while (0)
// [endregion]

// [region leap-year]
bool isLeap(int year) {                      // wrong: forgets the century rule
    return year % 4 == 0;
}
// [endregion]

int main() {
    CHECK_EQ(isLeap(2024), true);
    CHECK_EQ(isLeap(2023), false);
    CHECK_EQ(isLeap(2000), true);
    CHECK_EQ(isLeap(1900), false);
    CHECK_EQ(isLeap(2100), false);
    cerr << checksFailed << " of " << checksRun << " checks failed\n";
    return checksFailed == 0 ? 0 : 1;
}
