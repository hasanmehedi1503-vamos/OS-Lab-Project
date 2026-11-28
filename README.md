# Hospital Emergency Triage – CPU Scheduling Simulator

## 1. Project Overview

Hospital Emergency Triage – CPU Scheduling Simulator is an Operating Systems Lab project developed using C++17.

The project simulates hospital patient treatment scheduling using different CPU scheduling algorithms. Each patient represents a process, treatment time represents CPU burst time, and patient priority represents process priority.

The main purpose of this project is to demonstrate how different CPU scheduling algorithms work and compare their performance through a hospital emergency triage simulation.

## 2. Project Objectives

- Understand CPU scheduling concepts.
- Implement different CPU scheduling algorithms.
- Simulate hospital patient treatment scheduling.
- Calculate scheduling performance metrics.
- Display scheduling sequences using Gantt charts.
- Compare different scheduling algorithms.
- Identify the best-performing algorithm based on average waiting time.

## 3. Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Programming Language |
| Ubuntu Linux | Development Environment |
| Visual Studio Code / Terminal | Code Editing |
| Git | Version Control |
| GitHub | Project Repository |
| Oracle VirtualBox | Virtual Environment |

## 4. Project Features

- Manual Patient Input.
- File-Based Patient Input.
- Input Validation.
- Interactive Menu System.
- Six CPU Scheduling Algorithms.
- Text-Based Gantt Charts.
- CPU Idle Time Display.
- Completion Time Calculation.
- Turnaround Time Calculation.
- Waiting Time Calculation.
- Response Time Calculation.
- Average Performance Metrics.
- Algorithm Performance Comparison.
- Best Algorithm Detection.
- Lower PID Tie-Breaking.
- Independent Process Copies for Each Algorithm.

## 5. Implemented CPU Scheduling Algorithms

The project implements the following algorithms:

### 1. First Come First Serve (FCFS)
Patients are scheduled according to their arrival time.

### 2. Shortest Job First (Non-preemptive SJF)
The patient with the shortest burst time among the available patients is selected.

### 3. Priority Scheduling (Non-preemptive)
Patients are scheduled according to their priority values.

### 4. Round Robin (RR)
Each patient receives CPU time according to a user-defined time quantum.

### 5. Shortest Remaining Time First (SRTF)
The process with the shortest remaining burst time is selected for execution.

### 6. Preemptive Priority Scheduling
The CPU selects the available process with the highest priority and can interrupt the currently running process when required.

Note: A smaller priority number represents a higher priority.

## 6. Patient Information

Each patient contains the following information:

| Field | Description |
|---|---|
| PID | Unique Patient/Process ID |
| Arrival Time | Time when the patient arrives |
| Burst Time | Required treatment time |
| Priority | Patient priority level |

## 7. Scheduling Performance Metrics

The simulator calculates the following metrics:

- Completion Time (CT)
- Turnaround Time (TAT)
- Waiting Time (WT)
- Response Time (RT)
- Average Turnaround Time
- Average Waiting Time
- Average Response Time

### Formulas

- Turnaround Time = Completion Time - Arrival Time
- Waiting Time = Turnaround Time - Burst Time
- Response Time = First Start Time - Arrival Time

## 8. Patient Input Methods

### Manual Patient Input

Users can enter patient information directly through the terminal.

### File-Based Patient Input

Users can load patient information from an external text file named `patients.txt`.

## 9. Input Validation

The system validates patient information to maintain valid input.

Validation includes:

- Non-negative arrival time.
- Positive burst time.
- Valid priority values.
- Unique patient IDs.
- Non-empty patient list.
- Valid numerical input.

## 10. Interactive Menu

The simulator provides an interactive menu with the following options:

1. Run FCFS Scheduling.
2. Run Non-preemptive SJF Scheduling.
3. Run Non-preemptive Priority Scheduling.
4. Run Round Robin Scheduling.
5. Run SRTF Scheduling.
6. Run Preemptive Priority Scheduling.
7. Compare All Algorithms.
8. Exit.

Users can select an algorithm, execute it, compare algorithm performance, or exit the program.

## 11. Project Directory Structure

```text
OS-Lab-Project/
│
├── main.cpp
├── README.md
├── patients.txt
├── patient/
│   └── patient.h
│
├── algorithms/
│   ├── fcfs.cpp
│   ├── fcfs.h
│   ├── sjf.cpp
│   ├── sjf.h
│   ├── priority.cpp
│   ├── priority.h
│   ├── roundrobin.cpp
│   ├── roundrobin.h
│   ├── srtf.cpp
│   ├── srtf.h
│   ├── preemptive_priority.cpp
│   └── preemptive_priority.h
│
├── documentation/
├── reports/
└── screenshots/
```

## 12. Compilation Instructions

Open the terminal and navigate to the project directory.

```bash
cd ~/OS-Lab-Project
```

Compile the project using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp algorithms/fcfs.cpp algorithms/sjf.cpp algorithms/priority.cpp algorithms/roundrobin.cpp algorithms/srtf.cpp algorithms/preemptive_priority.cpp -o hospital_test
```

## 13. Execution Instructions

Run the compiled program:

```bash
./hospital_test
```

Select the required input method and scheduling algorithm from the interactive menu.

## 14. Performance Comparison

The simulator allows users to compare the performance of all implemented scheduling algorithms.

The comparison includes:

- Average Waiting Time.
- Average Turnaround Time.
- Average Response Time.
- Best Algorithm Detection.

The best algorithm is identified based on the lowest average waiting time.

## 15. Project Team Information

Project Title: Hospital Emergency Triage – CPU Scheduling Simulator

Course: Operating Systems Lab

Programming Language: C++17

Team Name: Dracarys

Team Members: 2

1. Name: Md Mehedi Hasan
Student ID: 242-115-245

2.Name: Jarin Taslim 
Student ID: 242-115-236


Project Instructor:Khalid Bin Selim



## 16. Future Improvements

- Graphical User Interface.
- Database Integration.
- Advanced Scheduling Visualization.
- Real-Time Patient Management.

## 17. Conclusion

This project demonstrates the practical implementation of different CPU scheduling algorithms through a hospital emergency triage simulation.

It helps students understand process scheduling, calculate scheduling metrics, visualize execution sequences, and compare the performance of different scheduling algorithms.
