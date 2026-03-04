#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "process.h"

void fcfs(std::vector<Process>& processes);
void round_robin(std::vector<Process>& processes, int time_quantum);
void sjf(std::vector<Process>& processes); 
void srtf(std::vector<Process>& processes);

#endif
