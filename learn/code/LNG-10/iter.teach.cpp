// Editing a playlist with iterators, teaching version.
// Input: q commands (q <= 60), each one of:
//   insert p x   put song x before position p (0 <= p <= size; p == size means "at the end")
//   erase p      remove the song at position p (0 <= p < size)
//   reverse      reverse the whole playlist
//   dedup        sort the songs and keep one copy of each
//   show         print the playlist from first to last ("empty" if there are no songs)
//   back         print it from last to first
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

void show(const std::vector<int>& songs) {
    if (songs.empty()) { std::cout << "empty\n"; return; }
    // [region loop]
    for (auto it = songs.begin(); it != songs.end(); ++it) {   // begin: first song; end: just past the last
        std::cout << *it << (it + 1 != songs.end() ? ' ' : '\n');   // *it is the song the iterator points at
    }
    // [endregion]
}

void showBackwards(const std::vector<int>& songs) {
    if (songs.empty()) { std::cout << "empty\n"; return; }
    for (auto it = songs.rbegin(); it != songs.rend(); ++it) {  // reverse iterators: ++ moves towards the front
        std::cout << *it << (it + 1 != songs.rend() ? ' ' : '\n');
    }
}

int main() {
    int q;
    std::cin >> q;
    std::vector<int> songs;
    for (int k = 0; k < q; k++) {
        std::string command;
        std::cin >> command;
        // [region edit]
        if (command == "insert") {
            int p, x;
            std::cin >> p >> x;
            songs.insert(songs.begin() + p, x);      // the iterator begin() + p marks the spot
        } else if (command == "erase") {
            int p;
            std::cin >> p;
            songs.erase(songs.begin() + p);          // later songs shift one place to the left
        } else if (command == "reverse") {
            std::reverse(songs.begin(), songs.end());  // a range: from begin up to, not including, end
        } else if (command == "dedup") {
            std::sort(songs.begin(), songs.end());
            auto firstExtra = std::unique(songs.begin(), songs.end());   // moves the extra copies to the back
            songs.erase(firstExtra, songs.end());                        // and this removes them
        } else if (command == "show") {
            show(songs);
        } else if (command == "back") {
            showBackwards(songs);
        }
        // [endregion]
    }
    return 0;
}
