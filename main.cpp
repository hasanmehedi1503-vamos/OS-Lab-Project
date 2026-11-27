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
#include "algorithms/preemptive_priority.h"

using namespace std;

struct Performance
{
    string name;
    double avgWT;
    double avgTAT;
    double avgRT;
};

// Read valid integer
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
                return value;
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

// Validate patient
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
        return false;

    usedIDs.insert(p.pid);

    return true;
}

// Initialize patient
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

    // Check extra data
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

// Display patient list
void displayPatients(const vector<Process>& patients)
{
    cout << "\n========== PATIENT LIST ==========\n";

    cout << "PID\tArrival\tTreatment\tPriority\n";

    for (const auto &p : patients)
    {
        cout << p.pid << "\t"
             << p.arrivalTime << "\t"
             << p.burstTime << "\t\t"
             << p.priority << endl;
    }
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

// Display performance comparison
void displayComparison(const vector<Performance>& results)
{
    cout << "\n\n========== SCHEDULING PERFORMANCE COMPARISON ==========\n";

    cout << left
         << setw(25) << "Algorithm"
         << setw(15) << "Avg WT"
         << setw(15) << "Avg TAT"
         << setw(15) << "Avg RT" << endl;

    cout << "-----------------------------------------------------------------------\n";

    for (const auto &r : results)
    {
        cout << left
             << setw(25) << r.name
             << setw(15) << fixed << setprecision(2) << r.avgWT
             << setw(15) << r.avgTAT
             << setw(15) << r.avgRT
             << endl;
    }

    cout << "-----------------------------------------------------------------------\n";

    // Find best algorithm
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

    cout << "\n========== BEST SCHEDULING ALGORITHM ==========\n";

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
}

// Compare all scheduling algorithms
void compareAllAlgorithms(const vector<Process>& patients)
{
    cout << "\n========== RUNNING ALL ALGORITHMS ==========\n";

    vector<Process> fcfsPatients = patients;
    vector<Process> sjfPatients = patients;
    vector<Process> priorityPatients = patients;
    vector<Process> preemptivePriorityPatients = patients;
    vector<Process> rrPatients = patients;
    vector<Process> srtfPatients = patients;

    int quantum =
        readPositiveInteger("\nEnter Time Quantum for Round Robin: ");

    fcfs(fcfsPatients);

    sjf(sjfPatients);

    priorityScheduling(priorityPatients);

    preemptivePriority(preemptivePriorityPatients);

    roundRobin(rrPatients, quantum);

    srtf(srtfPatients);

    vector<Performance> results = {

        calculatePerformance("FCFS", fcfsPatients),

        calculatePerformance("SJF", sjfPatients),

        calculatePerformance("Priority", priorityPatients),

        calculatePerformance("Preemptive Priority",
                             preemptivePriorityPatients),

        calculatePerformance("Round Robin", rrPatients),

        calculatePerformance("SRTF", srtfPatients)
    };

    displayComparison(results);
}

// Display interactive menu
void displayMenu()
{
    cout << "\n========================================\n";
    cout << "       CPU SCHEDULING MAIN MENU\n";
    cout << "========================================\n";

    cout << "1. Run FCFS Scheduling\n";
    cout << "2. Run Non-preemptive SJF Scheduling\n";
    cout << "3. Run Non-preemptive Priority Scheduling\n";
    cout << "4. Run Round Robin Scheduling\n";
    cout << "5. Run SRTF Scheduling\n";
    cout << "6. Run Preemptive Priority Scheduling\n";
    cout << "7. Compare All Algorithms\n";
    cout << "8. Exit\n";

    cout << "========================================\n";
}

// Main function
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

    displayPatients(patients);

    // Interactive menu loop
    while (true)
    {
        displayMenu();

        int menuChoice = readInteger("Enter your choice: ");

        switch (menuChoice)
        {
            case 1:
            {
                vector<Process> data = patients;
                fcfs(data);
                break;
            }

            case 2:
            {
                vector<Process> data = patients;
                sjf(data);
                break;
            }

            case 3:
            {
                vector<Process> data = patients;
                priorityScheduling(data);
                break;
            }

            case 4:
            {
                vector<Process> data = patients;

                int quantum =
                    readPositiveInteger("Enter Time Quantum: ");

                roundRobin(data, quantum);
                break;
            }

            case 5:
            {
                vector<Process> data = patients;
                srtf(data);
                break;
            }

            case 6:
            {
                vector<Process> data = patients;
                preemptivePriority(data);
                break;
            }

            case 7:
            {
                compareAllAlgorithms(patients);
                break;
            }

            case 8:
            {
                cout << "\nThank you for using Hospital Emergency System!\n";
                cout << "Program terminated successfully.\n";
                return 0;
            }

            default:
            {
                cout << "\nInvalid menu choice! Please select 1 to 8.\n";
            }
        }
    }

    return 0;
}
