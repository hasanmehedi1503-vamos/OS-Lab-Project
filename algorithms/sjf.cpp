#include <iostream>
#include <vector>
#include <string>
#include "sjf.h"

using namespace std;

void sjf(vector<Process>& patients)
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

    cout << "\n========== SJF SCHEDULING ==========\n";
    cout << "\nPID\tAT\tBT\tST\tCT\tTAT\tWT\tRT\n";

    while (completed < n)
    {
        int shortest = -1;

        // Find shortest available process
        for (size_t i = 0; i < n; i++)
        {
            if (!isCompleted[i] &&
                patients[i].arrivalTime <= currentTime)
            {
                if (shortest == -1 ||
                    patients[i].burstTime <
                    patients[shortest].burstTime ||
                    (patients[i].burstTime ==
                     patients[shortest].burstTime &&
                     patients[i].pid < patients[shortest].pid))
                {
                    shortest = static_cast<int>(i);
                }
            }
        }

        // CPU Idle Handling
        if (shortest == -1)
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

        Process &p = patients[shortest];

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

        isCompleted[shortest] = true;
        completed++;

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

    ganttTime.push_back(currentTime);

    // Gantt Chart
    cout << "\n========== SJF GANTT CHART ==========\n";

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

    cout << "\n\nSJF Scheduling Completed!\n";
}
