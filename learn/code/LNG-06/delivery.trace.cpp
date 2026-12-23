// LNG-06.05 Trace: the 12 cells of the delivery table, calculated by the teaching version's two questions.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| Total | Member | Standard | Express |\n|---|---|---:|---:|\n";
    string band[] = {"under 3000", "3000 to 4999", "5000 or more"};
    int sample[] = {2000, 4000, 6000};
    for (int b = 0; b < 3; b++)
        for (int member = 0; member < 2; member++) {
            int cost[2];
            for (int express = 0; express < 2; express++) {
                int total = sample[b];
                cost[express] = (total >= 5000 || (member == 1 && total >= 3000)) ? 0 : 495;
                if (express == 1) cost[express] += 800;
            }
            cout << "| " << band[b] << " | " << (member ? "yes" : "no") << " | " << cost[0] << " | " << cost[1] << " |\n";
        }
}
