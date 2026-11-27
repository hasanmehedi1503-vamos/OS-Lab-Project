#include <iostream>
#include <vector>
#include <string>
#include "preemptive_priority.h"

using namespace std;

void preemptivePriority(vector<Process>& patients)
{
    if (patients.empty())
    {
        cout << "\nNo patients available!\n";
        return;
    }

    int n = patients.size();

    int currentTime = 0;
    int completed = 0;

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    vector<string> ganttChart;
    vector<int> ganttTime;

    cout << "\n========== PREEMPTIVE PRIORITY SCHEDULING ==========\n";

    // Continue until all patients are completed
    while (completed < n)
    {
        int selected = -1;

        // Find highest priority available patient
        // Smaller priority number means higher priority
        // Lower PID wins when priority is equal

        for (int i = 0; i < n; i++)
        {
            if (patients[i].arrivalTime <= currentTime &&
                patients[i].remainingTime > 0)
            {
                if (selected == -1 ||
                    patients[i].priority < patients[selected].priority ||
                    (patients[i].priority == patients[selected].priority &&
                     patients[i].pid < patients[selected].pid))
                {
                    selected = i;
                }
            }
        }

        string currentProcess;

        // CPU Idle Time
        if (selected == -1)
        {
            currentProcess = "IDLE";
        }
        else
        {
            Process &p = patients[selected];

            currentProcess = "P" + to_string(p.pid);

            // Record first response time
            if (p.firstStartTime == -1)
            {
                p.firstStartTime = currentTime;
            }

            // Execute for one time unit
            p.remainingTime--;

            // Check completion
            if (p.remainingTime == 0)
            {
                p.completionTime = currentTime + 1;

                p.turnaroundTime =
                    p.completionTime - p.arrivalTime;

                p.waitingTime =
                    p.turnaroundTime - p.burstTime;

                p.responseTime =
                    p.firstStartTime - p.arrivalTime;

                totalWT += p.waitingTime;
                totalTAT += p.turnaroundTime;
                totalRT += p.responseTime;

                completed++;
            }
        }

        // Build Gantt Chart
        // Merge consecutive execution of same process

        if (ganttChart.empty() ||
            ganttChart.back() != currentProcess)
        {
            ganttChart.push_back(currentProcess);
            ganttTime.push_back(currentTime);
        }

        currentTime++;
    }

    ganttTime.push_back(currentTime);

    // Display Patient Scheduling Information

    cout << "\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT\tRT\n";

    for (const auto &p : patients)
    {
        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.priority << "\t\t"
             << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\t"
             << p.responseTime << endl;
    }

    // Display Gantt Chart

    cout << "\n========== PREEMPTIVE PRIORITY GANTT CHART ==========\n";

    for (size_t i = 0; i < ganttChart.size(); i++)
    {
        cout << ganttTime[i]
             << " -- " << ganttChart[i] << " -- ";
    }

    cout << currentTime << endl;

    // Display Average Performance

    cout << "\nAverage Waiting Time: "
         << totalWT / n;

    cout << "\nAverage Turnaround Time: "
         << totalTAT / n;

    cout << "\nAverage Response Time: "
         << totalRT / n;

    cout << "\n\nPreemptive Priority Scheduling Completed!\n";
}
