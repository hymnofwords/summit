#include <bits/stdc++.h>
using namespace std;
// A trip: drive 10 km at 1 litre/km, a leak starts (0.5 litre/km), drive 8 km, fill, drive 12 km, mechanic, drive 6 km.
int main() {
    struct E { char k; double km, amount; };
    vector<E> trip = {{'D', 10, 1}, {'L', 0, 0.5}, {'D', 8, 1}, {'F', 0, 0}, {'D', 12, 1}, {'M', 0, 0}, {'D', 6, 1}};
    cout << "| tank size | fuel left after each drive, in order | reaches the goal? |\n|---:|---|:---:|\n";
    for (double cap : {20.0, 23.0, 24.0}) {
        double fuel = cap, leak = 0;
        string steps;
        bool ok = true;
        for (auto& e : trip) {
            if (e.k == 'D') {
                fuel -= e.km * (e.amount + leak);
                ostringstream os; os << fixed << setprecision(1) << fuel;
                steps += (steps.empty() ? "" : ", ") + os.str();
                if (fuel < 0) { ok = false; steps += " (empty)"; break; }
            } else if (e.k == 'L') leak += e.amount;
            else if (e.k == 'F') { fuel = cap; steps += (steps.empty() ? "" : ", ") + string("fill"); }
            else leak = 0;
        }
        ostringstream cs; cs << fixed << setprecision(0) << cap;
        cout << "| " << cs.str() << " | " << steps << " | " << (ok ? "yes" : "no") << " |\n";
    }
}
