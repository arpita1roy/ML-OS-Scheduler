#include <iostream>
#include <vector>
#include <string>
#include "process.h"
#include "scheduler.h"
#include "ml_model.h"

using namespace std;

int main() {
    vector<Process> processes;
    int n;

    cout << "================ ML-Aware OS Scheduler ================\n";
    cout << "Enter number of processes: ";
    cin >> n;

    // Input processes
    for (int i = 0; i < n; i++) {
        int at, bt;
        cout << "Process " << i + 1 << " Arrival Time: ";
        cin >> at;
        cout << "Process " << i + 1 << " Burst Time: ";
        cin >> bt;
        processes.push_back(Process(i + 1, at, bt));
    }

    cout << "\nChoose mode: 0 = Manual Scheduler, 1 = ML Scheduler: ";
    int mode;
    cin >> mode;

    int scheduler_type;
    int tq = 0;
    string sched_name;

    if (mode == 0) {
        cout << "Choose scheduler: 0=FCFS 1=SJF 2=SRTF 3=RR: ";
        cin >> scheduler_type;

        if (scheduler_type == 0) sched_name = "FCFS";
        else if (scheduler_type == 1) sched_name = "SJF";
        else if (scheduler_type == 2) sched_name = "SRTF";
        else sched_name = "RR";

        if (scheduler_type == 3) {
            cout << "Enter Time Quantum for RR: ";
            cin >> tq;
        }
    } else {
        // ML predicts scheduler and TQ
        scheduler_type = choose_scheduler(processes);
        tq = predict_time_quantum(processes);

        if (scheduler_type == 0) sched_name = "FCFS";
        else if (scheduler_type == 1) sched_name = "SJF";
        else if (scheduler_type == 2) sched_name = "SRTF";
        else sched_name = "RR";
    }

    cout << "\nSelected Scheduler: " << sched_name << endl;
    if (scheduler_type == 3) cout << "Time Quantum = " << tq << endl;

    // Run scheduler
    if (scheduler_type == 0) fcfs(processes);
    else if (scheduler_type == 1) sjf(processes);
    else if (scheduler_type == 2) srtf(processes);
    else round_robin(processes, tq);

    // Ask user to log this run
    cout << "\nDo you want to log this run to CSV? (1=Yes / 0=No): ";
    int log_choice;
    cin >> log_choice;

    if (log_choice == 1) {
        log_runtime_data(processes, sched_name, tq); // Fixed: pass string, not int
        cout << "Run logged successfully!\n";
    }

    cout << "\n================= Simulation Complete =================\n";
    return 0;
}
 

