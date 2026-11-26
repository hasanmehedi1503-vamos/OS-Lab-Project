#include <iostream>
#include <vector>
#include <set>
#include <iomanip>
#include <string>
#include <sstream>
#include <fstream>
#include <cstdlib>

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

// Read a valid integer from keyboard
int readInteger(string prompt)
{
    int value;
    string line;

    while (true)
    {
        cout << prompt;

        if (!getline(cin, line))
        {
            cout << "\nInput ended. Program terminated.\n";
            exit(0);
        }

        stringstream ss(line);

        if (ss >> value)
        {
            ss >> ws;

            if (ss.eof())
            {
                return value;
            }
        }

        cout << "Invalid input! Please enter an integer.\n";
    }
}

// Read positive integer
int readPositiveInteger(string prompt)
{
    int value;

    while (true)
    {
        value = readInteger(prompt);

        if (value > 0)
            return value;

        cout << "Value must be greater than 0!\n";
    }
}

// Read non-negative integer
int readNonNegativeInteger(string prompt)
{
    int value;

    while (true)
    {
        value = readInteger(prompt);

        if (value >= 0)
            return value;

        cout << "Negative values are not allowed!\n";
    }
}

// Validate one patient
bool validatePatient(const Process &p, set<int> &usedIDs)
{
    if (p.pid < 0 ||
        p.arrivalTime < 0 ||
        p.burstTime <= 0 ||
        p.priority < 0)
    {
        return false;
    }

    if (usedIDs.count(p.pid))
    {
        return false;
    }

    usedIDs.insert(p.pid);

    return true;
}

// Initialize patient values
void initializePatient(Process &p)
{
    p.completionTime = 0;
    p.turnaroundTime = 0;
    p.waitingTime = 0;
    p.responseTime = 0;
    p.remainingTime = p.burstTime;
    p.firstStartTime = -1;
}

// Manual patient input
vector<Process> manualInput()
{
    vector<Process> patients;
    set<int> usedIDs;

    int n = readPositiveInteger("Enter number of patients: ");

    for (int i = 0; i < n; i++)
    {
        Process p;

        cout << "\nEnter information for Patient "
             << i + 1 << endl;

        while (true)
        {
            p.pid = readNonNegativeInteger("Patient ID: ");

            if (usedIDs.count(p.pid) == 0)
            {
                usedIDs.insert(p.pid);
                break;
            }

            cout << "Duplicate Patient ID! Enter another ID.\n";
        }

        p.arrivalTime =
            readNonNegativeInteger("Arrival Time: ");

        p.burstTime =
            readPositiveInteger("Treatment Time: ");

        p.priority =
            readNonNegativeInteger("Priority: ");

        initializePatient(p);

        patients.push_back(p);
    }

    return patients;
}

// File-based patient input
vector<Process> fileInput()
{
    vector<Process> patients;
    set<int> usedIDs;

    ifstream file("patients.txt");

    if (!file.is_open())
    {
        cout << "Error: Cannot open patients.txt!\n";
        return patients;
    }

    int n;

    if (!(file >> n) || n <= 0)
    {
        cout << "Error: Invalid patient count in file!\n";
        return patients;
    }

    for (int i = 0; i < n; i++)
    {
        Process p;

        if (!(file >> p.pid
                   >> p.arrivalTime
                   >> p.burstTime
                   >> p.priority))
        {
            cout << "Error: Missing or invalid patient data at record "
                 << i + 1 << "!\n";

            patients.clear();
            return patients;
        }

        if (!validatePatient(p, usedIDs))
        {
            cout << "Error: Invalid or duplicate patient data at record "
                 << i + 1 << "!\n";

            patients.clear();
            return patients;
        }

        initializePatient(p);

        patients.push_back(p);
    }

    // Check for unexpected extra data
    string extraData;

    if (file >> extraData)
    {
        cout << "Error: Extra data found in patients.txt!\n";
        patients.clear();
        return patients;
    }

    file.close();

    cout << "\nPatient data loaded successfully from patients.txt!\n";

    return patients;
}

// Calculate performance
Performance calculatePerformance(
    string name,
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
}

int main()
{
    cout << "=================================\n";
    cout << " HOSPITAL EMERGENCY SYSTEM\n";
    cout << " CPU SCHEDULING SIMULATOR\n";
    cout << "=================================\n";

    cout << "\nSelect Patient Input Method:\n";
    cout << "1. Manual Patient Input\n";
    cout << "2. File-based Patient Input\n";

    int choice;

    while (true)
    {
        choice = readInteger("Enter your choice: ");

        if (choice == 1 || choice == 2)
            break;

        cout << "Invalid choice! Enter 1 or 2.\n";
    }

    vector<Process> patients;

    if (choice == 1)
    {
        patients = manualInput();
    }
    else
    {
        patients = fileInput();
    }

    if (patients.empty())
    {
        cout << "\nNo valid patient data available. Program terminated.\n";
        return 0;
    }

    // Display patient information
    cout << "\n========== PATIENT LIST ==========\n";

    cout << "PID\tArrival\tTreatment\tPriority\n";

    for (const auto &p : patients)
    {
        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t\t"
             << p.priority << endl;
    }

    // Create independent copies
    vector<Process> fcfsPatients = patients;
    vector<Process> sjfPatients = patients;
    vector<Process> priorityPatients = patients;
    vector<Process> rrPatients = patients;
    vector<Process> srtfPatients = patients;

    // Run algorithms
    fcfs(fcfsPatients);

    sjf(sjfPatients);

    priorityScheduling(priorityPatients);

    int quantum =
        readPositiveInteger("\nEnter Time Quantum for Round Robin: ");

    roundRobin(rrPatients, quantum);

    srtf(srtfPatients);

    // Performance results
    vector<Performance> results = {
        calculatePerformance("FCFS", fcfsPatients),
        calculatePerformance("SJF", sjfPatients),
        calculatePerformance("Priority", priorityPatients),
        calculatePerformance("Round Robin", rrPatients),
        calculatePerformance("SRTF", srtfPatients)
    };

    // Performance comparison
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

    // Best algorithm detection
    cout << "\n========== BEST SCHEDULING ALGORITHM ==========\n";

    double bestAvgWT = results[0].avgWT;

    for (size_t i = 1; i < results.size(); i++)
    {
        if (results[i].avgWT < bestAvgWT)
        {
            bestAvgWT = results[i].avgWT;
        }
    }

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

    cout << "\nBEST ALGORITHM PERFORMANCE DETAILS\n";

    for (size_t index : bestAlgorithms)
    {
        cout << "\nAlgorithm: "
             << results[index].name << endl;

        cout << "Average WT: " << results[index].avgWT << endl;
        cout << "Average TAT: " << results[index].avgTAT << endl;
        cout << "Average RT: " << results[index].avgRT << endl;
    }

    cout << "\n------------------------------------------\n";

    return 0;
}
