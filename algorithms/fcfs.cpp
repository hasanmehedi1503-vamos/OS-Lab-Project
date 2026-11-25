#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include "fcfs.h"

using namespace std;

void fcfs(vector<Process>& patients)
{
    if (patients.empty())
    {
        cout << "\nNo patients available!\n";
        return;
    }

    // Sort by Arrival Time, then lower PID
    stable_sort(patients.begin(), patients.end(),
        [](const Process& a, const Process& b)
        {
            if (a.arrivalTime != b.arrivalTime)
                return a.arrivalTime < b.arrivalTime;

            return a.pid < b.pid;
        });

    int currentTime = 0;

    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    double totalResponseTime = 0;

    vector<string> ganttChart;
    vector<int> ganttTime;

    cout << "\n========== FCFS SCHEDULING ==========\n";

    cout << "\nPID\tAT\tBT\tST\tCT\tTAT\tWT\tRT\n";

    for (auto &p : patients)
    {
        int startTime = max(currentTime, p.arrivalTime);

        // CPU Idle Time
        if (currentTime < p.arrivalTime)
        {
            ganttChart.push_back("IDLE");
            ganttTime.push_back(currentTime);
        }

        // Patient execution
        ganttChart.push_back("P" + to_string(p.pid));
        ganttTime.push_back(startTime);

        p.firstStartTime = startTime;

        p.completionTime = startTime + p.burstTime;

        p.turnaroundTime =
            p.completionTime - p.arrivalTime;

        p.waitingTime =
            p.turnaroundTime - p.burstTime;

        p.responseTime =
            startTime - p.arrivalTime;

        p.remainingTime = 0;

        currentTime = p.completionTime;

        totalWaitingTime += p.waitingTime;
        totalTurnaroundTime += p.turnaroundTime;
        totalResponseTime += p.responseTime;

        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << startTime << "\t"
             << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\t"
             << p.responseTime << endl;
    }

    // Final completion time
    ganttTime.push_back(currentTime);

    // Display Gantt Chart
    cout << "\n========== FCFS GANTT CHART ==========\n";

    for (size_t i = 0; i < ganttChart.size(); i++)
    {
        cout << ganttTime[i]
             << " -- " << ganttChart[i] << " -- ";
    }

    cout << currentTime << endl;

    // Average Metrics
    cout << "\nAverage Waiting Time: "
         << totalWaitingTime / patients.size();

    cout << "\nAverage Turnaround Time: "
         << totalTurnaroundTime / patients.size();

    cout << "\nAverage Response Time: "
         << totalResponseTime / patients.size();

    cout << "\n\nFCFS Scheduling Completed!\n";
}
