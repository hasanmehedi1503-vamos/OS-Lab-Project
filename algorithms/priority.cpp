#include <iostream>
#include <vector>
#include <string>
#include "priority.h"

using namespace std;

void priorityScheduling(vector<Process>& patients)
{
    if (patients.empty())
    {
        cout << "\nNo patients available!\n";
        return;
    }

    size_t n = patients.size();
    int currentTime = 0;
    size_t completed = 0;

    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    double totalResponseTime = 0;

    vector<bool> isCompleted(n, false);
    vector<string> ganttChart;
    vector<int> ganttTime;

    cout << "\n========== PRIORITY SCHEDULING ==========\n";
    cout << "\nPID\tAT\tBT\tPriority\tST\tCT\tTAT\tWT\tRT\n";

    while (completed < n)
    {
        int highestPriority = -1;

        // Find highest priority available patient
        // Smaller priority number means higher priority
        for (size_t i = 0; i < n; i++)
        {
            if (!isCompleted[i] &&
                patients[i].arrivalTime <= currentTime)
            {
                if (highestPriority == -1 ||
                    patients[i].priority <
                    patients[highestPriority].priority ||
                    (patients[i].priority ==
                     patients[highestPriority].priority &&
                     patients[i].arrivalTime <
                     patients[highestPriority].arrivalTime) ||
                    (patients[i].priority ==
                     patients[highestPriority].priority &&
                     patients[i].arrivalTime ==
                     patients[highestPriority].arrivalTime &&
                     patients[i].pid <
                     patients[highestPriority].pid))
                {
                    highestPriority = static_cast<int>(i);
                }
            }
        }

        // CPU Idle Handling
        if (highestPriority == -1)
        {
            int nextArrival = -1;

            for (size_t i = 0; i < n; i++)
            {
                if (!isCompleted[i])
                {
                    if (nextArrival == -1 ||
                        patients[i].arrivalTime < nextArrival)
                    {
                        nextArrival = patients[i].arrivalTime;
                    }
                }
            }

            ganttChart.push_back("IDLE");
            ganttTime.push_back(currentTime);

            currentTime = nextArrival;
            continue;
        }

        Process &p = patients[highestPriority];

        int startTime = currentTime;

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

        isCompleted[highestPriority] = true;
        completed++;

        totalWaitingTime += p.waitingTime;
        totalTurnaroundTime += p.turnaroundTime;
        totalResponseTime += p.responseTime;

        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.priority << "\t\t"
             << startTime << "\t"
             << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\t"
             << p.responseTime << endl;
    }

    ganttTime.push_back(currentTime);

    // Gantt Chart
    cout << "\n========== PRIORITY GANTT CHART ==========\n";

    for (size_t i = 0; i < ganttChart.size(); i++)
    {
        cout << ganttTime[i]
             << " -- " << ganttChart[i] << " -- ";
    }

    cout << currentTime << endl;

    // Average Metrics
    cout << "\nAverage Waiting Time: "
         << totalWaitingTime / n;

    cout << "\nAverage Turnaround Time: "
         << totalTurnaroundTime / n;

    cout << "\nAverage Response Time: "
         << totalResponseTime / n;

    cout << "\n\nPriority Scheduling Completed!\n";
}
