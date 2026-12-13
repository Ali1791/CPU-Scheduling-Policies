#include <queue>
#include <vector>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <queue>
#include <algorithm>

using namespace std;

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

struct Algorithm
{
    int id;
    int quantum;
};

struct Result
{
    string algorithmName;
    vector<vector<char>> timeline;
    vector<Process> processes;
};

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
        p.priority = p.service;

        p.remaining = p.service;
        p.finish = 0;
        p.turnaround = 0;
        p.normTurn = 0;

        processes.push_back(p);
    }

    return processes;
}

void FCFS(Result& result, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;
    int finished = 0;

    queue<int> ready;
    vector<bool> added(n, false);

    while (finished < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (added[i] == false &&
                result.processes[i].arrival <= currentTime)
            {
                ready.push(i);
                added[i] = true;
            }
        }

        if (ready.empty())
        {
            currentTime++;
            continue;
        }

        int selected = ready.front();
        ready.pop();

        int finish = currentTime + result.processes[selected].service;

        for (int t = currentTime; t < finish && t <= lastInstant; t++)
        {
            result.timeline[selected][t] = '*';

            for (int i = 0; i < n; i++)
            {
                if (i != selected &&
                    added[i] &&
                    result.processes[i].arrival <= t &&
                    result.processes[i].finish == 0)
                {
                    result.timeline[i][t] = '.';
                }
            }

            for (int i = 0; i < n; i++)
            {
                if (added[i] == false &&
                    result.processes[i].arrival <= t + 1)
                {
                    ready.push(i);
                    added[i] = true;
                }
            }
        }

        result.processes[selected].finish = finish;
        result.processes[selected].remaining = 0;

        result.processes[selected].turnaround =
            finish - result.processes[selected].arrival;

        result.processes[selected].normTurn =
            (double)result.processes[selected].turnaround /
            result.processes[selected].service;

        finished++;
        currentTime = finish;
    }
}

void RR(Result& result, int quantum, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;
    int finished = 0;

    queue<int> ready;
    vector<bool> added(n, false);

    while (finished < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (added[i] == false &&
                result.processes[i].arrival <= currentTime)
            {
                ready.push(i);
                added[i] = true;
            }
        }

        if (ready.empty())
        {
            currentTime++;
            continue;
        }

        int selected = ready.front();
        ready.pop();

        int runTime = quantum;

        if (result.processes[selected].remaining < quantum)
            runTime = result.processes[selected].remaining;

        for (int t = currentTime; t < currentTime + runTime; t++)
        {
            if (t <= lastInstant)
                result.timeline[selected][t] = '*';

            for (int i = 0; i < n; i++)
            {
                if (i != selected &&
                    added[i] &&
                    result.processes[i].remaining > 0)
                {
                    if (t <= lastInstant)
                        result.timeline[i][t] = '.';
                }
            }

            for (int i = 0; i < n; i++)
            {
                if (added[i] == false &&
                    result.processes[i].arrival <= t + 1)
                {
                    ready.push(i);
                    added[i] = true;
                }
            }
        }

        result.processes[selected].remaining -= runTime;
        currentTime += runTime;

        if (result.processes[selected].remaining == 0)
        {
            result.processes[selected].finish = currentTime;

            result.processes[selected].turnaround =
                currentTime - result.processes[selected].arrival;

            result.processes[selected].normTurn =
                (double)result.processes[selected].turnaround /
                result.processes[selected].service;

            finished++;
        }
        else
        {
            ready.push(selected);
        }
    }
}

void SPN_HRRN(Result& result, int algorithmId, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;
    int finished = 0;

    while (finished < n)
    {
        int selected = -1;

        for (int i = 0; i < n; i++)
        {
            if (result.processes[i].arrival <= currentTime &&
                result.processes[i].remaining > 0)
            {
                if (selected == -1)
                {
                    selected = i;
                }
                else if (algorithmId == 3 &&
                         result.processes[i].service <
                         result.processes[selected].service)
                {
                    selected = i;
                }
                else if (algorithmId == 5)
                {
                    double ratio1 =
                        (double)(currentTime -
                        result.processes[i].arrival +
                        result.processes[i].service) /
                        result.processes[i].service;

                    double ratio2 =
                        (double)(currentTime -
                        result.processes[selected].arrival +
                        result.processes[selected].service) /
                        result.processes[selected].service;

                    if (ratio1 > ratio2)
                        selected = i;
                }
            }
        }

        if (selected == -1)
        {
            currentTime++;
            continue;
        }

        int runTime = result.processes[selected].remaining;

        for (int t = currentTime;
             t < currentTime + runTime && t <= lastInstant; t++)
        {
            result.timeline[selected][t] = '*';

            for (int i = 0; i < n; i++)
            {
                if (i != selected &&
                    result.processes[i].arrival <= t &&
                    result.processes[i].remaining > 0)
                {
                    result.timeline[i][t] = '.';
                }
            }
        }

        currentTime += runTime;

        result.processes[selected].remaining = 0;
        result.processes[selected].finish = currentTime;

        result.processes[selected].turnaround =
            currentTime - result.processes[selected].arrival;

        result.processes[selected].normTurn =
            (double)result.processes[selected].turnaround /
            result.processes[selected].service;

        finished++;
    }
}

