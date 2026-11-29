# Testing Documentation
## Hospital Emergency Triage – CPU Scheduling Simulator

### 1. Introduction

This document describes the testing process and actual test results of the Hospital Emergency Triage – CPU Scheduling Simulator.

The purpose of testing is to verify input validation, scheduling algorithms, performance calculations, CPU idle time, and menu operations.

### 2. Compilation Test

Compile the project using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp algorithms/fcfs.cpp algorithms/sjf.cpp algorithms/priority.cpp algorithms/roundrobin.cpp algorithms/srtf.cpp algorithms/preemptive_priority.cpp -o hospital_test
```

Actual Result:
- Project compiled successfully.
- No compilation errors occurred.
- No compiler warnings were reported.

Status: PASS

### 3. Input Testing

| Test Case | Expected Result | Actual Result |
|---|---|---|
| Valid manual input | Patient data accepted | PASS |
| Valid file input | Patient data loaded | PASS |
| Negative arrival time | Input rejected | PASS |
| Negative priority | Input rejected | PASS |
| Zero burst time | Input rejected | PASS |
| Duplicate PID | Input rejected | PASS |
| Zero patient count | Input rejected | PASS |
| Negative patient count | Input rejected | PASS |
| Invalid integer input | Input rejected | Not Tested |
| Missing file | Error message displayed | Not Tested |
| Extra file data | Input rejected | Not Tested |

### 4. Scheduling Algorithm Testing

The following six algorithms were tested:

1. FCFS
2. Non-preemptive SJF
3. Non-preemptive Priority
4. Round Robin
5. SRTF
6. Preemptive Priority

Actual Results:
- All six algorithms executed successfully.
- Gantt Charts were displayed.
- CT, TAT, WT, and RT were calculated.
- Average Waiting Time, Turnaround Time, and Response Time were displayed.

Status: PASS

### 5. Round Robin Testing

Round Robin was tested using a positive time quantum.

Actual Result:
- Positive time quantum was accepted.
- Round Robin scheduling executed successfully.
- Gantt Chart and performance metrics were displayed.

Zero and negative time quantum tests have not been performed.

Status: PARTIALLY TESTED

### 6. Comparison Testing

Compare All Algorithms was tested.

Actual Result:
- All six algorithms executed.
- Separate copies of patient data were used.
- Average WT, TAT, and RT were displayed.
- The algorithm with the lowest average waiting time was identified.

Test Result:
- Best algorithm by average waiting time: SRTF
- Average Waiting Time: 4.00

Status: PASS

### 7. CPU Idle Time Testing

A test was performed with patients arriving at different times.

Actual Gantt Chart:

```text
0 -- IDLE -- 2 -- P3 -- 3 -- P6 -- 4
```

Actual Result:
- CPU idle time was displayed correctly.
- Scheduling started when the first patient arrived.

Status: PASS

### 8. Tie-Breaking Testing

A test was performed using multiple patients with the same arrival time.

Actual Result:
- FCFS selected the patient with the lower PID first.
- The execution order was P1, P2, P3.

Status: PASS

### 9. Menu Testing

The interactive menu was tested.

Actual Result:
- Scheduling options were displayed.
- The program returned to the menu after execution.
- Compare All Algorithms worked successfully.
- Exit option terminated the program successfully.

Status: PASS

### 10. Overall Test Results

| Test Category | Result |
|---|---|
| Compilation | PASS |
| Manual Input | PASS |
| File Input | PASS |
| Input Validation | PASS (selected cases) |
| Scheduling Algorithms | PASS |
| Performance Metrics | PASS |
| Algorithm Comparison | PASS |
| CPU Idle Time | PASS |
| FCFS Tie-Breaking | PASS |
| Interactive Menu | PASS |
| Exit Option | PASS |
| Round Robin Invalid Quantum | Not Tested |
| Invalid Integer Input | Not Tested |
| Missing File | Not Tested |
| Extra File Data | Not Tested |

### 11. Conclusion

The project was successfully compiled and the main scheduling features were tested.

All six scheduling algorithms, manual and file-based input, selected input validation cases, performance metrics, comparison functionality, CPU idle time, and interactive menu operations worked successfully.

Some additional negative test cases remain untested and should be checked before final submission.
