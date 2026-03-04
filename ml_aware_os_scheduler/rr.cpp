#include <iostream>
#include <vector>
#include <queue>
#include "process.h"

using namespace std;

int main() {
    vector<Process> processes;
    processes.push_back(Process(1, 0, 5));
    processes.push_back(Process(2, 1, 3));
    processes.push_back(Process(3, 2, 8));

    int time_quantum = 2;
    int current_time = 0;
    int completed = 0;
    int n = processes.size();

    queue<int> ready_queue;

    // Initially add first process
    ready_queue.push(0);

    cout << "\nGantt Chart:\n|";

    while (completed < n) {
        if (ready_queue.empty()) {
            current_time++;
            continue;
        }

        int idx = ready_queue.front();
        ready_queue.pop();
        Process &p = processes[idx];

        if (p.remaining_time > 0) {
            cout << " P" << p.pid << " |";

            int exec_time = min(time_quantum, p.remaining_time);
            p.remaining_time -= exec_time;
            current_time += exec_time;

            // Add newly arrived processes
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival_time <= current_time &&
                    processes[i].remaining_time > 0 &&
                    i != idx) {
                    ready_queue.push(i);
                }
            }

            if (p.remaining_time == 0) {
                p.completion_time = current_time;
                p.turnaround_time = p.completion_time - p.arrival_time;
                p.waiting_time = p.turnaround_time - p.burst_time;
                completed++;
            } else {
                ready_queue.push(idx);
            }
        }
    }

    cout << "\n\nProcess Details:\n";
    cout << "PID\tAT\tBT\tCT\tTAT\tWT\n";

    for (auto p : processes) {
        cout << p.pid << "\t"
             << p.arrival_time << "\t"
             << p.burst_time << "\t"
             << p.completion_time << "\t"
             << p.turnaround_time << "\t"
             << p.waiting_time << "\n";
    }

    return 0;
}