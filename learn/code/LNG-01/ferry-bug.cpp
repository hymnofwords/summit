// Practice task: a ferry queue with one fault in its rule. Compiles without a message.
#include <iostream>

int main() {
    int n, room;
    std::cin >> n >> room;
    int boarded = 0;
    for (int i = 0; i < n; i++) {
        int car;
        std::cin >> car;
        if (car <= room) {
            room -= car;
            boarded++;
        }
    }
    std::cout << boarded << "\n";
}
