#include "ml_model.h"
#include <string>  
#include "process.h" 
#include <iostream>

using namespace std;

/*
 Scheduler codes:
 0 = FCFS
 1 = SJF
 2 = SRTF
 3 = RR
*/

// Heuristic ML (Phase-1)
int choose_scheduler(const std::vector<Process>& processes) {
// For now, a dummy ML-based choice:
    // 0 = FCFS, 1 = SJF, 2 = SRTF, 3 = RR
    // Example: choose RR if any burst_time > 5
    for (auto &p : processes)
        if (p.burst_time > 5) return 3; 
    return 0; // otherwise FCFS
}

// Time quantum predictor
int predict_time_quantum(const std::vector<Process>& processes) 
{
    // Dummy ML prediction: average burst_time / 2
    int total = 0;
    for (auto &p : processes) total += p.burst_time;
    return std::max(1, static_cast<int>(total / (2 * processes.size())));
}

int ml_predict_wait(int at, int bt) {
    std::string cmd = "python ml_predict.py " + std::to_string(at) + " " + std::to_string(bt);
    return system(cmd.c_str());
}