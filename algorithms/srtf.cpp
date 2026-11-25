#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

#include "srtf.h"

using namespace std;

struct SRTFEntry
{
    int pid;
    int start;
    int end;
};

// Add Gantt entry and merge consecutive same process entries
void addSRTFGanttEntry(vector<SRTFEntry>& chart,
                       int pid, int start, int end)
{
    if (!chart.empty() &&
        chart.back().pid == pid &&
        chart.back().end == start)
    {
        chart.back().end = end;
    }
    else
    {
        chart.push_back({pid, start, end});
    }
}

void srtf(vector<Process>& patients)
{
    int n = patients.size();

    if (n == 0)
    {
        cout << "No patients available!\n";
        return;
    }

    // Reset process values before scheduling
    for (auto& p : patients)
    {
        p.remainingTime = p.burstTime;
        p.completionTime = 0;
        p.turnaroundTime = 0;
        p.waitingTime = 0;
        p.responseTime = 0;
        p.firstStartTime = -1;
    }

    int completed = 0;
    int currentTime = 0;

    vector<SRTFEntry> ganttChart;

    while (completed < n)
    {
        int shortest = -1;

        // Find process with shortest remaining time
        // If tied, lower PID gets priority
        for (int i = 0; i < n; i++)
        {
            if (patients[i].arrivalTime <= currentTime &&
                patients[i].remainingTime > 0)
            {
                if (shortest == -1 ||
                    patients[i].remainingTime < patients[shortest].remainingTime ||
                    (patients[i].remainingTime == patients[shortest].remainingTime &&
                     patients[i].pid < patients[shortest].pid))
                {
                    shortest = i;
                }
            }
        }

        // CPU Idle condition
        if (shortest == -1)
        {
            int nextArrival = -1;

            for (int i = 0; i < n; i++)
            {
                if (patients[i].remainingTime > 0 &&
                    (nextArrival == -1 ||
                     patients[i].arrivalTime < nextArrival))
                {
                    nextArrival = patients[i].arrivalTime;
                }
            }

            addSRTFGanttEntry(ganttChart, -1,
                              currentTime, nextArrival);

            currentTime = nextArrival;
            continue;
        }

        Process& p = patients[shortest];

        // First response time
        if (p.firstStartTime == -1)
        {
            p.firstStartTime = currentTime;
            p.responseTime = currentTime - p.arrivalTime;
        }

        int start = currentTime;

        // Execute process for one time unit
        p.remainingTime--;
        currentTime++;

        addSRTFGanttEntry(ganttChart, p.pid, start, currentTime);

        // Check process completion
        if (p.remainingTime == 0)
        {
            completed++;

            p.completionTime = currentTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
        }
    }

    // Display Gantt Chart
    cout << "\n========== SRTF GANTT CHART ==========\n";

    for (const auto& entry : ganttChart)
    {
        cout << entry.start << " -- ";

        if (entry.pid == -1)
            cout << "IDLE";
        else
            cout << "P" << entry.pid;

        cout << " -- ";
    }

    cout << currentTime << endl;

    // Display Scheduling Table
    cout << "\n========== SRTF SCHEDULING ==========\n";

    cout << "PID\tAT\tBT\tCT\tTAT\tWT\tRT\n";

    for (const auto& p : patients)
    {
        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t"
             << p.completionTime << "\t"
             << p.turnaroundTime << "\t"
             << p.waitingTime << "\t"
             << p.responseTime << endl;
    }

    // Calculate average performance
    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    for (const auto& p : patients)
    {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;
    }

    cout << fixed << setprecision(2);

    cout << "\n========== SRTF PERFORMANCE ==========\n";

    cout << "Average Waiting Time: "
         << totalWT / n << endl;

    cout << "Average Turnaround Time: "
         << totalTAT / n << endl;

    cout << "Average Response Time: "
         << totalRT / n << endl;
}
