// A growing array built by hand, teaching version.
// It shows what std::vector does inside push_back: when the block is full,
// get a block twice as big, copy everything across, and carry on.
// Input: q, then q commands: "push x", "pop", "back", "size", "get i", "set i x".
// Output: one line for every back, size and get command.
#include <iostream>
#include <string>
#include <vector>

// [region grow]
std::vector<int> block;   // the storage. We never grow it in place: we only replace it,
                          // so it behaves like a fixed-size array whose size we choose at run time
int used = 0;             // how many boxes of the block hold real values
long long copies = 0;     // how many values have been carried to a new block, in total

int capacity() {
    return static_cast<int>(block.size());  // the number of boxes in the current block
}

void pushBack(int value) {
    if (used == capacity()) {                          // no free box left
        int newCapacity = (capacity() == 0) ? 1 : 2 * capacity();
        std::vector<int> bigger(newCapacity);          // the new, empty block
        for (int i = 0; i < used; i++) {
            bigger[i] = block[i];                      // carry box i across
        }
        copies += used;
        block.swap(bigger);                            // from now on, use the big block
    }                                                  // (the old block is freed here)
    block[used] = value;                               // fill the first free box
    used++;
}
// [endregion]

void popBack() {
    used--;           // the box still exists; we only stop counting it
}

int main() {
    int q;
    std::cin >> q;
    for (int step = 0; step < q; step++) {
        std::string command;
        std::cin >> command;
        if (command == "push") {
            int x;
            std::cin >> x;
            pushBack(x);
        } else if (command == "pop") {
            popBack();
        } else if (command == "back") {
            std::cout << block[used - 1] << '\n';     // the last real value
        } else if (command == "size") {
            std::cout << used << '\n';
        } else if (command == "get") {
            int i;
            std::cin >> i;
            std::cout << block[i] << '\n';
        } else if (command == "set") {
            int i, x;
            std::cin >> i >> x;
            block[i] = x;
        }
    }
    // Promise from the lesson: total copies stay below 2 x (number of pushes).
    // Checked here so the stress test also tests the claim, not just the answers.
    if (copies > 2LL * q) return 1;
    return 0;
}
