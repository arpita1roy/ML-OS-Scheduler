#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include "scheduler.h"
#include <fstream>

using namespace std;

/* ================= GANTT BLOCK ================= */

struct GanttBlock {
    int pid;
    int start;
    int end;
};

/* ================= HELPER FUNCTIONS ================= */

bool compareArrival(Process a, Process b) {
    return a.arrival_time < b.arrival_time;
}

double average_burst_time(const vector<Process>& processes) {
    double sum = 0;
    for (auto &p : processes)
        sum += p.burst_time;
    return sum / processes.size();
}

/* ================= FCFS ================= */

void fcfs(vector<Process>& processes) {

    sort(processes.begin(), processes.end(), compareArrival);

    int current_time = 0;
    vector<GanttBlock> gantt;

    for (size_t i = 0; i < processes.size(); i++) {

        if (current_time < processes[i].arrival_time)
            current_time = processes[i].arrival_time;

        int start = current_time;
        current_time += processes[i].burst_time;
        int end = current_time;

        gantt.push_back({processes[i].pid, start, end});

        processes[i].completion_time = end;
        processes[i].turnaround_time =
            end - processes[i].arrival_time;
        processes[i].waiting_time =
            processes[i].turnaround_time - processes[i].burst_time;
    }

    cout << "\nFCFS Scheduling Result\n";
    cout << "PID AT BT CT TAT WT\n";

    for (auto &p : processes) {
        cout << p.pid << "  "
             << p.arrival_time << "  "
             << p.burst_time << "  "
             << p.completion_time << "  "
             << p.turnaround_time << "  "
             << p.waiting_time << endl;
    }

    cout << "\nGantt Chart:\n|";
    for (auto &g : gantt)
        cout << " P" << g.pid << " |";
    cout << "\n";

    cout << gantt[0].start;
    for (auto &g : gantt)
        cout << "   " << g.end;
    cout << endl;

    double total_wt = 0, total_tat = 0;
    for (auto &p : processes) {
        total_wt += p.waiting_time;
        total_tat += p.turnaround_time;
    }

    cout << "\nAverage Waiting Time = "
         << total_wt / processes.size() << endl;

    cout << "Average Turnaround Time = "
         << total_tat / processes.size() << endl;
}

/* ================= ROUND ROBIN ================= */

void round_robin(vector<Process>& processes, int tq) {

    int n = processes.size();
    queue<int> q;
    int current_time = 0, completed = 0;

    for (auto &p : processes)
        p.remaining_time = p.burst_time;

    vector<bool> in_queue(n, false);

    cout << "\nRound Robin Scheduling (TQ = " << tq << ")\n";
    cout << "Gantt Chart:\n|";

    while (completed < n) {

        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time &&
                !in_queue[i] &&
                processes[i].remaining_time > 0) {

                q.push(i);
                in_queue[i] = true;
            }
        }

        if (q.empty()) {
            current_time++;
            continue;
        }

        int idx = q.front();
        q.pop();

        cout << " P" << processes[idx].pid << " |";

        int exec = min(tq, processes[idx].remaining_time);
        processes[idx].remaining_time -= exec;
        current_time += exec;

        if (processes[idx].remaining_time > 0)
            q.push(idx);
        else {
            processes[idx].completion_time = current_time;
            completed++;
        }
    }

    cout << "\n\nPID AT BT CT TAT WT\n";

    for (auto &p : processes) {
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;

        cout << p.pid << "  "
             << p.arrival_time << "  "
             << p.burst_time << "  "
             << p.completion_time << "  "
             << p.turnaround_time << "  "
             << p.waiting_time << endl;
    }

    double total_wt = 0, total_tat = 0;
    for (auto &p : processes) {
        total_wt += p.waiting_time;
        total_tat += p.turnaround_time;
    }

    cout << "\nAverage Waiting Time = "
         << total_wt / processes.size() << endl;

    cout << "Average Turnaround Time = "
         << total_tat / processes.size() << endl;
}

void sjf(vector<Process>& processes) {

    int n = processes.size();
    int current_time = 0;
    int completed = 0;

    vector<bool> done(n, false);

    cout << "\nSJF (Non-Preemptive) Scheduling\n";
    cout << "Gantt Chart:\n|";

    while (completed < n) {

        int idx = -1;
        int min_bt = 1e9;

        // pick shortest job among arrived
        for (int i = 0; i < n; i++) {
            if (!done[i] &&
                processes[i].arrival_time <= current_time &&
                processes[i].burst_time < min_bt) {

                min_bt = processes[i].burst_time;
                idx = i;
            }
        }

        // CPU idle
        if (idx == -1) {
            current_time++;
            continue;
        }

        cout << " P" << processes[idx].pid << " |";

        current_time += processes[idx].burst_time;
        processes[idx].completion_time = current_time;

        processes[idx].turnaround_time =
            processes[idx].completion_time - processes[idx].arrival_time;

        processes[idx].waiting_time =
            processes[idx].turnaround_time - processes[idx].burst_time;

        done[idx] = true;
        completed++;
    }

    cout << "\n\nPID AT BT CT TAT WT\n";
    for (auto &p : processes) {
        cout << p.pid << "  "
             << p.arrival_time << "  "
             << p.burst_time << "  "
             << p.completion_time << "  "
             << p.turnaround_time << "  "
             << p.waiting_time << endl;
    }
}
void srtf(vector<Process>& processes) {

    int n = processes.size();
    int completed = 0;
    int current_time = 0;
    int prev = -1;

    for (auto &p : processes)
        p.remaining_time = p.burst_time;

    cout << "\nSRTF Scheduling\n";
    cout << "Gantt Chart:\n|";

    while (completed < n) {

        int idx = -1;
        int min_rt = 1e9;

        // pick process with minimum remaining time
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time &&
                processes[i].remaining_time > 0 &&
                processes[i].remaining_time < min_rt) {

                min_rt = processes[i].remaining_time;
                idx = i;
            }
        }

        // CPU idle
        if (idx == -1) {
            current_time++;
            continue;
        }

        // context switch visualization
        if (prev != idx) {
            cout << " P" << processes[idx].pid << " |";
            prev = idx;
        }

        processes[idx].remaining_time--;
        current_time++;

        if (processes[idx].remaining_time == 0) {
            completed++;
            processes[idx].completion_time = current_time;
            processes[idx].turnaround_time =
                processes[idx].completion_time - processes[idx].arrival_time;
            processes[idx].waiting_time =
                processes[idx].turnaround_time - processes[idx].burst_time;
        }
    }

    cout << "\n\nPID AT BT CT TAT WT\n";
    for (auto &p : processes) {
        cout << p.pid << "  "
             << p.arrival_time << "  "
             << p.burst_time << "  "
             << p.completion_time << "  "
             << p.turnaround_time << "  "
             << p.waiting_time << endl;
    }
}
void log_runtime_data(const vector<Process>& processes,
                      const string& scheduler,
                      int tq) {

    ofstream file("runtime_data.csv", ios::app);

    for (auto &p : processes) {
        file << scheduler << ","
             << tq << ","
             << p.arrival_time << ","
             << p.burst_time << ","
             << p.waiting_time << ","
             << p.turnaround_time << "\n";
    }

    file.close();
}