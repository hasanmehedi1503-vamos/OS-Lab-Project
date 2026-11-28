# Project Overview
## Hospital Emergency Triage – CPU Scheduling Simulator

### 1. Introduction
The Hospital Emergency Triage – CPU Scheduling Simulator is a C++17 based project that demonstrates different CPU scheduling algorithms using a hospital patient management scenario.

In this project, each patient is represented as a process. The simulator schedules patients according to different CPU scheduling techniques and calculates their performance metrics.

### 2. Objectives
The main objectives of this project are:

- To understand CPU scheduling concepts.
- To implement different CPU scheduling algorithms.
- To compare scheduling algorithm performance.
- To calculate waiting time, turnaround time, completion time, and response time.
- To display scheduling sequences using Gantt Charts.
- To demonstrate CPU idle time.
- To practice C++ programming and problem-solving.

### 3. Technologies Used
- Programming Language: C++17
- Compiler: G++
- Operating System: Ubuntu Linux
- Development Environment: Visual Studio Code / Ubuntu Terminal
- Version Control: Git and GitHub

### 4. Main Features
- Manual patient input.
- File-based patient input.
- Input validation.
- Six CPU scheduling algorithms.
- Interactive menu system.
- Text-based Gantt Chart.
- CPU idle time display.
- Scheduling performance calculation.
- Average performance comparison.
- Best algorithm detection based on average waiting time.

### 5. Scheduling Algorithms
The simulator implements the following algorithms:

1. First Come First Serve (FCFS)
2. Shortest Job First (Non-preemptive SJF)
3. Non-preemptive Priority Scheduling
4. Round Robin (RR)
5. Shortest Remaining Time First (SRTF)
6. Preemptive Priority Scheduling

### 6. Patient Information
Each patient contains the following information:

| Field | Description |
|---|---|
| PID | Unique Patient ID |
| Arrival Time (AT) | Time when the patient arrives |
| Burst Time (BT) | Required treatment or CPU execution time |
| Priority | Patient priority level |
| Completion Time (CT) | Time when execution finishes |
| Turnaround Time (TAT) | Total time spent in the system |
| Waiting Time (WT) | Total waiting time |
| Response Time (RT) | Time until first execution |

### 7. Performance Metrics
The simulator calculates:

- Completion Time (CT)
- Turnaround Time (TAT)
- Waiting Time (WT)
- Response Time (RT)
- Average Waiting Time
- Average Turnaround Time
- Average Response Time

### 8. Algorithm Comparison
The Compare All Algorithms option runs all six algorithms using separate copies of the original patient data.

It displays the average waiting time, average turnaround time, and average response time of each algorithm.

The algorithm with the lowest average waiting time is identified as the best algorithm. If multiple algorithms have practically equal values within the implemented tolerance, all are displayed.

### 9. Conclusion
This project demonstrates how different CPU scheduling algorithms work and how they affect system performance. It provides practical experience with process scheduling, input validation, data handling, and performance analysis using C++.
