// Different method: for every team and problem, scan the whole log again; rank = 1 + number of
// teams strictly better; order by (rank, name) with a simple selection sort.
#include <iostream>
#include <string>
#include <vector>
int main() {
    int T, P, S;
    std::cin >> T >> P >> S;
    std::vector<std::string> names(T);
    for (auto& n : names) std::cin >> n;
    std::vector<int> minute(S);
    std::vector<std::string> who(S), prob(S), verdict(S);
    for (int s = 0; s < S; s++) std::cin >> minute[s] >> who[s] >> prob[s] >> verdict[s];
    std::vector<long long> solved(T, 0), penalty(T, 0), last(T, 0);
    for (int t = 0; t < T; t++)
        for (int p = 0; p < P; p++) {
            int bad = 0;
            for (int s = 0; s < S; s++) {
                if (who[s] != names[t] || prob[s][0] - 'A' != p) continue;
                if (verdict[s] == "AC") { solved[t]++; penalty[t] += minute[s] + 20 * bad; if (minute[s] > last[t]) last[t] = minute[s]; break; }
                if (verdict[s] != "CE") bad++;
            }
        }
    std::vector<int> rank(T);
    for (int t = 0; t < T; t++) {
        rank[t] = 1;
        for (int u = 0; u < T; u++) {
            bool better = solved[u] > solved[t] || (solved[u] == solved[t] && (penalty[u] < penalty[t] || (penalty[u] == penalty[t] && last[u] < last[t])));
            if (better) rank[t]++;
        }
    }
    std::vector<bool> printed(T, false);
    for (int k = 0; k < T; k++) {
        int best = -1;
        for (int t = 0; t < T; t++)
            if (!printed[t] && (best < 0 || rank[t] < rank[best] || (rank[t] == rank[best] && names[t] < names[best]))) best = t;
        printed[best] = true;
        std::cout << rank[best] << " " << names[best] << " " << solved[best] << " " << penalty[best] << "\n";
    }
}
