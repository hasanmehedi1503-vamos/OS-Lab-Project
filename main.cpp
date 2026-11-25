#include <iostream>
#include <vector>
#include <set>
#include <iomanip>
#include <string>

#include "patient/patient.h"
#include "algorithms/fcfs.h"
#include "algorithms/sjf.h"
#include "algorithms/priority.h"
#include "algorithms/roundrobin.h"
#include "algorithms/srtf.h"

using namespace std;

struct Performance
{
string name;
double avgWT;
double avgTAT;
double avgRT;
};

int main()
{
int n;

vector<Process> patients;
set<int> usedIDs;

cout << "=================================\n";
cout << " HOSPITAL EMERGENCY SYSTEM\n";
cout << " CPU SCHEDULING SIMULATOR\n";
cout << "=================================\n";

cout << "Enter number of patients: ";
cin >> n;

if (cin.fail() || n <= 0)
{
    cout << "Invalid number of patients!\n";
    return 0;
}

// Manual Patient Input

for (int i = 0; i < n; i++)
{
    Process p;

    cout << "\nEnter information for Patient "
         << i + 1 << endl;

    cout << "Patient ID: ";
    cin >> p.pid;

    if (cin.fail() || p.pid <= 0 ||
        usedIDs.count(p.pid))
    {
        cout << "Invalid or duplicate Patient ID!\n";
        return 0;
    }

    usedIDs.insert(p.pid);

    cout << "Arrival Time: ";
    cin >> p.arrivalTime;

    if (cin.fail() || p.arrivalTime < 0)
    {
        cout << "Invalid Arrival Time!\n";
        return 0;
    }

    cout << "Treatment Time: ";
    cin >> p.burstTime;

    if (cin.fail() || p.burstTime <= 0)
    {
        cout << "Invalid Treatment Time!\n";
        return 0;
    }

    cout << "Priority: ";
    cin >> p.priority;

    if (cin.fail() || p.priority <= 0)
    {
        cout << "Invalid Priority!\n";
        return 0;
    }

    // Initialize Process Values

    p.completionTime = 0;
    p.turnaroundTime = 0;
    p.waitingTime = 0;
    p.responseTime = 0;
    p.remainingTime = p.burstTime;
    p.firstStartTime = -1;

    patients.push_back(p);
}

// Display Patient Information

cout << "\n========== PATIENT LIST ==========\n";

cout << "PID\tArrival\tTreatment\tPriority\n";

for (const auto &p : patients)
{
    cout << p.pid << "\t"
         << p.arrivalTime << "\t"
         << p.burstTime << "\t\t"
         << p.priority << endl;
}

cout << "\nPatient information saved successfully!\n";

// Create Independent Copies for Each Algorithm

vector<Process> fcfsPatients = patients;
vector<Process> sjfPatients = patients;
vector<Process> priorityPatients = patients;
vector<Process> rrPatients = patients;
vector<Process> srtfPatients = patients;

// Run Scheduling Algorithms

fcfs(fcfsPatients);

sjf(sjfPatients);

priorityScheduling(priorityPatients);

int quantum;

cout << "\nEnter Time Quantum for Round Robin: ";
cin >> quantum;

if (cin.fail() || quantum <= 0)
{
    cout << "Invalid Time Quantum!\n";
    return 0;
}

roundRobin(rrPatients, quantum);

srtf(srtfPatients);

// Calculate Performance

auto calculatePerformance = [](string name,
                               const vector<Process>& data)
{
    Performance result;

    double totalWT = 0;
    double totalTAT = 0;
    double totalRT = 0;

    for (const auto &p : data)
    {
        totalWT += p.waitingTime;
        totalTAT += p.turnaroundTime;
        totalRT += p.responseTime;
    }

    result.name = name;
    result.avgWT = totalWT / data.size();
    result.avgTAT = totalTAT / data.size();
    result.avgRT = totalRT / data.size();

    return result;
};

// Store All Algorithm Results

vector<Performance> results = {
    calculatePerformance("FCFS", fcfsPatients),
    calculatePerformance("SJF", sjfPatients),
    calculatePerformance("Priority", priorityPatients),
    calculatePerformance("Round Robin", rrPatients),
    calculatePerformance("SRTF", srtfPatients)
};

// Performance Comparison

cout << "\n\n========== SCHEDULING PERFORMANCE COMPARISON ==========\n";

cout << left
     << setw(15) << "Algorithm"
     << setw(15) << "Avg WT"
     << setw(15) << "Avg TAT"
     << setw(15) << "Avg RT" << endl;

cout << "------------------------------------------------------------\n";

for (const auto &r : results)
{
    cout << left
         << setw(15) << r.name
         << setw(15) << fixed << setprecision(2) << r.avgWT
         << setw(15) << r.avgTAT
         << setw(15) << r.avgRT
         << endl;
}

cout << "============================================================\n";

// Best Algorithm Detection
// Lowest Average Waiting Time is the Best

cout << "\n\n========== BEST SCHEDULING ALGORITHM ==========\n";

double bestAvgWT = results[0].avgWT;

for (size_t i = 1; i < results.size(); i++)
{
    if (results[i].avgWT < bestAvgWT)
    {
        bestAvgWT = results[i].avgWT;
    }
}

// Detect Tie

vector<size_t> bestAlgorithms;

for (size_t i = 0; i < results.size(); i++)
{
    if (results[i].avgWT <= bestAvgWT + 0.001)
    {
        bestAlgorithms.push_back(i);
    }
}

cout << "\nBest Average Waiting Time: "
     << fixed << setprecision(2)
     << bestAvgWT << endl;

cout << "\n------------------------------------------\n";

if (bestAlgorithms.size() == 1)
{
    cout << "BEST SCHEDULING ALGORITHM: "
         << results[bestAlgorithms[0]].name << endl;
}
else
{
    cout << "MULTIPLE BEST SCHEDULING ALGORITHMS:\n";

    for (size_t index : bestAlgorithms)
    {
        cout << results[index].name << endl;
    }
}

// Display Best Algorithm Details

cout << "\nBEST ALGORITHM PERFORMANCE DETAILS\n";

for (size_t index : bestAlgorithms)
{
    cout << "\nAlgorithm: "
         << results[index].name << endl;

    cout << "Average WT: "
         << results[index].avgWT << endl;

    cout << "Average TAT: "
         << results[index].avgTAT << endl;

    cout << "Average RT: "
         << results[index].avgRT << endl;
}

cout << "------------------------------------------\n";

return 0;

}
