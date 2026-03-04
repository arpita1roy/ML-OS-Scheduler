#ifndef ML_MODEL_H
#define ML_MODEL_H

#include <vector>
#include "process.h"


void log_runtime_data(const std::vector<Process>& processes,
                      const std::string& scheduler,
                      int tq);

// Predict optimal time quantum
int predict_time_quantum(const std::vector<Process>& processes);

// Decide best scheduler
int choose_scheduler(const std::vector<Process>& processes);

#endif