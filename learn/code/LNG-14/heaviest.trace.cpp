#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Parcel { int id, weight; string city; };

int main() {
    vector<Parcel> ps{{1, 300, "Leeds"}, {2, 900, "York"}, {3, 900, "Bath"}, {4, 450, "Leeds"}};
    Parcel best = ps[0];
    cout << "| parcel p | p.weight | heavier than best? | best after the step |\n|---|---:|---|---|\n";
    for (const Parcel& p : ps) {
        bool better = p.weight > best.weight;
        if (better) best = p;
        cout << "| id " << p.id << ", " << p.city << " | " << p.weight << " | " << (better ? "yes" : "no") << " | id " << best.id << ", " << best.weight << " |\n";
    }
}
