#include <iostream>
using namespace std;

// One shipment per input. Leave unread weights after a stop.
void load(int n, int room) {
    int count = 0, stop = 0;
    for (int i = 1; i <= n; ++i) {
        int w;
        cin >> w;
        if (w < 0) continue;
        if (!w || w > room) {
            stop = i;
            break;
        }
        room -= w;
        ++count;
    }
    cout << count << ' ' << room << ' ' << stop << '\n';
}

int main() {
    int n, room;
    cin >> n >> room;
    load(n, room);
}
