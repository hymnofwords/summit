#include <bits/stdc++.h>
using namespace std;
struct Task { int priority, arrival; string name; };
struct TaskLess {
    bool operator()(const Task& a, const Task& b) const {
        if (a.priority != b.priority) return a.priority < b.priority;
        return a.arrival > b.arrival;
    }
};
int main() {
    vector<Task> in = {{2, 0, "print"}, {5, 1, "backup"}, {5, 2, "email"}, {1, 3, "tidy"}, {5, 4, "alarm"}};
    priority_queue<Task, vector<Task>, TaskLess> pq;
    cout << "Pushed in this order:\n\n| arrival | name | priority |\n|---:|---|---:|\n";
    for (auto& t : in) { pq.push(t); cout << "| " << t.arrival << " | " << t.name << " | " << t.priority << " |\n"; }
    cout << "\nPopped:\n\n| pop | name | priority | arrival |\n|---:|---|---:|---:|\n";
    int n = 0;
    while (!pq.empty()) {
        Task t = pq.top(); pq.pop();
        cout << "| " << ++n << " | " << t.name << " | " << t.priority << " | " << t.arrival << " |\n";
    }
}
