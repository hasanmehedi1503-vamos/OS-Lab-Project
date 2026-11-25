#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>

#include "roundrobin.h"

using namespace std;

struct GanttEntry
{
    int pid;
    int start;
    int end;
};

// Add Gantt entry and merge consecutive same process entries
void addRRGanttEntry(vector<GanttEntry>& chart,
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

void roundRobin(vector<Process>& patients, int quantum)
{
    int n = patients.size();

    if (n == 0)
    {
        cout << "No patients available!\n";
        return;
    }

    if (quantum <= 0)
    {
        cout << "Invalid Time Quantum!\n";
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

    // Store original indexes in arrival-time and PID order
    vector<int> order(n);

    for (int i = 0; i < n; i++)
    {
        order[i] = i;
    }

    sort(order.begin(), order.end(),
         [&](int a, int b)
         {
             if (patients[a].arrivalTime != patients[b].arrivalTime)
                 return patients[a].arrivalTime < patients[b].arrivalTime;

             return patients[a].pid < patients[b].pid;
         });

    queue<int> readyQueue;
    vector<bool> visited(n, false);
    vector<GanttEntry> ganttChart;

    int completed = 0;
    int currentTime = 0;
    int nextToArrive = 0;

    while (completed < n)
    {
        // Add all arrived patients to ready queue
        while (nextToArrive < n &&
               patients[order[nextToArrive]].arrivalTime <= currentTime)
        {
            int index = order[nextToArrive];

            readyQueue.push(index);
            visited[index] = true;

            nextToArrive++;
        }

        // CPU Idle condition
        if (readyQueue.empty())
        {
            int nextArrival = patients[order[nextToArrive]].arrivalTime;

            addRRGanttEntry(ganttChart, -1, currentTime, nextArrival);

            currentTime = nextArrival;
            continue;
        }

        int index = readyQueue.front();
        readyQueue.pop();

        Process& p = patients[index];

        // First response time
        if (p.firstStartTime == -1)
        {
            p.firstStartTime = currentTime;
            p.responseTime = currentTime - p.arrivalTime;
        }

        int start = currentTime;

        // Execute for quantum or remaining time
        int executionTime = min(quantum, p.remainingTime);

        currentTime += executionTime;
        p.remainingTime -= executionTime;

        addRRGanttEntry(ganttChart, p.pid, start, currentTime);

        // Add newly arrived patients before re-queuing current patient
        while (nextToArrive < n &&
               patients[order[nextToArrive]].arrivalTime <= currentTime)
        {
            int newIndex = order[nextToArrive];

            readyQueue.push(newIndex);
            visited[newIndex] = true;

            nextToArrive++;
        }

        // Check completion
        if (p.remainingTime > 0)
        {
            readyQueue.push(index);
        }
        else
        {
            completed++;

            p.completionTime = currentTime;
            p.turnaroundTime = p.completionTime - p.arrivalTime;
            p.waitingTime = p.turnaroundTime - p.burstTime;
        }
    }

    // Display Gantt Chart
    cout << "\n========== ROUND ROBIN GANTT CHART ==========\n";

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
    cout << "\n========== ROUND ROBIN SCHEDULING ==========\n";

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

    cout << "\n========== ROUND ROBIN PERFORMANCE ==========\n";

    cout << "Average Waiting Time: "
         << totalWT / n << endl;

    cout << "Average Turnaround Time: "
         << totalTAT / n << endl;

    cout << "Average Response Time: "
         << totalRT / n << endl;
}
