#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

// Store information about each process
struct Process 
{
char name;
int arrival;
int service;
int priority;

int remaining;
int finish;
int turnaround;
double normTurn;
};

// Store algorithm number and its quantum
struct Algorithm
{
int id;
int quantum;
};

// Store the result of one scheduling algorithm
struct Result 
{
vector<vector<char>> timeline;
vector<Process> processes;
};

// Read the algorithms from the input
vector<Algorithm> readAlgorithms(string line)
{
    vector<Algorithm> algorithms;
    stringstream ss(line);
    string part;

    while (getline(ss, part, ','))
    {
        Algorithm a;
        stringstream temp(part);
        string id, quantum;

        getline(temp, id, '-');
        a.id = stoi(id);

        if (getline(temp, quantum, '-'))
            a.quantum = stoi(quantum);
        else
            a.quantum = 0;

        algorithms.push_back(a);
    }

    return algorithms;
}
// Read all processes
vector<Process> readProcesses(int n)
{
    vector<Process> processes;

    for (int i = 0; i < n; i++)
    {
        string line;
        getline(cin, line);

        stringstream ss(line);
        string part;
        Process p;

        getline(ss, part, ',');
        p.name = part[0];

        getline(ss, part, ',');
        p.arrival = stoi(part);

        getline(ss, part, ',');
        p.service = stoi(part);
        p.priority = p.service;//------------------------------------------------------------------checks

        p.remaining = p.service;
        p.finish = 0;
        p.turnaround = 0;
        p.normTurn = 0;

        processes.push_back(p);
    }
    return processes;
}
// Algorithms
void FCFS(Result& result, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;
    int finished = 0;

    vector<bool> completed(n, false);

    while (finished < n)
    {
        int selected = -1;

        // Find the first process that arrived
        for (int i = 0; i < n; i++)
        {
            if (completed[i] == false &&
                result.processes[i].arrival <= currentTime)
            {
                if (selected == -1)
                {
                    selected = i;
                }
                else if (result.processes[i].arrival <
                         result.processes[selected].arrival)
                {
                    selected = i;
                }
            }
        }

        // If no process is ready, increase time
        if (selected == -1)
        {
            currentTime++;
        }
        else
        {
            // Run the process
            int finish = currentTime + result.processes[selected].service;

            for (int t = currentTime; t < finish && t < lastInstant; t++)
            {
                result.timeline[selected][t] = '*';

                for (int i = 0; i < n; i++)
                {
                    if (i != selected &&
                        completed[i] == false &&
                        result.processes[i].arrival <= t)
                    {
                        result.timeline[i][t] = '.';
                    }
                }
            }

            // Save results
            result.processes[selected].finish = finish;
            result.processes[selected].remaining = 0;

            result.processes[selected].turnaround =
                finish - result.processes[selected].arrival;

            result.processes[selected].normTurn =
                (double)result.processes[selected].turnaround /
                result.processes[selected].service;

            completed[selected] = true;
            finished++;

            currentTime = finish;
        }
    }
}

void RR(Result& result, int quantum, int lastInstant);
void SPN_HRRN(Result& result, int algorithmId, int lastInstant);
void SRT(Result& result, int lastInstant);
void FB(Result& result, int algorithmId, int lastInstant);
void Aging(Result& result, int quantum, int lastInstant);

// Run the selected scheduling algorithm
Result runAlgorithm(vector<Process> processes, Algorithm algorithm, int lastInstant)
{
    Result result;

    result.processes = processes;
    result.timeline.resize(processes.size(), vector<char>(lastInstant, ' '));

    switch (algorithm.id)
    {
        case 1:
            FCFS(result, lastInstant);
            break;
        case 2:
            RR(result, algorithm.quantum, lastInstant);
            break;
        case 3:
        case 5:
            SPN_HRRN(result, algorithm.id, lastInstant);
            break;
        case 4:
            SRT(result, lastInstant);
            break;
        case 6:
        case 7:
            FB(result, algorithm.id, lastInstant);
            break;

        case 8:
            Aging(result, algorithm.quantum, lastInstant);
            break;
    }
    return result;
}

// Print trace output
void printTrace(Result result, int lastInstant) {

    // We will implement the required output format here

}

// Print statistics output
void printStats(Result result) {

    // We will implement the required output format here

}


int main() {
    string mode;
    string algorithmLine;

    int lastInstant;
    int n;

    // Read input
    cin >> mode;
    cin >> algorithmLine;
    cin >> lastInstant;
    cin >> n;

    cin.ignore();
    // Read algorithms
    vector<Algorithm> algorithms = readAlgorithms(algorithmLine);

    // Read processes
    vector<Process> processes = readProcesses(n);

    // Run every selected algorithm
    for (int i = 0; i < algorithms.size(); i++) 
    {
        Result result = runAlgorithm(processes,algorithms[i],lastInstant);
        if (mode == "trace")
        {
            printTrace(result, lastInstant);
        } 
        else 
        {
            printStats(result);
        }
    }

    return 0;
}