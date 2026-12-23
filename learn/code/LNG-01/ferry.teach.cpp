// Ferry queue: cars board in order until the first one that does not fit.
#include <iostream>

int main() {
    int n, room;
    std::cin >> n >> room;
    int boarded = 0;
    for (int i = 0; i < n; i++) {
        int car;
        std::cin >> car;
        if (car > room) break;
        room -= car;
        boarded++;
    }
    std::cout << boarded << "\n";
}
