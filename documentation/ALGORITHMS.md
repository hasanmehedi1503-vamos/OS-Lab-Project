# CPU Scheduling Algorithms

## 1. First Come First Serve (FCFS)
- FCFS is a non-preemptive scheduling algorithm.
- The patient who arrives first gets the CPU first.
- If arrival times are equal, the lower PID is selected first.
- The CPU remains idle when no patient has arrived.

## 2. Shortest Job First (SJF)
- SJF is a non-preemptive scheduling algorithm.
- The patient with the shortest burst time is selected.
- If burst times are equal, the lower PID is selected.
- The CPU waits when no patient is available.

## 3. Non-preemptive Priority Scheduling
- The patient with the highest priority is selected first.
- A smaller priority number means higher priority.
- If priorities are equal, the lower PID is selected.
- Once execution starts, it continues until completion.

## 4. Round Robin (RR)
- Round Robin is a preemptive scheduling algorithm.
- Each patient gets CPU time according to a user-defined time quantum.
- If a patient is not finished, it goes to the end of the ready queue.
- The time quantum must be greater than zero.

## 5. Shortest Remaining Time First (SRTF)
- SRTF is the preemptive version of SJF.
- The patient with the shortest remaining burst time is selected.
- A newly arrived patient may preempt the current patient.
- If remaining times are equal, the lower PID is selected.

## 6. Preemptive Priority Scheduling
- The patient with the highest priority gets the CPU.
- A smaller priority number means higher priority.
- A newly arrived higher-priority patient can preempt the running patient.
- If priorities are equal, the lower PID is selected.

## 7. Performance Metrics

The simulator calculates the following metrics:

- Completion Time (CT): Time when a patient finishes execution.
- Turnaround Time (TAT): Total time spent in the system.
- Waiting Time (WT): Total time spent waiting.
- Response Time (RT): Time from arrival until first execution.

### Formulas

- TAT = CT - Arrival Time
- WT = TAT - Burst Time
- RT = First Start Time - Arrival Time

## 8. Average Metrics

- Average Waiting Time = Total Waiting Time / Number of Patients
- Average Turnaround Time = Total Turnaround Time / Number of Patients
- Average Response Time = Total Response Time / Number of Patients

## 9. Gantt Chart

The Gantt Chart displays the order and execution time of patients.

IDLE is displayed when the CPU has no patient to execute.

## 10. Algorithm Comparison

The simulator compares all six algorithms using separate copies of patient data.

The algorithm with the lowest average waiting time is identified as the best algorithm.