void SRT(Result& result, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;
    int finished = 0;

    while (finished < n)
    {
        int selected = -1;

        for (int i = 0; i < n; i++)
        {
            if (result.processes[i].arrival <= currentTime &&
                result.processes[i].remaining > 0)
            {
                if (selected == -1 ||
                    result.processes[i].remaining <
                    result.processes[selected].remaining)
                {
                    selected = i;
                }
            }
        }

        if (selected == -1)
        {
            currentTime++;
            continue;
        }

        if (currentTime <= lastInstant)
            result.timeline[selected][currentTime] = '*';

        for (int i = 0; i < n; i++)
        {
            if (i != selected &&
                result.processes[i].arrival <= currentTime &&
                result.processes[i].remaining > 0)
            {
                if (currentTime <= lastInstant)
                    result.timeline[i][currentTime] = '.';
            }
        }

        result.processes[selected].remaining--;
        currentTime++;

        if (result.processes[selected].remaining == 0)
        {
            result.processes[selected].finish = currentTime;

            result.processes[selected].turnaround =
                currentTime - result.processes[selected].arrival;

            result.processes[selected].normTurn =
                (double)result.processes[selected].turnaround /
                result.processes[selected].service;

            finished++;
        }
    }
}


void FB(Result& result, int algorithmId, int lastInstant)
{
    int n = result.processes.size();

    int currentTime = 0;
    int finished = 0;

    int totalService = 0;

    for (int i = 0; i < n; i++)
    {
        totalService += result.processes[i].service;
        result.processes[i].remaining =
            result.processes[i].service;
    }

    vector<queue<int>> queues(totalService + 2);

    vector<bool> added(n, false);
    vector<int> level(n, 0);
    vector<int> quantumLeft(n, 0);

    int currentProcess = -1;

    while (finished < n)
    {
        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                result.processes[i].arrival <= currentTime)
            {
                queues[0].push(i);
                added[i] = true;
            }
        }

        int highestQueue = -1;

        for (int q = 0; q < (int)queues.size(); q++)
        {
            if (!queues[q].empty())
            {
                highestQueue = q;
                break;
            }
        }

        if (currentProcess != -1 &&
            quantumLeft[currentProcess] == 0 &&
            highestQueue != -1 &&
            highestQueue <= level[currentProcess])
        {
            queues[level[currentProcess]].push(currentProcess);
            currentProcess = -1;
        }

        if (currentProcess == -1)
        {
            if (highestQueue == -1)
            {
                currentTime++;
                continue;
            }

            currentProcess = queues[highestQueue].front();
            queues[highestQueue].pop();
        }

        if (quantumLeft[currentProcess] == 0)
        {
            if (algorithmId == 6)
                quantumLeft[currentProcess] = 1;
            else
                quantumLeft[currentProcess] =
                    (1 << level[currentProcess]);
        }

        result.timeline[currentProcess][currentTime] = '*';

        result.processes[currentProcess].remaining--;

        quantumLeft[currentProcess]--;

        currentTime++;

        if (result.processes[currentProcess].remaining == 0)
        {
            result.processes[currentProcess].finish = currentTime;

            result.processes[currentProcess].turnaround =
                currentTime -
                result.processes[currentProcess].arrival;

            result.processes[currentProcess].normTurn =
                (double)result.processes[currentProcess].turnaround /
                result.processes[currentProcess].service;

            finished++;

            currentProcess = -1;
        }

        else if (quantumLeft[currentProcess] == 0)
        {
            bool anotherWaiting = false;

            for (int q = 0; q < (int)queues.size(); q++)
            {
                if (!queues[q].empty())
                {
                    anotherWaiting = true;
                    break;
                }
            }

            if (anotherWaiting)
            {
                level[currentProcess]++;

                queues[level[currentProcess]].push(currentProcess);

                currentProcess = -1;
            }

        }
    }

    for (int i = 0; i < n; i++)
    {
        int start = result.processes[i].arrival;
        int finish = result.processes[i].finish;

        for (int t = start; t < finish && t <= lastInstant; t++)
        {
            if (result.timeline[i][t] == ' ')
            {
                result.timeline[i][t] = '.';
            }
        }
    }
}


