# User Guide
## Hospital Emergency Triage – CPU Scheduling Simulator

### 1. Requirements
- Ubuntu Linux
- G++ compiler
- C++17 support

### 2. Open the Project Directory

Open the Ubuntu Terminal and run:

```bash
cd ~/OS-Lab-Project
```

### 3. Compile the Project

Run the following command:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp algorithms/fcfs.cpp algorithms/sjf.cpp algorithms/priority.cpp algorithms/roundrobin.cpp algorithms/srtf.cpp algorithms/preemptive_priority.cpp -o hospital_test
```

### 4. Run the Simulator

After successful compilation, run:

```bash
./hospital_test
```

### 5. Select Patient Input Method

The simulator provides two input methods:

1. Manual Patient Input
2. File-based Patient Input

For manual input, enter the patient information when requested.

For file-based input, make sure `patients.txt` exists in the project root directory.

### 6. File Input Format

The first line contains the number of patients.

Each following line contains:

PID Arrival_Time Burst_Time Priority

Example:

```text
5
1 0 7 2
2 2 4 1
3 4 5 3
4 6 3 2
5 8 6 1
```

### 7. Scheduling Menu

After loading patient information, select an option:

1. FCFS
2. Non-preemptive SJF
3. Non-preemptive Priority
4. Round Robin
5. SRTF
6. Preemptive Priority
7. Compare All Algorithms
8. Exit

### 8. Round Robin

When selecting Round Robin, enter a positive time quantum.

### 9. Compare All Algorithms

Select option 7 to compare all six scheduling algorithms.

The simulator displays average waiting time, average turnaround time, and average response time.

### 10. Exit

Select option 8 to exit the simulator.
