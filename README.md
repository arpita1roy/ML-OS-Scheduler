The ML-Aware OS Scheduler is a C++ project that simulates CPU scheduling with ML integration to dynamically select 
the most suitable scheduler (FCFS, SJF, SRTF, or RR) and predict the optimal time quantum for Round Robin. Unlike traditional schedulers, 
it uses a trained ML model to make runtime decisions, improving efficiency and adaptability. The project logs 
process execution data (arrival time, burst time, waiting time, turnaround time, completion time) to runtime_data.csv for continuous learning. 
It displays Gantt charts, per-process metrics, and average waiting and turnaround times, providing full visualization of scheduling. Users can run 
the project via:
g++ -std=c++11 main.cpp scheduler.cpp ml_model.cpp -o ml_aware_os_scheduler 
and execute it in the terminal. Python 3 with libraries pandas, scikit-learn, and joblib is required for ML prediction. 
The workflow is: 
1. ML predicts scheduler and time quantum
2. selected scheduler executes processes
3. statistics and Gantt chart are displayed
4. runtime data is logged.
This project demonstrates dynamic scheduler selection, optimized RR scheduling, and continuous learning from logged data, making it a
step above traditional OS scheduler simulators and suitable for educational, research, and experimental purposes