void Aging(Result& result, int quantum, int lastInstant)
{
    int n = result.processes.size();
    int currentTime = 0;

    if (quantum <= 0)
        quantum = 1;

    vector<int> ready;
    vector<bool> added(n, false);

    int previous = -1;

    while (currentTime < lastInstant)
    {
        if (previous != -1)
        {
            result.processes[previous].priority =
                result.processes[previous].service;

            ready.push_back(previous);
        }

        for (int i = 0; i < n; i++)
        {
            if (!added[i] &&
                result.processes[i].arrival <= currentTime)
            {
                ready.push_back(i);
                added[i] = true;
            }
        }

        for (int i : ready)
        {
            if (i != previous)
                result.processes[i].priority++;
        }

        int selectedPosition = -1;

        for (int i = 0; i < (int)ready.size(); i++)
        {
            int p = ready[i];

            if (selectedPosition == -1 ||
                result.processes[p].priority >
                result.processes[ready[selectedPosition]].priority)
            {
                selectedPosition = i;
            }
        }

        if (selectedPosition == -1)
        {
            currentTime++;
            previous = -1;
            continue;
        }

        int selected = ready[selectedPosition];

        ready.erase(ready.begin() + selectedPosition);

        for (int q = 0;
             q < quantum && currentTime < lastInstant;
             q++)
        {
            result.timeline[selected][currentTime] = '*';

            for (int i : ready)
            {
                result.timeline[i][currentTime] = '.';
            }

            currentTime++;
        }

        previous = selected;
    }
}


Result runAlgorithm(vector<Process> processes,
                    Algorithm algorithm,
                    int lastInstant)
{
    Result result;
    result.processes = processes;

    switch (algorithm.id)
    {
        case 1:
            result.algorithmName = "FCFS";
            break;

        case 2:
            result.algorithmName = "RR-" + to_string(algorithm.quantum);
            break;

        case 3:
            result.algorithmName = "SPN";
            break;

        case 4:
            result.algorithmName = "SRT";
            break;

        case 5:
            result.algorithmName = "HRRN";
            break;

        case 6:
            result.algorithmName = "FB-1";
            break;

        case 7:
            result.algorithmName = "FB-2i";
            break;

        case 8:
            result.algorithmName = "Aging";
            break;
    }

    result.timeline.resize(
        processes.size(),
        vector<char>(lastInstant + 1, ' ')
    );

    switch (algorithm.id)
    {
        case 1:
            FCFS(result, lastInstant);
            break;

        case 2:
            RR(result, algorithm.quantum, lastInstant);
            break;

        case 3:
            SPN_HRRN(result, algorithm.id, lastInstant);
            break;

        case 4:
            SRT(result, lastInstant);
            break;

        case 5:
            SPN_HRRN(result, algorithm.id, lastInstant);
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

void printTrace(Result result, int lastInstant)
{
    int n = result.processes.size();

    cout << left << setw(6) << result.algorithmName;

    for (int t = 0; t <= lastInstant; t++)
        cout << t % 10 << " ";

    cout << endl;

    cout << string(6 + 2 * (lastInstant + 1), '-') << endl;

    for (int i = 0; i < n; i++)
    {
        cout << left << setw(6) << result.processes[i].name;

        for (int t = 0; t <= lastInstant; t++)
            cout << "|" << result.timeline[i][t];

        cout << endl;
    }

    cout << string(6 + 2 * (lastInstant + 1), '-') << endl;
    cout << endl;
}

void printStats(Result result)
{
    int n = result.processes.size();
    double meanTurnaround = 0;
    double meanNormTurn = 0;

    cout << result.algorithmName << endl;

    cout << left << setw(11) << "Process" << "|";

    for (int i = 0; i < n; i++)
        cout << "  " << result.processes[i].name << "  |";

    cout << endl;

    cout << left << setw(11) << "Arrival" << "|";

    for (int i = 0; i < n; i++)
        cout << right << setw(3) << result.processes[i].arrival << "  |";

    cout << endl;

    cout << left << setw(11) << "Service" << "|";

    for (int i = 0; i < n; i++)
        cout << right << setw(3) << result.processes[i].service << "  |";

    cout << " Mean|" << endl;

    cout << left << setw(11) << "Finish" << "|";

    for (int i = 0; i < n; i++)
        cout << right << setw(3) << result.processes[i].finish << "  |";

    cout << "-----|" << endl;

    cout << left << setw(11) << "Turnaround" << "|";

    for (int i = 0; i < n; i++)
    {
        cout << right << setw(3)
             << result.processes[i].turnaround << "  |";

        meanTurnaround += result.processes[i].turnaround;
    }

    cout << right << setw(5) << fixed << setprecision(2)
         << meanTurnaround / n << "|" << endl;

    cout << left << setw(11) << "NormTurn" << "|";

    for (int i = 0; i < n; i++)
    {
        cout << right << setw(5) << fixed << setprecision(2)
             << result.processes[i].normTurn << "|";

        meanNormTurn += result.processes[i].normTurn;
    }

    cout << right << setw(5) << fixed << setprecision(2)
         << meanNormTurn / n << "|" << endl;

    cout << endl;
}

int main()
{
    string mode;
    string algorithmLine;

    int lastInstant;
    int n;

    cin >> mode;
    cin >> algorithmLine;
    cin >> lastInstant;
    cin >> n;

    cin.ignore();

    vector<Algorithm> algorithms = readAlgorithms(algorithmLine);

    vector<Process> processes = readProcesses(n);

    for (size_t i = 0; i < algorithms.size(); i++)
    {
        Result result = runAlgorithm(
            processes,
            algorithms[i],
            lastInstant
        );

        if (mode == "trace")
            printTrace(result, lastInstant);
        else
            printStats(result);
    }

    return 0;
}
