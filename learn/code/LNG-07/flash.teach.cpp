#include <iostream>
using namespace std;

int main() {
    int first, gap, stop;
    cin >> first >> gap >> stop;
    int flashes = 0;  // None have happened before the first test.
    for (int time = first; time < stop; time += gap) {
        cout << time << '\n';  // Print before moving to the next time.
        ++flashes;
    }
    cout << "END " << flashes << '\n';  // Also runs for an empty schedule.
}
