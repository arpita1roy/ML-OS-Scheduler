#include <iostream>
#include <vector>
#include <algorithm>
#include "process.h"

using namespace std;

bool compareArrival(Process a, Process b) {
    return a.arrival_time < b.arrival_time;
}

int main() {
    vector<Process> processes;
    processes.push_back(Process(1, 0, 5));
    processes.push_back(Process(2, 1, 3));
    processes.push_back(Process(3, 2, 8));

    sort(processes.begin(), processes.end(), compareArrival);

    int current_time = 0;
    int n = processes.size();

    for (int i = 0; i < n; i++) {

        if (current_time < processes[i].arrival_time) {
            current_time = processes[i].arrival_time;
        }

        current_time += processes[i].burst_time;

        processes[i].completion_time = current_time;
        processes[i].turnaround_time =
            processes[i].completion_time - processes[i].arrival_time;

        processes[i].waiting_time =
            processes[i].turnaround_time - processes[i].burst_time;
    }

    cout << "\nPID AT BT CT TAT WT\n";
    for (auto p : processes) {
        cout << p.pid << "  "
             << p.arrival_time << "  "
             << p.burst_time << "  "
             << p.completion_time << "  "
             << p.turnaround_time << "  "
             << p.waiting_time << endl;
    }

    return 0;
}