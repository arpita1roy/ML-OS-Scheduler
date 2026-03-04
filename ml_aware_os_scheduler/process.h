#ifndef PROCESS_H
#define PROCESS_H

#include <string>

struct Process {
    int pid;            // Process ID
    int arrival_time;   // When process arrives in ready queue
    int burst_time;     // CPU time needed
    int remaining_time; // For preemptive scheduling
    int completion_time;
    int waiting_time;
    int turnaround_time;

    Process(int id, int at, int bt) {
        pid = id;
        arrival_time = at;
        burst_time = bt;
        remaining_time = bt;
        completion_time = 0;
        waiting_time = 0;
        turnaround_time = 0;
    }
};

#endif