
                if (processes[i].arrival_time <= current_time &&
                    processes[i].remaining_time > 0 &&
                    i != idx) {
                    ready_queue.push(i);
                }
            }

            if (p.remaining_time == 0) {
                p.