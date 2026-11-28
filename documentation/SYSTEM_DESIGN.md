# System Design
## Hospital Emergency Triage – CPU Scheduling Simulator

### 1. System Architecture
The simulator is divided into different functional modules.

The main program manages patient input, validation, menu operations, and performance comparison.

Each scheduling algorithm is implemented in a separate source file.

### 2. System Modules

#### 2.1 Patient Module
File: patient/patient.h

The Process structure stores patient information and scheduling results.

Fields:
- pid
- arrivalTime
- burstTime
- priority
- completionTime
- turnaroundTime
- waitingTime
- responseTime
- remainingTime
- firstStartTime

#### 2.2 Input Module
Implemented in main.cpp.

The system supports two input methods:

1. Manual Patient Input
2. File-based Patient Input

#### 2.3 Validation Module
The system checks:

- Patient ID must not be negative.
- Arrival time must not be negative.
- Burst time must be greater than zero.
- Priority must not be negative.
- Duplicate Patient IDs are not allowed.
- Patient count must be positive.
- Invalid integer input is rejected.

File input also checks missing records, invalid records, and extra data.

#### 2.4 Scheduling Module
The scheduling module contains six algorithms:

- FCFS
- Non-preemptive SJF
- Non-preemptive Priority
- Round Robin
- SRTF
- Preemptive Priority

Each algorithm has its own header and source file inside the algorithms directory.

#### 2.5 Performance Module
The performance module calculates average waiting time, average turnaround time, and average response time.

It also compares all six algorithms and identifies the algorithm with the lowest average waiting time.

### 3. System Workflow

1. Start the simulator.
2. Select the patient input method.
3. Enter patient information manually or load it from patients.txt.
4. Validate the patient information.
5. Display the patient list.
6. Display the scheduling menu.
7. Select a scheduling algorithm or compare all algorithms.
8. Calculate scheduling metrics.
9. Display the scheduling table and Gantt Chart.
10. Return to the menu or exit the program.

### 4. Process Data Isolation
The simulator creates separate copies of the original patient list when running scheduling algorithms.

This prevents one algorithm's scheduling changes from affecting the input data used by another algorithm.

### 5. Project Directory Structure

```text
OS-Lab-Project/
|
|-- algorithms/
|   |-- fcfs.cpp
|   |-- fcfs.h
|   |-- sjf.cpp
|   |-- sjf.h
|   |-- priority.cpp
|   |-- priority.h
|   |-- roundrobin.cpp
|   |-- roundrobin.h
|   |-- srtf.cpp
|   |-- srtf.h
|   |-- preemptive_priority.cpp
|   |-- preemptive_priority.h
|
|-- patient/
|   |-- patient.h
|
|-- documentation/
|   |-- PROJECT_OVERVIEW.md
|   |-- SYSTEM_DESIGN.md
|   |-- ALGORITHMS.md
|   |-- USER_GUIDE.md
|   |-- TESTING.md
|
|-- main.cpp
|-- patients.txt
|-- README.md

