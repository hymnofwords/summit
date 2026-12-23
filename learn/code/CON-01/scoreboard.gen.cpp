// Random contest: 1 to 5 teams, 1 to 4 problems, 0 to 25 submissions in time order; many ties.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>
int main(int, char** argv) {
    std::mt19937 rng(std::strtoul(argv[1], nullptr, 10));
    int T = 1 + rng() % 5, P = 1 + rng() % 4, S = rng() % 26;
    const char* pool[] = {"Ants", "Bees", "Cats", "Dogs", "Eels", "Fox", "Gnu"};
    std::vector<std::string> names(pool, pool + 7);
    std::shuffle(names.begin(), names.end(), rng);
    names.resize(T);
    std::vector<int> minutes(S);
    for (int& m : minutes) m = (rng() % 3 == 0) ? (int)(rng() % 20) : (int)(rng() % 300);
    std::sort(minutes.begin(), minutes.end());
    const char* verdicts[] = {"AC", "AC", "WA", "TLE", "RE", "MLE", "CE"};
    std::printf("%d %d %d\n", T, P, S);
    for (int i = 0; i < T; i++) std::printf("%s%c", names[i].c_str(), i + 1 < T ? ' ' : '\n');
    for (int s = 0; s < S; s++)
        std::printf("%d %s %c %s\n", minutes[s], names[rng() % T].c_str(), 'A' + (int)(rng() % P), verdicts[rng() % 7]);
}
