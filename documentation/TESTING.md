# Testing Documentation
## Hospital Emergency Triage – CPU Scheduling Simulator

### 1. Introduction
This document describes the testing process of the CPU Scheduling Simulator.

The purpose of testing is to verify input validation, scheduling algorithms, performance calculations, and menu operations.

### 2. Compilation Test

Compile the project using:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp algorithms/fcfs.cpp algorithms/sjf.cpp algorithms/priority.cpp algorithms/roundrobin.cpp algorithms/srtf.cpp algorithms/preemptive_priority.cpp -o hospital_test
```

Expected result:
- The program should compile successfully.
- No compilation errors should occur.

### 3. Input Testing

| Test Case | Expected Result |
|---|---|
| Valid manual input | Patient data accepted |
| Valid file input | Patient data loaded |
| Negative arrival time | Input rejected |
| Negative priority | Input rejected |
| Zero burst time | Input rejected |
| Duplicate PID | Input rejected |
| Zero patient count | Input rejected |
| Invalid integer input | Input rejected |
| Missing file | Error message displayed |
| Extra file data | Input rejected |

### 4. Scheduling Algorithm Testing

The following algorithms should be tested:

1. FCFS
2. Non-preemptive SJF
3. Non-preemptive Priority
4. Round Robin
5. SRTF
6. Preemptive Priority

For each algorithm, check:
- Correct execution order.
- Correct Gantt Chart.
- Correct CPU idle time.
- Correct CT, TAT, WT, and RT.
- Correct average metrics.

### 5. Round Robin Testing

Test Round Robin with:
- A valid positive time quantum.
- A zero time quantum.
- A negative time quantum.

Expected result:
- A positive quantum should be accepted.
- Invalid quantum values should be rejected.

### 6. Comparison Testing

Select Compare All Algorithms.

Check that:
- All six algorithms execute.
- Each algorithm uses a separate copy of patient data.
- Average WT, TAT, and RT are displayed.
- The lowest average waiting time is identified.

### 7. Menu Testing

Check that:
- Every menu option works correctly.
- The program returns to the menu after an algorithm finishes.
- Exit option closes the program.

### 8. Test Results

Record the actual results after running each test.

| Test Category | Result |
|---|---|
| Compilation | Pending |
| Manual Input | Pending |
| File Input | Pending |
| Input Validation | Pending |
| Scheduling Algorithms | Pending |
| Performance Metrics | Pending |
| Algorithm Comparison | Pending |
| Interactive Menu | Pending |

### 9. Conclusion

Testing helps verify that the simulator works according to the project requirements. Actual test results should be recorded after executing the test cases.
